// CFactPresetSimpleDlg (dialog 108). See fact_preset_dlg.h and docs/rebuild_dlgpreset.md.
#include "dlgpreset/fact_preset_dlg.h"
#include "common/interfaces.h"
#include "data/chs_data.h"
#include "ecs/ecs_bus.h"
#include <cstdlib>

namespace windas {

namespace {
// Member brushes this+0xa20 .. this+0xa3c (constructor 0x415740).
const DWORD kBr0 = 0xb4dcf0;   // +0xa20 dialog
const DWORD kBr4 = 0xffffc8;   // +0xa30 list box
const DWORD kBr5 = 0xb4dcf0;   // +0xa34 statics
const DWORD kBr6 = 0x6464fa;   // +0xa38 highlight labels
const DWORD kBr7 = 0x0000ff;   // +0xa3c scroll bar of the selected field (ctor 0x415c62)
const DWORD kBrushCtlSgButton = 0xdcb4f0;   // global 0x46057c (see fact_preset_dlg.cpp)
} // namespace

static const PresetMsgMapEntry kSimpleMsgEntries[] = {
    {kWM_HSCROLL, 0, 0, 0, 0x1d, 0x4171c0, "OnHScroll"},
    {kWM_COMMAND, 0, IDC_FP_RESTORE, IDC_FP_RESTORE, 0xc, 0x41815a, "OnRestore"},
    {kWM_COMMAND, 0, IDC_FP_SAVE, IDC_FP_SAVE, 0xc, 0x4182a1, "OnSave"},
    {kWM_CTLCOLOR, 0, 0, 0, 0x4, 0x418351, "OnCtlColor"},
    {kWM_COMMAND, 0, IDC_FPS_OK, IDC_FPS_OK, 0xc, 0x418601, "OnOK"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const PresetMsgMap kSimpleMsgMap = {"CDialog", kSimpleMsgEntries};

// Original: 0x415740 CFactPresetSimpleDlg::CFactPresetSimpleDlg
CFactPresetSimpleDlg::CFactPresetSimpleDlg(const PresetDlgEnv& env, IFactPresetView& view)
    : m_env(env), m_view(view) {
    m_savingFromPrompt = 0;   // this+0xa5a
}

// Original: 0x415cb7 CFactPresetSimpleDlg::~CFactPresetSimpleDlg
// Original: 0x418690 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CFactPresetSimpleDlg; if (flags & 1) CObject::operator delete)
CFactPresetSimpleDlg::~CFactPresetSimpleDlg() = default;

// Original: 0x41651d CFactPresetSimpleDlg::GetMessageMap
const PresetMsgMap* CFactPresetSimpleDlg::GetMessageMap() { return &kSimpleMsgMap; }

// Original: 0x416513 CFactPresetSimpleDlg::_GetBaseMessageMap
const char* CFactPresetSimpleDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x416165 CFactPresetSimpleDlg::DoDataExchange
const std::vector<DdxBinding>& CFactPresetSimpleDlg::DoDataExchange() {
    static const std::vector<DdxBinding> b = [] {
        std::vector<DdxBinding> v = {
            {0x434, 0x60, "CStatic OK label"}, {2, 0xa0, "CButton OK"}, {0x404, 0xe0, "CStatic"},
            {0x402, 0x120, "CButton Save"}, {0x403, 0x160, "CButton Restore"},
        };
        for (int i = 0; i < 8; ++i) v.push_back({0x414 - i, 0x1a0u + 0x40u * i, "CStatic"});
        for (int i = 0; i < 8; ++i) v.push_back({0x401 - 2 * i, 0x3a0u + 0x40u * i, "CStatic name"});
        v.push_back({0x432, 0x5a0, "CStatic save label"});
        v.push_back({0x433, 0x5e0, "CStatic restore label"});
        for (int i = 0; i < 8; ++i) v.push_back({0x3f1 - i, 0x620u + 0x40u * i, "CScrollBar"});
        for (int i = 0; i < 8; ++i) v.push_back({0x400 - 2 * i, 0x820u + 0x40u * i, "CEdit"});
        return v;
    }();
    return b;
}

bool CFactPresetSimpleDlg::OnCommand(int id, int code) {
    if (code != 0) return false;
    switch (id) {
    case IDC_FP_RESTORE: OnRestore(); return true;
    case IDC_FP_SAVE: OnSave(); return true;
    case IDC_FPS_OK: OnOK(); return true;
    default: return false;
    }
}

// Original: 0x41652d CFactPresetSimpleDlg::OnInitDialog
int CFactPresetSimpleDlg::OnInitDialog() {
    // CSgModeGuard + CGlobals stack helpers (empty objects).
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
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
        // ORIGINAL BUG: after the virtual OnOK (= CDialog::OnOK) the code jumps to ReadAllValues, so the
        // 8 registers are still read over the failed link.
        m_view.EndDialog(kIDOK);
        ReadAllValues();
        return 1;
    }
    m_env.host->MdlEnterSgMode(0);
    for (int i = 0; i < 8; ++i)
        m_view.SetControlText(IDC_FP_NAME0 + 2 * i,
                              PFmt("%-6s", m_env.RegName(m_env.TimingHandle(i)).c_str()));
    ReadAllValues();
    return 1;
}

namespace fact_preset_simple {
// Original: 0x416e60 SignExtend8 (copy 2, the FactPresetSimpleDlg.cpp copy; body identical to 0x413939)
int SignExtend8(int v) {
    if (v & 0x80) v = (v & 0x7f) - 0x80;
    return v;
}
} // namespace fact_preset_simple

// Original: 0x416aeb CFactPresetSimpleDlg::ReadAllValues
void CFactPresetSimpleDlg::ReadAllValues() {
    for (int i = 0; i < 8; ++i) {
        int v = 0;
        m_env.io->ReadReg(static_cast<WORD>(m_env.TimingHandle(i)), v, 1);
        m_values[i] = static_cast<short>(m_min[i] == 0 ? v : fact_preset_simple::SignExtend8(v));   // 0x416e60
    }
    RefreshValues();
}

// Original: 0x416b79 CFactPresetSimpleDlg::RefreshValues
void CFactPresetSimpleDlg::RefreshValues() {
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    for (int i = 0; i < 8; ++i) {
        m_view.SetControlText(IDC_FP_EDIT0 + 2 * i, PFmt("%-5d", (int)m_values[i]));
        m_view.SetScrollPos(IDC_FP_SCROLL0 + i, m_values[i]);
    }
}

// Original: 0x416e89 CFactPresetSimpleDlg::ApplyEditValue
void CFactPresetSimpleDlg::ApplyEditValue() {
    if (m_sel < 0 || m_sel > 7) return;   // DEVIATION: the original indexes the tables with -1
    const std::string text = m_view.GetControlText(IDC_FP_EDIT0 + 2 * m_sel);
    int n = std::atoi(text.c_str());
    if (text.substr(0, 2) == "0 ") {
        n = 0;
    } else if (n == 0) {
        RefreshValues();   // ORIGINAL BUG: a bare "0" is not written (as in CFactPresetDlg)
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

// Original: 0x4171c0 CFactPresetSimpleDlg::OnHScroll
void CFactPresetSimpleDlg::OnHScroll(unsigned code, unsigned pos, int scrollBarId) {
    if (code == kSB_ENDSCROLL) return;
    m_state = 0;
    short v = static_cast<short>(m_view.GetScrollPos(scrollBarId));
    for (int i = 0; i < 8; ++i)
        if (scrollBarId == IDC_FP_SCROLL0 + i) m_sel = static_cast<short>(i);
    if (m_sel < 0 || m_sel > 7) return;   // DEVIATION: the original indexes the tables with -1
    switch (code) {
    case kSB_LINELEFT: v = static_cast<short>(v - 1); break;
    case kSB_LINERIGHT: v = static_cast<short>(v + 1); break;
    case kSB_PAGELEFT: v = static_cast<short>(v - 20); break;
    case kSB_PAGERIGHT: v = static_cast<short>(v + 20); break;
    case kSB_THUMBPOSITION: case kSB_THUMBTRACK: v = static_cast<short>(pos); break;
    default: break;
    }
    if (v < m_min[m_sel]) v = m_min[m_sel];
    if (v > m_max[m_sel]) v = m_max[m_sel];
    m_newValue = v;
    m_env.io->WriteReg(static_cast<WORD>(m_env.TimingHandle(m_sel)), m_newValue, 1);
    m_values[m_sel] = m_newValue;
    RefreshValues();
    m_modified = 1;
    m_view.SetScrollPos(scrollBarId, m_newValue);
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
}

// Original: 0x41741c CFactPresetSimpleDlg::StepValue
int CFactPresetSimpleDlg::StepValue() {
    m_state = 0;
    if (m_sel < 0 || m_sel > 7) return 0;   // DEVIATION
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

// Original: 0x4176fb CFactPresetSimpleDlg::NextField
void CFactPresetSimpleDlg::NextField() {
    IFactPresetView& v = m_view;
    if (!m_shift) {
        switch (m_state) {
        case 0:
            if (m_sel == 7) {
                m_state = 8;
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
        case 8:
            m_state = 9;
            v.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_RESTORE_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FP_RESTORE);
            break;
        case 9:
            m_state = 10;
            v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
            v.ShowControl(IDC_FP_OK_LBL, kSW_SHOW);
            v.SetFocusControl(IDC_FPS_OK);
            break;
        default:
            m_state = 0;
            v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
            m_sel = 0;
            v.SetFocusControl(IDC_FP_EDIT0);
            RefreshValues();
            break;
        }
        return;
    }
    switch (m_state) {
    case 0:
        if (m_sel == 0) {
            m_state = 10;
            m_sel = -1;
            RefreshValues();
            v.ShowControl(IDC_FP_OK_LBL, kSW_SHOW);   // (no SetFocus here)
            return;
        }
        if (m_sel >= 1 && m_sel <= 7) v.SetFocusControl(IDC_FP_EDIT0 + 2 * (m_sel - 1));
        else v.SetFocusControl(IDC_FP_EDIT0 + 2 * 7);
        m_sel = static_cast<short>(m_sel - 1);
        RefreshValues();
        break;
    case 8:
        m_state = 0;
        m_sel = 7;
        v.SetFocusControl(IDC_FP_EDIT0 + 2 * 7);
        v.ShowControl(IDC_FP_SAVE_LBL, kSW_HIDE);
        RefreshValues();
        break;
    case 9:
        m_state = 8;
        v.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
        v.ShowControl(IDC_FP_SAVE_LBL, kSW_SHOW);
        v.SetFocusControl(IDC_FP_SAVE);
        break;
    default:
        m_state = 9;
        v.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
        v.ShowControl(IDC_FP_RESTORE_LBL, kSW_SHOW);
        v.SetFocusControl(IDC_FP_RESTORE_LBL);   // ORIGINAL BUG: the static, not the button
        break;
    }
}

// Original: 0x417bc2 CFactPresetSimpleDlg::PreTranslateMessage
int CFactPresetSimpleDlg::PreTranslateMessage(unsigned message, unsigned key) {
    if (message == kWM_KEYUP && key == kVK_SHIFT) m_shift = 0;
    if (message != kWM_KEYDOWN) return 0;
    if (key == kVK_SHIFT) m_shift = 1;
    auto letter = [this](int field) {
        // ORIGINAL BUG: sets state 1 (the CFactPresetDlg field state); here fields are state 0, so Enter
        // and the arrow keys do nothing until Tab or a scroll resets it.
        m_state = 1;
        m_sel = static_cast<short>(field);
        RefreshValues();
        m_view.SetFocusControl(IDC_FP_EDIT0 + 2 * field);
        return 1;
    };
    auto step = [this](short s) {
        if (m_state == 8 || m_state == 9 || m_state == 10) return 1;
        m_step = s;
        StepValue();
        return 1;
    };
    switch (key) {
    case kVK_TAB: NextField(); return 1;
    case 'Q': return letter(0);
    case 'W': return letter(1);
    case 'E': return letter(2);
    case 'R': return letter(3);
    case 'T': return letter(4);
    case 'Y': return letter(5);
    case 'U': return letter(6);
    case 'I': return letter(7);
    case kVK_HOME: return step(32000);
    case kVK_END: return step(-32000);
    case kVK_PRIOR: return step(20);
    case kVK_NEXT: return step(-20);
    case kVK_UP:
        if (m_state == 8 || m_state == 9 || m_state == 10) return 1;
        if (m_state == 0) { m_step = 1; StepValue(); return 1; }
        return 0;
    case kVK_DOWN:
        if (m_state == 8 || m_state == 9 || m_state == 10) return 1;
        if (m_state == 0) { m_step = -1; StepValue(); return 1; }
        return 0;
    case kVK_ESCAPE:
        m_view.EndDialog(kIDOK);   // virtual OnOK = CDialog::OnOK: no save prompt
        return 1;
    case kVK_RETURN:
        switch (m_state) {
        case 0: ApplyEditValue(); return 1;
        case 8: OnSave(); return 1;
        case 9: OnRestore(); return 1;
        case 10: m_view.EndDialog(kIDOK); return 1;   // CDialog::OnOK
        default: return 0;
        }
    default:
        return 0;
    }
}

// Original: 0x41815a CFactPresetSimpleDlg::OnRestore
void CFactPresetSimpleDlg::OnRestore() {
    m_view.BeginWaitCursor();
    m_state = 10;
    m_sel = -1;
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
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

// Original: 0x4182a1 CFactPresetSimpleDlg::OnSave
void CFactPresetSimpleDlg::OnSave() {
    m_state = 9;
    m_sel = -1;
    m_view.ShowControl(IDC_FP_RESTORE_LBL, kSW_HIDE);
    m_view.ShowControl(IDC_FP_OK_LBL, kSW_HIDE);
    m_env.io->WriteReg(static_cast<WORD>(m_env.Item(0x16)), 0, 1);
    ReadAllValues();
    m_modified = 0;
    if (m_savingFromPrompt == 0) m_view.ShowControl(IDC_FP_SAVE_LBL, kSW_SHOW);
    m_view.FlushKeyMessages();
}

// Original: 0x418351 CFactPresetSimpleDlg::OnCtlColor
CtlColorResult CFactPresetSimpleDlg::OnCtlColor(int ctlId, int ctlType) const {
    CtlColorResult r;
    switch (ctlType) {
    case kCTLCOLOR_DLG: r = MakeCtlColor(true, -1, kBr0); break;
    case kCTLCOLOR_BTN:
        r = MakeCtlColor(true, -1, kBrushCtlSgButton);
        if (ctlId == IDC_FP_SAVE && m_state == 9) { r.setTextColor = true; r.textColor = 0xff; }
        break;
    case kCTLCOLOR_LISTBOX: r = MakeCtlColor(true, 0, kBr4); break;
    case kCTLCOLOR_STATIC:
        r = MakeCtlColor(true, -1, kBr5);
        if (ctlId == IDC_FP_SAVE_LBL || ctlId == IDC_FP_RESTORE_LBL || ctlId == IDC_FP_OK_LBL) r.brushColor = kBr6;
        break;
    case kCTLCOLOR_SCROLLBAR:
        for (int i = 0; i < 8; ++i)
            if (ctlId == IDC_FP_SCROLL0 + i && m_sel == i) r = MakeCtlColor(false, -1, kBr7);
        break;
    default: break;
    }
    return r;
}

// Original: 0x418601 CFactPresetSimpleDlg::OnOK
void CFactPresetSimpleDlg::OnOK() {
    // CSgModeGuard stack helper. No MdlExitSgMode / MonitorExitService / SgInit here (UNSURE whether
    // the caller does them; OnFactPreset 0x41cf98 does not).
    if (!m_env.host->EcsLinkFailed() && m_modified == 1) {
        if (m_view.MessageBox("Do you save previous mode ?", kMB_YESNO_ICONQUESTION) == kIDYES) OnSave();
        m_modified = 0;
    }
    m_view.EndDialog(kIDOK);
}

} // namespace windas
