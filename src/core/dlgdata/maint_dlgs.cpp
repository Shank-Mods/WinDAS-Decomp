// CFailureDlg / CMaintenanceDlg / CPasswordDlg / CEtiDlg logic.
#include "dlgdata/maint_dlgs.h"
#include "data/chs_data.h"
#include "data/mdl_data.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <cstring>

namespace windas {

namespace {
WORD MaintChsItem(const DlgGlobals& g, int byteOffset)
{
    return static_cast<WORD>(g.chs->GetData()->items[byteOffset / 2]);
}
std::string Field(const char* p, std::size_t n)   // DEVIATION: bounded read of a fixed char field
{
    std::size_t k = 0;
    while (k < n && p[k]) ++k;
    return std::string(p, k);
}
} // namespace

void ManualSgPrepare(DlgGlobals& g, IServiceSgOps& sg)
{
    // SgGetTiming() is taken first in the original (no side effect).
    if (sg.GetSgType() == 8) {
        sg.ModelSelectTiming(g.mdl->GetData()->defaultPre);   // *(short*)(g_mdlBlock + 0x14)
        sg.SgLoadTimingFromModel();
        sg.SgSetTimingModeNo(0xC9);                           // timing[0x20..0x23] = C9 00 00 00
        sg.SgOutput();
        sg.RunManualSgDlg();
    }
}

// ============================================================================================
// CFailureDlg
// ============================================================================================
static const DlgMsgMapEntry kFailureEntries[] = {
    {kWM_CTLCOLOR, 0, 0, 0, kAfxSig_hDWw, 0x418f2e, "OnCtlColor"},
    {kWM_COMMAND, kBN_CLICKED, CFailureDlg::IDC_REFRESH, CFailureDlg::IDC_REFRESH, kAfxSig_vv, 0x418db1, "OnRefresh"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const DlgMsgMap kFailureMap = {"CDialog", kFailureEntries};   // 0x450f38

// Original: 0x4186c0 CFailureDlg::CFailureDlg
CFailureDlg::CFailureDlg(DlgGlobals& g, IFailureView& view, IServiceSgOps& sg) : m_g(g), m_view(view), m_sg(sg)
{
    // CDialog(132), CStatic +0x60, CListBox +0xa0, CStatic +0xe0, six brushes (kBrush*) in globals.
}

// Original: 0x4188ca CFailureDlg::~CFailureDlg
// Original: 0x419040 (scalar deleting destructor)
CFailureDlg::~CFailureDlg() = default;   // deletes the six brushes, destroys the controls

// Original: 0x418a59 CFailureDlg::DoDataExchange
std::vector<int> CFailureDlg::DdxControls() { return {IDC_TITLE, IDC_LIST}; }

// Original: 0x418aa8 CFailureDlg::GetMessageMap
const DlgMsgMap* CFailureDlg::GetMessageMap() { return &kFailureMap; }

// Original: 0x418a9e CFailureDlg::_GetBaseMessageMap
const char* CFailureDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x418ab8 CFailureDlg::OnInitDialog
int CFailureDlg::OnInitDialog()
{
    ManualSgPrepare(m_g, m_sg);
    if (m_g.stateFlag46058e == 0) m_g.monitor->MonitorEnterService();
    if (m_g.bEcsLinkFailed == 0)
        ReadFailures();
    else
        OnOK();   // vtable +0xcc
    return 1;
}

// Original: 0x418c0d CFailureDlg::ReadFailures
// For each failure register (chs+0x2b8, up to 5, 0 ends): "== <reg name> ==", then one line per named bit.
void CFailureDlg::ReadFailures()
{
    m_view.LogReset(IDC_LIST);
    const ChsFailure* f = m_g.chs->GetData()->failure;
    for (int i = 0; i < 5; ++i, ++f) {
        if (f->reg == 0) return;
        int v = 0;   // DEVIATION: uninitialised in the original if the read fails
        m_g.ecs->ReadReg(static_cast<WORD>(f->reg), v, 1);
        m_view.LogAdd(IDC_LIST, StrFormat("== %-6s ==", m_g.ecs->GetRegName(static_cast<WORD>(f->reg))));
        for (int k = 0; k < 8; ++k) {
            if (f->bitNames[k][0] == 0) continue;
            std::string name = Field(f->bitNames[k], 16);
            if (static_cast<unsigned>(v) & (1u << k))
                m_view.LogAdd(IDC_LIST, StrFormat("%-15s  : Error ", name.c_str()));
            else
                m_view.LogAdd(IDC_LIST, StrFormat("%-15s  : Normal", name.c_str()));
        }
    }
}

// Original: 0x418e56 CFailureDlg::ClearFailures
// Writes 0 to every failure register.
void CFailureDlg::ClearFailures()
{
    m_view.LogReset(IDC_LIST);
    const ChsFailure* f = m_g.chs->GetData()->failure;
    // UNSURE: the original's loop counter ([ebp-4]) is never initialised, so the "< 5" bound depends on stack
    // garbage; the list end (reg 0) is what stops it for every shipped chassis. Here: 0..4, as ReadFailures.
    for (int i = 0; i < 5; ++i, ++f) {
        if (f->reg == 0) return;
        m_g.ecs->WriteReg(static_cast<WORD>(f->reg), 0, 1);
    }
}

// Original: 0x418db1 CFailureDlg::OnRefresh
void CFailureDlg::OnRefresh()
{
    ClearFailures();
    m_view.BeginWaitCursor();
    m_g.monitor->MonitorPowerOff();
    m_g.Sleep(1000);
    m_g.monitor->MonitorPowerOn();
    m_g.Sleep(2000);
    ReadFailures();
    m_view.LogAdd(IDC_LIST, "=== Refresh done ===");
    m_view.EndWaitCursor();
}

// Original: 0x418ebe CFailureDlg::OnOK
void CFailureDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0 && m_g.stateFlag46058e == 0) m_g.monitor->MonitorExitService();
    m_view.EndDialog(kIDOK);
}

// Original: 0x418f2e CFailureDlg::OnCtlColor
CtlColorResult CFailureDlg::OnCtlColor(int nCtlColor) const
{
    CtlColorResult r;
    if (nCtlColor == kCTLCOLOR_DLG) {
        r.custom = true; r.transparent = true; r.brushColor = kBrushDlg;
    } else if (nCtlColor == kCTLCOLOR_EDIT) {
        r.custom = true; r.transparent = true; r.setTextColor = true; r.brushColor = kBrushEdit;
    } else if (nCtlColor == kCTLCOLOR_LISTBOX) {
        r.custom = true; r.transparent = true; r.setTextColor = true; r.brushColor = kBrushList;
    } else if (nCtlColor == kCTLCOLOR_STATIC) {
        r.custom = true; r.transparent = true; r.brushColor = kBrushStatic;
    }
    return r;
}

// Original: 0x418fe5 CFailureDlg::PreTranslateMessage
// Esc closes through OnOK (so service mode is left); 1 = handled, 0 = CDialog::PreTranslateMessage.
int CFailureDlg::PreTranslateMessage(int message, int wParam)
{
    if (message == kWM_KEYDOWN && wParam == kVK_ESCAPE) {
        OnOK();
        return 1;
    }
    return 0;
}

// ============================================================================================
// CMaintenanceDlg
// ============================================================================================
static const DlgMsgMapEntry kMaintEntries[] = {
    {kWM_COMMAND, kBN_CLICKED, CMaintenanceDlg::IDC_DEGAUSS, CMaintenanceDlg::IDC_DEGAUSS, kAfxSig_vv, 0x421034, "OnDegauss"},
    {kWM_COMMAND, kBN_CLICKED, CMaintenanceDlg::IDC_POWER, CMaintenanceDlg::IDC_POWER, kAfxSig_vv, 0x421067, "OnPower"},
    {kWM_COMMAND, kBN_CLICKED, CMaintenanceDlg::IDC_AGING, CMaintenanceDlg::IDC_AGING, kAfxSig_vv, 0x421220, "OnAging"},
    {kWM_CTLCOLOR, 0, 0, 0, kAfxSig_hDWw, 0x42139b, "OnCtlColor"},
    {0, 0, 0, 0, 0, 0, nullptr},
};
static const DlgMsgMap kMaintMap = {"CDialog", kMaintEntries};   // 0x451640

// Original: 0x420510 CMaintenanceDlg::CMaintenanceDlg
CMaintenanceDlg::CMaintenanceDlg(DlgGlobals& g, MaintGlobals& mg, IMaintenanceView& view, IServiceSgOps& sg)
    : m_g(g), m_mg(mg), m_view(view), m_sg(sg)
{
    // CDialog(134), 3 CStatic + 3 CButton, six brushes (kBrush*) in globals 0x45fe7c..0x45fe68.
}

// Original: 0x420750 CMaintenanceDlg::~CMaintenanceDlg
// Original: 0x421580 (scalar deleting destructor)
CMaintenanceDlg::~CMaintenanceDlg() = default;

// Original: 0x420915 CMaintenanceDlg::DoDataExchange
std::vector<int> CMaintenanceDlg::DdxControls()
{
    return {IDC_1106, IDC_FACTORY_ID, IDC_MONITOR_ID, IDC_AGING, IDC_DEGAUSS, IDC_POWER};
}

// Original: 0x4209c3 CMaintenanceDlg::GetMessageMap
const DlgMsgMap* CMaintenanceDlg::GetMessageMap() { return &kMaintMap; }

// Original: 0x4209b9 CMaintenanceDlg::_GetBaseMessageMap
const char* CMaintenanceDlg::_GetBaseMessageMap() { return "CDialog"; }

WORD CMaintenanceDlg::Item(int byteOffset) const { return MaintChsItem(m_g, byteOffset); }

// Original: 0x4209d3 CMaintenanceDlg::OnInitDialog
int CMaintenanceDlg::OnInitDialog()
{
    ManualSgPrepare(m_g, m_sg);
    const ChsBlock* chs = m_g.chs->GetData();
    m_view.ShowControl(IDC_DEGAUSS, chs->maintFlags[0] == 0 ? kSW_HIDE : kSW_SHOW);   // chs+0x858
    m_view.ShowControl(IDC_AGING, chs->maintFlags[1] == 0 ? kSW_HIDE : kSW_SHOW);     // chs+0x859
    m_view.ShowControl(IDC_POWER, chs->maintFlags[2] == 0 ? kSW_HIDE : kSW_SHOW);     // chs+0x85a
    m_g.monitor->MonitorEnterService();
    if (m_g.bEcsLinkFailed != 0) {
        OnOK();
        return 1;
    }
    // DEVIATION: the original's read buffers are uninitialised when a read fails; here they start at 0.
    int v = 0;
    m_g.ecs->ReadReg(Item(0x50), v, 1);
    m_view.SetControlText(IDC_MONITOR_ID, StrFormat("Monitor ID : %4X", v));
    WORD fid = Item(0x52);
    if (fid == 0) {
        m_view.ShowControl(IDC_FACTORY_ID, kSW_HIDE);
    } else {
        int a = 0, b = 0, c = 0, d = 0;
        m_g.ecs->ReadReg(fid, a, 1);
        m_g.ecs->ReadReg(static_cast<WORD>(fid + 1), b, 1);
        m_g.ecs->ReadReg(static_cast<WORD>(fid + 2), c, 1);
        m_g.ecs->ReadReg(static_cast<WORD>(fid + 3), d, 1);
        // %1c takes the low byte of each int; UNSURE: "%1C" (wide char in MSVCRT sprintf) is taken as the
        // plain character, which is what it prints for 0..0x7f.
        std::string s1 = StrFormat("%1c%1c%1c%1c", a >> 8, a, b >> 8, b);
        std::string s2 = StrFormat("%1c", d & 0xff);
        std::string s3 = StrFormat("%1d%1d%1d", c >> 8, c & 0xff, d >> 8);
        m_view.SetControlText(IDC_FACTORY_ID, std::string("Factory ID : ") + s1 + s2 + s3);
    }
    WORD pwr = Item(0x64);
    if (pwr == 0) {
        m_view.ShowControl(IDC_POWER, kSW_HIDE);
    } else {
        m_g.ecs->ReadReg(pwr, v, 1);
        if (m_sg.GetSgType() == 9) {
            m_mg.powerState = static_cast<unsigned>(v) & 3;
            m_view.SetControlText(IDC_POWER, m_mg.powerState == 2 ? "POWER OFF" : "POWER ON");
        } else {
            m_mg.powerState = static_cast<unsigned>(v) & 1;
            m_view.SetControlText(IDC_POWER, m_mg.powerState == 0 ? "POWER ON" : "POWER OFF");
        }
    }
    WORD aging = Item(0x6c);
    if (aging == 0) {
        m_view.ShowControl(IDC_AGING, kSW_HIDE);
    } else {
        m_g.ecs->ReadReg(aging, v, 1);
        m_mg.agingState = static_cast<unsigned>(v);
        m_view.SetControlText(IDC_AGING, v == 0 ? "Aging ON" : "Aging OFF");
    }
    m_view.ShowControl(IDC_1106, m_sg.GetSgType() == 9 ? kSW_HIDE : kSW_SHOW);
    return 1;
}

// Original: 0x421034 CMaintenanceDlg::OnDegauss
void CMaintenanceDlg::OnDegauss()
{
    m_g.ecs->WriteReg(Item(0x6a), 1, 1);
}

// Original: 0x421067 CMaintenanceDlg::OnPower
void CMaintenanceDlg::OnPower()
{
    m_view.BeginWaitCursor();
    IMonitorOps& mon = *m_g.monitor;
    if (m_sg.GetSgType() == 9) {
        if (m_mg.powerState == 2) {
            if (mon.MonitorPowerOffResult() == 1) {
                m_g.Sleep(1000);
                m_view.SetControlText(IDC_POWER, "POWER ON");
                m_mg.powerState = 3;
            }
        } else {
            if (mon.MonitorPowerOnResult() == 1) {
                m_g.Sleep(1000);
                m_view.SetControlText(IDC_POWER, "POWER OFF");
                m_mg.powerState = 2;
            }
            m_g.Sleep(1000);
        }
    } else if (m_mg.powerState == 0) {
        if (mon.MonitorPowerOnResult() == 1) {
            m_g.Sleep(1000);
            m_view.SetControlText(IDC_POWER, "POWER OFF");
            m_mg.powerState = 1;
        }
        m_g.Sleep(1000);
    } else {
        if (mon.MonitorPowerOffResult() == 1) {
            m_g.Sleep(1000);
            m_view.SetControlText(IDC_POWER, "POWER ON");
            m_mg.powerState = 0;
        }
    }
    m_view.FlushKeyMessages();
    m_view.EndWaitCursor();
}

bool CMaintenanceDlg::SetAging(unsigned value, unsigned& readBack)
{
    WORD h = Item(0x6c);
    for (int tries = 3; tries != 0; --tries) {
        int v = static_cast<int>(value);   // the read buffer is preset to the value written
        m_g.ecs->WriteReg(h, static_cast<int>(value), 1);
        m_g.Sleep(200);
        int r = m_g.ecs->ReadReg(h, v, 1);
        if (r == 1 && static_cast<unsigned>(v) == value) {
            readBack = static_cast<unsigned>(v);
            return true;
        }
    }
    return false;
}

// Original: 0x421220 CMaintenanceDlg::OnAging
// Toggles aging (write until the read-back matches, 3 tries). Turning it on also waits 3 s.
void CMaintenanceDlg::OnAging()
{
    m_view.BeginWaitCursor();
    (void)m_g.ecs->GetRegName(Item(0x6c));   // taken and not used
    m_g.Sleep(1000);
    unsigned rb = 0;
    if (m_mg.agingState == 0) {
        if (SetAging(1, rb)) {
            m_view.SetControlText(IDC_AGING, "Aging OFF");
            m_mg.agingState = rb;
        }
        m_g.Sleep(3000);
    } else {
        if (SetAging(0, rb)) {
            m_view.SetControlText(IDC_AGING, "Aging ON");
            m_mg.agingState = rb;
        }
    }
    m_view.EndWaitCursor();
}

// Original: 0x42139b CMaintenanceDlg::OnCtlColor
CtlColorResult CMaintenanceDlg::OnCtlColor(int nCtlColor) const
{
    CtlColorResult r;
    if (nCtlColor == kCTLCOLOR_DLG) {
        r.custom = true; r.transparent = true; r.brushColor = kBrushDlg;
    } else if (nCtlColor == kCTLCOLOR_BTN) {
        r.custom = true; r.transparent = true; r.brushColor = kBrushBtn;
    } else if (nCtlColor == kCTLCOLOR_STATIC) {
        r.custom = true; r.transparent = true; r.brushColor = kBrushStatic;
    }
    return r;
}

// Original: 0x42141b CMaintenanceDlg::OnOK
// Leaving with aging on switches it off first, then leaves service mode.
void CMaintenanceDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0) {
        if (m_mg.agingState != 0) {
            unsigned rb = 0;
            if (SetAging(0, rb)) {
                m_view.SetControlText(IDC_AGING, "Aging ON");
                m_mg.agingState = rb;
            }
        }
        m_g.monitor->MonitorExitService();
    }
    m_view.EndDialog(kIDOK);
}

// Original: 0x421526 CMaintenanceDlg::PreTranslateMessage
int CMaintenanceDlg::PreTranslateMessage(int message, int wParam)
{
    if (message == kWM_KEYDOWN && wParam == kVK_ESCAPE) {
        OnOK();
        return 1;
    }
    return 0;
}

// ============================================================================================
// CPasswordDlg
// ============================================================================================
static const DlgMsgMapEntry kEmptyEntries[] = {{0, 0, 0, 0, 0, 0, nullptr}};
static const DlgMsgMap kPasswordMap = {"CDialog", kEmptyEntries};   // 0x451aa0 (no entries)
static const DlgMsgMap kEtiMap = {"CDialog", kEmptyEntries};        // 0x4506a8 (no entries)

// Original: 0x42a4e0 CPasswordDlg::CPasswordDlg
CPasswordDlg::CPasswordDlg(IPasswordView& view) : m_view(view) {}

// Original: 0x42a53f CPasswordDlg::~CPasswordDlg
// Original: 0x42a690 (scalar deleting destructor)
CPasswordDlg::~CPasswordDlg() = default;

// Original: 0x42a593 CPasswordDlg::DoDataExchange
std::vector<int> CPasswordDlg::DdxControls() { return {IDC_PASSWORD}; }

// Original: 0x42a5cb CPasswordDlg::GetMessageMap
const DlgMsgMap* CPasswordDlg::GetMessageMap() { return &kPasswordMap; }

// Original: 0x42a5c1 CPasswordDlg::_GetBaseMessageMap
const char* CPasswordDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x42a5db CPasswordDlg::OnOK
void CPasswordDlg::OnOK()
{
    std::string text = m_view.GetControlText(IDC_PASSWORD);
    if (text == "GET_ETI") m_ok = 1;   // operator==(const char*, CString) 0x42a6c0 (strcmp == 0)
    m_view.EndDialog(kIDOK);
}

// Original: 0x42a669 CPasswordDlg::OnCancel
void CPasswordDlg::OnCancel()
{
    m_ok = 0;
    m_view.EndDialog(kIDCANCEL);
}

// ============================================================================================
// CEtiDlg
// ============================================================================================
// Original: 0x40eb10 CEtiDlg::CEtiDlg
CEtiDlg::CEtiDlg(IDlgView& view) : m_view(view) {}

// Original: 0x40ec30 CEtiDlg::~CEtiDlg
// Original: 0x40ec00 (scalar deleting destructor)
CEtiDlg::~CEtiDlg() = default;

// Original: 0x40eb6f CEtiDlg::DoDataExchange
std::vector<int> CEtiDlg::DdxControls() { return {IDC_HOURS}; }

// Original: 0x40eba7 CEtiDlg::GetMessageMap
const DlgMsgMap* CEtiDlg::GetMessageMap() { return &kEtiMap; }

// Original: 0x40eb9d CEtiDlg::_GetBaseMessageMap
const char* CEtiDlg::_GetBaseMessageMap() { return "CDialog"; }

// Original: 0x40ebb7 CEtiDlg::OnInitDialog
int CEtiDlg::OnInitDialog()
{
    // sprintf into a 12-byte stack buffer; DEVIATION: StrFormat is unbounded instead of overflowing for
    // hours >= 1e10.
    m_view.SetControlText(IDC_HOURS, StrFormat("%-10.1f", static_cast<double>(hours)));
    return 1;
}

} // namespace windas
