// PRC HOOK: see prc_hook.h. Rebuild-only test bench code (no original functions).
#include "integ/prc_hook.h"
#include "prc/ProcedureRunner.h"
#include "prc/PrcFormat.h"
#include "sg/sg_pattern_generator.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <memory>

namespace windas {

using prc::Fmt;

namespace {

struct PrcAbort {
    int status;
    std::string reason;
};

std::string Hex4(int h) { return Fmt("%04X", h & 0xFFFF); }

// Shared recorder for the UI, the host and the register proxy.
struct Recorder {
    std::vector<std::string> events;
    std::vector<PrcRegAccess> regs;
    std::vector<std::string> messages;
    std::string cause = "init";
    long long virtualMs = 0;
    int stepsRun = 0;
    int maxSteps = 0;
    const prc::CProcedureRunner* runner = nullptr;
    void Add(const std::string& s) { events.push_back(s); }
};

// IRegisterIO proxy over the session bus.
class RecordingRegs : public IRegisterIO {
public:
    RecordingRegs(CEcsMonitor& bus, Recorder& rec) : m_bus(bus), m_rec(rec) {}

    bool Exists(WORD h) const
    {
        int block = h >> 8, idx = h & 0xFF;
        if (block >= m_bus.GetBlockCount() || block >= kEcsBlockTableSize) return false;
        return idx < m_bus.GetBlock(block)->Count();
    }
    int ReadReg(WORD handle, int& value, int flags) override
    {
        int rc = m_bus.ReadReg(handle, value, flags);
        Record('R', handle, value, flags, rc);
        return rc;
    }
    int WriteReg(WORD handle, int value, int flags) override
    {
        int rc = m_bus.WriteReg(handle, value, flags);
        Record('W', handle, value, flags, rc);
        return rc;
    }

private:
    void Record(char kind, WORD handle, int value, int flags, int rc)
    {
        PrcRegAccess a;
        a.kind = kind;
        a.handle = handle;
        a.value = value;
        a.flags = flags;
        a.rc = rc;
        if (m_rec.runner) {
            prc::CProcedureRunner* r = const_cast<prc::CProcedureRunner*>(m_rec.runner);
            a.step = r->Globals().cur;
            a.code = (a.step >= 0 && a.step < prc::kSlotCount) ? r->File().Record(a.step).Code() : 0;
        }
        a.cause = m_rec.cause;
        a.missing = !Exists(handle);
        m_rec.regs.push_back(a);
        m_rec.Add(Fmt("%c %s = %d flags=%d rc=%s%s", kind, Hex4(handle).c_str(), value, flags,
                      rc == 1 ? "1" : Fmt("%08X", (unsigned)rc).c_str(), a.missing ? " MISSING" : ""));
    }
    CEcsMonitor& m_bus;
    Recorder& m_rec;
};

// char[16] name followed by more record bytes: the original prints the record pointer with %s,
// so a 16-character name without NUL runs on into the command bytes.
// UNSURE: we stop at the end of the 0x24-byte record (the original would read further).
std::string RecordName(const char* p)
{
    std::size_t n = 0;
    while (n < 0x24 && p[n]) ++n;
    return std::string(p, n);
}

class SimPrcHost : public prc::IPrcHost {
public:
    SimPrcHost(SimSession& s, IRegisterIO& regs, Recorder& rec, int sgType)
        : m_s(s), m_regs(regs), m_rec(rec), m_sgType(sgType) {}
    std::string GetRegName(WORD h) override { return RecordName(m_s.Bus().GetRegName(h)); }
    short GetRegMax(WORD h) override { return m_s.Bus().GetRegMax(h); }
    short GetRegMin(WORD h) override { return m_s.Bus().GetRegMin(h); }
    void ClearCache() override { m_s.Bus().ClearCache(); m_rec.Add("HOST clearcache"); }
    void SetGroupModeIndex(int m) override
    {
        // JobPolaritySweep/Show (0x437ea5 / 0x4383da): every GRP with a non-zero +0x10 field gets arg B
        // (+0x16) = m. The decomp copies the group to local_84 (ebp-0x84) and sets local_6e (ebp-0x6e),
        // i.e. offset +0x16, as the real host src/ui/StepDlg.cpp does. (Wave 3: this was +0x12, review
        // finding T1; see docs/rebuild_integ.md "Wave 3 safety".)
        CEcsMonitor& bus = m_s.Bus();
        for (int i = 0; i < bus.GetGroupCount() && i < kEcsGroupTableSize; ++i) {
            EcsGroup g = bus.GetGroup(i);
            if (g.ArgBSource() != 0) {
                g.raw[0x16] = static_cast<BYTE>(m);
                bus.SetGroup(i, g);
            }
        }
        m_rec.Add(Fmt("HOST groupmode %d", m));
    }
    void RunStdSequenceA() override { RunSeq("A", m_s.Std().GetData()->seqA); }
    void RunStdSequenceB() override { RunSeq("B", m_s.Std().GetData()->seqB); }
    int GetSgType() override { return m_sgType; }
    void SgSelectTiming(int signal) override { m_rec.Add(Fmt("HOST sgtiming %d", signal)); }
    void SgCopyTiming() override { m_rec.Add("HOST sgcopy"); }
    void SgSend() override { m_rec.Add("HOST sgsend"); }
    void SgSetIreWindow(int ire, int box) override { m_rec.Add(Fmt("HOST ire %d %d", ire, box)); }

private:
    // Same rules as RunStdSequenceA/B 0x43e540/0x43e69b (src/core/app/monitor_ops.cpp, not linked
    // here): list ends at reg 0 (10 entries at most), "Timer" = sleep value x 100 ms, WriteReg flags 1,
    // 0x20000002 -> " ECS syntax Error ", 0x20000001 -> " Bus is NG ! ..." and stop.
    void RunSeq(const char* which, const StdSeqEntry* seq)
    {
        m_rec.Add(std::string("HOST stdseq ") + which);
        for (int i = 0; i < 10 && seq[i].reg != 0; ++i) {
            WORD h = static_cast<WORD>(seq[i].reg);
            std::string name = RecordName(m_s.Bus().GetRegName(h));
            if (name == "Timer") {
                m_rec.virtualMs += 100LL * seq[i].value;
                m_rec.Add(Fmt("SLEEP %d", 100 * seq[i].value));
                continue;
            }
            int r = m_regs.WriteReg(h, seq[i].value, 1);
            if (r == ECS_ERR_FORMAT) Box(" ECS syntax Error ");
            if (r == ECS_ERR_COMM) { Box(" Bus is NG ! \n Check connection . "); return; }
        }
    }
    void Box(const std::string& t) { m_rec.messages.push_back(t); m_rec.Add("HOST BOX " + t); }
    SimSession& m_s;
    IRegisterIO& m_regs;
    Recorder& m_rec;
    int m_sgType;
};

class ScriptedPrcUI : public prc::IProcedureUI {
public:
    ScriptedPrcUI(Recorder& rec, const PrcRunOptions& o) : m_rec(rec), m_opt(o) {}
    bool closed = false;
    std::string title;
    std::map<int, int> sliderPos;
    std::map<int, std::string> sliderText;
    bool sliderShown[8] = {};

    void SetWindowTitle(const std::string& t) override { title = t; Add("UI title " + t); }
    void SetStepNoText(const std::string& t) override
    {
        Add("UI stepno" + t);
        if (++m_rec.stepsRun > m_rec.maxSteps)
            throw PrcAbort{PRC_RUN_STEP_LIMIT, Fmt("more than %d step executions without reaching an operator screen "
                                                   "often enough (automatic loop)", m_rec.maxSteps)};
    }
    void SetStepNameText(const std::string& t) override { Add("UI stepname" + t); }
    void ShowDebugPanel(bool s) override { Add(Fmt("UI debugpanel %d", (int)s)); }
    void ClearLog() override { Add("UI clearlog"); }
    void Log(const std::string& l) override { Add("LOG " + l); }
    void SetLogVisible(bool v) override { Add(Fmt("UI logvisible %d", (int)v)); }
    void SetSignalStatus(const std::string& t) override
    {
        std::string s = t;
        for (std::size_t p; (p = s.find("\r\n")) != std::string::npos;) s.replace(p, 2, " | ");
        Add("UI status " + s);
    }
    void ShowMessageBox(const std::string& t, unsigned type) override
    {
        m_rec.messages.push_back(t);
        Add(Fmt("BOX %u ", type) + Flat(t));
    }
    void CloseDialog() override { closed = true; Add("UI close"); }
    void SetFocus(prc::PrcFocusKind k, int i) override { Add(Fmt("UI focus %d %d", (int)k, i)); }
    void Sleep(int ms) override { m_rec.virtualMs += ms; Add(Fmt("SLEEP %d", ms)); }
    void ShowButton(int s, const std::string& l) override { Add(Fmt("BTN %d ", s) + l); }
    void HideButton(int s) override { Add(Fmt("UI hidebtn %d", s)); }
    void ShowDebugLabel(int s, const std::string& t) override { Add(Fmt("UI dbglabel %d ", s) + t); }
    void HideDebugLabel(int s) override { Add(Fmt("UI hidedbg %d", s)); }
    void ShowSlider(int i, const std::string& name, int mn, int mx, int pos, const std::string& vt) override
    {
        sliderPos[i] = pos;
        sliderText[i] = vt;
        if (i >= 0 && i < 8) sliderShown[i] = true;
        Add(Fmt("SLIDER %d [%s] %d..%d pos %d [%s]", i, name.c_str(), mn, mx, pos, vt.c_str()));
    }
    void HideSlider(int i) override
    {
        if (i >= 0 && i < 8) sliderShown[i] = false;
        Add(Fmt("UI hideslider %d", i));
    }
    void SetSliderPos(int i, int p) override { sliderPos[i] = p; Add(Fmt("UI sliderpos %d %d", i, p)); }
    void SetSliderText(int i, const std::string& t) override { sliderText[i] = t; Add(Fmt("UI slidertext %d ", i) + t); }
    int GetSliderPos(int i) override { return sliderPos[i]; }
    std::string GetSliderText(int i) override { return sliderText[i]; }
    void ShowReadbackName(int i, const std::string& n) override { Add(Fmt("RBNAME %d ", i) + n); }
    void ShowReadbackValue(int i, const std::string& t) override { Add(Fmt("RBVAL %d ", i) + t); }
    void HideReadback(int i) override { Add(Fmt("UI hiderb %d", i)); }
    void ShowProductInfo() override { Add("UI showproduct"); }
    void HideProductInfo() override { Add("UI hideproduct"); }
    std::string GetProductInfoText(int f) override
    {
        std::string t = (f >= 0 && f < 3) ? m_opt.productText[f] : std::string();
        Add(Fmt("UI productedit %d ", f) + t);
        return t;
    }
    void ShowDcnvDialog(int c, int r, int reg) override { Add(Fmt("DCNV show %d %d %s", c, r, Hex4(reg).c_str())); }
    void SelectDcnvPoint(int x, int y) override { Add(Fmt("DCNV point %d %d", x, y)); }
    // The sub-dialogs are separate areas; here they are answered with OK and nothing else.
    // NOTE (safety): the real CFactPresetDlg / CFailureDlg write registers on their own.
    void RunFactoryDialog(bool simple) override { Add(Fmt("DLG factory %d (answered OK, not modelled)", (int)simple)); }
    void RunFailureDialog() override { Add("DLG failure (answered OK, not modelled)"); }
    void RunManualSgDialog(bool ire, const std::string& t) override { Add(Fmt("DLG manualsg %d ", (int)ire) + t + " (answered OK)"); }

private:
    static std::string Flat(const std::string& t)
    {
        std::string s = t;
        for (char& c : s) if (c == '\n' || c == '\r') c = '|';
        return s;
    }
    void Add(const std::string& s) { m_rec.Add(s); }
    Recorder& m_rec;
    const PrcRunOptions& m_opt;
};

// Button preference of the simulated operator (label ids, see ButtonLabel). CANCEL last.
const int kButtonOrder[] = {1, 21, 7, 8, 5, 16, 10, 9, 18, 19, 20, 22, 23, 11, 12, 13, 14, 15, 6, 3, 4, 17, 0, 2};

int Rank(int id)
{
    for (int i = 0; i < (int)(sizeof kButtonOrder / sizeof kButtonOrder[0]); ++i)
        if (kButtonOrder[i] == id) return i;
    return 100 + id;
}

} // namespace

PrcSimResult RunProcedureOnSim(SimSession& s, const std::string& prcFile, const std::vector<int>& buttons)
{
    PrcRunOptions o;
    o.buttons = buttons;
    return RunProcedureOnSim(s, prcFile, o);
}

PrcSimResult RunProcedureOnSim(SimSession& s, const std::string& prcFile, const PrcRunOptions& opt)
{
    PrcSimResult res;
    Recorder rec;
    rec.maxSteps = opt.maxSteps;
    RecordingRegs regs(s.Bus(), rec);
    SimPrcHost host(s, regs, rec, opt.sgType);
    ScriptedPrcUI ui(rec, opt);
    LoggingPatternGenerator pg;
    prc::CMsgTable msgs;

    // Message tables: <root>\WINDAS\MSG. The session root is the folder that holds mdlsel.ins.
    std::string root = prcFile;
    {
        // prcFile = <root>/WinDAS/<CHS>/<name>.prc
        std::size_t p = root.find_last_of("/\\");
        if (p != std::string::npos) root = root.substr(0, p);   // .../WinDAS/CR1
        p = root.find_last_of("/\\");
        if (p != std::string::npos) root = root.substr(0, p);   // .../WinDAS
    }
    msgs.SetDir(root + "/Msg");

    // Chassis data as SetChassisGlobals 0x43d9a0 exposes it.
    prc::PrcChassisData chs;
    const ChsBlock* cb = s.Chs().GetData();
    const MdlBlock* mb = s.Mdl().GetData();
    const StdBlock* sb = s.Std().GetData();
    auto item = [&](int off) { return static_cast<WORD>(cb->items[off / 2]); };
    chs.regModeCount = item(0x0c);
    chs.regServiceSave = item(0x14);
    chs.regUserSave = item(0x16);
    chs.regAudioSave = item(0x18);
    chs.regColorSave = item(0x22);
    chs.regAbl = item(0x28);
    chs.regHFreq = item(0x2a);
    chs.regVFreq = item(0x2c);
    chs.regSyncStatus = item(0x2e);
    chs.regMode = item(0x32);
    for (int i = 0; i < cb->sliderCount && i < 50; ++i) {
        chs.linkFrom.push_back(cb->sliderA[i]);
        chs.linkTo.push_back(cb->sliderB[i]);
    }
    chs.sgSettleCount = cb->sgWait;
    chs.presetTimings = mb->nPre;
    chs.userTimings = mb->nAdj;
    chs.defaultTiming = mb->defaultPre;
    chs.umtNo = static_cast<WORD>(mb->umtNo);
    for (int i = 0; i < sb->count && i < 30; ++i) {
        const StdMpuBlock& b = sb->blocks[i];
        prc::PrcStdModeEntry e;
        e.enabled = b.rows != 0;              // DAT_00460660 + 0xb8 + i*0x21c
        e.block = b.block;                    // +0xbe
        for (int k = 0; k < b.n; ++k) e.indices.push_back(b.idx[k]);   // count +0xb9, idx +0xbf
        e.resetReg = b.postReg;               // +0xbc
        chs.stdModes.push_back(e);
    }
    chs.debug = false;

    prc::PrcGlobals g;
    std::unique_ptr<prc::CProcedureRunner> run(new prc::CProcedureRunner(regs, pg, host, ui, msgs, g, chs));
    rec.runner = run.get();

    std::map<int, int> visits;
    std::size_t scripted = 0;
    try {
        Bytes prcData;
        if (!ReadWholeFile(prcFile, prcData)) {
            res.status = PRC_RUN_LOAD_FAILED;
            res.stopReason = "cannot open " + prcFile;
        } else {
            run->OnInitDialogFromBytes(prcData, opt.titlePath.empty() ? prcFile : opt.titlePath);
            res.status = PRC_RUN_COMPLETED;
            res.stopReason = "procedure closed itself";
            while (!ui.closed) {
                if (res.presses >= opt.maxPresses) {
                    res.status = PRC_RUN_PRESS_LIMIT;
                    res.stopReason = Fmt("more than %d operator actions", opt.maxPresses);
                    break;
                }
                int step = g.cur;
                // ADJUST-type screen: one step up and one down on slider 0 (net zero change).
                if (opt.adjustSliders && g.slidersShown > 0 && ui.sliderShown[0] &&
                    !(opt.cancelFirstScreen && res.presses == 0)) {
                    rec.cause = "slider";
                    rec.Add(Fmt("> slider 0 +1 (step %d)", step));
                    run->OnHScroll(1, 0, 0);
                    rec.Add(Fmt("> slider 0 -1 (step %d)", step));
                    run->OnHScroll(0, 0, 0);
                }
                // Buttons on this screen.
                std::vector<int> slots;
                for (int i = 0; i < 5 && g.btnIds[i] != 0; ++i) slots.push_back(i + 1);
                int slot = 0;
                bool guard = false;
                if (opt.cancelFirstScreen && res.presses == 0) {
                    guard = true;   // ends the run after this press, like the loop guard
                    for (int sl : slots)
                        if (g.btnIds[sl - 1] == 2) slot = sl;
                } else if (scripted < opt.buttons.size()) {
                    slot = opt.buttons[scripted++];
                } else {
                    int v = visits[step]++;
                    std::vector<int> order;
                    int cancelSlot = 0;
                    for (int sl : slots) {
                        if (g.btnIds[sl - 1] == 2) { cancelSlot = sl; continue; }
                        order.push_back(sl);
                    }
                    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
                        return Rank(g.btnIds[a - 1]) < Rank(g.btnIds[b - 1]);
                    });
                    if (v < opt.maxVisits && !order.empty()) {
                        slot = order[v % order.size()];   // k-th visit -> k-th preferred button
                    } else {
                        guard = true;
                        slot = cancelSlot;
                    }
                }
                ++res.presses;
                if (guard && slot == 0) {
                    rec.cause = "esc";
                    rec.Add(Fmt("> key Esc (step %d: loop guard, no CANCEL button)", step));
                    run->PreTranslateMessage(true, 0x1B);
                } else if (slot == 0) {
                    // A screen without buttons cannot be left by the operator: Esc closes it.
                    rec.cause = "esc";
                    rec.Add(Fmt("> key Esc (step %d: no buttons shown)", step));
                    run->PreTranslateMessage(true, 0x1B);
                } else {
                    std::string label = prc::CProcedureRunner::ButtonLabel(g.btnIds[slot - 1]);
                    rec.cause = label;
                    rec.Add(Fmt("> press F%d %s (step %d%s)", slot, label.c_str(), step,
                                guard ? ", loop guard" : ""));
                    run->OnStepButton(static_cast<short>(slot));
                }
                if (guard && opt.cancelFirstScreen && res.presses == 1) {
                    res.stopReason = Fmt("operator cancelled at the first screen (step %d) with %s", step,
                                         slot ? "CANCEL" : "Esc");
                    break;
                }
                if (guard) {
                    res.status = PRC_RUN_LOOP_GUARD;
                    res.stopReason = Fmt("step %d shown more than %d times; operator gave up with %s", step,
                                         opt.maxVisits, slot ? "CANCEL" : "Esc");
                    break;
                }
            }
        }
    } catch (const PrcAbort& a) {
        res.status = a.status;
        res.stopReason = a.reason;
        rec.Add("> ABORT " + a.reason);
    }
    rec.cause = "teardown";
    run.reset();
    rec.runner = nullptr;

    res.title = ui.title;
    res.messages = rec.messages;
    res.events = std::move(rec.events);
    res.regs = std::move(rec.regs);
    res.stepsRun = rec.stepsRun;
    res.virtualMs = rec.virtualMs;
    for (const PrcRegAccess& a : res.regs)
        if (a.handle == 0xCDCD) res.writesCdcd = true;
    return res;
}

std::string PrcGoldenText(const std::string& prcName, const std::string& model, const PrcRunOptions& o,
                          const PrcSimResult& r, const std::string& winLog)
{
    static const char* const kStatus[] = {"completed", "loop_guard", "step_limit", "press_limit", "load_failed"};
    std::string t;
    t += "# prc: " + prcName + "\n";
    t += "# model: " + model + "\n";
    t += Fmt("# sg_type: %d\n", o.sgType);
    t += "# title: " + r.title + "\n";
    t += std::string("# status: ") + kStatus[r.status] + " (" + r.stopReason + ")\n";
    t += Fmt("# presses: %d  steps: %d  virtual_ms: %lld  boxes: %d\n", r.presses, r.stepsRun, r.virtualMs,
             (int)r.messages.size());
    t += "# --- events ---\n";
    for (const std::string& e : r.events) t += e + "\n";
    t += "# --- log ---\n";
    t += winLog;
    return t;
}

} // namespace windas
