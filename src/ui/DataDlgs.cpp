// MFC shells of the dlgdata dialogs (see DataDlgs.h).
#include "stdafx.h"
#include "DataDlgs.h"
#include "WINDAS.h"
#include "dialogs.h"
#include "dlg_run.h"

// ======================================================================== host adapters, globals

namespace {
windas::DlgGlobals g_dlg;          // the globals the dlgdata dialogs share (persist between dialogs)
windas::ConfigGlobals g_config;    // 0x45f7f0..0x45f80c
windas::ExpertGlobals g_expert;    // 0x45f940 table, 0x45fb98 selected mode
windas::MaintGlobals g_maint;      // 0x45fe64 power state, 0x45fe60 aging state
windas::ViewerGlobals g_viewer;    // 0x4606d8 model question answered, 0x4606dc selected line

// CGlobals helpers over the one Windows host object; g_app.bEcsLinkFailed is copied back after
// MonitorEnterService because the dialogs read it from DlgGlobals.
class CMonitorOpsAdapter : public windas::IMonitorOps {
public:
    void MonitorEnterService() override {
        UiHost().MonitorEnterService();
        g_dlg.bEcsLinkFailed = windas::g_app.bEcsLinkFailed;
    }
    void MonitorExitService() override { UiHost().MonitorExitService(); }
    void RunStdSequenceA() override { UiHost().RunStdSequenceA(); }
    void RunStdSequenceB() override { UiHost().RunStdSequenceB(); }
    void MonitorPowerOn() override { UiHost().MonitorPowerOn(); }
    void MonitorPowerOff() override { UiHost().MonitorPowerOff(); }
} g_monitorOps;

class CReleaseInfoAdapter : public windas::IReleaseInfo {
public:
    std::string LastReleaseText() override { return UiHost().LastReleaseText(); }
    std::vector<windas::ReleaseRecord> ReadRecords() override {
        std::vector<windas::ReleaseRecord> out;
        for (const CWinDasHost::ReleaseRow& r : UiHost().ReleaseRecords())
            out.push_back(windas::ReleaseRecord{r.version, r.editor, r.date});
        return out;
    }
} g_releaseInfo;

class CConfigOpsAdapter : public windas::IConfigOps {
public:
    void SgReopen(int sgName, int sgPort, int sgIsa) override { UiHost().SgReopen(sgName, sgPort, sgIsa); }
    void ReopenEcsPort(int port) override { UiHost().ReopenEcsPort(port); }
} g_configOps;

windas::DlgGlobals& Globals();

// CModelSelDlg's selection. The dialog sets g_strModelName / g_strMdlFile in DlgGlobals (a copy), so they
// are handed to g_app before SaveLastModelToRegistry; after the reload the copy is refreshed.
class CModelSelOpsAdapter : public windas::IModelSelOps {
public:
    void EcsSetType(short comType) override { UiHost().EcsSetType(comType); }
    void SaveLastModelToRegistry() override { UiHost().SaveLastModelToRegistry(g_dlg.modelName, g_dlg.mdlFile); }
    void ReloadCurrentModel() override {
        UiHost().ReloadCurrentModel();
        Globals();
    }
} g_modelSelOps;

// The original reads its globals directly; DlgGlobals is a copy, so refresh it before every dialog
// (objects may have been reloaded) and hand the flags back afterwards.
windas::DlgGlobals& Globals() {
    windas::AppGlobals& a = windas::g_app;
    g_dlg.ecs = a.pEcs;
    g_dlg.std = a.pStd;
    g_dlg.chs = a.pChs;
    g_dlg.mdl = a.pMdl;
    g_dlg.sg = &UiHost().Sg();
    g_dlg.settings = a.settings;
    g_dlg.monitor = &g_monitorOps;
    g_dlg.sleepMs = [](int ms) { UiHost().Sleep(ms); };
    g_dlg.modelName = a.strModelName;
    g_dlg.mdlFile = a.strMdlFile;
    g_dlg.bDebug = a.bDebug;
    g_dlg.bExpert = a.bExpert;
    g_dlg.bEcsLinkFailed = a.bEcsLinkFailed;
    g_dlg.stateFlag46058e = a.unrelatedStateFlag;
    return g_dlg;
}
void WriteBackGlobals() {
    windas::g_app.bDebug = g_dlg.bDebug;   // About: Debug ON/OFF
}
} // namespace

// ======================================================================== CDataDlgBase

void CDataDlgBase::ViewShow(int id, int nCmdShow) {
    if (CWnd* w = GetDlgItem(id)) w->ShowWindow(nCmdShow);
}
void CDataDlgBase::ViewEnable(int id, bool enable) {
    if (CWnd* w = GetDlgItem(id)) w->EnableWindow(enable ? TRUE : FALSE);
}
void CDataDlgBase::ViewSetText(int id, const std::string& text) {
    if (CWnd* w = GetDlgItem(id)) w->SetWindowText(text.c_str());
}
HBRUSH CDataDlgBase::ApplyCtlColor(CDC* pDC, HBRUSH def, const windas::CtlColorResult& r) {
    if (!r.custom) return def;
    if (r.transparent) pDC->SetBkMode(TRANSPARENT);
    if (r.setTextColor) pDC->SetTextColor(r.textColor);
    return UiBrush(r.brushColor);
}
windas::FileDialogResult CDataDlgBase::ViewFileDialog(const windas::FileDialogRequest& req) {
    // MFC ord 355 CFileDialog ctor + DoModal; the old-style dialog as in MFC 4.2 (m_ofn fields honoured).
    CFileDialog dlg(req.open ? TRUE : FALSE, req.defExt.c_str(), NULL, req.flags, req.filter.c_str(), this,
                    0, FALSE);
    if (!req.initialDir.empty()) dlg.m_ofn.lpstrInitialDir = req.initialDir.c_str();
    if (!req.title.empty()) dlg.m_ofn.lpstrTitle = req.title.c_str();
    windas::FileDialogResult r;
    r.result = (int)dlg.DoModal();
    if (r.result == IDOK) {
        r.fileName = (LPCSTR)dlg.GetFileName();
        r.pathName = (LPCSTR)dlg.GetPathName();
    }
    return r;
}

// ======================================================================== CAboutDlg (100)

// Original: 0x4442a1 CAboutDlg::GetMessageMap
// Original: 0x444297 CAboutDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)   // 0x4522d8
    ON_BN_CLICKED(windas::CAboutDlg::IDC_DEB_BTN, &CAboutDlg::OnDeb)   // 1082 -> 0x444487
    ON_BN_CLICKED(windas::CAboutDlg::IDC_LOG_BTN, &CAboutDlg::OnLog)   // 1083 -> 0x444538
END_MESSAGE_MAP()

CAboutDlg::CAboutDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), *this, g_releaseInfo) {}

// Original: 0x444c20 (compiler-generated: CAboutDlg scalar deleting destructor: call ~CAboutDlg; if (flags & 1) CObject::operator delete 0x406d40)
// Original: 0x4440e2 CAboutDlg::~CAboutDlg (member destructors only; the release buffer the original
// keeps at +0x60 is never freed there, see CWinDasHost::LastReleaseText)
CAboutDlg::~CAboutDlg() { WriteBackGlobals(); }

BOOL CAboutDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CAboutDlg::OnOK() { m_logic.OnOK(); }
BOOL CAboutDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage((int)pMsg->message, pMsg->pt.x, pMsg->pt.y)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
void CAboutDlg::OnDeb() { m_logic.OnDeb(); WriteBackGlobals(); }
void CAboutDlg::OnLog() { m_logic.OnLog(); }

windas::DlgRect CAboutDlg::GetControlRect(int id) {
    windas::DlgRect r;
    if (CWnd* w = GetDlgItem(id)) {
        CRect rc;
        w->GetWindowRect(&rc);
        r.left = rc.left; r.top = rc.top; r.right = rc.right; r.bottom = rc.bottom;
    }
    return r;
}
bool CAboutDlg::RunPasswordDlg() {
    CPasswordDlg pw(this);
    pw.DoModal();
    return pw.ok() == 1;
}
void CAboutDlg::RunEtiDlg(float hours) {
    CEtiDlg eti(this);
    eti.m_logic.hours = hours;
    eti.DoModal();
}

// ======================================================================== CConfigDlg (131)

// Original: 0x406317 CConfigDlg::GetMessageMap
// Original: 0x40630d CConfigDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CConfigDlg, CDialog)   // 0x44f6d0
    ON_CBN_SELCHANGE(windas::CConfigDlg::IDC_ECS_PORT, &CConfigDlg::OnSelchangeEcsPort)   // 0x40690a
    ON_CBN_SELCHANGE(windas::CConfigDlg::IDC_SG_NAME, &CConfigDlg::OnSelchangeSgName)     // 0x40695a
    ON_CBN_SELCHANGE(windas::CConfigDlg::IDC_SG_PORT, &CConfigDlg::OnSelchangeSgPort)     // 0x406ab4
    ON_CBN_SELCHANGE(windas::CConfigDlg::IDC_SG_ISANO, &CConfigDlg::OnSelchangeSgIsaNo)   // 0x406b04
    ON_WM_CTLCOLOR()                                                                      // 0x406ccb
END_MESSAGE_MAP()

CConfigDlg::CConfigDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), g_config, *this, g_configOps) {}

// Original: 0x4060f7 CConfigDlg::~CConfigDlg
// Original: 0x406d00 (compiler-generated: CConfigDlg scalar deleting destructor: call ~CConfigDlg; if (flags & 1) CObject::operator delete 0x406d40)
// The original deletes the six global brushes of the constructor (0x460580..0x46056c, which the
// Save/Load dialogs also create and delete) and destroys the four combo boxes. The shells share cached
// brushes (UiBrush, DEVIATION), so only the member destructors remain.
CConfigDlg::~CConfigDlg() {}

BOOL CConfigDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CConfigDlg::OnOK() { m_logic.OnOK(); }
void CConfigDlg::OnCancel() { m_logic.OnCancel(); }
void CConfigDlg::OnSelchangeEcsPort() { m_logic.OnSelchangeEcsPort(); }
void CConfigDlg::OnSelchangeSgName() { m_logic.OnSelchangeSgName(); }
void CConfigDlg::OnSelchangeSgPort() { m_logic.OnSelchangeSgPort(); }
void CConfigDlg::OnSelchangeSgIsaNo() { m_logic.OnSelchangeSgIsaNo(); }

// Original: 0x406ccb CConfigDlg::OnCtlColor (only returns CDialog::OnCtlColor)
HBRUSH CConfigDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// ======================================================================== CSaveDataDlg (136)

// Original: 0x43b06e CSaveDataDlg::GetMessageMap
// Original: 0x43b064 CSaveDataDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CSaveDataDlg, CDialog)   // 0x451eb8
    ON_BN_CLICKED(IDC_GO, &CSaveDataDlg::OnGo)                 // 0x43d635
    ON_BN_CLICKED(windas::CSaveDataDlg::IDC_DISPLAY, &CSaveDataDlg::OnDisplayData)   // 0x43d648
    ON_WM_CTLCOLOR()                                                                 // 0x43d692
END_MESSAGE_MAP()

CSaveDataDlg::CSaveDataDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), *this, m_file) {}

BOOL CSaveDataDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CSaveDataDlg::OnOK() { m_logic.OnOK(); }
void CSaveDataDlg::OnCancel() { m_logic.OnCancel(); }
void CSaveDataDlg::OnGo() { m_logic.OnGo(); }
void CSaveDataDlg::OnDisplayData() { m_logic.OnDisplayData(); }
HBRUSH CSaveDataDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== CLoadDataDlg (137)

// Original: 0x419e0b CLoadDataDlg::GetMessageMap
// Original: 0x419e01 CLoadDataDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CLoadDataDlg, CDialog)   // 0x4510a0
    ON_BN_CLICKED(IDC_GO, &CLoadDataDlg::OnGo)                 // 0x41c8f0
    ON_BN_CLICKED(windas::CLoadDataDlg::IDC_DISPLAY, &CLoadDataDlg::OnDisplayData)   // 0x41c916
    ON_WM_CTLCOLOR()                                                                 // 0x41c960
END_MESSAGE_MAP()

CLoadDataDlg::CLoadDataDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), *this, m_file) {}

BOOL CLoadDataDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CLoadDataDlg::OnOK() { m_logic.OnOK(); }
void CLoadDataDlg::OnCancel() { m_logic.OnCancel(); }
void CLoadDataDlg::OnGo() { m_logic.OnGo(); }
void CLoadDataDlg::OnDisplayData() { m_logic.OnDisplayData(); }
HBRUSH CLoadDataDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== CExpertDlg (143)

// Original: 0x40eeba CExpertDlg::GetMessageMap
// Original: 0x40eeb0 CExpertDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CExpertDlg, CDialog)   // 0x4507a0
    ON_BN_CLICKED(IDC_VIEWER, &CExpertDlg::OnViewer)              // 1085 -> 0x40ef59
    ON_BN_CLICKED(IDC_DOWN_TIMING, &CExpertDlg::OnDownTiming)     // 1086 -> 0x40efcc
    ON_BN_CLICKED(IDC_TIMING_EDIT, &CExpertDlg::OnTimingEdit)     // 1087 -> 0x40f344
    ON_BN_CLICKED(IDC_H, &CExpertDlg::OnHPlus)                    // 1090 -> 0x40fdbb
    ON_BN_CLICKED(IDC_H_1091, &CExpertDlg::OnHMinus)              // 1091 -> 0x40fea5
    ON_BN_CLICKED(IDC_V, &CExpertDlg::OnVPlus)                    // 1092 -> 0x40ff8f
    ON_BN_CLICKED(IDC_V_1093, &CExpertDlg::OnVMinus)              // 1093 -> 0x410079
    ON_BN_CLICKED(IDC_HP, &CExpertDlg::OnHPolarity)               // 1094 -> 0x410163
    ON_BN_CLICKED(IDC_VP, &CExpertDlg::OnVPolarity)               // 1095 -> 0x410260
    ON_BN_CLICKED(IDC_SYNC, &CExpertDlg::OnSync)                  // 1096 -> 0x41035d
    ON_BN_CLICKED(IDC_READ, &CExpertDlg::OnRead)                  // 1097 -> 0x40fad6
    ON_BN_CLICKED(IDC_WRITE, &CExpertDlg::OnWrite)                // 1098 -> 0x40fcbc
    ON_BN_CLICKED(IDC_RELEASE_VER, &CExpertDlg::OnReleaseVer)     // 1088 -> 0x40f03f
END_MESSAGE_MAP()

// Original: 0x40f92a CExpertDlg::GetEventSinkMap
// Original: 0x40f920 CExpertDlg::_GetBaseEventSinkMap
BEGIN_EVENTSINK_MAP(CExpertDlg, CDialog)   // 0x4508f8
    ON_EVENT(CExpertDlg, windas::CExpertDlg::IDC_GRID, DISPID_CLICK, CExpertDlg::OnClickGrid, VTS_NONE)
    ON_EVENT(CExpertDlg, windas::CExpertDlg::IDC_GRID, DISPID_KEYDOWN, CExpertDlg::OnKeyDownGrid, VTS_PI2 VTS_I2)
    ON_EVENT(CExpertDlg, windas::CExpertDlg::IDC_GRID, DISPID_KEYPRESS, CExpertDlg::OnKeyPressGrid, VTS_PI2)
END_EVENTSINK_MAP()

CExpertDlg::CExpertDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), g_expert, *this, UiHost().EcsType(), &g_releaseInfo) {}

// Original: 0x4109f0 (compiler-generated: CExpertDlg scalar deleting destructor: call ~CExpertDlg; if (flags & 1) CObject::operator delete 0x406d40)
// Original: 0x410a20 CExpertDlg::~CExpertDlg (member destructors: grid, 9 buttons, mode static)
CExpertDlg::~CExpertDlg() {}

void CExpertDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, windas::CExpertDlg::IDC_GRID, m_grid);
}
BOOL CExpertDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CExpertDlg::OnOK() { m_logic.OnOK(); }
void CExpertDlg::OnViewer() { m_logic.OnViewer(); }
void CExpertDlg::OnDownTiming() { m_logic.OnDownTiming(); }
void CExpertDlg::OnTimingEdit() { m_logic.OnTimingEdit(); }
void CExpertDlg::OnRead() { m_logic.OnRead(); }
void CExpertDlg::OnWrite() { m_logic.OnWrite(); }
void CExpertDlg::OnClickGrid() { m_logic.OnClickGrid(); }

void CExpertDlg::OnHPlus() { m_logic.OnHPlus(); }
void CExpertDlg::OnHMinus() { m_logic.OnHMinus(); }
void CExpertDlg::OnVPlus() { m_logic.OnVPlus(); }
void CExpertDlg::OnVMinus() { m_logic.OnVMinus(); }
void CExpertDlg::OnHPolarity() { m_logic.OnHPolarity(); }
void CExpertDlg::OnVPolarity() { m_logic.OnVPolarity(); }
void CExpertDlg::OnSync() { m_logic.OnSync(); }
void CExpertDlg::OnReleaseVer() { m_logic.OnReleaseVer(); }
void CExpertDlg::OnKeyDownGrid(short* KeyCode, short Shift) { m_logic.OnKeyDownGrid(KeyCode, Shift); }
void CExpertDlg::OnKeyPressGrid(short* KeyAscii) { m_logic.OnKeyPressGrid(KeyAscii); }

void CExpertDlg::RunViewerDlg() {
    CViewerDlg dlg(this);
    DoModalChecked(dlg);
}
void CExpertDlg::RunDownloadTimingDlg() { ::RunDownloadTimingDlg(this); }

// ======================================================================== CPasswordDlg (109)
// ctor / dtor / DDX / GetMessageMap of the wave 4 dialogs are tagged with the logic classes
// (src/core/dlgdata/maint_dlgs.cpp, mpu_viewer_dlgs.cpp, model_sel_dlg.cpp): they are the same functions.

BEGIN_MESSAGE_MAP(CPasswordDlg, CDialog)   // 0x451aa0 (no entries)
END_MESSAGE_MAP()

CPasswordDlg::CPasswordDlg(CWnd* pParent) : CDataDlgBase(IDD, pParent), m_logic(*this) {}

std::string CPasswordDlg::GetControlText(int id) {
    CString s;
    GetDlgItemText(id, s);
    return std::string((LPCSTR)s);
}
void CPasswordDlg::OnOK() { m_logic.OnOK(); }
void CPasswordDlg::OnCancel() { m_logic.OnCancel(); }

// ======================================================================== CEtiDlg (110)

BEGIN_MESSAGE_MAP(CEtiDlg, CDialog)   // 0x4506a8 (no entries)
END_MESSAGE_MAP()

CEtiDlg::CEtiDlg(CWnd* pParent) : CDataDlgBase(IDD, pParent), m_logic(*this) {}

BOOL CEtiDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}

// ======================================================================== CModelSelDlg (130)

BEGIN_MESSAGE_MAP(CModelSelDlg, CDialog)   // 0x4517a0
    ON_WM_CTLCOLOR()                        // 0x423769
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CModelSelDlg, CDialog)   // 0x4517d8
    ON_EVENT(CModelSelDlg, windas::CModelSelDlg::IDC_GRID, DISPID_CLICK, CModelSelDlg::OnClickGrid, VTS_NONE)
    ON_EVENT(CModelSelDlg, windas::CModelSelDlg::IDC_GRID, DISPID_DBLCLICK, CModelSelDlg::OnDblClickGrid, VTS_NONE)
END_EVENTSINK_MAP()

namespace {
// The model list lives in the program folder (the original: the exe folder).
windas::ModelDbContext ModelDb() {
    windas::ModelDbContext ctx;
    ctx.exeDir = UiModuleDir();
    return ctx;
}
} // namespace

CModelSelDlg::CModelSelDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), *this, g_modelSelOps, ModelDb()) {}

void CModelSelDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, windas::CModelSelDlg::IDC_GRID, m_grid);
}
BOOL CModelSelDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CModelSelDlg::OnOK() { m_logic.OnOK(); }
void CModelSelDlg::OnCancel() { m_logic.OnCancel(); }
BOOL CModelSelDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage((int)pMsg->message, (int)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
HBRUSH CModelSelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}
void CModelSelDlg::OnClickGrid() { m_logic.OnClickGrid(); }
void CModelSelDlg::OnDblClickGrid() { m_logic.SelectModelRow(); }

// ======================================================================== CFailureDlg (132)

BEGIN_MESSAGE_MAP(CFailureDlg, CDialog)   // 0x450f38
    ON_WM_CTLCOLOR()                                     // 0x418f2e
    ON_BN_CLICKED(IDC_REFRESH, &CFailureDlg::OnRefresh)  // 1049 -> 0x418db1
END_MESSAGE_MAP()

CFailureDlg::CFailureDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_sgOps(this), m_logic(Globals(), *this, m_sgOps) {}

BOOL CFailureDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CFailureDlg::OnOK() { m_logic.OnOK(); }
BOOL CFailureDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage((int)pMsg->message, (int)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
void CFailureDlg::OnRefresh() { m_logic.OnRefresh(); }
HBRUSH CFailureDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== CMaintenanceDlg (134)

BEGIN_MESSAGE_MAP(CMaintenanceDlg, CDialog)   // 0x451640
    ON_BN_CLICKED(IDC_DEGAUSS, &CMaintenanceDlg::OnDegauss)                         // 1033 -> 0x421034
    ON_BN_CLICKED(windas::CMaintenanceDlg::IDC_POWER, &CMaintenanceDlg::OnPower)    // 1035 -> 0x421067
    ON_BN_CLICKED(IDC_AGING, &CMaintenanceDlg::OnAging)                             // 1034 -> 0x421220
    ON_WM_CTLCOLOR()                                                                // 0x42139b
END_MESSAGE_MAP()

CMaintenanceDlg::CMaintenanceDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_sgOps(this), m_logic(Globals(), g_maint, *this, m_sgOps) {}

void CMaintenanceDlg::FlushKeyMessages() {
    MSG msg;
    while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) {
    }
}
BOOL CMaintenanceDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CMaintenanceDlg::OnOK() { m_logic.OnOK(); }
BOOL CMaintenanceDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage((int)pMsg->message, (int)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
void CMaintenanceDlg::OnDegauss() { m_logic.OnDegauss(); }
void CMaintenanceDlg::OnPower() { m_logic.OnPower(); }
void CMaintenanceDlg::OnAging() { m_logic.OnAging(); }
HBRUSH CMaintenanceDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== CMpuDlg (138)

BEGIN_MESSAGE_MAP(CMpuDlg, CDialog)   // 0x451940
    ON_BN_CLICKED(IDC_GO, &CMpuDlg::OnGo)                                       // 1039 -> 0x4270e1
    ON_BN_CLICKED(windas::CMpuDlg::IDC_DISPLAY, &CMpuDlg::OnDisplayData)        // 1040 -> 0x4270f4
    ON_WM_CTLCOLOR()                                                            // 0x42713e
END_MESSAGE_MAP()

CMpuDlg::CMpuDlg(CWnd* pParent) : CDataDlgBase(IDD, pParent), m_logic(Globals(), *this) {}

BOOL CMpuDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CMpuDlg::OnOK() { m_logic.OnOK(); }
void CMpuDlg::OnGo() { m_logic.OnGo(); }
void CMpuDlg::OnDisplayData() { m_logic.OnDisplayData(); }
HBRUSH CMpuDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== CViewerDlg (140)

BEGIN_MESSAGE_MAP(CViewerDlg, CDialog)   // 0x452130
    ON_LBN_DBLCLK(windas::CViewerDlg::IDC_BLOCKS, &CViewerDlg::OnDblclkList)   // 1057 -> 0x442784
    ON_WM_CTLCOLOR()                                                           // 0x443c6f
END_MESSAGE_MAP()

CViewerDlg::CViewerDlg(CWnd* pParent)
    : CDataDlgBase(IDD, pParent), m_logic(Globals(), g_viewer, *this, m_file) {}

BOOL CViewerDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CViewerDlg::OnCancel() { m_logic.OnCancel(); }
void CViewerDlg::OnDblclkList() { m_logic.OnDblclkList(); }
HBRUSH CViewerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor((int)nCtlColor));
}

// ======================================================================== entry points (dlg_run.h)

static bool Ready() {
    if (UiHost().ModelReady()) return true;
    UiNoModelMessage();
    return false;
}

void RunAboutDlg(CWnd* parent) {
    // The About box only needs the chs block for the (password-gated) ETI read.
    CAboutDlg dlg(parent);
    dlg.DoModal();
}
void RunConfigDlg(CWnd* parent) {
    CConfigDlg dlg(parent);   // registry and port settings only; no model data needed
    DoModalChecked(dlg);
}
void RunSaveDataDlg(CWnd* parent) {
    if (!Ready()) return;
    CSaveDataDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunLoadDataDlg(CWnd* parent) {
    if (!Ready()) return;
    CLoadDataDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunExpertDlg(CWnd* parent) {
    if (!Ready()) return;
    CExpertDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunModelSelDlg(CWnd* parent) {
    CModelSelDlg dlg(parent);   // reads mdlsel.* from the program folder; no model data needed
    DoModalChecked(dlg);
}
void RunFailureDlg(CWnd* parent) {
    if (!Ready()) return;
    CFailureDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunMaintenanceDlg(CWnd* parent) {
    if (!Ready()) return;
    CMaintenanceDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunMpuDlg(CWnd* parent) {
    if (!Ready()) return;
    CMpuDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunViewerDlg(CWnd* parent) {
    if (!Ready()) return;
    CViewerDlg dlg(parent);
    DoModalChecked(dlg);
}
