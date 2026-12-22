// Test doubles for the dlgdata area: a register bus over the real CR1/G1 tables whose ReadReg/WriteReg
// go to a memory map (and are recorded), a view that records every UI call, and a monitor-ops fake.
#pragma once
#include "minitest.h"
#include "data/chs_data.h"
#include "data/data_io.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include "dlgdata/dlg_common.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace dlgtest {

using namespace windas;

#define CHECK_STR(a, b) do { std::string _sa = (a), _sb = (b); if (_sa != _sb) { \
    std::printf("  FAIL %s:%d: %s == %s (got \"%s\" vs \"%s\")\n", __FILE__, __LINE__, #a, #b, \
    _sa.c_str(), _sb.c_str()); ++minitest::Failures(); } } while (0)

inline const std::string& Root() { static std::string r = WINDAS_ORIGINAL; return r; }
inline std::string DataPath(const std::string& f) { return Root() + "/data/" + f; }
inline bool HaveOriginal()
{
    if (DataFileExists(DataPath("CR1.std"))) return true;
    std::printf("  (skipped: %s not found)\n", Root().c_str());
    return false;
}

struct RegOp {
    char kind;      // 'R' or 'W'
    WORD handle;
    int value;
    int flags;
    int row;        // arg B of the register's group at the time of the call (-1 if the group has no row)
};

// CEcsMonitor with the real tables, but ReadReg/WriteReg answered from memory.
class FakeBus : public CEcsMonitor {
public:
    std::map<long, int> mem;          // key: handle | (row+1) << 16
    std::vector<RegOp> ops;
    std::map<long, int> failRead;     // key -> result code to return
    std::map<long, int> failWrite;
    std::map<WORD, int> failReadAnyRow;   // handle -> result code, whatever the row
    int clearCacheMark = 0;

    static long Key(WORD h, int row) { return (long)h | ((long)(row + 1) << 16); }

    int RowOf(WORD h) const
    {
        int regIdx = GetBlockStart((h >> 8) & 0xff) + (h & 0xff);
        EcsReg r = GetReg(regIdx);
        int grp = (signed char)r.Group();
        if (grp <= 0) return -1;
        EcsGroup g = GetGroup(grp);
        return g.ArgBSource() ? (int)(signed char)g.ArgB() : -1;
    }
    int ReadReg(WORD handle, int& value, int flags) override
    {
        int row = RowOf(handle);
        ops.push_back({'R', handle, 0, flags, row});
        auto f = failRead.find(Key(handle, row));
        if (f != failRead.end()) return f->second;
        auto fa = failReadAnyRow.find(handle);
        if (fa != failReadAnyRow.end()) return fa->second;
        auto it = mem.find(Key(handle, row));
        value = it == mem.end() ? 0 : it->second;
        ops.back().value = value;
        return ECS_OK;
    }
    int WriteReg(WORD handle, int value, int flags) override
    {
        int row = RowOf(handle);
        ops.push_back({'W', handle, value, flags, row});
        auto f = failWrite.find(Key(handle, row));
        if (f != failWrite.end()) return f->second;
        mem[Key(handle, row)] = value;
        return ECS_OK;
    }
};

class FakeMonitor : public IMonitorOps {
public:
    std::vector<std::string> calls;
    void MonitorEnterService() override { calls.push_back("EnterService"); }
    void MonitorExitService() override { calls.push_back("ExitService"); }
    void RunStdSequenceA() override { calls.push_back("SeqA"); }
    void RunStdSequenceB() override { calls.push_back("SeqB"); }
    void MonitorPowerOn() override { calls.push_back("PowerOn"); }
    void MonitorPowerOff() override { calls.push_back("PowerOff"); }
};

// Records every view call as a line of text; message boxes answer from a queue (default IDOK/IDYES).
class RecordingView {
public:
    std::vector<std::string> calls;
    std::vector<std::string> boxes;
    std::vector<std::string> log;
    std::vector<int> answers;
    std::map<int, std::string> texts;
    std::map<int, int> shown;
    std::map<int, bool> enabled;
    int endResult = -1;
    FileDialogResult fileResult;
    FileDialogRequest lastFileReq;

    int Answer(int type)
    {
        if (!answers.empty()) { int a = answers.front(); answers.erase(answers.begin()); return a; }
        return type == kMB_YESNO ? kIDYES : kIDOK;
    }
};

// Implements every view interface of the area on top of RecordingView.
template <class Iface>
class FakeViewT : public Iface, public RecordingView {
public:
    void ShowControl(int id, int n) override { shown[id] = n; calls.push_back("Show " + std::to_string(id) + " " + std::to_string(n)); }
    void EnableControl(int id, bool e) override { enabled[id] = e; calls.push_back("Enable " + std::to_string(id) + " " + std::to_string(e)); }
    void SetControlText(int id, const std::string& t) override { texts[id] = t; calls.push_back("Text " + std::to_string(id) + " " + t); }
    int MessageBox(const std::string& t, int type) override { boxes.push_back(t); calls.push_back("Box " + t); return Answer(type); }
    void EndDialog(int r) override { endResult = r; calls.push_back("End " + std::to_string(r)); }
};

template <class Iface>
class FakeDataViewT : public FakeViewT<Iface> {
public:
    std::vector<int> progress;
    void LogAdd(int, const std::string& s) override { this->log.push_back(s); }
    void LogReset(int) override { this->log.clear(); }
    void SetProgressRange(int, int, int) override {}
    void SetProgressPos(int, int p) override { progress.push_back(p); }
    FileDialogResult RunFileDialog(const FileDialogRequest& r) override { this->lastFileReq = r; return this->fileResult; }
};

// A loaded chassis: std, chs, tables in a FakeBus, and the globals that point at them.
struct Chassis {
    CStdData std;
    CChsData chs;
    CMdlData mdl;
    std::unique_ptr<FakeBus> bus{new FakeBus()};
    FakeMonitor monitor;
    MemorySettings settings;
    DlgGlobals g;
    std::vector<int> sleeps;
    bool ok = false;

    Chassis(const std::string& stdFile, const std::string& chsFile, const std::string& busFile)
    {
        ok = std.Load(DataPath(stdFile)) != 0 && chs.Load(DataPath(chsFile)) != 0 &&
             bus->LoadFile(DataPath(busFile)) != 0;
        g.ecs = bus.get();
        g.std = &std;
        g.chs = &chs;
        g.mdl = &mdl;
        g.settings = &settings;
        g.monitor = &monitor;
        g.sleepMs = [this](int ms) { sleeps.push_back(ms); };
    }
};

} // namespace dlgtest
