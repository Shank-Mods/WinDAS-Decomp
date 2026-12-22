// CFactPresetDlg (dialog 133). See fact_preset_dlg.h and docs/rebuild_dlgpreset.md.
#include "dlgpreset/fact_preset_dlg.h"
#include "common/interfaces.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "ecs/ecs_bus.h"
#include "sg/sg_ctrl.h"
#include <cstdlib>
#include <cstring>

namespace windas {

namespace {

// Brush colours created in the constructor (COLORREF 0x00bbggrr), globals 0x45fbf0 .. 0x45fbd4.
const DWORD kBrushDlg     = 0xb4dcf0;   // 0x45fbf0 dialog background
const DWORD kBrushListBox = 0xffffc8;   // 0x45fbe0
const DWORD kBrushStatic  = 0xb4dcf0;   // 0x45fbdc
const DWORD kBrushHilite  = 0x6464fa;   // 0x45fbd8 highlight labels 0x432 / 0x433 / 0x434 / 0x436
const DWORD kBrushSel     = 0x0000ff;   // 0x45fbd4 scroll bar of the selected field
// Global 0x46057c belongs to CControlSgDlg (created in its constructor with 0xdcb4f0, deleted in its
// destructor). UNSURE: after a Control SG dialog was closed the handle is a deleted brush.
const DWORD kBrushCtlSgButton = 0xdcb4f0;

std::string Field16(const char* s) {
    // DEVIATION: the original passes the 16-byte name to %s; a name without NUL would run on.
    return std::string(s, strnlen(s, 16));
}

const char kEmpty[] = "";   // 0x45fc00.. CString globals; UNSURE: assumed empty (nothing assigns them)

} // namespace

static const PresetMsgMapEntry kFactPresetMsgEntries[] = {
    {kWM_COMMAND, kLBN_DBLCLK, IDC_FP_TIMING_LIST, IDC_FP_TIMING_LIST, 0xc, 0x412295, "OnDblclkTiming"},
    {kWM_HSCROLL, 0, 0, 0, 0x1d, 0x41280f, "OnHScroll"},
    {kWM_CHAR, 0, 0, 0, 0x10, 0x413962, "OnChar"},
    {kWM_CTLCOLOR, 0, 0, 0, 0x4, 0x413983, "OnCtlColor"},
    {kWM_COMMAND, 0, IDC_FP_RESTORE, IDC_FP_RESTORE, 0xc, 0x413c24, "OnRestore"},
    {kWM_COMMAND, 0, IDC_FP_SAVE, IDC_FP_SAVE, 0xc, 0x413d98, "OnSave"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kFactPresetMsgMap = {"CDialog", kFactPresetMsgEntries};

// Original: 0x410b9f CFactPresetDlg::CFactPresetDlg
CFactPresetDlg::CFactPresetDlg(const PresetDlgEnv& env, IFactPresetView& view, int mode)
    : m_env(env), m_view(view), m_mode(mode) {
    // The original creates the eight brushes above and a "Courier" font (0x45fbb8); the view owns them.
}

// Original: 0x41117e CFactPresetDlg::~CFactPresetDlg
// Original: 0x415340 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CFactPresetDlg; if (flags & 1) CObject::operator delete)
CFactPresetDlg::~CFactPresetDlg() = default;   // (deletes the brushes / font / CWnd members)

// Original: 0x411b29 CFactPresetDlg::GetMessageMap
const PresetMsgMap* CFactPresetDlg::GetMessageMap() { return &kFactPresetMsgMap; }

// Original: 0x411b1f CFactPresetDlg::_GetBaseMessageMap
const char* CFactPresetDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x41169c CFactPresetDlg::DoDataExchange
const std::vector<DdxBinding>& CFactPresetDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = [] {
        std::vector<DdxBinding> v = {
            {0x436, 0x64, "CStatic timing label"}, {0x433, 0xa4, "CStatic restore label"},
            {0x434, 0xe4, "CStatic OK label"}, {0x432, 0x124, "CStatic save label"},
            {0x402, 0x164, "CButton Save"}, {0x403, 0x1a4, "CButton Restore"}, {1, 0x1e4, "CButton OK"},
            {0x428, 0x224, "CStatic sync"}, {0x41b, 0x264, "CStatic model"}, {0x418, 0x2a4, "CStatic marks"},
        };
        for (int i = 0; i < 8; ++i) v.push_back({0x414 - i, 0x2e4u + 0x40u * i, "CStatic"});
        for (int i = 0; i < 8; ++i) v.push_back({0x3f1 - i, 0x4e4u + 0x40u * i, "CScrollBar"});
        v.push_back({0x404, 0x6e4, "CStatic disp size"});
        v.push_back({0x406, 0x724, "CStatic hfreq"});
        v.push_back({0x407, 0x764, "CStatic vfreq"});
        v.push_back({0x408, 0x7a4, "CStatic mode no"});
        v.push_back({0x405, 0x7e4, "CStatic sig no"});
        for (int i = 0; i < 8; ++i) v.push_back({0x400 - 2 * i, 0x824u + 0x40u * i, "CEdit"});
        for (int i = 0; i < 8; ++i) v.push_back({0x401 - 2 * i, 0xa24u + 0x40u * i, "CStatic name"});
        v.push_back({0x3e9, 0xc24, "CListBox timing"});
        return v;
    }();
    return b;
}

bool CFactPresetDlg::OnCommand(int id, int code) {
    for (const PresetMsgMapEntry* e = kFactPresetMsgEntries; e->handler; ++e) {
        if (e->message != kWM_COMMAND || e->code != (unsigned)code || e->id != (unsigned)id) continue;
        switch (e->handler) {
        case 0x412295: OnDblclkTiming(); return true;
        case 0x413c24: OnRestore(); return true;
        case 0x413d98: OnSave(); return true;
        default: return false;
        }
    }
    return false;
}

std::string CFactPresetDlg::TimingName(int n) const {
    const MdlBlock* m = m_env.Mdl();
    if (!m) return std::string();
    if (m_mode == 0) return (n >= 0 && n < 30) ? Field16(m->pre[n].name) : std::string();
    return (n >= 0 && n < 10) ? Field16(m->avPre[n].name) : std::string();
}

// Original: 0x411b39 CFactPresetDlg::OnInitDialog
int CFactPresetDlg::OnInitDialog() {
    // CSgModeGuard + CGlobals stack helpers (empty objects).
    m_view.SetCourierFont(IDC_FP_TIMING_LIST);
    m_view.SetCourierFont(IDC_FP_MARKS);
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_view.SetControlText(IDC_FP_MODEL, m_env.host->ModelName());
    m_sel = -1;
    m_state = 0;
    for (int i = 0; i < 8; ++i) {
        const WORD h = static_cast<WORD>(m_env.TimingHandle(i));
        m_max[i] = m_env.bus->GetRegMax(h);
        m_min[i] = m_env.bus->GetRegMin(h);
        m_view.SetScrollRange(IDC_FP_SCROLL0 + i, m_min[i], m_max[i]);
    }
    if (!m_env.host->UnrelatedStateFlag()) m_env.host->MonitorEnterService();
    if (m_env.host->EcsLinkFailed()) {
        OnOK();   // virtual OnOK: CFactPresetDlg::OnOK (closes the dialog)
        return 1;
    }
    m_env.host->MdlEnterSgMode(0);
    m_env.host->MonitorUmtOnOffA();
    m_view.ListReset(IDC_FP_TIMING_LIST);
    const MdlBlock* m = m_env.Mdl();
    if (m_mode == 0) {
        for (int i = 0; i < m->nPre; ++i) {
            m_view.ListAdd(IDC_FP_TIMING_LIST, PFmt("%2d:%-15s", i + 1, TimingName(i).c_str()));
            if (i < 30) m_marks[i] = "";   // DEVIATION: the original writes past 30 markers if nPre > 30
        }
    } else {
        for (int i = 0; i < m->nAvPre; ++i) {
            m_view.ListAdd(IDC_FP_TIMING_LIST, PFmt("%2d:%-15s", i + 1, TimingName(i).c_str()));
            if (i < 30) m_marks[i] = "";
        }
    }
    m_timingIdx = -1;
    m_selected = -1;
    m_modified = 0;
    for (int i = 0; i < 8; ++i)
        m_view.SetControlText(IDC_FP_NAME0 + 2 * i,
                              PFmt("%-6s", m_env.RegName(m_env.TimingHandle(i)).c_str()));
    ShowSignalInfo();
    return 1;
}

// Original: 0x412295 CFactPresetDlg::OnDblclkTiming
void CFactPresetDlg::OnDblclkTiming() {
    m_view.BeginWaitCursor();
    m_timingIdx = m_view.ListGetCurSel(IDC_FP_TIMING_LIST);
    SelectTiming();
    m_view.EndWaitCursor();
}

// Original: 0x4122cb CFactPresetDlg::SelectTiming
int CFactPresetDlg::SelectTiming() {
    // (constructs a CManualSgDlg and a CSgCtrl on the stack)
    if (m_timingIdx == m_selected) return 1;
    m_selected = m_timingIdx;
    if (m_selected != -1 && m_modified == 1) {
        if (m_view.MessageBox("Do you save previous mode ?", kMB_YESNO_ICONQUESTION) == kIDYES) {
            m_savingFromPrompt = 1;
            OnSave();
            m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
            m_savingFromPrompt = 0;
        }
    }
    // DEVIATION: the original continues with index -1 (no selection in the list) and indexes the marker
    // and timing arrays with it. We stop here.
    if (m_timingIdx < 0 || m_timingIdx >= 30) {
        m_selected = -1;
        m_timingIdx = -1;
        return 0;
    }
    m_sel = 0;
    m_state = 1;
    m_view.SetFocusControl(IDC_FP_EDIT0);
    m_modified = 0;
    m_marks[m_timingIdx] = "*";
    ShowTimingName(m_timingIdx);

    CSgCtrl& sg = *m_env.sg;
    m_env.sgState->timingUnchanged = 0;   // 0x4606d0
    m_env.sgState->colorUnchanged = 0;    // 0x4606d4
    SgPatternState& ps = sg.GetSgPatternState();
    ps.pattern = 0;
    ps.color = 3;
    ps.inverse = 0;
    // ORIGINAL BUG?: with mode != 0 (AVPRE list) this still selects PRE timing idx+1 (kept).
    m_env.host->ModelSelectTiming(static_cast<short>(m_timingIdx + 1));
    SgModelTiming t;
    std::memcpy(&t, m_env.Mdl()->curTiming, sizeof t);
    sg.SgLoadTimingFromModel(t);
    sg.SgOutput();
    if (sg.GetSgType() == 8) m_view.DoModalManualSg();
    m_env.chs->WaitSg([this](int ms) { m_env.host->Sleep(ms); });
    ShowSignalInfo();
    if (m_timingIdx + 1 == m_monitorMode) {
        m_view.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
        ReadAllValues();
        return 1;
    }
    m_view.MessageBox(PFmt("The monitor has selected mode %d instead of %d.", (int)m_monitorMode,
                           m_timingIdx + 1), kMB_OK);
    m_selected = -1;
    m_timingIdx = -1;
    for (int i = 0; i < 8; ++i) {
        m_view.SetControlText(IDC_FP_EDIT0 + 2 * i, kEmpty);
        m_view.SetScrollPos(IDC_FP_SCROLL0 + i, m_min[i]);
    }
    return 0;
}

// Original: 0x41277f CFactPresetDlg::MoveTimingSelection
void CFactPresetDlg::MoveTimingSelection(int dir) {
    int n = m_view.ListGetCurSel(IDC_FP_TIMING_LIST);
    if (dir == 1) n = n + 1;
    if (dir == -1) n = n - 1;
    if (n < 0) n = 0;
    // ORIGINAL BUG (harmless): the upper check is `n > nPre` (not >=), so Down on the last entry asks the
    // list box for index nPre, which it ignores; and it uses nPre even when the AVPRE list is shown.
    if (n > m_env.Mdl()->nPre) n = m_env.Mdl()->nPre - 1;
    m_view.ListSetCurSel(IDC_FP_TIMING_LIST, n);
}

// Original: 0x41280f CFactPresetDlg::OnHScroll
void CFactPresetDlg::OnHScroll(unsigned code, unsigned pos, int scrollBarId) {
    if (code == kSB_ENDSCROLL) return;
    if (m_selected == -1) return;
    m_state = 1;
    short v = static_cast<short>(m_view.GetScrollPos(scrollBarId));
    for (int i = 0; i < 8; ++i)
        if (scrollBarId == IDC_FP_SCROLL0 + i) m_sel = static_cast<short>(i);
    if (m_sel < 0 || m_sel > 7) return;   // DEVIATION: the original indexes the tables with -1
    switch (code) {
    case kSB_LINELEFT: v = static_cast<short>(v - 1); break;
    case kSB_LINERIGHT: v = static_cast<short>(v + 1); break;
    case kSB_PAGELEFT: v = static_cast<short>(v - 20); break;
    case kSB_PAGERIGHT: v = static_cast<short>(v + 20); break;
    case kSB_THUMBPOSITION: v = static_cast<short>(pos); break;
    case kSB_THUMBTRACK: v = static_cast<short>(pos); break;
    default: break;   // SB_TOP / SB_BOTTOM: value unchanged, still written
    }
    if (v < m_min[m_sel]) v = m_min[m_sel];
    if (v > m_max[m_sel]) v = m_max[m_sel];
    m_newValue = v;
    m_env.io->WriteReg(static_cast<WORD>(m_env.TimingHandle(m_sel)), m_newValue, 1);
    m_values[m_sel] = m_newValue;
    RefreshValues();
    m_modified = 1;
    m_view.SetScrollPos(scrollBarId, m_newValue);
    m_view.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    // CDialog::OnHScroll(code, pos, bar) follows (the shell's default handling).
}

// Original: 0x412a87 CFactPresetDlg::StepValue
int CFactPresetDlg::StepValue() {
    m_state = 1;
    if (m_sel < 0 || m_sel > 7) return 0;   // DEVIATION: the original indexes the tables with -1
    switch (m_step) {
    case 32000: m_newValue = m_max[m_sel]; break;
    case -32000: m_newValue = m_min[m_sel]; break;
    case 20: m_newValue = static_cast<short>(m_values[m_sel] + 20); break;
    case -20: m_newValue = static_cast<short>(m_values[m_sel] - 20); break;
    case 1: m_newValue = static_cast<short>(m_values[m_sel] + 1); break;
    case -1: m_newValue = static_cast<short>(m_values[m_sel] - 1); break;
    default: return 0;
    }
    if (m_newValue < m_min[m_sel]) m_newValue = m_min[m_sel];
    if (m_newValue > m_max[m_sel]) m_newValue = m_max[m_sel];
    m_env.io->WriteReg(static_cast<WORD>(m_env.TimingHandle(m_sel)), m_newValue, 1);
    m_values[m_sel] = m_newValue;
    RefreshValues();
    m_modified = 1;
    m_view.SetScrollPos(IDC_FP_SCROLL0 + m_sel, m_newValue);
    return 1;
}

// Original: 0x412d57 CFactPresetDlg::ApplyEditValue
void CFactPresetDlg::ApplyEditValue() {
    if (m_sel < 0 || m_sel > 7) return;   // DEVIATION: the original indexes the tables with -1
    const std::string text = m_view.GetControlText(IDC_FP_EDIT0 + 2 * m_sel);
    int n = std::atoi(text.c_str());
    if (text.substr(0, 2) == "0 ") {
        n = 0;
    } else if (n == 0) {
        // ORIGINAL BUG: typing a bare "0" (or anything atoi reads as 0 without the "0 " of the "%-5d"
        // text) does not write; the old value is shown again.
        RefreshValues();
        return;
    }
    if (n < m_min[m_sel]) n = m_min[m_sel];
    if (n > m_max[m_sel]) n = m_max[m_sel];
    m_env.io->WriteReg(static_cast<WORD>(m_env.TimingHandle(m_sel)), n, 1);
    m_values[m_sel] = static_cast<short>(n);
    RefreshValues();
    m_modified = 1;
    m_view.SetScrollPos(IDC_FP_SCROLL0 + m_sel, n);
}

// Original: 0x41308b CFactPresetDlg::ReadAllValues
void CFactPresetDlg::ReadAllValues() {
    for (int i = 0; i < 8; ++i) {
        int v = 0;
        m_env.io->ReadReg(static_cast<WORD>(m_env.TimingHandle(i)), v, 1);
        m_values[i] = static_cast<short>(m_min[i] == 0 ? v : SignExtend8(v));
    }
    RefreshValues();
}

// Original: 0x413113 CFactPresetDlg::RefreshValues
void CFactPresetDlg::RefreshValues() {
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
    for (int i = 0; i < 8; ++i) {
        m_view.SetControlText(IDC_FP_EDIT0 + 2 * i, PFmt("%-5d", (int)m_values[i]));
        m_view.SetScrollPos(IDC_FP_SCROLL0 + i, m_values[i]);
    }
}

// Original: 0x4133da CFactPresetDlg::ShowSignalInfo
void CFactPresetDlg::ShowSignalInfo() {
    IRegisterIO& io = *m_env.io;
    int v = 0;
    const WORD hSync = static_cast<WORD>(m_env.Item(0x2e));
    io.ReadReg(hSync, v, 1);   // return codes are not checked
    const short hpol = static_cast<short>(v & 1);
    const short vpol = static_cast<short>((v & 2) >> 1);
    if (m_env.RegName(hSync)[0] == '#') {
        switch (((v & 0x3c) >> 2) & 0xf) {
        case 0: m_view.SetControlText(IDC_FP_SYNC, "Sync_G"); break;
        case 2: m_view.SetControlText(IDC_FP_SYNC, "Comp"); break;
        case 10: m_view.SetControlText(IDC_FP_SYNC, "Ext"); break;
        default: break;
        }
    } else {
        switch ((v & 0xc) >> 2) {
        case 0: m_view.SetControlText(IDC_FP_SYNC, "Ext"); break;
        case 2: m_view.SetControlText(IDC_FP_SYNC, "Comp"); break;
        case 3: m_view.SetControlText(IDC_FP_SYNC, "Sync_G"); break;
        default: break;
        }
    }
    const WORD hH = static_cast<WORD>(m_env.Item(0x2a));
    std::string text = m_env.RegName(hH);   // assigned to a CString and not used
    io.ReadReg(hH, v, 1);
    // fild v; fdiv 10.0f; fst dword f; fstp qword: the first Format gets the unrounded double quotient,
    // the later ones reload the float f. (No visible difference at %3.2f for 16-bit register values.)
    double q = static_cast<double>(v) / 10.0;
    float f = static_cast<float>(q);
    text = PFmt("%3.2f[KHz]", q);
    if (m_env.RegName(hH)[0] == '#')
        text = hpol ? PFmt("+%3.2f[KHz]", f) : PFmt("-%3.2f[KHz]", f);
    else
        text = hpol ? PFmt("-%3.2f[KHz]", f) : PFmt("+%3.2f[KHz]", f);
    m_view.SetControlText(IDC_FP_HFREQ, text);

    const WORD hV = static_cast<WORD>(m_env.Item(0x2c));
    io.ReadReg(hV, v, 1);
    q = static_cast<double>(v) / 100.0;   // same fst/fstp pattern as above
    f = static_cast<float>(q);
    text = PFmt("%3.2f[Hz]", q);
    if (m_env.RegName(hV)[0] == '#')
        text = vpol ? PFmt("+%3.2f[Hz]", f) : PFmt("-%3.2f[Hz]", f);
    else
        text = vpol ? PFmt("-%3.2f[Hz]", f) : PFmt("+%3.2f[Hz]", f);
    m_view.SetControlText(IDC_FP_VFREQ, text);

    io.ReadReg(static_cast<WORD>(m_env.Item(0x32)), v, 1);
    m_monitorMode = static_cast<short>(v + 1);
    m_view.SetControlText(IDC_FP_MODE_NO, PFmt("%-5d", (int)m_monitorMode));
}

// Original: 0x4137c0 CFactPresetDlg::ShowTimingName
void CFactPresetDlg::ShowTimingName(int n) {
    const MdlBlock* m = m_env.Mdl();
    const char* size = (m_mode == 0) ? m->pre[n].sizeStr : m->avPre[n < 10 ? n : 9].sizeStr;
    m_view.SetControlText(IDC_FP_DISP_SIZE, PFmt("%-8s", std::string(size, strnlen(size, 8)).c_str()));
    m_view.SetControlText(IDC_FP_SIG_NO, PFmt("%-2d", n + 1));
    // Only the first 11 markers are shown (the static has room for 11 lines).
    std::string marks;
    for (int i = 0; i <= 10; ++i) marks += m_marks[i] + "\n";
    m_view.SetControlText(IDC_FP_MARKS, marks);
}

// Original: 0x413962 CFactPresetDlg::OnChar
bool CFactPresetDlg::OnChar(unsigned, unsigned, unsigned) { return true; }

// Original: 0x413983 CFactPresetDlg::OnCtlColor
CtlColorResult CFactPresetDlg::OnCtlColor(int ctlId, int ctlType) const {
    CtlColorResult r;
    switch (ctlType) {
    case kCTLCOLOR_DLG:
        r = MakeCtlColor(true, -1, kBrushDlg);
        break;
    case kCTLCOLOR_BTN:
        r = MakeCtlColor(true, -1, kBrushCtlSgButton);
        if (ctlId == IDC_FP_SAVE && m_state == 9) { r.setTextColor = true; r.textColor = 0xff; }
        break;
    case kCTLCOLOR_LISTBOX:
        r = MakeCtlColor(true, 0, kBrushListBox);
        break;
    case kCTLCOLOR_STATIC:
        r = MakeCtlColor(true, -1, kBrushStatic);
        if (ctlId == IDC_FP_SAVE_LBL || ctlId == IDC_FP_RESTORE_LBL || ctlId == IDC_FP_OK_LBL ||
            ctlId == IDC_FP_TIMING_LBL)
            r.brushColor = kBrushHilite;
        break;
    case kCTLCOLOR_SCROLLBAR:
        for (int i = 0; i < 8; ++i)
            if (ctlId == IDC_FP_SCROLL0 + i && m_sel == i) r = MakeCtlColor(false, -1, kBrushSel);
        break;
    default:
        break;
    }
    return r;
}

// Original: 0x413c24 CFactPresetDlg::OnRestore
void CFactPresetDlg::OnRestore() {
    if (m_selected == -1) return;
    m_view.BeginWaitCursor();
    m_state = 10;
    m_sel = -1;
    m_view.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_sel = -1;
    RefreshValues();
    m_env.io->WriteReg(static_cast<WORD>(m_env.Item(0x1a)), 0, 1);
    if (m_env.host->EcsType() == 2) {
        m_env.host->MonitorPowerOff();
        m_env.host->Sleep(1000);
        m_env.host->MonitorPowerOn();
        m_env.host->Sleep(1000);
    }
    ReadAllValues();
    m_modified = 0;
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_SHOW);
    m_view.FlushKeyMessages();
    m_view.EndWaitCursor();
}

// Original: 0x413d98 CFactPresetDlg::OnSave
void CFactPresetDlg::OnSave() {
    if (m_selected == -1) return;
    m_state = 9;
    m_sel = -1;
    m_view.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_env.io->WriteReg(static_cast<WORD>(m_env.Item(0x16)), 0, 1);
    ReadAllValues();
    m_modified = 0;
    if (!m_savingFromPrompt) m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_SHOW);
    m_view.FlushKeyMessages();
}

// Original: 0x413e63 CFactPresetDlg::OnOK
void CFactPresetDlg::OnOK() {
    if (!m_env.host->EcsLinkFailed()) {
        if (m_modified == 1) {
            if (m_view.MessageBox("Do you save previous mode ?", kMB_YESNO_ICONQUESTION) == kIDYES) OnSave();
            m_modified = 0;
        }
        m_env.host->MdlExitSgMode(0);
        if (!m_env.host->UnrelatedStateFlag()) m_env.host->MonitorExitService();
    }
    m_env.sg->SgInit();
    m_view.EndDialog(kIDOK);
}

// Original: 0x413f47 CFactPresetDlg::NextField
void CFactPresetDlg::NextField() {
    IFactPresetView& v = m_view;
    if (m_timingIdx == -1) {
        if (m_state == 0) {
            m_state = 11;
            v.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_OK_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_OK);
        } else {
            m_state = 0;
            v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_TIMING_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_TIMING_LIST);
        }
        return;
    }
    if (!m_shift) {
        switch (m_state) {
        case 0:
            m_state = 1;
            v.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
            v.SetFocusControl(IDC_FP_EDIT0);
            m_sel = 0;
            RefreshValues();
            break;
        case 1:
            if (m_sel == 7) {
                m_state = 9;
                m_sel = -1;
                RefreshValues();
                v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
                v.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
                v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
                v.ShowControl(IDC_FP_SAVE_LBL, kSW_SHOW);
                v.SetFocusControl(IDC_FP_SAVE);
                return;
            }
            if (m_sel >= 0 && m_sel <= 5) v.SetFocusControl(IDC_FP_EDIT0 + 2 * (m_sel + 1));
            else v.SetFocusControl(IDC_FP_EDIT0 + 2 * 7);
            m_sel = static_cast<short>(m_sel + 1);
            RefreshValues();
            break;
        case 9:
            m_state = 10;
            v.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_RESTORE_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_RESTORE);
            break;
        case 10:
            m_state = 11;
            v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_OK_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_OK);
            break;
        default:
            m_state = 0;
            v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_TIMING_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_TIMING_LIST);
            break;
        }
        return;
    }
    switch (m_state) {
    case 0:
        m_state = 11;
        v.ShowControl(IDC_FP_OK_LBL, kSW_SHOW);
        v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
        v.ShowControl(IDC_FP_TIMING_LBL, kSW_HIDE);
        v.SetFocusControl(IDC_FP_OK);
        break;
    case 1:
        if (m_sel == 0) {
            m_state = 0;
            m_sel = -1;
            RefreshValues();
            v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_TIMING_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_TIMING_LIST);
            return;
        }
        if (m_sel >= 1 && m_sel <= 7) v.SetFocusControl(IDC_FP_EDIT0 + 2 * (m_sel - 1));
        else v.SetFocusControl(IDC_FP_EDIT0 + 2 * 7);
        m_sel = static_cast<short>(m_sel - 1);
        RefreshValues();
        break;
    case 9:
        m_state = 1;
        m_sel = 7;
        v.SetFocusControl(IDC_FP_EDIT0 + 2 * 7);
        v.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
        RefreshValues();
        break;
    case 10:
        m_state = 9;
        v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
        v.ShowControl(IDC_FP_SAVE_LBL, kSW_SHOW);
        v.SetFocusControl(IDC_FP_SAVE);
        break;
    default:
        m_state = 10;
        v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
        v.ShowControl(IDC_FP_RESTORE_LBL, kSW_SHOW);
        // ORIGINAL BUG: focus goes to the Restore highlight static (0x433), not the Restore button.
        v.SetFocusControl(IDC_FP_RESTORE_LBL);
        break;
    }
}

void CFactPresetDlg::SelectTimingByKey(int idx) {
    // No check against the list size (ORIGINAL BUG for models with fewer than 10 timings: digit keys
    // beyond the list select a timing index with no entry). DEVIATION: SelectTiming refuses idx >= 30.
    m_timingIdx = idx;
    m_view.ListSetCurSel(IDC_FP_TIMING_LIST, idx);
    SelectTiming();
}

// Original: 0x4145bc CFactPresetDlg::PreTranslateMessage
int CFactPresetDlg::PreTranslateMessage(unsigned message, unsigned key) {
    if (message == kWM_KEYUP && key == kVK_SHIFT) m_shift = 0;
    if (message == kWM_KEYDOWN) {
        if (key == kVK_SHIFT) m_shift = 1;
        if (m_timingIdx == -1) {
            if (key == '0' || key == 0x60) { SelectTimingByKey(9); return 1; }
            if (key >= '1' && key <= '9') { SelectTimingByKey(static_cast<int>(key - '1')); return 1; }
            if (key >= 0x61 && key <= 0x69) { SelectTimingByKey(static_cast<int>(key - 0x61)); return 1; }
            if (key != kVK_TAB && key != kVK_RETURN && key != kVK_ESCAPE && key != kVK_UP && key != kVK_DOWN)
                return 1;
        }
        auto letter = [this](int field) {
            m_state = 1;
            m_sel = static_cast<short>(field);
            RefreshValues();
            m_view.SetFocusControl(IDC_FP_EDIT0 + 2 * field);
            return 1;
        };
        auto step = [this](short s) {
            if (m_state == 0 || m_state == 9 || m_state == 10 || m_state == 11) return 1;
            m_step = s;
            StepValue();
            return 1;
        };
        switch (key) {
        case kVK_TAB: NextField(); return 1;
        case kVK_RETURN:
            switch (m_state) {
            case 0: m_timingIdx = m_view.ListGetCurSel(IDC_FP_TIMING_LIST); SelectTiming(); return 1;
            case 1: ApplyEditValue(); return 1;
            case 9: OnSave(); return 1;
            case 10: OnRestore(); return 1;
            case 11: OnOK(); return 1;
            default: break;
            }
            break;
        case kVK_ESCAPE: OnOK(); return 1;
        case kVK_PRIOR: return step(20);
        case kVK_NEXT: return step(-20);
        case kVK_END: return step(-32000);
        case kVK_HOME: return step(32000);
        case kVK_UP:
            if (m_state == 9 || m_state == 10 || m_state == 11) return 1;
            if (m_state == 0) { MoveTimingSelection(-1); return 1; }
            if (m_state == 1) { m_step = 1; StepValue(); return 1; }
            break;
        case kVK_DOWN:
            if (m_state == 9 || m_state == 10 || m_state == 11) return 1;
            if (m_state == 0) { MoveTimingSelection(1); return 1; }
            if (m_state == 1) { m_step = -1; StepValue(); return 1; }
            break;
        case 'Q': return letter(0);
        case 'W': return letter(1);
        case 'E': return letter(2);
        case 'R': return letter(3);
        case 'T': return letter(4);
        case 'Y': return letter(5);
        case 'U': return letter(6);
        case 'I': return letter(7);
        default: break;
        }
    }
    // Tail (also reached by WM_KEYDOWN keys not handled above).
    if (message == kWM_SYSKEYUP) {
        // Alt+digit / Alt+letter: same shortcuts, released with Alt held (WM_SYSKEYUP, 0x105).
        if (key == kVK_TAB) return 1;
        if (key == '0') { SelectTimingByKey(9); return 1; }
        if (key >= '1' && key <= '9') { SelectTimingByKey(static_cast<int>(key - '1')); return 1; }
        static const char kLetters[] = "QWERTYUI";
        const char* p = (key >= 'A' && key <= 'Z') ? std::strchr(kLetters, static_cast<int>(key)) : nullptr;
        if (p) {
            if (m_timingIdx == -1) return 1;
            const int field = static_cast<int>(p - kLetters);
            if (field == 0) m_state = 1;   // only 'Q' sets the field state here
            m_sel = static_cast<short>(field);
            RefreshValues();
            m_view.SetFocusControl(IDC_FP_EDIT0 + 2 * field);
        }
        return 1;
    }
    return 0;   // CDialog::PreTranslateMessage
}

} // namespace windas
