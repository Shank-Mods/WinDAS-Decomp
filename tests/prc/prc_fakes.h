// Fakes for the procedure engine tests: one shared event list records register traffic,
// pattern-generator calls, host calls and UI calls in the order they happen.
#pragma once
#include "prc/ProcedureRunner.h"
#include "prc/PrcFormat.h"
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace prctest {

using namespace windas;
using namespace windas::prc;

struct EventLog {
    std::vector<std::string> ev;
    void Add(const std::string& s) { ev.push_back(s); }
    // Events whose text starts with one of the prefixes, in order.
    std::vector<std::string> Filter(const std::vector<std::string>& prefixes, size_t from = 0) const {
        std::vector<std::string> out;
        for (size_t i = from; i < ev.size(); ++i)
            for (const std::string& p : prefixes)
                if (ev[i].compare(0, p.size(), p) == 0) { out.push_back(ev[i]); break; }
        return out;
    }
};

inline std::string H(int handle) { return Fmt("%02X:%02X", (handle >> 8) & 0xff, handle & 0xff); }

class FakeRegisterIO : public IRegisterIO {
public:
    explicit FakeRegisterIO(EventLog& log) : m_log(log) {}
    std::map<int, int> values;          // current register values
    std::map<int, std::vector<int>> script;   // queued read results per register (consumed first)
    std::set<int> failRead, failWrite;  // registers whose access fails (ECS_ERR_COMM)
    int ReadReg(WORD handle, int& value, int flags) override {
        (void)flags;
        if (failRead.count(handle)) { m_log.Add("R " + H(handle) + " FAIL"); return ECS_ERR_COMM; }
        auto s = script.find(handle);
        if (s != script.end() && !s->second.empty()) {
            values[handle] = s->second.front();
            s->second.erase(s->second.begin());
        }
        value = values[handle];
        m_log.Add("R " + H(handle) + Fmt(" -> %d", value));
        return ECS_OK;
    }
    int WriteReg(WORD handle, int value, int flags) override {
        (void)flags;
        if (failWrite.count(handle)) { m_log.Add("W " + H(handle) + Fmt(" = %d FAIL", value)); return ECS_ERR_COMM; }
        values[handle] = value;
        m_log.Add("W " + H(handle) + Fmt(" = %d", value));
        return ECS_OK;
    }
private:
    EventLog& m_log;
};

class FakePG : public IPatternGenerator {
public:
    explicit FakePG(EventLog& log) : m_log(log) {}
    void SetSignal(int s) override { m_log.Add(Fmt("SG signal %d", s)); }
    void SetPattern(int p) override { m_log.Add(Fmt("SG pattern %d", p)); }
    void SetColor(int c) override { m_log.Add(Fmt("SG color %d", c)); }
private:
    EventLog& m_log;
};

class FakeHost : public IPrcHost {
public:
    explicit FakeHost(EventLog& log) : m_log(log) {}
    std::map<int, std::string> names;
    std::map<int, short> mins, maxs;
    int sgType = 0;
    std::string GetRegName(WORD h) override {
        auto it = names.find(h);
        return it != names.end() ? it->second : H(h);
    }
    short GetRegMax(WORD h) override { auto it = maxs.find(h); return it != maxs.end() ? it->second : (short)255; }
    short GetRegMin(WORD h) override { auto it = mins.find(h); return it != mins.end() ? it->second : (short)0; }
    void ClearCache() override { m_log.Add("HOST clearcache"); }
    void SetGroupModeIndex(int m) override { m_log.Add(Fmt("HOST groupmode %d", m)); }
    void RunStdSequenceA() override { m_log.Add("HOST seqA"); }
    void RunStdSequenceB() override { m_log.Add("HOST seqB"); }
    int GetSgType() override { return sgType; }
    void SgCopyTiming() override { m_log.Add("HOST sgcopy"); }
    void SgSend() override { m_log.Add("HOST sgsend"); }
    void SgSetIreWindow(int ire, int box) override { m_log.Add(Fmt("HOST ire %d %d", ire, box)); }
private:
    EventLog& m_log;
};

class FakeUI : public IProcedureUI {
public:
    explicit FakeUI(EventLog& log) : m_log(log) {}
    long long sleptMs = 0;
    bool closed = false;
    std::string title;
    std::string productText[3];
    std::map<int, int> sliderPos;
    std::map<int, std::string> sliderText;
    std::vector<std::string> logLines;   // current contents of the log list box

    void SetWindowTitle(const std::string& t) override { title = t; m_log.Add("UI title " + t); }
    void SetStepNoText(const std::string& t) override { m_log.Add("UI stepno" + t); }
    void SetStepNameText(const std::string& t) override { m_log.Add("UI stepname" + t); }
    void ShowDebugPanel(bool s) override { m_log.Add(Fmt("UI debugpanel %d", (int)s)); }
    void ClearLog() override { logLines.clear(); m_log.Add("UI clearlog"); }
    void Log(const std::string& l) override { logLines.push_back(l); m_log.Add("LOG " + l); }
    void SetLogVisible(bool v) override { m_log.Add(Fmt("UI logvisible %d", (int)v)); }
    void SetSignalStatus(const std::string& t) override { m_log.Add("UI status " + t); }
    void ShowMessageBox(const std::string& t, unsigned type) override { m_log.Add(Fmt("BOX %u ", type) + t); }
    void CloseDialog() override { closed = true; m_log.Add("UI close"); }
    void SetFocus(PrcFocusKind k, int i) override { m_log.Add(Fmt("UI focus %d %d", (int)k, i)); }
    void Sleep(int ms) override { sleptMs += ms; m_log.Add(Fmt("SLEEP %d", ms)); }
    void ShowButton(int s, const std::string& l) override { m_log.Add(Fmt("BTN %d ", s) + l); }
    void HideButton(int s) override { m_log.Add(Fmt("UI hidebtn %d", s)); }
    void ShowDebugLabel(int s, const std::string& t) override { m_log.Add(Fmt("UI dbglabel %d ", s) + t); }
    void HideDebugLabel(int s) override { m_log.Add(Fmt("UI hidedbg %d", s)); }
    void ShowSlider(int i, const std::string& name, int mn, int mx, int pos, const std::string& vt) override {
        sliderPos[i] = pos;
        sliderText[i] = vt;
        m_log.Add(Fmt("SLIDER %d [%s] %d..%d pos %d [%s]", i, name.c_str(), mn, mx, pos, vt.c_str()));
    }
    void HideSlider(int i) override { m_log.Add(Fmt("UI hideslider %d", i)); }
    void SetSliderPos(int i, int p) override { sliderPos[i] = p; m_log.Add(Fmt("UI sliderpos %d %d", i, p)); }
    void SetSliderText(int i, const std::string& t) override { sliderText[i] = t; m_log.Add(Fmt("UI slidertext %d ", i) + t); }
    int GetSliderPos(int i) override { return sliderPos[i]; }
    std::string GetSliderText(int i) override { return sliderText[i]; }
    void ShowReadbackName(int i, const std::string& n) override { m_log.Add(Fmt("RBNAME %d ", i) + n); }
    void ShowReadbackValue(int i, const std::string& t) override { m_log.Add(Fmt("RBVAL %d ", i) + t); }
    void HideReadback(int i) override { m_log.Add(Fmt("UI hiderb %d", i)); }
    void ShowProductInfo() override { m_log.Add("UI showproduct"); }
    void HideProductInfo() override { m_log.Add("UI hideproduct"); }
    std::string GetProductInfoText(int f) override { return productText[f]; }
    void ShowDcnvDialog(int c, int r, int reg) override { m_log.Add(Fmt("DCNV show %d %d %d", c, r, reg)); }
    void SelectDcnvPoint(int x, int y) override { m_log.Add(Fmt("DCNV point %d %d", x, y)); }
    void RunFactoryDialog(bool simple) override { m_log.Add(Fmt("DLG factory %d", (int)simple)); }
    void RunFailureDialog() override { m_log.Add("DLG failure"); }
    void RunManualSgDialog(bool ire, const std::string& t) override { m_log.Add(Fmt("DLG manualsg %d ", (int)ire) + t); }
private:
    EventLog& m_log;
};

// Bundles everything a runner needs.
struct Rig {
    EventLog log;
    FakeRegisterIO regs{log};
    FakePG pg{log};
    FakeHost host{log};
    FakeUI ui{log};
    CMsgTable msgs;
    PrcGlobals g;
    PrcChassisData chs;
    Rig() {
        // CR1.chs special registers (read from original/windas/data/CR1.chs, see test notes).
        chs.regModeCount = 0x1008;
        chs.regServiceSave = 0x0300;
        chs.regUserSave = 0x0301;
        chs.regAudioSave = 0x0000;
        chs.regColorSave = 0x0302;
        chs.regAbl = 0x0507;
        chs.regHFreq = 0x0500;
        chs.regVFreq = 0x0501;
        chs.regSyncStatus = 0x0504;
        chs.regMode = 0x0505;
        chs.sgSettleCount = 0;
        chs.presetTimings = 20;
        chs.userTimings = 20;
        chs.defaultTiming = 101;
    }
};

// Builds .prc images in memory for synthetic tests.
struct PrcBuilder {
    std::vector<PrcRecord> recs;
    PrcBuilder() {
        PrcRecord h;
        for (BYTE& b : h.raw) b = 0xCD;
        std::memcpy(h.raw, "TEST.chs", 9);
        std::memcpy(h.raw + 0x0C, "Synthetic", 10);
        recs.push_back(h);
    }
    // Adds a step with no SG change (255/255/255) and no wait; returns its step number.
    int Add(BYTE code, const char* name = "step") {
        PrcRecord r;
        std::memset(r.raw, 0, sizeof(r.raw));
        std::strncpy((char*)r.raw, name, 19);
        r.raw[REC_SIGNAL] = 0xff;
        r.raw[REC_PATTERN] = 0xff;
        r.raw[REC_RGB] = 0xff;
        r.raw[REC_CODE] = code;
        recs.push_back(r);
        return (int)recs.size() - 1;
    }
    PrcRecord& At(int i) { return recs[i]; }
    void U8(int step, int off, int v) { recs[step].raw[off] = (BYTE)v; }
    void U16(int step, int off, int v) {
        recs[step].raw[off] = (BYTE)(v & 0xff);
        recs[step].raw[off + 1] = (BYTE)((v >> 8) & 0xff);
    }
    void FillU16(int step, int off, int n, int v) { for (int i = 0; i < n; ++i) U16(step, off + 2 * i, v); }
    void Screen(int step, std::vector<int> msgs, std::vector<int> btns, std::vector<int> jumps) {
        FillU16(step, 0x1A, 8, 0xFFFF);
        for (size_t i = 0; i < msgs.size(); ++i) U16(step, 0x1A + 2 * (int)i, msgs[i]);
        for (size_t i = 0; i < btns.size(); ++i) U8(step, 0x2A + (int)i, btns[i]);
        for (size_t i = 0; i < jumps.size(); ++i) U8(step, 0x2F + (int)i, jumps[i]);
    }
    Bytes Build() {
        int end = Add(STEP_END, "END");
        recs[0].raw[0x2A] = (BYTE)(end & 0xff);
        recs[0].raw[0x2B] = (BYTE)(end >> 8);
        Bytes out;
        for (const PrcRecord& r : recs) out.insert(out.end(), r.raw, r.raw + kRecordSize);
        return out;
    }
};

} // namespace prctest
