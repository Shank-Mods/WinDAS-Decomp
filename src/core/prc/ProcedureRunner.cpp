#include "prc/ProcedureRunner.h"
#include "prc/PrcButtonLabels.h"
#include "prc/PrcFormat.h"
#include <cstring>

namespace windas {
namespace prc {

namespace {
// MSVC6 sscanf "%d" / "%ld" into a variable; false (variable untouched) when no digits.
bool ScanDecimal(const std::string& s, long& out) {
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || (s[i] >= '\t' && s[i] <= '\r'))) ++i;
    bool neg = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) { neg = (s[i] == '-'); ++i; }
    if (i >= s.size() || s[i] < '0' || s[i] > '9') return false;
    unsigned long v = 0;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') { v = v * 10ul + (unsigned long)(s[i] - '0'); ++i; }
    out = neg ? (long)(0ul - v) : (long)v;
    return true;
}

// MSVC6 atoi (no overflow check).
int MsAtoi(const std::string& s) {
    long v = 0;
    if (!ScanDecimal(s, v)) return 0;
    return (int)v;
}
} // namespace

PrcGlobals::PrcGlobals() {
    // The originals are zero-initialised .bss globals.
    std::memset(rsvRegs, 0, sizeof(rsvRegs));
    std::memset(rsvVals, 0, sizeof(rsvVals));
    rsvValid = 0;
    std::memset(rgbVals, 0, sizeof(rgbVals));
    std::memset(btnIds, 0, sizeof(btnIds));
    std::memset(jumps, 0, sizeof(jumps));
    std::memset(msgIds, 0, sizeof(msgIds));
    std::memset(adjRegs, 0, sizeof(adjRegs));
    std::memset(monRegs, 0, sizeof(monRegs));
    std::memset(monDelays, 0, sizeof(monDelays));
    std::memset(monVals, 0, sizeof(monVals));
    std::memset(linked, 0, sizeof(linked));
    std::memset(productRegs, 0, sizeof(productRegs));
    std::memset(sliderPos, 0, sizeof(sliderPos));
    std::memset(sliderMin, 0, sizeof(sliderMin));
    std::memset(sliderMax, 0, sizeof(sliderMax));
    sel = keyDelta = newValue = 0;
    focus = shift = buttonsShown = slidersShown = readbacksShown = 0;
    stepCount = cur = autoAdvance = 0;
    dcnvCond = 0;
    std::memset(dcnvTable, 0, sizeof(dcnvTable));
    dcnvX = dcnvY = 0;
    std::memset(rowJumps, 0, sizeof(rowJumps));
    gridCols = 3;     // 0x45bab4/0x45bab6 are initialised data (3, 3)
    gridRows = 3;
    dcnvResetReg = 0;
    sgSignal = sgPattern = sgColor = sgColorFlag = 0;
    ire = box = 0;
    sgSignalSame = sgColorSame = 0;
    procOpen = 0;
    activeRunner = nullptr;
}

CProcedureRunner::CProcedureRunner(IRegisterIO& regs, IPatternGenerator& pg, IPrcHost& host,
                                   IProcedureUI& ui, const CMsgTable& msgs, PrcGlobals& g,
                                   const PrcChassisData& chs)
    : m_regs(regs), m_pg(pg), m_host(host), m_ui(ui), m_msgs(msgs), m_g(g), m_chs(chs),
      m_productMode(0) {
    std::memset(m_blank.raw, 0, sizeof(m_blank.raw));
    m_blank.raw[REC_CODE] = STEP_EMPTY;
    // DEVIATION: the original never initialises the SG-type-9 colour toggle fields (the dialog
    // is a stack object), so their first use reads garbage. We start with "no registers"
    // (0xFFFF), which makes RunSteps skip SetInternalColor until JOB_SG_SET has run.
    for (int i = 0; i < 3; ++i) { m_toggleFlag[i] = 0; m_toggleReg[i] = -1; }
    // 0x42d584: DAT_004604f8 = this; gUnrelatedStateFlag (0x46058e) = 1. The interpreter globals
    // themselves are NOT reset here (V1..V100, reserve registers, DCNV table survive).
    m_g.activeRunner = this;
    m_g.procOpen = 1;
}

// Original: 0x42dd67 CPrcRunDlg::~CPrcRunDlg
// Original: 0x4387a0 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CStepDlg 0x42dd67; if (flags & 1) CObject::operator delete)
// State part only: gUnrelatedStateFlag = 0. (g_pStepDlg is left dangling in the original; we
// clear it if it still points here.) Deleting the 5+5+8x5 control objects (only 4 of the 8
// read-back statics per array: ORIGINAL BUG leak), the 6 fonts, the 7 brushes, the 3 product
// edits and the CDcnvPointDlg (DestroyWindow + delete) is the shell's job.
CProcedureRunner::~CProcedureRunner() {
    m_g.procOpen = 0;
    if (m_g.activeRunner == this) m_g.activeRunner = nullptr;   // DEVIATION: original leaves it set
}

void CProcedureRunner::SetSgToggleState(const short flags[3], const short regs[3]) {
    for (int i = 0; i < 3; ++i) { m_toggleFlag[i] = flags[i]; m_toggleReg[i] = regs[i]; }
}

const PrcRecord& CProcedureRunner::Rec(int i) const {
    // DEVIATION: the original indexes its 256-slot array with any step number (e.g. a header
    // step count above 256 lets cur run past it). Out-of-range steps read as an empty slot.
    if (i < 0 || i >= kSlotCount) return m_blank;
    return m_file.Record(i);
}

std::string CProcedureRunner::RegName(int handle) {
    return m_host.GetRegName((WORD)handle);
}

std::string CProcedureRunner::ButtonLabel(int id) {
    // DEVIATION: the original indexes its 24-entry label table without a check.
    if (id < 0 || id >= 24) return std::string();
    return g_prcButtonLabels.label[id];   // InitPrcButtonLabels 0x42d3ed
}

std::string CProcedureRunner::LoadMsg(int table, int number) {
    std::string text, path;
    if (!m_msgs.LoadMsg(table, number, text, &path)) {
        // Catch handler 0x42220b: "FILE OPEN ERR(" + path + ")".
        m_ui.ShowMessageBox("FILE OPEN ERR(" + path + ")", PRC_MB_OK);
        return std::string();
    }
    return text;
}

// ---------------------------------------------------------------------------------------------
// Dialog setup
// ---------------------------------------------------------------------------------------------

// Original: 0x42f074 CStepDlg::LoadPrc (window title part; the file was read by CPrcFile)
void CProcedureRunner::LoadPrc(const std::string& titlePath) {
    std::string padded = Fmt("%-15s", titlePath.c_str());
    std::string mid = padded.size() > 2 ? padded.substr(2) : std::string();   // CString::Mid(2)
    std::string title = Fmt(" %-12s:", mid.c_str()) + Fmt("%-30s", m_file.Header().Title().c_str());
    m_ui.SetWindowTitle(title);
}

// Original: 0x42e3e7 CStepDlg::OnInitDialog (procedure part, after the controls are created)
void CProcedureRunner::OnInitDialogFromBytes(const Bytes& prcData, const std::string& titlePath) {
    m_g.autoAdvance = 0;
    m_file.PresetSlots();
    for (int i = 0; i < 0x65; ++i) m_g.vars.Vset[i] = 0;   // V values themselves survive
    for (int i = 0; i < 25; ++i) m_g.rsvRegs[i] = -1;
    m_g.rsvValid = 0;
    m_g.dcnvCond = 0;
    m_file.LoadFromBytes(prcData);
    LoadPrc(titlePath);
    m_g.stepCount = m_file.Header().StepCount();
    ResetSgCache();
    m_g.cur = 1;
    RunSteps();
}

bool CProcedureRunner::OnInitDialog(const std::string& prcPath) {
    Bytes data;
    if (!ReadWholeFile(prcPath, data)) return false;   // UNSURE, see CPrcFile::LoadPrc
    OnInitDialogFromBytes(data, prcPath);
    return true;
}

// Original: 0x435348 (SG cache reset)
void CProcedureRunner::ResetSgCache() {
    m_g.sgSignal = -1;
    m_g.sgPattern = -1;
    m_g.sgColor = -1;
    m_g.sgColorFlag = -1;
    m_g.sgSignalSame = 0;
}

// ---------------------------------------------------------------------------------------------
// Step loop
// ---------------------------------------------------------------------------------------------

// Original: 0x42f85f CStepDlg::RunSteps
void CProcedureRunner::RunSteps() {
    for (;;) {
        m_ui.BeginWaitCursor();
        m_g.focus = 1;
        m_ui.SetFocus(PRC_FOCUS_BUTTON, 1);
        m_g.sel = -1;
        m_ui.ClearLog();
        m_ui.ShowDebugPanel(m_chs.debug);
        m_ui.SetStepNoText(Fmt(" Step No = %3d ", (int)m_g.cur));
        m_ui.SetStepNameText(Fmt(" %-20s", CurRec().Name().c_str()));

        if (m_g.stepCount <= m_g.cur) {
            if (m_chs.debug && m_g.cur == m_g.stepCount)
                m_ui.ShowMessageBox(" Debug Mode : Prodedure END ! ", PRC_MB_OK);
            if (m_g.stepCount < m_g.cur)
                m_ui.ShowMessageBox(Fmt("JUMP NO is NG \nPRC JMP NO = %3d \nPRC END NO = %3d",
                                        (int)m_g.cur, (int)m_g.stepCount), PRC_MB_YESNO_QUEST);
            OnOK();   // vtable slot 0xcc (0x42f9fe)
            return;               // (the original returns with the wait cursor still on)
        }

        const PrcRecord& r = CurRec();
        BYTE code = r.Code();
        if (code == STEP_EMPTY || code == STEP_SKIP) {
            m_g.autoAdvance = 1;
            m_ui.Log(" === SKIP done ===");
        } else {
            if (m_host.GetSgType() == 9) {
                if (m_toggleReg[0] != -1 && m_toggleReg[1] != -1 && m_toggleReg[2] != -1 &&
                    r.Rgb() < 0x17)
                    SetInternalColor((char)r.Rgb());
            } else {
                if (SgSetSignalPatternRgb(r.Signal(), r.Pattern(), r.Rgb()) == 0)
                    m_ui.ShowMessageBox(" SG set is NG -> can't set .\n Check DasEdit data ", PRC_MB_OK);
            }
            PrcWait(r.WaitCode());
            ShowSignalStatus();
            HideButtonsFrom(1);
            HideSlidersFrom(1);
            HideReadbacksFrom(1);
            HideProductInfo();
            switch (code) {
            case STEP_ADJUST: case STEP_MESSAGE: case STEP_DCNV_ADJUST: case STEP_ADJUST_MONITOR:
            case STEP_PRODUCT_INFO: case STEP_ADJUST_RESULT: case STEP_POLARITY_SWEEP:
            case STEP_POLARITY_SHOW:
                m_g.autoAdvance = 0;
                break;
            case JOB_FACTORY: case JOB_FAIL_INFO:
                m_g.autoAdvance = 1;
                if (m_chs.debug) {
                    m_g.btnIds[0] = 1;
                    m_g.btnIds[1] = 0;
                    ShowButtons();
                    m_g.slidersShown = 0;
                }
                m_g.autoAdvance = m_chs.debug ? 0 : 1;
                break;
            case STEP_DCNV_TABLE: {
                m_g.autoAdvance = 1;
                PrcDcnvTableParams p = PrcDcnvTableParams::Decode(r);
                short col = (short)(p.column - 1);
                // DEVIATION: the original stores into column (value-1) of the 48x4 table with no
                // check; columns outside 1..4 write into neighbouring globals. We skip them.
                if (col >= 0 && col < 4)
                    for (int i = 0; i < 48; ++i) m_g.dcnvTable[i][col] = (short)p.regs[i];
                break;
            }
            default:
                m_g.autoAdvance = 1;
                if (m_chs.debug) {
                    m_g.btnIds[0] = 1;
                    m_g.btnIds[1] = 2;
                    m_g.btnIds[2] = 0;
                    ShowButtons();
                    m_g.slidersShown = 0;
                    m_g.autoAdvance = 0;
                }
                break;
            }
            m_ui.SetLogVisible(false);
            ExecStep();
        }
        m_ui.EndWaitCursor();
        if (m_g.autoAdvance == 0) break;
        ++m_g.cur;
    }
    m_ui.SetLogVisible(true);
}

// Original: 0x435867 PrcWait
int CProcedureRunner::WaitCodeToMs(BYTE code) {
    static const int kTable[41] = {
        0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100,                    // 0..10
        150, 200, 250, 300, 350, 400, 450, 500,                        // 11..18
        600, 700, 800, 900, 1000,                                      // 19..23
        1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000,                // 24..31
        6000, 7000, 8000, 9000, 10000,                                 // 32..36
        15000, 20000, 25000, 30000,                                    // 37..40
    };
    if (code >= 1 && code <= 40) return kTable[code];
    return 0;
}

void CProcedureRunner::PrcWait(BYTE code) {
    int ms = WaitCodeToMs(code);
    if (ms > 0) m_ui.Sleep(ms);
}

// ---------------------------------------------------------------------------------------------
// Pattern generator
// ---------------------------------------------------------------------------------------------

// Original: 0x435381 SgSetSignalPatternRgb (a free function in the original; it only uses
// globals, which live in PrcGlobals here). Returns 1 = ok, 0 = invalid number (box shown).
int CProcedureRunner::SgSetSignalPatternRgb(short sig, short pat, short rgb) {
    bool changed = false;
    m_g.sgSignalSame = 1;
    m_g.sgColorSame = 1;
    if (sig == 0xc9) sig = m_chs.defaultTiming;
    if (sig < 1 || (m_chs.presetTimings < sig && sig < 0x65) ||
        ((short)(m_chs.userTimings + 100) < sig && sig < 0xc9) || (0xc9 < sig && sig < 0xff) ||
        0xff < sig) {
        m_ui.ShowMessageBox(Fmt("SIGNAL No.[%3d] is not allowed ! \n Check the data. ", (int)sig), PRC_MB_OK);
        return 0;
    }
    if (sig != 0xff && m_g.sgSignal != sig) {
        m_g.sgSignal = sig;
        m_host.SgSelectTiming(sig);       // CModel::SelectTiming
        m_pg.SetSignal(sig);
        m_g.sgSignalSame = 0;
        changed = true;
    }
    if (pat < 0 || (0x10 < pat && pat < 0xff) || 0xff < pat) {
        m_ui.ShowMessageBox(Fmt("PATTERN No.[%3d] is not allowed ! \n Check the data. ", (int)pat), PRC_MB_OK);
        return 0;
    }
    if (pat != 0xff) {
        if (pat == 14) {
            // Pattern 14 = IRE window 100 IRE / 50 %, sent to the SG as pattern 13.
            m_g.box = 50;
            m_g.ire = 100;
            m_g.sgPattern = pat;
            m_host.SgSetIreWindow(100, 50);
            m_pg.SetPattern(13);
            changed = true;
        } else if (m_g.sgPattern != pat) {
            m_g.sgPattern = pat;
            m_pg.SetPattern(pat);
            changed = true;
        }
    }
    if (rgb < 0 || (6 < rgb && rgb < 10) || (0x10 < rgb && rgb < 0xff) || 0xff < rgb) {
        m_ui.ShowMessageBox(Fmt("RGB No.[%3d] is not allowed ! \n Check the data. ", (int)rgb), PRC_MB_OK);
        return 0;
    }
    if (rgb != 0xff) {
        short raw = rgb;
        short flag = (short)(9 < rgb);
        if (flag) rgb = (short)(rgb - 10);
        bool colorChanged = false;
        if (m_g.sgColor != rgb) {
            m_g.sgColor = rgb;
            m_g.sgColorSame = 0;
            colorChanged = true;
        }
        if (m_g.sgColorFlag != flag) {
            m_g.sgColorFlag = flag;
            m_g.sgColorSame = 0;
            colorChanged = true;
        }
        if (colorChanged) {
            // SG parameter block: [1] = colour 0..6, [2] = flag (codes 10..16). Reported to the
            // pattern generator as the raw record code.
            m_pg.SetColor(raw);
            changed = true;
        }
    }
    if (changed) {
        m_host.SgCopyTiming();    // FUN_0043e95b
        m_host.SgSend();          // FUN_0043efa8
        if (m_host.GetSgType() == 8) m_ui.RunManualSgDialog(false, std::string());
        // FUN_00405026: settle time, 100 ms x chs+0x678 when that is 0..255.
        short n = m_chs.sgSettleCount;
        if (n >= 0 && n < 0x100)
            for (short k = 0; k < n; ++k) m_ui.Sleep(100);
    }
    return 1;
}

// Original: 0x42f27d CPrcRunDlg::SetInternalColor
// SG type 9 (monitor-internal pattern): three toggle registers switch R/G/B on and off; writing
// 1 to a register toggles that gun. rgb 0 = red only (1,0,0), rgb 3 = white (1,1,1); other
// colours are ignored.
void CProcedureRunner::SetInternalColor(char rgb) {
    short& a = m_toggleFlag[0];
    short& b = m_toggleFlag[1];
    short& c = m_toggleFlag[2];
    auto toggle = [&](int i) { m_regs.WriteReg((WORD)m_toggleReg[i], 1, 1); };
    if (rgb == 0) {
        if (a == 0 && b == 0 && c == 0) { toggle(0); }
        else if (a == 0 && b == 0 && c == 1) { toggle(0); toggle(2); }
        else if (a == 0 && b == 1 && c == 0) { toggle(0); toggle(1); }
        else if (a == 0 && b == 1 && c == 1) { toggle(0); toggle(1); toggle(2); }
        // ORIGINAL BUG: from (1,0,1) only the third register needs toggling to reach (1,0,0),
        // but the original toggles the second and the third (ending at (1,1,0)).
        else if (a == 1 && b == 0 && c == 1) { toggle(1); toggle(2); }
        else if (a == 1 && b == 1 && c == 0) { toggle(1); }
        else if (a == 1 && b == 1 && c == 1) { toggle(1); toggle(2); }
        a = 1; c = 0; b = 0;
    } else if (rgb == 3) {
        if (a == 0 && b == 0 && c == 0) { toggle(0); toggle(1); toggle(2); }
        else if (a == 0 && b == 0 && c == 1) { toggle(0); toggle(1); }
        else if (a == 0 && b == 1 && c == 0) { toggle(0); toggle(2); }
        else if (a == 0 && b == 1 && c == 1) { toggle(0); }
        else if (a == 1 && b == 0 && c == 0) { toggle(1); toggle(2); }
        else if (a == 1 && b == 0 && c == 1) { toggle(1); }
        else if (a == 1 && b == 1 && c == 0) { toggle(2); }
        c = 1; b = 1; a = 1;
    }
}

// Original: 0x42fde8 CPrcRunDlg::ShowSignalStatus
void CProcedureRunner::ShowSignalStatus() {
    // One read buffer for all four reads: a failed read leaves the previous value.
    // UNSURE: its initial value is stack garbage; we use 0.
    int v = 0;
    std::string sync;
    m_regs.ReadReg(m_chs.regSyncStatus, v, 1);
    int polH = v & 1;
    int polV = (v & 2) >> 1;
    std::string syncName = RegName(m_chs.regSyncStatus);
    if (!syncName.empty() && syncName[0] == '#') {
        short s = (short)((v & 0x3c) >> 2);
        if (s == 0) sync = "Sync :Sync_G";
        else if (s == 2) sync = "Sync :Comp";
        else if (s == 10) sync = "Sync :Ext";
    } else {
        short s = (short)((v & 0xc) >> 2);
        if (s == 0) sync = "Sync :Ext";
        else if (s == 2) sync = "Sync :Comp";
        else if (s == 3) sync = "Sync :Sync_G";
    }
    m_regs.ReadReg(m_chs.regHFreq, v, 1);
    float f = (float)((double)v / 10.0);
    std::string hName = RegName(m_chs.regHFreq);
    bool hHash = !hName.empty() && hName[0] == '#';
    std::string hfre;
    if (hHash) hfre = Fmt(polH == 0 ? "HFre :+%3.2f[KHz]" : "HFre :-%3.2f[KHz]", (double)f);
    else       hfre = Fmt(polH == 0 ? "HFre :-%3.2f[KHz]" : "HFre :+%3.2f[KHz]", (double)f);
    m_regs.ReadReg(m_chs.regVFreq, v, 1);
    f = (float)((double)v / 100.0);
    // ORIGINAL BUG (probably harmless): the sign convention for V is chosen from the name of the
    // H-frequency register, not the V one.
    hName = RegName(m_chs.regHFreq);
    hHash = !hName.empty() && hName[0] == '#';
    std::string vfre;
    if (hHash) vfre = Fmt(polV == 0 ? "VFre :+%3.2f[Hz]" : "VFre :-%3.2f[Hz]", (double)f);
    else       vfre = Fmt(polV == 0 ? "VFre :-%3.2f[Hz]" : "VFre :+%3.2f[Hz]", (double)f);
    m_regs.ReadReg(m_chs.regMode, v, 1);
    std::string mode = Fmt("Mode :%-3d", v + 1);
    m_ui.SetSignalStatus(mode + "\r\n" + hfre + "\r\n" + vfre + "\r\n" + sync);
}

// ---------------------------------------------------------------------------------------------
// Screen helpers
// ---------------------------------------------------------------------------------------------

// Original: 0x433ed5 (hide buttons and debug labels from slot n, 1-based)
void CProcedureRunner::HideButtonsFrom(short n) {
    if (n > 0 && n < 6)
        for (short i = (short)(n - 1); i < 5; ++i) { m_ui.HideButton(i); m_ui.HideDebugLabel(i); }
}

// Original: 0x433e4f (hide sliders from n, 1-based)
void CProcedureRunner::HideSlidersFrom(short n) {
    if (n > 0 && n < 9)
        for (short i = (short)(n - 1); i < 8; ++i) m_ui.HideSlider(i);
}

// Original: 0x433dde (hide read-backs from n, 1-based)
void CProcedureRunner::HideReadbacksFrom(short n) {
    if (n > 0 && n < 5)
        for (short i = (short)(n - 1); i < 4; ++i) m_ui.HideReadback(i);
}

// Original: 0x433b56 CPrcRunDlg::ShowMessages
void CProcedureRunner::ShowMessages() {
    for (int i = 0; i < 8 && m_g.msgIds[i] != -1; ++i) {
        short id = m_g.msgIds[i];
        std::string text = LoadMsg((id >> 8) - 'A', id & 0xff);
        size_t colon = text.find(':');
        text = (colon == std::string::npos) ? text : text.substr(colon + 1);
        std::string rest = text;
        for (;;) {
            size_t pos = rest.find("\\n");          // the two characters '\' 'n'
            if (rest.compare(0, 1, "#") == 0 && !rest.empty()) break;
            if (pos == std::string::npos) {
                m_ui.Log(rest);
                break;
            }
            m_ui.Log(rest.substr(0, pos));
            rest = rest.substr(pos + 2);
        }
    }
}

// Original: 0x433f40 CPrcRunDlg::ShowButtons
void CProcedureRunner::ShowButtons() {
    short slot = 0;
    for (;;) {
        if (slot > 4) return;
        if (m_g.btnIds[slot] == 0) break;
        m_g.buttonsShown = (short)(slot + 1);
        m_ui.ShowButton(slot, ButtonLabel(m_g.btnIds[slot]));
        const PrcRecord& r = CurRec();
        switch (r.Code()) {
        case STEP_ADJUST: case STEP_MESSAGE: case STEP_ADJUST_MONITOR: case STEP_PRODUCT_INFO:
        case STEP_ADJUST_RESULT: case STEP_POLARITY_SWEEP: case STEP_POLARITY_SHOW:
            m_g.jumps[slot] = r.U8(0x2F + slot);
            break;
        case STEP_DCNV_ADJUST:
            m_g.jumps[slot] = r.U8(0x31 + slot);
            // PREVIOUS in F3 without a jump: back one step, or stay when at grid column 1.
            if (slot == 2 && m_g.btnIds[2] == 0x11 && m_g.jumps[2] == 0) {
                m_g.jumps[2] = (short)(m_g.cur - 1);
                if (m_g.dcnvX == 1) m_g.jumps[2] = m_g.cur;
            }
            // BYPASS in F4 without a jump: the row's jump from JOB_DCNV_COND.
            if (slot == 3 && m_g.btnIds[3] == 6 && m_g.jumps[3] == 0) {
                // Original reads the byte at 0x4604fb + y, i.e. rowJumps[y - 1].
                // DEVIATION: y = 0 reads a byte of an unrelated pointer and y > 15 reads other
                // globals; both give 0 here (0 = "next step").
                int y = m_g.dcnvY;
                m_g.jumps[3] = (y >= 1 && y <= 15) ? m_g.rowJumps[y - 1] : 0;
            }
            // TILT in F5 without a jump: repeat this step. Dead code: ExecDcnvAdjust zeroes
            // btnIds[4], so slot 4 is never shown for code 0x19.
            if (slot == 4 && m_g.btnIds[4] == 0xe && m_g.jumps[4] == 0) m_g.jumps[4] = m_g.cur;
            break;
        default:
            break;
        }
        if (!m_chs.debug) {
            m_ui.HideDebugLabel(slot);
        } else {
            if (m_g.btnIds[slot] != 1 && m_g.btnIds[slot] != 2 &&
                (m_g.jumps[slot] == 0 || m_g.stepCount < m_g.jumps[slot])) {
                m_ui.Log(Fmt("Jump%d :not registered ", slot + 1));
                m_ui.ShowMessageBox(" JUMP data is NG -> not registered !\n Check DasEdit data! ", PRC_MB_OK);
            }
            if (m_g.autoAdvance != 0) m_g.jumps[0] = 0;
            FixupButtonJumps();
            m_ui.ShowDebugLabel(slot, Fmt("%-5d", (int)m_g.jumps[slot]));
        }
        ++slot;
    }
    HideButtonsFrom((short)(slot + 1));
}

// Original: 0x434d8f FixupButtonJumps (only called in debug mode, from ShowButtons)
void CProcedureRunner::FixupButtonJumps() {
    for (int i = 0; i < 5; ++i) {
        if (m_g.btnIds[i] == 1 && m_g.jumps[i] == 0) m_g.jumps[i] = (short)(m_g.cur + 1);
        if (m_g.btnIds[i] == 2) m_g.jumps[i] = 0;
    }
}

// Original: 0x434682 CPrcRunDlg::SetupSliders
void CProcedureRunner::SetupSliders(bool wide) {
    (void)wide;   // only changes the slider layout (row spacing x2)
    for (int i = 0; i < 8; ++i) m_g.linked[i] = -1;
    const int nLinks = (int)m_chs.linkFrom.size();
    if (0 < nLinks) {
        for (int i = 0; i < 8 && 0 < m_g.adjRegs[i]; ++i) {
            for (int j = 0; j < nLinks; ++j) {
                if (m_chs.linkFrom[j] == m_g.adjRegs[i]) {
                    m_g.linked[i] = j < (int)m_chs.linkTo.size() ? m_chs.linkTo[j] : (short)0;
                    // DEVIATION: original also writes 0xFFFF to linked[i+1]; for i = 7 that is
                    // productRegs[0] (0x4602f0). Never observable (0x1C reloads productRegs
                    // before use), so the out-of-range write is dropped.
                    if (i + 1 < 8) m_g.linked[i + 1] = -1;
                    break;
                }
            }
        }
    }
    HideSlidersFrom(1);
    m_g.slidersShown = 0;
    // UNSURE: the read buffer is shared by all iterations and uninitialised; a failed read keeps
    // the previous value (0 initially here).
    int value = 0;
    for (short i = 0; i < 8; ++i) {
        if (m_g.adjRegs[i] < 1) break;
        m_g.slidersShown = (short)(i + 1);
        std::string name = Fmt("%-6s", RegName(m_g.adjRegs[i]).c_str());
        m_g.sliderMax[i] = m_host.GetRegMax((WORD)m_g.adjRegs[i]);
        m_g.sliderMin[i] = m_host.GetRegMin((WORD)m_g.adjRegs[i]);
        m_regs.ReadReg((WORD)m_g.adjRegs[i], value, 1);
        if (m_g.sliderMin[i] == 0) {
            m_g.sliderPos[i] = (short)value;
        } else {
            // registers with a non-zero minimum are 8-bit signed (SignExtend8 0x43510b)
            m_g.sliderPos[i] = (short)SignExtend8((unsigned)value);
        }
        m_ui.ShowSlider(i, name, m_g.sliderMin[i], m_g.sliderMax[i], m_g.sliderPos[i],
                        Fmt("%-5d", (int)m_g.sliderPos[i]));
    }
}

// Original: 0x4342e8 CPrcRunDlg::ShowReadback
void CProcedureRunner::ShowReadback() {
    HideReadbacksFrom(1);
    m_g.readbacksShown = 0;
    for (int i = 0; i < 4; ++i) m_g.monVals[i] = 0;
    const PrcRecord& r = CurRec();
    int value = 0;   // UNSURE: shared, uninitialised read buffer in the original
    for (short i = 0; i < 4 && 0 < m_g.monRegs[i]; ++i) {
        m_g.readbacksShown = (short)(i + 1);
        m_ui.ShowReadbackName(i, Fmt("%-6s", RegName(m_g.monRegs[i]).c_str()));
        if (r.Code() == STEP_ADJUST_RESULT)
            m_regs.WriteReg(r.U16(0x4A), (int)r.S16(0x4C), 1);
        m_regs.ReadReg((WORD)m_g.monRegs[i], value, 1);
        m_g.monVals[i] = (short)value;
        m_ui.ShowReadbackValue(i, Fmt("%-5d", (int)m_g.monVals[i]));
    }
    if (r.Code() == STEP_ADJUST_RESULT) {
        // value control of slot 2: hidden, text set, shown again
        m_ui.ShowReadbackValue(2, Fmt("%-5d", ((int)m_g.monVals[0] + (int)m_g.monVals[1]) / 2));
    }
}

// Original: 0x43456f CPrcRunDlg::ShowProductInfo
void CProcedureRunner::ShowProductInfo() { m_ui.ShowProductInfo(); }

// Original: 0x434615 CPrcRunDlg::HideProductInfo
void CProcedureRunner::HideProductInfo() { m_ui.HideProductInfo(); }

// Original: 0x434f0b CPrcRunDlg::WriteProductInfo
void CProcedureRunner::WriteProductInfo() {
    // The edit texts go through strcpy into char[12] before sscanf.
    // DEVIATION: longer texts overflow that buffer in the original; we parse the first 11 chars.
    auto field = [&](int f) {
        std::string s = m_ui.GetProductInfoText(f);
        return s.size() > 11 ? s.substr(0, 11) : s;
    };
    // UNSURE: if a field has no number sscanf leaves the (uninitialised) variable; we use 0.
    long year = 0, week = 0, serial = 0;
    ScanDecimal(field(0), year);
    ScanDecimal(field(1), week);
    ScanDecimal(field(2), serial);
    short y = (short)year;     // %d into a short local: low 16 bits
    short w = (short)week;
    y = (short)(y - 1990);
    if (y < 0) {
        m_ui.ShowMessageBox("Product Year Err!", PRC_MB_OK);
        y = 0;
    }
    m_host.ClearCache();
    m_regs.WriteReg((WORD)m_g.productRegs[0], (int)y, 1);
    if (w < 0 || 0x35 < w) {
        m_ui.ShowMessageBox("Product Week Err!", PRC_MB_OK);
        w = 0;
    }
    m_host.ClearCache();
    m_regs.WriteReg((WORD)m_g.productRegs[1], (int)w, 1);
    for (int k = 0; k < 4; ++k) {
        WORD b = (WORD)(((unsigned long)serial >> (8 * k)) & 0xff);
        m_host.ClearCache();
        m_regs.WriteReg((WORD)m_g.productRegs[2 + k], (int)(short)b, 1);
    }
}

// ---------------------------------------------------------------------------------------------
// ExecStep and the step handlers
// ---------------------------------------------------------------------------------------------

void CProcedureRunner::CopyScreenBlock(const PrcRecord& r, int nMsgs) {
    for (int i = 0; i < 5; ++i) {
        m_g.btnIds[i] = r.U8(0x2A + i);
        m_g.jumps[i] = r.U8(0x2F + i);
    }
    for (int i = 0; i < nMsgs; ++i) m_g.msgIds[i] = r.S16(0x1A + 2 * i);
}

// Original: 0x4302e2 CPrcRunDlg::ExecStep (dispatch; jump table at 0x433ada)
void CProcedureRunner::ExecStep() {
    int value = 0;   // local_abc: one read/write buffer per call, initialised to 0
    switch (CurRec().Code()) {
    case STEP_ADJUST:         ExecAdjust(); break;
    case STEP_MESSAGE:        ExecMessage(); break;
    case JOB_SERVICE_SAVE:    JobServiceSave(value); break;
    case JOB_USER_SAVE:       JobUserSave(value); break;
    case JOB_COLOR_SAVE:      JobColorSave(value); break;
    case JOB_AUDIO_SAVE:      JobAudioSave(value); break;
    case JOB_READ:            JobRead(value); break;
    case JOB_WRITE:           JobWrite(value); break;
    case JOB_REG_WRITE:       JobRegWrite(); break;
    case JOB_FACTORY:         JobFactory(); break;
    case JOB_FAIL_INFO:       JobFailInfo(); break;
    case JOB_MATH:            JobMathStep(); break;
    case JOB_ABL:             JobAbl(value); break;
    case JOB_RSV_SET:         JobRsvSet(); break;
    case JOB_RSV_READ:        JobRsvRead(value); break;
    case JOB_RSV_WRITE:       JobRsvWrite(value); break;
    case JOB_RGB_MIN_JMP:     JobRgbMinJmp(value); break;
    case JOB_RGB_MAX_JMP:     JobRgbMaxJmp(value); break;
    case JOB_IRE_SET:         JobIreSet(); break;
    case JOB_MAX_MIN:         JobMaxMin(); break;
    case JOB_SG_SET:          JobSgSet(); break;
    case JOB_DCNV_COND:       JobDcnvCond(); break;
    case JOB_DCNV_RST:        JobDcnvRst(); break;
    case STEP_DCNV_ADJUST:    ExecDcnvAdjust(); break;
    case STEP_ADJUST_MONITOR: ExecAdjustMonitor(); break;
    case STEP_PRODUCT_INFO:   ExecProductInfo(); break;
    case STEP_ADJUST_RESULT:  ExecAdjustResult(); break;
    case STEP_POLARITY_SWEEP: ExecPolaritySweep(); break;
    case STEP_POLARITY_SHOW:  ExecPolarityShow(); break;
    default:
        // Original: 0x433a60 (0x0D SKIP, 0x1A DCNV table and unknown codes: nothing to do)
        break;
    }
}

// Original: 0x4303eb ExecStep case 0x01 (ADJUST)
void CProcedureRunner::ExecAdjust() {
    const PrcRecord& r = CurRec();
    for (int i = 0; i < 5; ++i) {
        m_g.btnIds[i] = r.U8(0x2A + i);
        m_g.jumps[i] = r.U8(0x2F + i);
    }
    for (int i = 0; i < 8; ++i) {
        m_g.adjRegs[i] = r.S16(0x34 + 2 * i);
        m_g.monRegs[i] = -1;
        m_g.monDelays[i] = -1;
    }
    for (int i = 0; i < 8; ++i) m_g.msgIds[i] = r.S16(0x1A + 2 * i);
    ShowButtons();
    SetupSliders(false);
    ShowMessages();
}

// Original: 0x430af5 ExecStep case 0x02 (MESSAGE)
void CProcedureRunner::ExecMessage() {
    CopyScreenBlock(CurRec(), 8);
    ShowButtons();
    m_g.slidersShown = 0;
    ShowMessages();
}

// Original: 0x430bfc ExecStep case 0x03 JOB_SERVICE_SAVE
void CProcedureRunner::JobServiceSave(int& value) {
    if (m_chs.regServiceSave == 0) {
        m_ui.Log(" JOB_SERVICE_SAVE is not registered !");
    } else {
        m_ui.Log(" === JOB_SERVICE_SAVE done ===");
        if (m_regs.WriteReg(m_chs.regServiceSave, value, 1) != ECS_OK)
            m_ui.Log(" JOB_SERVICE_SAVE is wrong!");
    }
}

// Original: 0x430c87 ExecStep case 0x04 JOB_USER_SAVE
void CProcedureRunner::JobUserSave(int& value) {
    if (m_chs.regUserSave == 0) {
        m_ui.Log(" JOB_USER_SAVE is not registered !");
    } else {
        m_ui.Log(" === JOB_USER_SAVE done ===");
        if (m_regs.WriteReg(m_chs.regUserSave, value, 1) != ECS_OK)
            m_ui.Log(" JOB_USER_SAVE is wrong!");
    }
}

// Original: 0x430d12 ExecStep case 0x05 JOB_COLOR_SAVE
void CProcedureRunner::JobColorSave(int& value) {
    if (m_chs.regColorSave == 0) {
        m_ui.Log(" JOB_COLOR_SAVE is not registered !");
    } else {
        m_ui.Log(" === JOB_COLOR_SAVE done ===");
        if (m_regs.WriteReg(m_chs.regColorSave, value, 1) != ECS_OK)
            m_ui.Log(" JOB_COLOR_SAVE is wrong!");
    }
}

// Original: 0x430d9b ExecStep case 0x06 JOB_AUDIO_SAVE
void CProcedureRunner::JobAudioSave(int& value) {
    if (m_chs.regAudioSave == 0) {
        m_ui.Log(" JOB_AUDIO_SAVE is not registered !");
    } else {
        m_ui.Log(" === JOB_AUDIO_SAVE done ===");
        if (m_regs.WriteReg(m_chs.regAudioSave, value, 1) != ECS_OK)
            m_ui.Log(" JOB_AUDIO_SAVE is wrong!");
    }
}

// Original: 0x430e26 ExecStep case 0x07 JOB_READ
void CProcedureRunner::JobRead(int& value) {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_READ done ===");
    for (int i = 0; i < 25 && r.S16(0x1A + 2 * i) != -1; ++i) {
        short reg = r.S16(0x1A + 2 * i);
        BYTE idx = r.U8(0x4C + i);
        m_ui.Log(Fmt("%02d:Read %-10s -> V%-3d", i + 1, RegName(reg).c_str(), (int)idx));
        if (idx == 0 || 100 < idx) {
            m_ui.ShowMessageBox(" V_XX data is NG  -> can't read .\n Set DasEdit data V_(1-100)", PRC_MB_OK);
        } else if (m_regs.ReadReg((WORD)reg, value, 1) == ECS_OK) {
            m_ui.Log(Fmt("%02d:V%-3d = %-6d", i + 1, (int)idx, value));
            m_g.vars.V[idx] = (short)value;
            m_g.vars.Vset[idx] = 1;
        } else {
            m_ui.Log(Fmt("%02d:%-10s :Read access NG !", i + 1, RegName(reg).c_str()));
            m_ui.ShowMessageBox(" REG read is NG -> can't access .\n Check condition ! ", PRC_MB_OK);
            m_g.vars.Vset[idx] = 0;
        }
    }
}

// Original: 0x431158 ExecStep case 0x08 JOB_WRITE
void CProcedureRunner::JobWrite(int& value) {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_WRITE done ===");
    for (int i = 0; i < 25 && r.S16(0x1A + 2 * i) != -1; ++i) {
        short reg = r.S16(0x1A + 2 * i);
        BYTE idx = r.U8(0x4C + i);
        // V[idx] is read for the log line before the range check; idx <= 255 stays inside the
        // original's globals but past V[100] for idx > 100.
        // DEVIATION: V[idx] for idx > 100 is shown as 0 (the original prints a neighbouring global).
        int shown = idx <= 100 ? (int)m_g.vars.V[idx] : 0;
        m_ui.Log(Fmt("%02d:V%-3d = %-6d -> %-10s ", i + 1, (int)idx, shown, RegName(reg).c_str()));
        if (idx == 0 || 100 < idx) {
            m_ui.ShowMessageBox(" V_XX data is NG  -> can't write .\n Set DasEdit data V_(1-100)", PRC_MB_OK);
        } else if (m_g.vars.Vset[idx] == 0) {
            std::string t = Fmt("V%-3d does not set the value", (int)idx);
            m_ui.Log(t);
            m_ui.ShowMessageBox(t + "\n Check DasEdit data ! ", PRC_MB_OK);
        } else {
            value = (int)m_g.vars.V[idx];
            if (m_regs.WriteReg((WORD)reg, value, 1) == ECS_OK) {
                m_ui.Log(Fmt("%02d:%-10s :Write Value = %-6d", i + 1, RegName(reg).c_str(), value));
            } else {
                m_ui.Log(Fmt("%02d:%-10s :Write access NG !", i + 1, RegName(reg).c_str()));
                m_ui.ShowMessageBox(" REG write is NG -> can't access .\n Check condition ! ", PRC_MB_OK);
            }
        }
    }
}

// Original: 0x431575 ExecStep case 0x09 JOB_REG_WRITE
void CProcedureRunner::JobRegWrite() {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_REG_WRITE done ===");
    for (int i = 0; i < 25 && r.S16(0x1A + 2 * i) != -1; ++i) {
        short reg = r.S16(0x1A + 2 * i);
        int v = (int)r.S16(0x4C + 2 * i);
        if (m_regs.WriteReg((WORD)reg, v, 1) == ECS_OK) {
            m_ui.Log(Fmt("%02d:%-10s :Write Value = %-6d", i + 1, RegName(reg).c_str(), v));
        } else {
            m_ui.Log(Fmt("%02d:%-10s :Write access NG !", i + 1, RegName(reg).c_str()));
            m_ui.ShowMessageBox(" REG write is NG -> can't access .\n Check condition ! ", PRC_MB_OK);
        }
    }
}

// Original: 0x431771 ExecStep case 0x0A JOB_FACTORY
void CProcedureRunner::JobFactory() {
    m_ui.Log(" === JOB_FACTORY done ===");
    m_ui.RunFactoryDialog(m_host.GetSgType() == 9);
}

// Original: 0x4317c2 ExecStep case 0x0B JOB_FAIL_INFO
void CProcedureRunner::JobFailInfo() {
    m_ui.Log(" === JOB_FAIL_INFO done ===");
    m_ui.RunFailureDialog();
}

// Original: 0x4317ea ExecStep case 0x0C JOB_MATH
void CProcedureRunner::JobMathStep() {
    m_ui.Log(" === JOB_MATH done ===");
    JobMath(CurRec().Str(0x1A));
}

// Original: 0x435ddf CPrcRunDlg::JobMath (evaluator in JobMath.cpp)
void CProcedureRunner::JobMath(const std::string& expr) {
    JobMathEval(expr, m_g.vars, [this](const std::string& s) { m_ui.Log(s); });
}

// Original: 0x43182d ExecStep case 0x0E JOB_ABL
void CProcedureRunner::JobAbl(int& value) {
    BYTE idx = CurRec().U8(0x1A);
    m_ui.Log(" === JOB_ABL done ===");
    m_ui.Log(Fmt("Read REG = %-10s -> V%-3d", RegName(m_chs.regAbl).c_str(), (int)idx));
    if (idx == 0 || 100 < idx)   // the box does not stop the job
        m_ui.ShowMessageBox(" V_XX data is NG  -> can't read .\n Set DasEdit data V_(1-100)", PRC_MB_OK);
    if (m_regs.ReadReg(m_chs.regAbl, value, 1) == ECS_OK) {
        // DEVIATION: idx > 100 writes past V[100]/Vset[100] in the original (into other
        // globals, Vset even into V itself); we skip the store.
        if (idx <= 100) {
            m_g.vars.V[idx] = (short)value;
            m_g.vars.Vset[idx] = 1;
        }
        m_ui.Log(Fmt("V%-3d = %-6d", (int)idx, value));
    } else {
        m_ui.Log("ABL read is NG -> can't read .");
        m_ui.ShowMessageBox(" ABL read is NG -> can't read .\n Check the condition ! ", PRC_MB_OK);
    }
}

// Original: 0x431a18 ExecStep case 0x0F JOB_RSV_SET
void CProcedureRunner::JobRsvSet() {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_RSV_SET done ===");
    for (int i = 0; i < 25; ++i) {
        m_g.rsvRegs[i] = r.S16(0x1A + 2 * i);
        if (m_g.rsvRegs[i] != -1)
            m_ui.Log(Fmt("RsvREG%-2d = %-10s ", i + 1, RegName(m_g.rsvRegs[i]).c_str()));
    }
}

// Original: 0x431b02 ExecStep case 0x10 JOB_RSV_READ
void CProcedureRunner::JobRsvRead(int& value) {
    m_ui.Log(" === JOB_RSV_READ done ===");
    if (m_g.rsvRegs[0] == -1) {
        m_ui.Log("Reserve read is NG -> not set reserve REG .");
        m_ui.ShowMessageBox(" Reserve read is NG -> not set reserve REG .\n Check DasEdit data! ", PRC_MB_OK);
        return;
    }
    m_g.rsvValid = 1;
    for (int i = 0; i < 25 && m_g.rsvRegs[i] != -1; ++i) {
        int res = m_regs.ReadReg((WORD)m_g.rsvRegs[i], value, 1);
        m_g.rsvVals[i] = (short)value;   // stored even when the read failed
        if (res == ECS_OK) {
            m_ui.Log(Fmt("RsvREG%-2d = %-10s :Read Value = %-6d", i + 1,
                         RegName(m_g.rsvRegs[i]).c_str(), (int)m_g.rsvVals[i]));
        } else {
            m_ui.Log(Fmt("RsvREG%-2d = %-10s :Read access NG !", i + 1, RegName(m_g.rsvRegs[i]).c_str()));
            m_ui.ShowMessageBox(" REG read is NG -> can't read .\n Check condition ! ", PRC_MB_OK);
            m_g.rsvValid = 0;
        }
    }
}

// Original: 0x431cbf ExecStep case 0x11 JOB_RSV_WRITE
void CProcedureRunner::JobRsvWrite(int& value) {
    m_ui.Log(" === JOB_RSV_WRITE done ===");
    if (m_g.rsvValid == 0) {
        m_ui.Log("Reserve write is NG -> not read reserve REG .");
        m_ui.ShowMessageBox(" Reserve write is NG -> not read reserve REG .\n Check DasEdit data! ", PRC_MB_OK);
        return;
    }
    for (int i = 0; i < 25 && m_g.rsvRegs[i] != -1; ++i) {
        value = (int)m_g.rsvVals[i];
        if (m_regs.WriteReg((WORD)m_g.rsvRegs[i], value, 1) == ECS_OK) {
            m_ui.Log(Fmt("RsvREG%-2d = %-10s :Write Value = %-6d", i + 1,
                         RegName(m_g.rsvRegs[i]).c_str(), value));
        } else {
            m_ui.Log(Fmt("RsvREG%-2d = %-10s :Value = %-6d:Write access NG !", i + 1,
                         RegName(m_g.rsvRegs[i]).c_str(), value));
            m_ui.ShowMessageBox(" REG write is NG -> can't write .\n Check condition ! ", PRC_MB_OK);
        }
    }
}

// Original: 0x4323e2 ExecStep case 0x12 JOB_RGB_MIN_JMP
// Reads three registers and jumps to the step paired with the smallest value.
void CProcedureRunner::JobRgbMinJmp(int& value) {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_RGB_MIN_JMP done ===");
    for (int i = 0; i < 3; ++i) {
        short reg = r.S16(0x1A + 2 * i);
        BYTE jump = r.U8(0x20 + i);
        if (reg == -1) {
            m_ui.Log(Fmt("REG%d :not registered ", i + 1));
            m_ui.ShowMessageBox(" JOB_RGB_MIN_JMP is NG -> not registered !\n Check DasEdit data! ", PRC_MB_OK);
            return;   // autoAdvance stays on: continues with the next step
        }
        if (jump == 0 || m_g.stepCount <= (short)jump) {
            m_ui.Log(Fmt("Jump%d is NG : %-3d ", i + 1, (int)jump));
            m_ui.ShowMessageBox(" JOB_RGB_MIN_JMP is NG -> data is wrong !\n Check DasEdit data! ", PRC_MB_OK);
            return;
        }
        if (m_regs.ReadReg((WORD)reg, value, 1) != ECS_OK) {
            m_ui.Log(Fmt("%1d : %-10s :Read access NG !", i + 1, RegName(reg).c_str()));
            m_ui.ShowMessageBox("Read access is NG.\n Check condition ! ", PRC_MB_OK);
            return;
        }
        m_g.rgbVals[i] = (short)value;
        m_g.jumps[i] = jump;
        m_ui.Log(Fmt("%1d : %-10s :Read Value = %-6d :Jump no = %-3d", i + 1, RegName(reg).c_str(),
                     value, (int)jump));
    }
    short m;
    int idx;
    if (m_g.rgbVals[1] <= m_g.rgbVals[0]) { m = m_g.rgbVals[1]; idx = 1; }   // ties pick the 2nd
    else { m = m_g.rgbVals[0]; idx = 0; }
    if (m_g.rgbVals[2] < m) { m = m_g.rgbVals[2]; idx = 2; }
    m_ui.Log(Fmt("MIN = %-10s :Value = %-6d :Jump no = %-3d", RegName(r.S16(0x1A + 2 * idx)).c_str(),
                 (int)m, (int)m_g.jumps[idx]));
    m_g.cur = (short)(m_g.jumps[idx] - 1);   // RunSteps' auto-advance adds the 1 back
}

// Original: 0x432959 ExecStep case 0x13 JOB_RGB_MAX_JMP
void CProcedureRunner::JobRgbMaxJmp(int& value) {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_RGB_MAX_JMP done ===");
    for (int i = 0; i < 3; ++i) {
        short reg = r.S16(0x1A + 2 * i);
        BYTE jump = r.U8(0x20 + i);
        if (reg == -1) {
            // UNSURE: Ghidra lost this Format argument; same layout as RGB_MIN (i + 1) assumed.
            m_ui.Log(Fmt("REG%d :not registered ", i + 1));
            m_ui.ShowMessageBox(" JOB_RGB_MAX_JMP is NG -> not registered !\n Check DasEdit data! ", PRC_MB_OK);
            return;
        }
        if (jump == 0 || m_g.stepCount <= (short)jump) {
            m_ui.Log(Fmt("Jump%d is NG : %-3d ", i + 1, (int)jump));   // UNSURE: same as above
            m_ui.ShowMessageBox(" JOB_RGB_MAX_JMP is NG -> data is wrong !\n Check DasEdit data! ", PRC_MB_OK);
            return;
        }
        if (m_regs.ReadReg((WORD)reg, value, 1) != ECS_OK) {
            // The original says "Write" for this read failure.
            m_ui.Log(Fmt("%1d : %-10s :Write access NG !", i + 1, RegName(reg).c_str()));
            m_ui.ShowMessageBox("Write access is NG.\n Check condition ! ", PRC_MB_OK);
            return;
        }
        m_g.rgbVals[i] = (short)value;
        m_g.jumps[i] = jump;
        m_ui.Log(Fmt("%1d : %-10s :Read Value = %-6d :Jump no = %-3d", i + 1, RegName(reg).c_str(),
                     value, (int)jump));
    }
    short m;
    int idx;
    if (m_g.rgbVals[0] <= m_g.rgbVals[1]) { m = m_g.rgbVals[1]; idx = 1; }   // ties pick the 2nd
    else { m = m_g.rgbVals[0]; idx = 0; }
    if (m < m_g.rgbVals[2]) { m = m_g.rgbVals[2]; idx = 2; }
    m_ui.Log(Fmt("MAX_REG = %-10s :Value = %-6d :Jump no = %-3d", RegName(r.S16(0x1A + 2 * idx)).c_str(),
                 (int)m, (int)m_g.jumps[idx]));
    m_g.cur = (short)(m_g.jumps[idx] - 1);
}

// Original: 0x432ed2 ExecStep case 0x14 JOB_IRE_SET
void CProcedureRunner::JobIreSet() {
    const PrcRecord& r = CurRec();
    short ire = r.S16(0x1A);
    short box = r.S16(0x1C);
    m_ui.Log(" === JOB_IRE_SET done ===");
    m_ui.Log(Fmt("Set IRE = %3d", (int)ire));
    m_ui.Log(Fmt("Set BOX = %3d", (int)box));
    if (ire < 0 || 100 < ire)
        m_ui.ShowMessageBox(" IRE data is NG  -> can't set .\n Set DasEdit data [IRE]", PRC_MB_OK);
    if (box < 0 || 100 < box)
        m_ui.ShowMessageBox(" IRE data is NG  -> can't set .\n Set DasEdit data [IRE]", PRC_MB_OK);
    m_g.box = box;
    m_g.ire = ire;
    m_host.SgSetIreWindow(ire, box);
    m_pg.SetPattern(13);       // SG parameter block pattern = 13
    m_g.sgPattern = 13;
    m_host.SgSend();           // FUN_0043efa8
    if (m_host.GetSgType() == 8)
        m_ui.RunManualSgDialog(true, Fmt("%3d[IRE],%3d[%%]", (int)m_g.ire, (int)m_g.box));
}

// Original: 0x431e6b ExecStep case 0x15 JOB_MAX_MIN
void CProcedureRunner::JobMaxMin() {
    const PrcRecord& r = CurRec();
    short mode = r.S16(0x1A);
    m_ui.Log(" === JOB_MAX_MIN done ===");
    if (mode < 1 || 2 < mode) {
        m_ui.Log("JOB_MAX_MIN is NG -> not read max_or_min .");
        m_ui.ShowMessageBox(" JOB_MAX_MIN is NG -> not read max_or_min .\n Check DasEdit data! ", PRC_MB_OK);
        return;
    }
    short res = r.U8(0x35);
    if (res == 0) {
        std::string t = "Result V is NG -> not set value data .";
        m_ui.Log(t);
        m_ui.ShowMessageBox(t + "\n Check DasEdit data! ", PRC_MB_OK);
        return;
    }
    // DEVIATION: V/Vset indices above 100 read and write past the original's arrays; here they
    // read as 0 / "not set" and are not written.
    auto vset = [&](int i) -> bool { return i <= 100 && m_g.vars.Vset[i] != 0; };
    auto vval = [&](int i) -> short { return i <= 100 ? m_g.vars.V[i] : (short)0; };
    short list[25];
    int count = 0;
    for (int i = 0; i < 25; ++i) {
        list[i] = r.U8(0x1C + i);
        if (list[i] == 0) break;
        count = i + 1;
        if (!vset(list[i])) {
            std::string t = Fmt("V[%-3d] is NG -> not set value data .", (int)list[i]);
            m_ui.Log(t);
            m_ui.ShowMessageBox(t + "\n Check DasEdit data! ", PRC_MB_OK);
            // DEVIATION: the original goes on to the min/max loop, which reads list entries after
            // this one from uninitialised stack; we stop the list here.
            break;
        }
        m_ui.Log(Fmt("V[%-3d] = %-5d ", (int)list[i], (int)vval(list[i])));
    }
    // list[0] is never 0 for count == 0? It can be: an empty list reads V[0].
    if (count == 0) list[0] = 0;
    short mx = vval(list[0]), mn = vval(list[0]);
    int mxI = 0, mnI = 0;
    for (int j = 1; j < 25 && j < count; ++j) {
        short v = vval(list[j]);
        if (mx < v) { mx = v; mxI = j; }
        if (v < mn) { mn = v; mnI = j; }
    }
    m_ui.Log("===== MAX MIN Data =====");
    m_ui.Log(Fmt("Max :V[%-3d] = %-5d ", (int)list[mxI], (int)mx));
    m_ui.Log(Fmt("Min :V[%-3d] = %-5d ", (int)list[mnI], (int)mn));
    if (res <= 100) {
        if (mode == 1) {
            m_g.vars.V[res] = mx;
            m_ui.Log("===== Result MAX data set =====");
        } else {
            m_g.vars.V[res] = mn;
            m_ui.Log("===== Result MIN Data set =====");
        }
        m_g.vars.Vset[res] = 1;
    } else {
        m_ui.Log(mode == 1 ? "===== Result MAX data set =====" : "===== Result MIN Data set =====");
    }
    m_ui.Log(Fmt("Result V[%-3d] = %-5d ", (int)res, (int)vval(res)));
}

// Original: 0x4330d8 ExecStep case 0x16 JOB_SG_SET
void CProcedureRunner::JobSgSet() {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_SG_SET done ===");
    if (r.S16(0x1A) != -1) m_regs.WriteReg(r.U16(0x1A), 1, 1);
    for (int i = 0; i < 3; ++i) {
        if (r.S16(0x1C + 2 * i) != -1) {
            m_toggleReg[i] = r.S16(0x1C + 2 * i);
            m_toggleFlag[i] = 1;
        }
    }
}

// Original: 0x43324b ExecStep case 0x17 JOB_DCNV_COND
void CProcedureRunner::JobDcnvCond() {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_DCNV_COND done ===");
    m_g.dcnvCond = 1;
    m_g.gridCols = r.U8(0x1A);
    m_g.gridRows = r.U8(0x1B);
    m_g.dcnvResetReg = r.S16(0x36);
    m_ui.ShowDcnvDialog(m_g.gridCols, m_g.gridRows, m_g.dcnvResetReg);
    m_g.dcnvX = 0;
    m_g.dcnvY = 0;
    m_ui.SelectDcnvPoint(0, 0);
    for (int i = 0; i < 15; ++i) m_g.rowJumps[i] = r.U8(0x1C + i);
}

// Original: 0x43339f ExecStep case 0x18 JOB_DCNV_RST
void CProcedureRunner::JobDcnvRst() {
    const PrcRecord& r = CurRec();
    m_ui.Log(" === JOB_DCNV_RST done ===");
    short base[11], vals[11];
    BYTE counts[11];
    for (int i = 0; i < 11; ++i) {
        base[i] = r.S16(0x1A + 2 * i);
        vals[i] = r.S16(0x30 + 2 * i);
        counts[i] = r.U8(0x46 + i);
    }
    for (int i = 0; i < 11 && base[i] != 0; ++i) {
        for (unsigned k = 0; k < 0x100 && counts[i] != k; ++k) {
            int handle = (int)base[i] + (int)k;
            m_regs.WriteReg((WORD)handle, (int)vals[i], 1);   // result ignored
            m_ui.Log(Fmt("INIT REG = %-10s :Value = %-6d ", RegName(handle).c_str(), (int)vals[i]));
        }
    }
}

// Original: 0x4335a8 ExecStep case 0x19 (DCNV_ADJUST)
void CProcedureRunner::ExecDcnvAdjust() {
    const PrcRecord& r = CurRec();
    if (m_g.dcnvCond == 1) {
        m_g.dcnvX = r.U8(0x1A);
        m_g.dcnvY = r.U8(0x1B);
        m_ui.SelectDcnvPoint(m_g.dcnvX, m_g.dcnvY);
        for (int i = 0; i < 5; ++i) {
            m_g.btnIds[i] = r.U8(0x2C + i);
            m_g.jumps[i] = r.U8(0x31 + i);
        }
        m_g.btnIds[4] = 0;             // 0x433767: at most four buttons
        for (int i = 0; i < 8; ++i) m_g.adjRegs[i] = r.S16(0x1C + 2 * i);
        m_g.adjRegs[4] = 0;            // 0x4337c9: at most four sliders
        for (int i = 0; i < 5; ++i) m_g.msgIds[i] = r.S16(0x36 + 2 * i);   // 5..7 keep old ids
        ShowButtons();
        SetupSliders(false);
        ShowMessages();
    } else {
        m_ui.Log("Dcnv Condtion (JOB) is not set .");
        m_ui.ShowMessageBox("Dcnv Condtion (JOB) is not set .\n Check DasEdit data !!! ", PRC_MB_OK);
        for (int i = 0; i < 2; ++i) {
            m_g.btnIds[i] = r.U8(0x2C + i);
            m_g.jumps[i] = r.U8(0x31 + i);
        }
        ShowButtons();
    }
}

// Original: 0x430919 ExecStep case 0x1B (ADJUST with monitored read-backs)
void CProcedureRunner::ExecAdjustMonitor() {
    const PrcRecord& r = CurRec();
    for (int i = 0; i < 5; ++i) {
        m_g.btnIds[i] = r.U8(0x2A + i);
        m_g.jumps[i] = r.U8(0x2F + i);
    }
    for (int i = 0; i < 8; ++i) {
        m_g.adjRegs[i] = r.S16(0x34 + 2 * i);
        m_g.monRegs[i] = r.S16(0x44 + 2 * i);
        m_g.monDelays[i] = r.S16(0x54 + 2 * i);
    }
    for (int i = 0; i < 8; ++i) m_g.msgIds[i] = r.S16(0x1A + 2 * i);
    ShowButtons();
    SetupSliders(true);
    ShowMessages();
    ShowReadback();
}

// Original: 0x4307a6 ExecStep case 0x1C (product year/week/serial entry)
void CProcedureRunner::ExecProductInfo() {
    const PrcRecord& r = CurRec();
    m_productMode = 1;
    for (int i = 0; i < 5; ++i) {
        m_g.btnIds[i] = r.U8(0x2A + i);
        m_g.jumps[i] = r.U8(0x2F + i);
    }
    for (int i = 0; i < 6; ++i) m_g.productRegs[i] = r.S16(0x34 + 2 * i);
    for (int i = 0; i < 8; ++i) m_g.msgIds[i] = r.S16(0x1A + 2 * i);
    ShowMessages();
    ShowButtons();
    ShowProductInfo();
}

// Original: 0x43056f ExecStep case 0x1D (ADJUST with triggered two-register result)
void CProcedureRunner::ExecAdjustResult() {
    const PrcRecord& r = CurRec();
    for (int i = 0; i < 5; ++i) {
        m_g.btnIds[i] = r.U8(0x2A + i);
        m_g.jumps[i] = r.U8(0x2F + i);
    }
    for (int i = 0; i < 8; ++i) {
        m_g.adjRegs[i] = r.S16(0x34 + 2 * i);
        m_g.monRegs[i] = -1;
        m_g.monDelays[i] = -1;
    }
    m_g.monRegs[0] = r.S16(0x46);
    m_g.monRegs[1] = r.S16(0x48);
    m_g.monDelays[0] = 300;
    m_g.monDelays[1] = 300;
    for (int i = 0; i < 8; ++i) m_g.msgIds[i] = r.S16(0x1A + 2 * i);
    ShowButtons();
    SetupSliders(false);
    ShowMessages();
    m_ui.ShowReadbackValue(2, std::string());   // text of DAT_00460514, an always-empty buffer
    ShowReadback();
    m_ui.ShowReadbackName(2, "Result");
}

// Original: 0x433853 ExecStep case 0x1E
void CProcedureRunner::ExecPolaritySweep() {
    CopyScreenBlock(CurRec(), 8);
    JobPolaritySweep();
    ShowButtons();
    ShowMessages();
}

// Original: 0x43395c ExecStep case 0x1F
void CProcedureRunner::ExecPolarityShow() {
    JobPolarityShow();
    CopyScreenBlock(CurRec(), 8);
    ShowButtons();
    ShowMessages();
}

// Original: 0x437ea5 CPrcRunDlg::JobPolaritySweep
// For the user-mode table entry selected by the model's UMT_NO, walk every mode and toggle the
// second register of the entry (polarity bit), then pulse the entry's reset register.
void CProcedureRunner::JobPolaritySweep() {
    m_host.ClearCache();
    m_host.RunStdSequenceA();
    int found = -1, k = 0;
    for (int i = 0; i < (int)m_chs.stdModes.size(); ++i) {
        if (m_chs.stdModes[i].enabled) {
            ++k;
            if ((int)m_chs.umtNo == k) { found = i; break; }
        }
    }
    if (found < 0) return;   // no sequence B in this case
    const PrcStdModeEntry& e = m_chs.stdModes[found];
    // UNSURE: both reads below use uninitialised locals when the read fails; we start from 0.
    int modeCount = 0;
    m_regs.ReadReg(m_chs.regModeCount, modeCount, 1);   // result ignored
    int count = (int)e.indices.size();
    int value = 0;
    for (int m = 0; m < modeCount; ++m) {
        m_host.SetGroupModeIndex(m);
        for (int r = 0; r < count; ++r) {
            WORD handle = (WORD)((e.block << 8) | e.indices[r]);
            m_host.ClearCache();
            int res = m_regs.ReadReg(handle, value, 0);
            if (res == ECS_ERR_COMM) {
                m_ui.ShowMessageBox("Check RS232C line", PRC_MB_OK);
                return;
            }
            // (The original formats "%-15s:%-5d :%4xH" / "%-15s:Read =err= " lines here but
            // never shows them.)
            if (res == ECS_OK && r == 1) {
                value = (value == 0) ? 1 : 0;
                res = m_regs.WriteReg(handle, value, 1);
                if (res == ECS_ERR_COMM) {
                    m_ui.ShowMessageBox("Check RS232C line", PRC_MB_OK);
                    return;
                }
            }
        }
    }
    if (e.resetReg != 0) {
        m_regs.WriteReg((WORD)e.resetReg, 0, 1);
        m_ui.Sleep(2000);
    }
    // UNSURE: writes the last read/toggled value to handle 1 (block 0, index 1). Looks like a
    // leftover; reproduced as is.
    m_regs.WriteReg(1, value, 1);
    m_host.ClearCache();
    m_host.RunStdSequenceB();
}

// Original: 0x4383da CPrcRunDlg::JobPolarityShow
void CProcedureRunner::JobPolarityShow() {
    m_host.ClearCache();
    m_host.RunStdSequenceA();
    int found = -1, k = 0;
    for (int i = 0; i < (int)m_chs.stdModes.size(); ++i) {
        if (m_chs.stdModes[i].enabled) {
            ++k;
            if ((int)m_chs.umtNo == k) { found = i; break; }
        }
    }
    if (found >= 0) {
        const PrcStdModeEntry& e = m_chs.stdModes[found];
        int modeCount = 0;   // UNSURE: uninitialised if the read fails
        m_regs.ReadReg(m_chs.regModeCount, modeCount, 1);
        int count = (int)e.indices.size();
        int value = 0;
        for (int m = 0; m < modeCount; ++m) {
            m_host.SetGroupModeIndex(m);
            for (int r = 0; r < count; ++r) {
                WORD handle = (WORD)((e.block << 8) | e.indices[r]);
                m_host.ClearCache();
                int res = m_regs.ReadReg(handle, value, 0);
                if (res == ECS_ERR_COMM) {
                    m_ui.ShowMessageBox("Check RS232C line", PRC_MB_OK);
                    return;   // no sequence B
                }
                if (res == ECS_OK && m == 0 && r == 1)
                    m_ui.Log(Fmt("Mode1 Polality(H) : %-5d", value));
            }
        }
    }
    m_host.RunStdSequenceB();
}

// ---------------------------------------------------------------------------------------------
// User interaction
// ---------------------------------------------------------------------------------------------

// Original: 0x434e11 CStepDlg::OnStepButton
void CProcedureRunner::OnStepButton(short slot) {
    // DEVIATION: slot outside 1..5 indexes outside the button tables in the original.
    if (slot < 1 || slot > 5) return;
    short id = m_g.btnIds[slot - 1];
    if (id == 0) {
        m_ui.ShowMessageBox("Can't use F-X key! ", PRC_MB_OK);
        return;
    }
    if (id == 2) {
        if (m_productMode == 1) m_productMode = 0;
        OnOK();   // vtable slot 0xcc (0x434e6d)
        // ORIGINAL BUG: CANCEL falls through to RunSteps after OnOK, so the current step is run
        // once more (SG setting, wait, status reads, handler register traffic) before the dialog
        // actually closes.
    } else {
        if (m_g.jumps[slot - 1] == 0) {
            if (m_chs.debug) m_ui.Log("Jump_number is not set. -> Set jump No.(DASEdit) ");
            ++m_g.cur;
        } else {
            m_g.cur = m_g.jumps[slot - 1];
        }
        if (m_productMode == 1) WriteProductInfo();
    }
    if (m_productMode == 1) m_productMode = 0;
    RunSteps();
}

// Original: 0x434c47 CStepDlg::OnGotoStep (called by the DCNV point dialog)
void CProcedureRunner::OnGotoStep(int row, int cols, int col) {
    short n = (short)(((short)row - 1) * (short)cols + (short)col);
    for (short s = 1; s < m_g.stepCount; ++s) {
        const PrcRecord& r = Rec(s);
        if (r.Code() != STEP_DCNV_ADJUST) continue;
        int a = (n - 1) % 0x30, b = (n - 1) / 0x30;
        // DEVIATION: point numbers outside 1..192 index outside the 48x4 table in the original.
        if (a < 0 || b < 0 || b >= 4) break;
        if (r.S16(0x1C) == m_g.dcnvTable[a][b]) {
            m_g.cur = s;
            break;
        }
    }
    RunSteps();
}

// Original: 0x436cc3 CPrcRunDlg::ApplySliderStep
int CProcedureRunner::ApplySliderStep() {
    short sel = m_g.sel;
    if (sel == -1) {
        for (int i = 0; i < 8; ++i) {
            if (m_g.adjRegs[i] == -1) return 1;
            m_ui.SetSliderPos(i, m_g.sliderPos[i]);
        }
        return 0;
    }
    // DEVIATION: sel outside 0..7 (never produced by the focus logic) indexes past the arrays.
    if (sel < 0 || sel > 7) return 0;
    short d = m_g.keyDelta;
    if (d == 0) m_g.newValue = m_g.sliderPos[sel];
    else if (d == -32000) m_g.newValue = m_g.sliderMin[sel];
    else if (d == -20) m_g.newValue = (short)(m_g.sliderPos[sel] - 20);
    else if (d == -1) m_g.newValue = (short)(m_g.sliderPos[sel] - 1);
    else if (d == 1) m_g.newValue = (short)(m_g.sliderPos[sel] + 1);
    else if (d == 20) m_g.newValue = (short)(m_g.sliderPos[sel] + 20);
    else if (d == 32000) m_g.newValue = m_g.sliderMax[sel];
    else return 0;
    if (m_g.newValue < m_g.sliderMin[sel]) m_g.newValue = m_g.sliderMin[sel];
    if (m_g.sliderMax[sel] < m_g.newValue) m_g.newValue = m_g.sliderMax[sel];
    m_regs.WriteReg((WORD)m_g.adjRegs[sel], (int)m_g.newValue, 1);
    if (m_g.linked[sel] != -1) m_regs.WriteReg((WORD)m_g.linked[sel], (int)m_g.newValue, 1);
    m_g.sliderPos[sel] = m_g.newValue;
    for (int i = 0; i < 8 && m_g.adjRegs[i] != -1; ++i) {
        m_ui.SetSliderPos(i, m_g.sliderPos[i]);
        m_ui.SetSliderText(i, Fmt("%-5d", (int)m_g.sliderPos[i]));
    }
    const PrcRecord& r = CurRec();
    int value = 0;   // UNSURE: shared, uninitialised read buffer in the original
    for (int i = 0; i < 4 && m_g.monRegs[i] != -1; ++i) {
        if (0 < m_g.monDelays[i]) m_ui.Sleep(m_g.monDelays[i]);
        if (r.Code() == STEP_ADJUST_RESULT) {
            m_regs.WriteReg(r.U16(0x4A), (int)r.S16(0x4C), 1);
            m_ui.Sleep(m_g.monDelays[i]);
        }
        m_regs.ReadReg((WORD)m_g.monRegs[i], value, 1);
        m_g.monVals[i] = (short)value;
        // value control: hidden, text set, shown again (the name stays)
        m_ui.ShowReadbackValue(i, Fmt("%-5d", (int)m_g.monVals[i]));
    }
    if (r.Code() == STEP_ADJUST_RESULT) {
        m_ui.ShowReadbackValue(2, Fmt("%-5d", ((int)m_g.monVals[0] + (int)m_g.monVals[1]) / 2));
    }
    return 1;
}

// Original: 0x435b80 CStepDlg::OnHScroll
void CProcedureRunner::OnHScroll(unsigned code, unsigned pos, int sliderIndex) {
    if (code == 8) return;   // SB_ENDSCROLL
    // DEVIATION: a scroll bar that is not one of the 8 sliders leaves sel unchanged in the
    // original (and then writes that slider); we ignore such events.
    if (sliderIndex < 0 || sliderIndex > 7) return;
    short p = (short)m_ui.GetSliderPos(sliderIndex);
    m_g.sel = (short)sliderIndex;
    m_g.focus = (short)(sliderIndex + 6);
    switch (code) {
    case 0: p = (short)(p - 1); break;       // SB_LINELEFT
    case 1: p = (short)(p + 1); break;       // SB_LINERIGHT
    case 2: p = (short)(p - 20); break;      // SB_PAGELEFT
    case 3: p = (short)(p + 20); break;      // SB_PAGERIGHT
    case 4: case 5: p = (short)pos; break;   // SB_THUMBPOSITION / SB_THUMBTRACK
    default: break;
    }
    short sel = m_g.sel;
    if (p < m_g.sliderMin[sel]) p = m_g.sliderMin[sel];
    if (m_g.sliderMax[sel] < p) p = m_g.sliderMax[sel];
    m_g.newValue = p;
    m_regs.WriteReg((WORD)m_g.adjRegs[sel], (int)p, 1);   // no linked-register write here
    m_g.sliderPos[sel] = m_g.newValue;
    m_ui.SetSliderText(sel, Fmt("%-5d", (int)m_g.newValue));
    m_ui.SetSliderPos(sel, m_g.newValue);
    if (m_g.focus == 6) m_g.focus = m_g.buttonsShown;
    else m_g.focus = (short)(m_g.focus - 1);
    FocusNext();   // re-focuses the same slider, which writes it again via ApplySliderStep
}

// Original: 0x437243 (Enter in a slider value edit)
void CProcedureRunner::OnSliderEditEnter() {
    short sel = m_g.sel;
    if (sel < 0 || sel > 7) return;   // DEVIATION: see ApplySliderStep
    std::string text = m_ui.GetSliderText(sel);
    int v = MsAtoi(text);
    if (text.compare(0, 2, "0 ") == 0 && text.size() >= 2) {
        v = 0;
    } else if (v == 0) {
        m_ui.SetSliderText(sel, Fmt("%-5d", (int)m_g.sliderPos[sel]));
        return;
    }
    m_g.sliderPos[sel] = (short)v;
    m_g.keyDelta = 0;
    ApplySliderStep();
    if (m_g.focus == 6) m_g.focus = m_g.buttonsShown;
    else m_g.focus = (short)(m_g.focus - 1);
    FocusNext();
}

// Original: 0x4373b8 (Tab / focus navigation; shift = reverse)
void CProcedureRunner::FocusNext() {
    PrcGlobals& g = m_g;
    auto selectNone = [&]() { g.sel = -1; g.keyDelta = 0; ApplySliderStep(); };
    if (g.shift != 0) {
        switch (g.focus) {
        case 0:
            if (g.slidersShown != 0) {
                g.focus = (short)(g.slidersShown + 5);
                m_ui.SetFocus(PRC_FOCUS_SLIDER, g.focus - 6);
                g.sel = (short)(g.focus - 6);
                g.keyDelta = 0;
                ApplySliderStep();
                return;
            }
            if (m_productMode == 0) {
                g.focus = g.buttonsShown;
                m_ui.SetFocus(PRC_FOCUS_BUTTON, g.buttonsShown);
                return;
            }
            g.focus = 0x10;
            m_ui.SetFocus(PRC_FOCUS_PRODUCT, 2);
            return;
        case 1:
            m_ui.SetFocus(PRC_FOCUS_LOG, 0);
            g.focus = 0;
            selectNone();
            return;
        case 2: case 3: case 4: case 5:
            g.focus = (short)(g.focus - 1);
            m_ui.SetFocus(PRC_FOCUS_BUTTON, g.focus);
            return;
        case 6:
            g.focus = g.buttonsShown;
            m_ui.SetFocus(PRC_FOCUS_BUTTON, g.buttonsShown);
            selectNone();
            return;
        case 7: case 8: case 9: case 10: case 11: case 12: case 13:
            g.focus = (short)(g.focus - 1);
            m_ui.SetFocus(PRC_FOCUS_SLIDER, g.focus - 6);
            g.sel = (short)(g.focus - 6);
            g.keyDelta = 0;
            ApplySliderStep();
            return;
        case 14: case 15: case 16:
            if (g.focus < 15) {
                g.focus = g.buttonsShown;
                m_ui.SetFocus(PRC_FOCUS_BUTTON, g.buttonsShown);
                selectNone();
                return;
            }
            g.focus = (short)(g.focus - 1);
            m_ui.SetFocus(PRC_FOCUS_PRODUCT, g.focus - 14);
            return;
        default:
            return;
        }
    }

    auto productOrWrap = [&]() {
        if (g.focus < 0x10) {
            g.focus = (short)(g.focus + 1);
            m_ui.SetFocus(PRC_FOCUS_PRODUCT, g.focus - 14);
        } else {
            m_ui.SetFocus(PRC_FOCUS_LOG, 0);
            g.focus = 0;
            selectNone();
        }
    };
    auto sliderCase = [&]() {
        if ((int)g.focus < g.slidersShown + 5) {
            m_ui.SetFocus(PRC_FOCUS_SLIDER, g.focus - 5);
            g.sel = (short)(g.focus - 5);
            g.keyDelta = 0;
            ApplySliderStep();
            g.focus = (short)(g.focus + 1);
        } else {
            m_ui.SetFocus(PRC_FOCUS_LOG, 0);
            g.focus = 0;
            selectNone();
        }
    };
    switch (g.focus) {
    case 0:
        g.focus = 1;
        m_ui.SetFocus(PRC_FOCUS_BUTTON, 1);
        return;
    case 1: case 2: case 3: case 4: case 5:
        if (g.focus < g.buttonsShown) {
            m_ui.SetFocus(PRC_FOCUS_BUTTON, g.focus + 1);
            g.focus = (short)(g.focus + 1);
            return;
        }
        if (g.focus == g.buttonsShown && g.slidersShown != 0) {
            m_ui.SetFocus(PRC_FOCUS_SLIDER, 0);
            g.sel = 0;
            g.keyDelta = 0;
            ApplySliderStep();
            g.focus = 6;
            return;
        }
        if (g.focus == g.buttonsShown && g.slidersShown == 0) {
            if (m_productMode == 1) {
                g.focus = 0xe;
                m_ui.SetFocus(PRC_FOCUS_PRODUCT, 0);
                return;
            }
            g.focus = 0;
            selectNone();
            m_ui.SetFocus(PRC_FOCUS_LOG, 0);
            return;
        }
        // focus > buttons shown: the original falls through into the slider case
        sliderCase();
        return;
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        sliderCase();
        return;
    case 14: case 15: case 16:
        productOrWrap();
        return;
    default:
        return;
    }
}

// Original: 0x437a15 CPrcRunDlg::PreTranslateMessage
bool CProcedureRunner::PreTranslateMessage(bool keyDown, unsigned vk) {
    if (!keyDown) {
        if (vk == 0x10) m_g.shift = 0;   // VK_SHIFT up
        return false;
    }
    if (vk == 0x10) m_g.shift = 1;
    auto pressById = [&](short id) {
        // ORIGINAL BUG: no break - every slot whose button has this id is pressed in turn.
        for (short i = 0; i < 5; ++i)
            if (m_g.btnIds[i] == id) OnStepButton((short)(i + 1));
    };
    auto jumpFocus = [&](short f) { m_g.focus = f; FocusNext(); };
    auto key = [&](short delta) { m_g.keyDelta = delta; ApplySliderStep(); };
    switch (vk) {
    case 0x09: FocusNext(); return true;                          // Tab
    case 0x0D:                                                    // Enter
        switch (m_g.focus) {
        case 0: return true;
        case 1: case 2: case 3: case 4: case 5: OnStepButton(m_g.focus); return true;
        case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
            OnSliderEditEnter(); return true;
        default: return false;
        }
    case 0x1B: OnOK(); return true;                               // Esc -> OnOK (0x437d4a)
    case 0x21: key(20); return true;                              // PgUp
    case 0x22: key(-20); return true;                             // PgDn
    case 0x23: key(-32000); return true;                          // End -> minimum
    case 0x24: key(32000); return true;                           // Home -> maximum
    case 0x26: key(1); return true;                               // Up
    case 0x28: key(-1); return true;                              // Down
    case 'C': pressById(2); return true;                          // CANCEL
    case 'J': pressById(3); return true;                          // READJUST
    case 'K': pressById(1); return true;                          // OK
    case 'Q': jumpFocus(5); return true;
    case 'W': jumpFocus(6); return true;
    case 'E': jumpFocus(7); return true;
    case 'R': jumpFocus(8); return true;
    case 'T': jumpFocus(9); return true;
    case 'Y': jumpFocus(10); return true;
    case 'U': jumpFocus(11); return true;
    case 'I': jumpFocus(12); return true;
    case 0x70: OnStepButton(1); return true;                      // F1..F5
    case 0x71: OnStepButton(2); return true;
    case 0x72: OnStepButton(3); return true;
    case 0x73: OnStepButton(4); return true;
    case 0x74: OnStepButton(5); return true;
    default: return false;
    }
}

} // namespace prc
} // namespace windas
