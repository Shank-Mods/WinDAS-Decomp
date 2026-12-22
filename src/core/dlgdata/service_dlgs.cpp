// CAboutDlg / CConfigDlg / CExpertDlg logic. Ground truth: decomp/raw 0x444009..0x44459e, 0x405edb..0x406c94,
// 0x40ec80..0x4105a8 and the disassembly (CString::Format / FlexGrid InvokeHelper arguments read from it).
#include "dlgdata/service_dlgs.h"
#include "data/chs_data.h"
#include "ecs/ecs_bus.h"
#include "ecs/ecs_port.h"
#include "sg/sg_ctrl.h"
#include <cstdlib>

namespace windas {

namespace {
short ChsItemReg(const DlgGlobals& g, int byteOffset)
{
    return g.chs->GetData()->items[byteOffset / 2];
}
} // namespace

// ============================================================================================
// CAboutDlg
// ============================================================================================

// Original: 0x444009 CAboutDlg::CAboutDlg
CAboutDlg::CAboutDlg(DlgGlobals& g, IAboutView& view, IReleaseInfo& rel) : m_g(g), m_view(view), m_rel(rel) {}

// Original: 0x4441c4 CAboutDlg::DoDataExchange
std::vector<int> CAboutDlg::DdxControls()
{
    return {IDC_ICON, IDC_VERSION, IDC_SW2, IDC_SW1, IDC_LOG_BTN, IDC_DEB_BTN, IDC_DEB_STATUS, IDC_LOG_STATUS};
}

// Original: 0x444312 CAboutDlg::OnInitDialog
int CAboutDlg::OnInitDialog()
{
    // The release records are calloc'd into dlg+0x60 and never freed (leak in the original).
    m_view.SetControlText(IDC_VERSION, std::string("WinDAS Version ") + m_rel.LastReleaseText());
    m_view.ShowControl(IDC_SW1, kSW_HIDE);
    m_view.ShowControl(IDC_SW2, kSW_HIDE);
    m_view.ShowControl(IDC_DEB_STATUS, kSW_HIDE);
    m_view.ShowControl(IDC_DEB_BTN, kSW_HIDE);
    m_view.ShowControl(IDC_LOG_STATUS, kSW_HIDE);
    m_view.ShowControl(IDC_LOG_BTN, kSW_HIDE);
    return 1;
}

bool CAboutDlg::InRect(const DlgRect& r, int x, int y)
{
    return r.left <= x && x <= r.right && r.top <= y && y <= r.bottom;   // edges inclusive, as the original
}

void CAboutDlg::ShowSwitchPanel(const char* debOn, const char* debOff, const char* logOpen, const char* logClose)
{
    m_view.ShowControl(IDC_DEB_STATUS, kSW_SHOW);
    m_view.ShowControl(IDC_DEB_BTN, kSW_SHOW);
    m_view.ShowControl(IDC_LOG_STATUS, kSW_SHOW);
    m_view.ShowControl(IDC_LOG_BTN, kSW_SHOW);
    m_view.SetControlText(IDC_DEB_STATUS, m_g.bDebug == 0 ? debOff : debOn);
    m_view.SetControlText(IDC_LOG_STATUS, EcsIsLogging() == 0 ? logClose : logOpen);
}

// Original: 0x44459e CAboutDlg::PreTranslateMessage
// Right-click on SW1 (1080) sets bit 1, on SW2 (1081) bit 2 (each hides its switch); both set (3) shows the
// Debug/Log panel. Right-click on the icon asks for the password and shows the elapsed-time (ETI) dialog.
int CAboutDlg::PreTranslateMessage(int message, int x, int y)
{
    DlgRect sw1 = m_view.GetControlRect(IDC_SW1);
    DlgRect sw2 = m_view.GetControlRect(IDC_SW2);
    DlgRect icon = m_view.GetControlRect(IDC_ICON);
    if (message != kWM_RBUTTONDOWN) return 0;
    if (InRect(sw1, x, y)) {
        m_g.aboutSwitchBits |= 1;
        m_view.ShowControl(IDC_SW1, kSW_HIDE);
        if (m_g.aboutSwitchBits == 3)
            ShowSwitchPanel("Debug ON", "Debug OFF", "Log open", "Log close ");   // 0x45f568.. 0x45f58c
        return 1;
    }
    if (InRect(sw2, x, y)) {
        m_g.aboutSwitchBits |= 2;
        m_view.ShowControl(IDC_SW2, kSW_HIDE);
        if (m_g.aboutSwitchBits == 3)
            ShowSwitchPanel("Debug ON", "Debug OFF", "Log open", "Log close ");   // 0x45f598.. 0x45f5bc
        return 1;
    }
    if (InRect(icon, x, y)) {
        if (m_view.RunPasswordDlg()) {
            int hi = 0, lo = 0;
            unsigned v;
            if (EcsGetType() == 2) {
                m_g.ecs->ReadReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_ETI_UPPER)), hi, 1);
                m_g.ecs->ReadReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_ETI_LOWER)), lo, 1);
                v = (static_cast<unsigned>(hi) << 16) | static_cast<unsigned>(lo);
            } else {
                m_g.monitor->MonitorEnterService();
                m_g.ecs->ReadReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_ETI_UPPER)), hi, 1);
                m_g.ecs->ReadReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_ETI_LOWER)), lo, 1);
                m_g.monitor->MonitorExitService();
                v = (static_cast<unsigned>(hi) << 8) | static_cast<unsigned>(lo);
            }
            float hours = static_cast<float>(static_cast<int>(v)) / 2.0f;
            m_view.RunEtiDlg(hours);
        }
        return 1;
    }
    return 0;
}

// Original: 0x444487 CAboutDlg::OnDeb
void CAboutDlg::OnDeb()
{
    if (m_g.aboutSwitchBits != 3) return;
    if (m_g.bDebug == 0) {
        m_g.bDebug = 1;
        if (m_g.sg) m_g.sg->SetSgLimitMsg(1);
        m_view.SetControlText(IDC_DEB_STATUS, "Debug ON");
    } else {
        m_g.bDebug = 0;
        if (m_g.sg) m_g.sg->SetSgLimitMsg(0);
        m_view.SetControlText(IDC_DEB_STATUS, "Debug OFF");
    }
}

// Original: 0x444538 CAboutDlg::OnLog
void CAboutDlg::OnLog()
{
    if (m_g.aboutSwitchBits != 3) return;
    if (EcsIsLogging() == 0) {
        EcsOpenLog();
        m_view.SetControlText(IDC_LOG_STATUS, "Log open ");   // trailing space as in 0x45f55c
    } else {
        EcsCloseLog();
        m_view.SetControlText(IDC_LOG_STATUS, "Log close");
    }
}

// Original: 0x44445f CAboutDlg::OnOK
void CAboutDlg::OnOK()
{
    if (m_g.aboutSwitchBits != 3) m_g.aboutSwitchBits = 0;   // a full unlock survives closing the dialog
    m_view.EndDialog(kIDOK);
}

// ============================================================================================
// CConfigDlg
// ============================================================================================
// Tables built at startup (0x405b4f / 0x405c6e / 0x405d42 / 0x405e16); "END" marks the end.
const char* const CConfigDlg::kEcsPorts[10] = {"NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", ""};
const char* const CConfigDlg::kSgNames[15] = {"VG-819", "VG-819S", "VG-823", "VG-823DAS", "VG-516", "VG-530",
                                              "QD-801_ISA", "QD-801_232", "MANUAL", "eVilla", "VG-802_PCI",
                                              "END", "", "", ""};
const char* const CConfigDlg::kSgPorts[10] = {"NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", ""};
const char* const CConfigDlg::kSgIsa[10] = {"NON", "ISA1", "Default", "ISA3", "ISA4", "END", "", "", "", ""};

// Original: 0x405edb CConfigDlg::CConfigDlg
CConfigDlg::CConfigDlg(DlgGlobals& g, ConfigGlobals& cfg, IConfigView& view, IConfigOps& ops)
    : m_g(g), m_c(cfg), m_view(view), m_ops(ops) {}

// Original: 0x406298 CConfigDlg::DoDataExchange
std::vector<int> CConfigDlg::DdxControls()
{
    return {IDC_SG_NAME, IDC_SG_PORT, IDC_SG_ISANO, IDC_ECS_PORT};
}

void CConfigDlg::EnableForSgType(int type, bool hasCase10)
{
    bool port = true, isa = true;
    switch (type) {
    case 0: case 1: case 2: case 3: port = true;  isa = false; break;
    case 4: case 5:                 port = false; isa = false; break;
    case 6:                         port = false; isa = true;  break;
    case 7:                         port = true;  isa = false; break;
    case 8:                         port = false; isa = false; break;
    case 10:
        if (hasCase10) { port = false; isa = false; break; }
        port = true; isa = true;   // OnInitDialog has no case 10: VG-802_PCI falls to default (ORIGINAL BUG)
        break;
    default:                        port = true;  isa = true;  break;
    }
    m_view.EnableControl(IDC_SG_PORT, port);
    m_view.EnableControl(IDC_SG_ISANO, isa);
}

// Original: 0x406327 CConfigDlg::OnInitDialog
// The security-key (HASP) check at the start of the original is not rebuilt.
int CConfigDlg::OnInitDialog()
{
    ISettingsStore& s = *m_g.settings;
    // UNSURE: the GetProfileString default is pushed as 0 (NULL) in the original; MFC treats it as "".
    if (s.GetString("WINDAS", "INIT", "") != "INIT_OK") {
        s.WriteString("WINDAS", "INIT", "INIT_OK");
        s.WriteInt("WINDAS", "ECS_PORT", 1);
        s.WriteInt("WINDAS", "SG_NAME", 0);
        s.WriteInt("WINDAS", "SG_PORT", 0);
        s.WriteInt("WINDAS", "SG_ISANO", 0);
        // The globals are left as they were (0 at program start), so the combos show entry 0 the first time.
    } else {
        m_c.ecsPortSaved = s.GetInt("WINDAS", "ECS_PORT", 0);
        m_c.sgNameSaved = s.GetInt("WINDAS", "SG_NAME", 0);
        m_c.sgPortSaved = s.GetInt("WINDAS", "SG_PORT", 0);
        m_c.sgIsaCur = s.GetInt("WINDAS", "SG_ISANO", 0);
        m_c.ecsPortCur = m_c.ecsPortSaved;
        m_c.sgNameCur = m_c.sgNameSaved;
        m_c.sgPortCur = m_c.sgPortSaved;
        m_c.sgIsaSaved = m_c.sgIsaCur;
    }
    m_view.ComboReset(IDC_ECS_PORT);
    m_view.ComboReset(IDC_SG_NAME);
    m_view.ComboReset(IDC_SG_PORT);
    m_view.ComboReset(IDC_SG_ISANO);
    for (int i = 0; i < 10 && std::string(kEcsPorts[i]) != "END"; ++i) m_view.ComboAdd(IDC_ECS_PORT, kEcsPorts[i]);
    for (int i = 0; i < 15 && std::string(kSgNames[i]) != "END"; ++i) m_view.ComboAdd(IDC_SG_NAME, kSgNames[i]);
    for (int i = 0; i < 10 && std::string(kSgPorts[i]) != "END"; ++i) m_view.ComboAdd(IDC_SG_PORT, kSgPorts[i]);
    for (int i = 0; i < 10 && std::string(kSgIsa[i]) != "END"; ++i) m_view.ComboAdd(IDC_SG_ISANO, kSgIsa[i]);
    // DEVIATION: the original indexes the tables with the registry values unchecked; out-of-range values
    // (a hand-edited registry) show "" here instead of reading past the table.
    auto at = [](const char* const* t, int n, int i) { return (i >= 0 && i < n) ? t[i] : ""; };
    m_view.SetControlText(IDC_ECS_PORT, at(kEcsPorts, 10, m_c.ecsPortSaved));
    m_view.SetControlText(IDC_SG_NAME, at(kSgNames, 15, m_c.sgNameSaved));
    m_view.SetControlText(IDC_SG_PORT, at(kSgPorts, 10, m_c.sgPortSaved));
    m_view.SetControlText(IDC_SG_ISANO, at(kSgIsa, 10, m_c.sgIsaSaved));
    EnableForSgType(m_c.sgNameCur, false);
    return 1;
}

// Original: 0x40690a CConfigDlg::OnSelchangeEcsPort
void CConfigDlg::OnSelchangeEcsPort()
{
    m_c.ecsPortCur = m_view.ComboGetSel(IDC_ECS_PORT);
    if (m_c.ecsPortCur != 0 && m_c.ecsPortCur == m_c.sgPortCur) {
        m_c.ecsPortCur = m_c.ecsPortSaved;   // the combo itself keeps showing the clashing port
        m_view.MessageBox("Ecs Port is same as SG Port -> Change Port No.", kMB_OK);
    }
}

// Original: 0x40695a CConfigDlg::OnSelchangeSgName
void CConfigDlg::OnSelchangeSgName()
{
    m_c.sgNameCur = m_view.ComboGetSel(IDC_SG_NAME);
    EnableForSgType(m_c.sgNameCur, true);
}

// Original: 0x406ab4 CConfigDlg::OnSelchangeSgPort
void CConfigDlg::OnSelchangeSgPort()
{
    m_c.sgPortCur = m_view.ComboGetSel(IDC_SG_PORT);
    if (m_c.sgPortCur != 0 && m_c.sgPortCur == m_c.ecsPortCur) {
        m_c.sgPortCur = m_c.sgPortSaved;
        m_view.MessageBox("SG Port is same as Ecs Port -> Change Port No.", kMB_OK);
    }
}

// Original: 0x406b04 CConfigDlg::OnSelchangeSgIsaNo
void CConfigDlg::OnSelchangeSgIsaNo()
{
    m_c.sgIsaCur = m_view.ComboGetSel(IDC_SG_ISANO);
}

// Original: 0x406b22 CConfigDlg::OnOK
void CConfigDlg::OnOK()
{
    m_view.BeginWaitCursor();
    ISettingsStore& s = *m_g.settings;
    s.WriteInt("WINDAS", "ECS_PORT", m_c.ecsPortCur);
    s.WriteInt("WINDAS", "SG_NAME", m_c.sgNameCur);
    s.WriteInt("WINDAS", "SG_PORT", m_c.sgPortCur);
    s.WriteInt("WINDAS", "SG_ISANO", m_c.sgIsaCur);
    m_ops.SgReopen(m_c.sgNameCur, m_c.sgPortCur, m_c.sgIsaCur);   // SgClose, SetSg*, SgOpen, SgInit
    m_ops.ReopenEcsPort(m_c.ecsPortCur);
    m_view.EndWaitCursor();
    m_view.EndDialog(kIDOK);
}

// Original: 0x406c94 CConfigDlg::OnCancel
// Hidden expert unlock: Cancel with ECS port "NON" (0), SG "QD-801_232" (7) and SG port "NON" (0) selected.
void CConfigDlg::OnCancel()
{
    if (m_c.ecsPortCur == 0 && m_c.sgNameCur == 7 && m_c.sgPortCur == 0) m_g.bExpert = 1;
    m_view.EndDialog(kIDCANCEL);
}

// ============================================================================================
// CExpertDlg
// ============================================================================================
const int CExpertDlg::kEditButtons[9] = {1098, 1095, 1093, 1092, 1096, 1094, 1091, 1090, 1097};

// Original: 0x40ec80 CExpertDlg::CExpertDlg
CExpertDlg::CExpertDlg(DlgGlobals& g, ExpertGlobals& ex, IExpertView& view, int ecsType, IReleaseInfo* rel)
    : m_g(g), m_x(ex), m_view(view), m_ecsType(ecsType), m_rel(rel) {}

// Original: 0x40ed96 CExpertDlg::DoDataExchange
std::vector<int> CExpertDlg::DdxControls()
{
    return {IDC_MODE, 1098, 1095, 1093, 1092, 1096, 1094, 1091, 1090, 1097, IDC_GRID};
}

// Original: 0x4104f0 CExpertDlg::HideTimingEdit
void CExpertDlg::HideTimingEdit()
{
    static const int ids[] = {IDC_GRID, 1090, 1091, 1094, 1092, 1093, 1095, 1096, 1097, 1098, IDC_MODE};
    for (int id : ids) m_view.ShowControl(id, kSW_HIDE);
}

// Original: 0x4105a8 CExpertDlg::ShowTimingEdit
void CExpertDlg::ShowTimingEdit()
{
    static const int ids[] = {IDC_GRID, 1090, 1091, 1094, 1092, 1093, 1095, 1096, 1097, 1098, IDC_MODE};
    for (int id : ids) m_view.ShowControl(id, kSW_SHOW);
}

// Original: 0x410660 CExpertDlg::ShowGrid
void CExpertDlg::ShowGrid()
{
    m_view.ShowControl(IDC_GRID, kSW_SHOW);
}

// Original: 0x40eeca CExpertDlg::OnInitDialog
int CExpertDlg::OnInitDialog()
{
    m_g.rowCount = 0;
    HideTimingEdit();
    m_g.monitor->MonitorEnterService();
    if (m_g.bEcsLinkFailed != 0) OnOK();
    return 1;
}

// Original: 0x40f8bb CExpertDlg::OnOK
void CExpertDlg::OnOK()
{
    if (m_g.bEcsLinkFailed == 0) m_g.monitor->MonitorExitService();
    m_view.EndDialog(kIDOK);
}

// Original: 0x40ef59 CExpertDlg::OnViewer
void CExpertDlg::OnViewer()
{
    HideTimingEdit();
    m_view.RunViewerDlg();
}

// Original: 0x40efcc CExpertDlg::OnDownTiming
void CExpertDlg::OnDownTiming()
{
    HideTimingEdit();
    m_view.RunDownloadTimingDlg();
}

// Cell text for column i+1: "%5d", sync column 0/2/3 -> EXT/COMP/SonG, polarity columns 0 -> "  +" else "  -".
std::string CExpertDlg::CellText(int i, int value) const
{
    std::string s = StrFormat("%5d", value);
    if (i == 0) {
        if (value == 0) s = "EXT";
        if (value == 2) s = "COMP";
        if (value == 3) s = "SonG";
    }
    if (i == 1 || i == 2) s = (value == 0) ? "  +" : "  -";
    return s;
}

void CExpertDlg::SelectRow(int row)
{
    m_g.groupCount = m_g.ecs->GetGroupCount();
    for (int gi = 0; gi < m_g.groupCount; ++gi) {
        EcsGroup grp = m_g.ecs->GetGroup(gi);
        if (grp.ArgBSource() == 0) continue;
        grp.raw[0x16] = static_cast<BYTE>(row);
        m_g.ecs->SetGroup(gi, grp);
    }
}

// Original: 0x40f344 CExpertDlg::OnTimingEdit
// Reads the number of user modes (chs item NEXT_U_MODE, clamped 0..30) and the 5 preset registers of every
// mode into the table, and fills the grid.
void CExpertDlg::OnTimingEdit()
{
    m_view.BeginWaitCursor();
    HideTimingEdit();
    static const int widths[7] = {0x190, 0x2bc, 0x1f4, 0x1f4, 0x384, 0x384, 0x384};
    for (int c = 0; c < 7; ++c) m_view.GridSetColWidth(c, widths[c]);
    static const char* const heads[6] = {" SYNC", " Hp", " Vp", " HFRE", " VFRE", " Mod"};
    m_view.GridSetRow(0);
    for (int c = 1; c <= 6; ++c) {
        m_view.GridSetCol(c);
        m_view.GridSetText(heads[c - 1]);
    }
    m_view.GridSetRows(0x15);
    m_view.GridSetCol(0);
    for (int r = 1; r < 0x15; ++r) {
        m_view.GridSetRow(r);
        m_view.GridSetText(std::to_string(r));   // _itoa(r, buf, 10)
        m_view.GridSetRowHeight(r, 0xf0);
    }
    m_view.GridSetRowHeight(m_x.selMode + 1, 0xf0);
    m_view.SetControlText(IDC_MODE, "Mode :");
    int n = 0;
    m_g.ecs->ReadReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_NEXT_U_MODE)), n, 1);
    m_g.rowCount = n;
    if (m_g.rowCount < 1) m_g.rowCount = 0;
    if (m_g.rowCount > 0x1e) m_g.rowCount = 0x1e;
    const short* regs = m_g.chs->GetData()->timing.presetRegs;
    for (int row = 0; row < m_g.rowCount; ++row) {
        (void)StrFormat("Mode = %-5d", row);   // formatted and not used
        SelectRow(row);
        for (int i = 0; i < 5; ++i) {
            m_g.ecs->ReadReg(static_cast<WORD>(regs[i]), m_x.table[i][row], 1);
            (void)StrFormat("%-15s:%-5d", m_g.ecs->GetRegName(static_cast<WORD>(regs[i])), m_x.table[i][row]);
            m_view.GridSetCol(i + 1);
            m_view.GridSetRow(row + 1);
            m_view.GridSetText(CellText(i, m_x.table[i][row]));
            m_view.GridSetCol(6);
            m_view.GridSetText("");   // UNSURE: text of .bss buffer 0x45fba8, never written: ""
        }
    }
    m_view.EndWaitCursor();
    m_view.GridSetRows(m_g.rowCount + 1);
    m_x.selMode = -1;
    ShowTimingEdit();
}

// Original: 0x40f93a CExpertDlg::OnClickGrid
void CExpertDlg::OnClickGrid()
{
    m_view.GridSetRowHeight(m_x.selMode + 1, 0xf0);
    m_view.SetControlText(IDC_MODE, "Select Mode");
    int row = m_view.GridGetRow();
    m_x.selMode = row - 1;
    if (m_x.selMode < 0 || m_g.rowCount <= m_x.selMode) {
        m_x.selMode = -1;
        m_view.GridSetRow(0);
        return;
    }
    m_view.GridSetRowHeight(row, 0x1f4);
    m_view.SetControlText(IDC_MODE, StrFormat("Mode : %2d", m_x.selMode));
    SelectRow(m_x.selMode);
}

// Original: 0x40fad6 CExpertDlg::OnRead
void CExpertDlg::OnRead()
{
    if (m_x.selMode == -1) {
        m_view.MessageBox("Select Mode !", kMB_OK);
        return;
    }
    const short* regs = m_g.chs->GetData()->timing.presetRegs;
    for (int i = 0; i < 5; ++i) {
        m_g.ecs->ReadReg(static_cast<WORD>(regs[i]), m_x.table[i][m_x.selMode], 1);
        m_view.GridSetCol(i + 1);
        m_view.GridSetText(CellText(i, m_x.table[i][m_x.selMode]));
    }
    m_view.GridSetCol(6);
    m_view.GridSetText("");   // UNSURE: .bss buffer 0x45fbac, never written: ""
}

// Original: 0x40fcbc CExpertDlg::OnWrite
// Writes the selected mode's 5 preset registers (the group row was selected by OnClickGrid), then on ECS2
// the Restore item with 0.
void CExpertDlg::OnWrite()
{
    if (m_x.selMode == -1) {
        m_view.MessageBox("Select Mode !", kMB_OK);
        return;
    }
    const short* regs = m_g.chs->GetData()->timing.presetRegs;
    for (int i = 0; i < 5; ++i)
        m_g.ecs->WriteReg(static_cast<WORD>(regs[i]), m_x.table[i][m_x.selMode], 1);
    if (m_ecsType == 2) m_g.ecs->WriteReg(static_cast<WORD>(ChsItemReg(m_g, CHS_ITEM_RESTORE)), 0, 1);
    m_view.GridSetCol(6);
    m_view.GridSetText(" wrt");
}

// Original: 0x40f03f CExpertDlg::OnReleaseVer
// Lists windas.rls (kind 1) in the grid: No. / Version / Editer / Date.
void CExpertDlg::OnReleaseVer()
{
    HideTimingEdit();
    std::vector<ReleaseRecord> recs;
    if (m_rel) recs = m_rel->ReadRecords();
    const int count = static_cast<int>(recs.size());
    static const int kWidths[7] = {0x190, 0x4b0, 0x6a4, 0x6a4, 0, 0, 0};
    for (int c = 0; c < 7; ++c) m_view.GridSetColWidth(c, kWidths[c]);
    m_view.GridSetRow(0);
    static const char* const kHeads[3] = {"Version", "Editer", "Date"};
    for (int c = 1; c <= 3; ++c) {
        m_view.GridSetCol(c);
        m_view.GridSetCellAlignment(4);
        m_view.GridSetText(kHeads[c - 1]);
    }
    // ORIGINAL BUG: GetReleaseCount returns -1 when windas.rls is missing; SetRows(0) then follows. Here
    // the record list is empty in that case, giving SetRows(1).
    m_view.GridSetRows(count + 1);
    for (int r = 1; r <= count; ++r) {
        const ReleaseRecord& rec = recs[static_cast<std::size_t>(r - 1)];
        m_view.GridSetRowHeight(r, 0xf0);
        m_view.GridSetCol(0);
        m_view.GridSetRow(r);
        m_view.GridSetText(StrFormat("%d", r));   // _itoa(r, buf, 10)
        m_view.GridSetCol(1);
        m_view.GridSetCellAlignment(1);
        m_view.GridSetText(rec.version);
        m_view.GridSetCol(2);
        m_view.GridSetText(rec.editor);
        m_view.GridSetCol(3);
        m_view.GridSetText(rec.date);
    }
    ShowGrid();
}

// The key handlers act only on the H / V columns (4, 5) of a data row (1..rowCount+1).
bool CExpertDlg::KeyCellOk()
{
    m_x.keyCol = m_view.GridGetCol();
    m_x.keyRow = m_view.GridGetRow();
    if (m_x.keyCol < 4 || m_x.keyCol > 5) return false;
    return m_x.keyRow >= 1 && m_x.keyRow <= m_g.rowCount + 1;
}

// Original: 0x41067b CExpertDlg::OnKeyDownGrid
// Backspace removes the last character of the cell (the value itself is updated by OnKeyPressGrid).
void CExpertDlg::OnKeyDownGrid(short* key, short shift)
{
    (void)shift;
    if (!KeyCellOk()) return;
    m_x.keyCode = *key;
    std::string text = m_view.GridGetText();
    int n = static_cast<short>(text.size());
    if (m_x.keyCode == kVK_BACK) {
        if (n < 2) text = "";   // UNSURE: .bss buffer 0x45fbb0, never written: ""
        int keep = n - 1;
        if (keep < 0) keep = 0;
        text = text.substr(0, static_cast<std::size_t>(keep) < text.size() ? static_cast<std::size_t>(keep) : text.size());
    }
    m_view.GridSetText(text);
}

// Original: 0x410816 CExpertDlg::OnKeyPressGrid
// Characters '0'..'`' are appended to the cell; the cell is then parsed (atoi) into the table and the row
// marked " mod".
void CExpertDlg::OnKeyPressGrid(short* key)
{
    if (!KeyCellOk()) return;
    std::string text = m_view.GridGetText();
    m_x.keyCode = *key;
    if (m_x.keyCode >= 0x30 && m_x.keyCode < 0x61) {
        text += static_cast<char>(m_x.keyCode);
        m_view.GridSetText(text);
    }
    // table[col-1][row-1]: 0x45f93c + (col-1)*0x78 + row*4. DEVIATION: row rowCount+1 = 31 would write past
    // the 30-entry column; guarded.
    if (m_x.keyRow - 1 < 30) m_x.table[m_x.keyCol - 1][m_x.keyRow - 1] = std::atoi(text.c_str());
    m_view.GridSetCol(6);
    m_view.GridSetText(" mod");
    m_view.GridSetCol(m_x.keyCol);
}

// H / V position +-1 of the selected mode (table rows 3 / 4, grid columns 4 / 5).
void CExpertDlg::StepSelected(int reg, int delta)
{
    if (m_x.selMode == -1) {
        m_view.MessageBox("Select Mode !", kMB_OK);
        return;
    }
    int& v = m_x.table[reg][m_x.selMode];
    v += delta;
    m_view.GridSetCol(reg + 1);
    m_view.GridSetText(StrFormat("%5d", v));
    m_view.GridSetCol(6);
    m_view.GridSetText(" mod");
}

// Original: 0x40fdbb CExpertDlg::OnHPlus
void CExpertDlg::OnHPlus() { StepSelected(3, 1); }

// Original: 0x40fea5 CExpertDlg::OnHMinus
void CExpertDlg::OnHMinus() { StepSelected(3, -1); }

// Original: 0x40ff8f CExpertDlg::OnVPlus
void CExpertDlg::OnVPlus() { StepSelected(4, 1); }

// Original: 0x410079 CExpertDlg::OnVMinus
void CExpertDlg::OnVMinus() { StepSelected(4, -1); }

// Polarity toggle (table rows 1 / 2, grid columns 2 / 3): 0 -> 1 "  -", else -> 0 "  +".
void CExpertDlg::TogglePolarity(int reg)
{
    if (m_x.selMode == -1) {
        m_view.MessageBox("Select Mode !", kMB_OK);
        return;
    }
    int& v = m_x.table[reg][m_x.selMode];
    std::string s;
    if (v == 0) {
        v = 1;
        s = "  -";
    } else {
        v = 0;
        s = "  +";
    }
    m_view.GridSetCol(reg + 1);
    m_view.GridSetText(s);
    m_view.GridSetCol(6);
    m_view.GridSetText(" mod");
}

// Original: 0x410163 CExpertDlg::OnHPolarity
void CExpertDlg::OnHPolarity() { TogglePolarity(1); }

// Original: 0x410260 CExpertDlg::OnVPolarity
void CExpertDlg::OnVPolarity() { TogglePolarity(2); }

// Original: 0x41035d CExpertDlg::OnSync
// Sync type of the selected mode cycles EXT(0) -> COMP(2) -> SonG(3) -> EXT; any other value is left as it
// is and the cell is set to "". Then the row is re-selected.
void CExpertDlg::OnSync()
{
    if (m_x.selMode == -1) {
        m_view.MessageBox("Select Mode !", kMB_OK);
        return;
    }
    int& v = m_x.table[0][m_x.selMode];
    std::string s;
    if (v == 0) {
        v = 2;
        s = "COMP";
    } else if (v == 2) {
        v = 3;
        s = "SonG";
    } else if (v == 3) {
        v = 0;
        s = "EXT";
    }
    m_view.GridSetCol(1);
    m_view.GridSetText(s);
    m_view.GridSetCol(6);
    m_view.GridSetText(" mod");
    m_view.GridSetCol(0);
    m_view.GridSetRow(m_x.selMode);
    m_view.GridSetRowSel(m_x.selMode + 2);
    m_view.GridSetRow(m_x.selMode + 1);
    ++m_x.syncCount;
}

} // namespace windas
