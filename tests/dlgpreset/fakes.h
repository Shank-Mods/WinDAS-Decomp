// Fakes for the dlgpreset tests: register I/O, host helpers and dialog views. All of them append to
// one shared event log so tests can check the order of register traffic and UI calls.
#pragma once
#include "minitest.h"
#include "common/interfaces.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "data/std_data.h"
#include "dlgpreset/fact_preset_dlg.h"
#include "dlgpreset/preset_dlg_common.h"
#include "dlgpreset/sg_dlgs.h"
#include "dlgpreset/timing_dlgs.h"
#include "ecs/ecs_bus.h"
#include "sg/sg_ctrl.h"
#include "sg/sg_driver.h"
#include <cstdio>
#include <cstring>
#include <memory>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace dlgtest {
using namespace windas;

const std::string kRoot = WINDAS_ORIGINAL;
const std::string kData = kRoot + "/data/";

inline bool HaveOriginal() {
    if (std::FILE* f = std::fopen((kData + "CR1.chs").c_str(), "rb")) { std::fclose(f); return true; }
    std::printf("  (skipped: %s not found)\n", kData.c_str());
    return false;
}

inline std::string Hex(int v) { char b[16]; std::snprintf(b, sizeof b, "0x%04x", v & 0xffff); return b; }

struct Log {
    std::vector<std::string> ev;
    void Add(const std::string& s) { ev.push_back(s); }
    bool Has(const std::string& s) const { for (auto& e : ev) if (e == s) return true; return false; }
    int Count(const std::string& s) const { int n = 0; for (auto& e : ev) if (e == s) ++n; return n; }
    int Index(const std::string& s, int from = 0) const {
        for (int i = from; i < (int)ev.size(); ++i) if (ev[i] == s) return i;
        return -1;
    }
    // Only register traffic ("R ..." / "W ...").
    std::vector<std::string> Regs() const {
        std::vector<std::string> r;
        for (auto& e : ev) if (e.size() > 2 && (e[0] == 'R' || e[0] == 'W') && e[1] == ' ') r.push_back(e);
        return r;
    }
    void Clear() { ev.clear(); }
    void Dump() const { for (auto& e : ev) std::printf("    %s\n", e.c_str()); }
};

class FakeIO : public IRegisterIO {
public:
    explicit FakeIO(Log& l) : log(l) {}
    Log& log;
    std::map<int, int> values;     // ReadReg results by handle
    std::map<int, int> writeRc;    // WriteReg result by handle (default 0)
    int ReadReg(WORD h, int& v, int flags) override {
        auto it = values.find(h);
        v = it == values.end() ? 0 : it->second;
        log.Add("R " + Hex(h) + " f" + std::to_string(flags));
        return 0;
    }
    int WriteReg(WORD h, int v, int flags) override {
        log.Add("W " + Hex(h) + "=" + std::to_string(v) + " f" + std::to_string(flags));
        auto it = writeRc.find(h);
        return it == writeRc.end() ? 0 : it->second;
    }
};

class FakeHost : public IPresetHost {
public:
    explicit FakeHost(Log& l) : log(l) {}
    Log& log;
    int ecsType = 2;
    bool linkFailed = false;
    bool failOnEnter = false;
    bool unrelated = false;
    bool debug = false;
    std::string model = "CPD-G520";
    CMdlData* mdl = nullptr;   // if set, ModelSelectTiming copies the name like CModel::SelectTiming
    void MonitorEnterService() override { log.Add("EnterService"); if (failOnEnter) linkFailed = true; }
    void MonitorExitService() override { log.Add("ExitService"); }
    void MonitorPowerOn() override { log.Add("PowerOn"); }
    void MonitorPowerOff() override { log.Add("PowerOff"); }
    void MonitorUmtOnOffA() override { log.Add("UmtOnOffA"); }
    void RunStdSequenceA() override { log.Add("StdSeqA"); }
    void RunStdSequenceB() override { log.Add("StdSeqB"); }
    void MdlEnterSgMode(short w) override { log.Add("MdlEnterSgMode " + std::to_string(w)); }
    void MdlExitSgMode(short w) override { log.Add("MdlExitSgMode " + std::to_string(w)); }
    int ModelSelectTiming(short n) override {
        log.Add("SelectTiming " + std::to_string(n));
        if (mdl && n > 0 && n <= 30) {
            MdlBlock* b = mdl->GetData();
            SgModelTiming t{};
            std::memcpy(t.signalName, b->pre[n - 1].name, 15);
            t.modeNo = n;
            std::memcpy(b->curTiming, &t, sizeof t);
        }
        return 1;
    }
    int DownloadPresetTimings() override { log.Add("DownloadPresetTimings"); return 1; }
    void Sleep(int ms) override { log.Add("Sleep " + std::to_string(ms)); }
    void AfxMessageBox(const std::string& t) override { log.Add("AfxMsg " + t); }
    int EcsType() const override { return ecsType; }
    bool EcsLinkFailed() const override { return linkFailed; }
    bool UnrelatedStateFlag() const override { return unrelated; }
    bool DebugMode() const override { return debug; }
    std::string ModelName() const override { return model; }
};

// Common IPresetDlgView part of every fake view.
struct FakeViewState {
    explicit FakeViewState(Log& l) : log(l) {}
    Log& log;
    std::map<int, std::string> text;
    std::map<int, int> shown;          // last ShowControl per id
    std::deque<int> msgAnswers;        // MessageBox answers (default IDYES)
    std::vector<std::string> messages;
    int focus = 0;
    int ended = -1;
    std::map<int, int> scrollPos;
    std::map<int, std::vector<std::string>> lists;
    std::map<int, int> curSel;
};

#define FAKE_DLG_VIEW_METHODS                                                                        \
    void ShowControl(int id, int s) override { st.shown[id] = s; st.log.Add("Show " + Hex(id) + " " + std::to_string(s)); } \
    void SetControlText(int id, const std::string& t) override { st.text[id] = t; st.log.Add("Text " + Hex(id) + " '" + t + "'"); } \
    std::string GetControlText(int id) override { return st.text[id]; }                             \
    void SetFocusControl(int id) override { st.focus = id; st.log.Add("Focus " + Hex(id)); }         \
    int GetFocusControl() override { return st.focus; }                                              \
    int MessageBox(const std::string& t, int type) override {                                        \
        st.messages.push_back(t); st.log.Add("MsgBox " + t + " /" + std::to_string(type));           \
        if (st.msgAnswers.empty()) return kIDYES;                                                    \
        int a = st.msgAnswers.front(); st.msgAnswers.pop_front(); return a; }                        \
    void EndDialog(int r) override { st.ended = r; st.log.Add("EndDialog " + std::to_string(r)); }

#define FAKE_LIST_METHODS                                                                            \
    void ListReset(int id) override { st.lists[id].clear(); st.log.Add("ListReset " + Hex(id)); }    \
    void ListAdd(int id, const std::string& t) override { st.lists[id].push_back(t); st.log.Add("ListAdd " + Hex(id) + " '" + t + "'"); } \
    int ListGetCurSel(int id) override { auto it = st.curSel.find(id); return it == st.curSel.end() ? -1 : it->second; } \
    void ListSetCurSel(int id, int i) override { st.curSel[id] = i; st.log.Add("SetCurSel " + Hex(id) + " " + std::to_string(i)); }

#define FAKE_GRID_METHODS                                                                            \
    void GridSetCols(int, int n) override { st.log.Add("Grid Cols " + std::to_string(n)); }          \
    void GridSetRows(int, int n) override { st.log.Add("Grid Rows " + std::to_string(n)); }          \
    void GridSetCol(int, int c) override { col = c; }                                                \
    void GridSetRow(int, int r) override { row = r; }                                                \
    void GridSetColWidth(int, int c, int w) override { st.log.Add("Grid ColWidth " + std::to_string(c) + " " + std::to_string(w)); } \
    void GridSetRowHeight(int, int r, int h) override { st.log.Add("Grid RowHeight " + std::to_string(r) + " " + std::to_string(h)); } \
    void GridSetCellAlignment(int, int) override {}                                                  \
    void GridSetText(int, const std::string& t) override { cells[{row, col}] = t; st.log.Add("Grid Text " + std::to_string(row) + "," + std::to_string(col) + " '" + t + "'"); } \
    int GridGetRow(int) override { return row; }                                                     \
    int GridGetCol(int) override { return col; }                                                     \
    int GridGetCols(int) override { return cols; }                                                   \
    int row = 0, col = 0, cols = 0;                                                                  \
    std::map<std::pair<int, int>, std::string> cells;                                                \
    std::string Cell(int r, int c) { return cells[std::make_pair(r, c)]; }

class FakeFactPresetView : public IFactPresetView {
public:
    explicit FakeFactPresetView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    FAKE_LIST_METHODS
    void SetCourierFont(int id) override { st.log.Add("Font " + Hex(id)); }
    void SetScrollRange(int id, int lo, int hi) override {
        st.log.Add("ScrollRange " + Hex(id) + " " + std::to_string(lo) + ".." + std::to_string(hi)); }
    void SetScrollPos(int id, int p) override { st.scrollPos[id] = p; }
    int GetScrollPos(int id) override { return st.scrollPos[id]; }
    void BeginWaitCursor() override { st.log.Add("BeginWait"); }
    void EndWaitCursor() override { st.log.Add("EndWait"); }
    void FlushKeyMessages() override { st.log.Add("FlushKeys"); }
    void DoModalManualSg() override { st.log.Add("DoModalManualSg"); }
};

class FakeControlSgView : public IControlSgView {
public:
    explicit FakeControlSgView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    FAKE_LIST_METHODS
    void SetCheck(int id, int c) override { st.log.Add("Check " + Hex(id) + " " + std::to_string(c)); }
};

class FakePlainView : public IPresetDlgView {
public:
    explicit FakePlainView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
};

class FakeManualSgView : public IManualSgView {
public:
    explicit FakeManualSgView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    FAKE_GRID_METHODS
};

class FakeDcnvView : public IDcnvPointView {
public:
    explicit FakeDcnvView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    FAKE_GRID_METHODS
    void MoveWindow(int x, int y, int w, int h, bool) override {
        st.log.Add("Move " + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(w) + "," + std::to_string(h)); }
    void NotifyStepDialog(unsigned m) override { st.log.Add("Notify " + Hex((int)m)); }
};

class FakeDownloadView : public IDownloadTimingDlgView {
public:
    explicit FakeDownloadView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    FAKE_LIST_METHODS
    void SetProgressRange(int id, int lo, int hi) override {
        st.log.Add("ProgressRange " + Hex(id) + " " + std::to_string(lo) + ".." + std::to_string(hi)); }
};

class FakeUmtView : public IUmtInitView {
public:
    explicit FakeUmtView(Log& l) : st(l) {}
    FakeViewState st;
    FAKE_DLG_VIEW_METHODS
    void SetProgressPos(int id, int p) override { st.log.Add("Progress " + Hex(id) + " " + std::to_string(p)); }
};

// A loaded model: real .mdl / .chs / .std / bus files from the original data folder.
struct Rig {
    Log log;
    CMdlData mdl;
    CChsData chs;
    CStdData stdData;
    CEcsBus bus;
    FakeIO io{log};
    FakeHost host{log};
    SgState sgState;
    RecordingSgDriver drv;
    RecordingSgHost sgHost;
    CSgCtrl sg{sgState, drv, sgHost};
    bool ok = false;

    Rig(const std::string& mdlFile, const std::string& chsFile, const std::string& stdFile,
        const std::string& busFile) {
        ok = mdl.Load(kData + mdlFile) != 0 && chs.Load(kData + chsFile) != 0 &&
             stdData.Load(kData + stdFile) != 0 && bus.LoadFile(kData + busFile) != 0;
        host.mdl = &mdl;
        sgState.sgType = 9;   // eVilla: SgOutput sends nothing
    }
    PresetDlgEnv Env() {
        PresetDlgEnv e;
        e.bus = &bus; e.io = &io; e.mdl = &mdl; e.chs = &chs; e.std = &stdData;
        e.sg = &sg; e.sgState = &sgState; e.host = &host;
        return e;
    }
    short Item(int off) const { return chs.GetData()->items[off / 2]; }
    short Handle(int i) const { return chs.GetData()->timing.handles[i]; }
};

} // namespace dlgtest
