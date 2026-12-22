// MFC shells of the dlgpreset dialogs (see PresetDlgs.h). Message maps: same entries as the original
// maps (addresses in the comments); every handler forwards to the logic class.
#include "stdafx.h"
#include "PresetDlgs.h"
#include "WINDAS.h"
#include "dialogs.h"
#include "dlg_run.h"

// ======================================================================== host adapter

namespace {
// windas::IPresetHost over the one Windows host object (apphost.h). Forwarding only.
class CPresetHostAdapter : public windas::IPresetHost {
public:
    void MonitorEnterService() override { UiHost().MonitorEnterService(); }
    void MonitorExitService() override { UiHost().MonitorExitService(); }
    void MonitorPowerOn() override { UiHost().MonitorPowerOn(); }
    void MonitorPowerOff() override { UiHost().MonitorPowerOff(); }
    void MonitorUmtOnOffA() override { UiHost().MonitorUmtOnOffA(); }
    void RunStdSequenceA() override { UiHost().RunStdSequenceA(); }
    void RunStdSequenceB() override { UiHost().RunStdSequenceB(); }
    void MdlEnterSgMode(short which) override { UiHost().MdlEnterSgMode(which); }
    void MdlExitSgMode(short which) override { UiHost().MdlExitSgMode(which); }
    int  ModelSelectTiming(short timingNo) override { return UiHost().ModelSelectTiming(timingNo); }
    int  DownloadPresetTimings() override { return UiHost().DownloadPresetTimings(); }
    void Sleep(int ms) override { UiHost().Sleep(ms); }
    void AfxMessageBox(const std::string& text) override { UiHost().ShowMessage(text); }
    int  EcsType() const override { return UiHost().EcsType(); }
    bool EcsLinkFailed() const override { return UiHost().EcsLinkFailed(); }
    bool UnrelatedStateFlag() const override { return UiHost().ProcedureOpen(); }
    bool DebugMode() const override { return UiHost().DebugMode(); }
    std::string ModelName() const override { return UiHost().ModelName(); }
};
CPresetHostAdapter g_presetHost;

// Grid size / save register / click result shared by CStepDlg and CDcnvPointDlg
// (0x45bab4, 0x45bab6, 0x46050c, 0x4604f0, 0x4604ec, 0x4604e8).
windas::DcnvShared g_dcnv;
} // namespace

// ======================================================================== CPresetDlgBase

windas::PresetDlgEnv CPresetDlgBase::Env() {
    windas::PresetDlgEnv e;
    e.bus = windas::g_app.pEcs;
    e.io = windas::g_app.pEcs;
    e.mdl = windas::g_app.pMdl;
    e.chs = windas::g_app.pChs;
    e.std = windas::g_app.pStd;
    e.sg = &UiHost().Sg();
    e.sgState = &theApp.m_sgState;
    e.host = &g_presetHost;
    return e;
}

void CPresetDlgBase::ViewShow(int id, int nCmdShow) {
    if (CWnd* w = GetDlgItem(id)) w->ShowWindow(nCmdShow);
}
void CPresetDlgBase::ViewSetText(int id, const std::string& text) {
    if (CWnd* w = GetDlgItem(id)) w->SetWindowText(text.c_str());
}
std::string CPresetDlgBase::ViewGetText(int id) {
    CString s;
    if (CWnd* w = GetDlgItem(id)) w->GetWindowText(s);
    return std::string((LPCSTR)s);
}
void CPresetDlgBase::ViewSetFocus(int id) {
    if (CWnd* w = GetDlgItem(id)) w->SetFocus();
}
int CPresetDlgBase::ViewGetFocus() {
    CWnd* f = CWnd::GetFocus();
    return f ? f->GetDlgCtrlID() : 0;
}
void CPresetDlgBase::ViewListReset(int id) { SendDlgItemMessage(id, LB_RESETCONTENT, 0, 0); }
void CPresetDlgBase::ViewListAdd(int id, const std::string& text) {
    SendDlgItemMessage(id, LB_ADDSTRING, 0, (LPARAM)text.c_str());
}
int CPresetDlgBase::ViewListGetCurSel(int id) { return (int)SendDlgItemMessage(id, LB_GETCURSEL, 0, 0); }
void CPresetDlgBase::ViewListSetCurSel(int id, int index) {
    SendDlgItemMessage(id, LB_SETCURSEL, (WPARAM)index, 0);
}

HBRUSH CPresetDlgBase::ApplyCtlColor(CDC* pDC, HBRUSH def, const windas::CtlColorResult& r) {
    if (!r.custom) return def;
    if (r.transparent) pDC->SetBkMode(TRANSPARENT);
    if (r.setTextColor) pDC->SetTextColor((COLORREF)r.textColor);
    return UiBrush((COLORREF)r.brushColor);
}

static void FlushKeys() {
    MSG msg;
    while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) {
    }
}

static void ScrollRange(CWnd* dlg, int id, int mn, int mx) {
    if (CWnd* w = dlg->GetDlgItem(id)) ::SetScrollRange(w->m_hWnd, SB_CTL, mn, mx, TRUE);
}
static void ScrollPos(CWnd* dlg, int id, int pos) {
    if (CWnd* w = dlg->GetDlgItem(id)) ::SetScrollPos(w->m_hWnd, SB_CTL, pos, TRUE);
}
static int ScrollGetPos(CWnd* dlg, int id) {
    CWnd* w = dlg->GetDlgItem(id);
    return w ? ::GetScrollPos(w->m_hWnd, SB_CTL) : 0;
}

// ======================================================================== CFactPresetDlg (133)

BEGIN_MESSAGE_MAP(CFactPresetDlg, CDialog)   // 0x450a80
    ON_LBN_DBLCLK(windas::IDC_FP_TIMING_LIST, &CFactPresetDlg::OnDblclkTiming)   // 0x412295
    ON_WM_HSCROLL()                                                               // 0x41280f
    ON_WM_CHAR()                                                                  // 0x413962
    ON_WM_CTLCOLOR()                                                              // 0x413983
    ON_BN_CLICKED(windas::IDC_FP_RESTORE, &CFactPresetDlg::OnRestore)             // 0x413c24
    ON_BN_CLICKED(windas::IDC_FP_SAVE, &CFactPresetDlg::OnSave)                   // 0x413d98
END_MESSAGE_MAP()

CFactPresetDlg::CFactPresetDlg(CWnd* pParent, int mode)
    : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this, mode) {}

BOOL CFactPresetDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CFactPresetDlg::OnOK() { m_logic.OnOK(); }
BOOL CFactPresetDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage(pMsg->message, (unsigned)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
void CFactPresetDlg::OnDblclkTiming() { m_logic.OnDblclkTiming(); }
void CFactPresetDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) {
    m_logic.OnHScroll(nSBCode, nPos, pScrollBar ? pScrollBar->GetDlgCtrlID() : 0);
}
void CFactPresetDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) {
    if (m_logic.OnChar(nChar, nRepCnt, nFlags)) Default();
}
HBRUSH CFactPresetDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor(pWnd ? pWnd->GetDlgCtrlID() : 0, (int)nCtlColor));
}
void CFactPresetDlg::OnRestore() { m_logic.OnRestore(); }
void CFactPresetDlg::OnSave() { m_logic.OnSave(); }

void CFactPresetDlg::SetCourierFont(int id) {
    if (CWnd* w = GetDlgItem(id)) w->SetFont(&UiCourierFont());
}
void CFactPresetDlg::SetScrollRange(int id, int mn, int mx) { ScrollRange(this, id, mn, mx); }
void CFactPresetDlg::SetScrollPos(int id, int pos) { ScrollPos(this, id, pos); }
int CFactPresetDlg::GetScrollPos(int id) { return ScrollGetPos(this, id); }
void CFactPresetDlg::FlushKeyMessages() { FlushKeys(); }
void CFactPresetDlg::DoModalManualSg() { RunManualSgDlg(this); }

// ======================================================================== CFactPresetSimpleDlg (108)

BEGIN_MESSAGE_MAP(CFactPresetSimpleDlg, CDialog)   // 0x450dc8
    ON_WM_HSCROLL()                                                       // 0x4171c0
    ON_BN_CLICKED(windas::IDC_FP_RESTORE, &CFactPresetSimpleDlg::OnRestore) // 0x41815a
    ON_BN_CLICKED(windas::IDC_FP_SAVE, &CFactPresetSimpleDlg::OnSave)       // 0x4182a1
    ON_WM_CTLCOLOR()                                                      // 0x418351
    ON_BN_CLICKED(windas::IDC_FPS_OK, &CFactPresetSimpleDlg::OnOKButton)    // 2 -> 0x418601
END_MESSAGE_MAP()

CFactPresetSimpleDlg::CFactPresetSimpleDlg(CWnd* pParent)
    : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {}

BOOL CFactPresetSimpleDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
BOOL CFactPresetSimpleDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage(pMsg->message, (unsigned)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
void CFactPresetSimpleDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) {
    m_logic.OnHScroll(nSBCode, nPos, pScrollBar ? pScrollBar->GetDlgCtrlID() : 0);
}
void CFactPresetSimpleDlg::OnRestore() { m_logic.OnRestore(); }
void CFactPresetSimpleDlg::OnSave() { m_logic.OnSave(); }
HBRUSH CFactPresetSimpleDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor(pWnd ? pWnd->GetDlgCtrlID() : 0, (int)nCtlColor));
}
void CFactPresetSimpleDlg::OnOKButton() { m_logic.OnOK(); }

void CFactPresetSimpleDlg::SetCourierFont(int id) {
    if (CWnd* w = GetDlgItem(id)) w->SetFont(&UiCourierFont());
}
void CFactPresetSimpleDlg::SetScrollRange(int id, int mn, int mx) { ScrollRange(this, id, mn, mx); }
void CFactPresetSimpleDlg::SetScrollPos(int id, int pos) { ScrollPos(this, id, pos); }
int CFactPresetSimpleDlg::GetScrollPos(int id) { return ScrollGetPos(this, id); }
void CFactPresetSimpleDlg::FlushKeyMessages() { FlushKeys(); }
void CFactPresetSimpleDlg::DoModalManualSg() { RunManualSgDlg(this); }

// ======================================================================== CControlSgDlg (139)

BEGIN_MESSAGE_MAP(CControlSgDlg, CDialog)   // 0x44f910
    ON_WM_CTLCOLOR()                                                            // 0x4081a0
    ON_LBN_DBLCLK(windas::IDC_CSG_TIMING_LIST, &CControlSgDlg::OnDblclkTiming)  // 0x40754d
    // 12 pattern radios 0x427..0x432 (0x4076a5..0x407c0f), 7 colour radios 0x433..0x439
    // (0x407c8d..0x407f8d), Normal 0x43a (0x40800d), Invert 0x43b (0x40808d)
    ON_CONTROL_RANGE(BN_CLICKED, windas::IDC_CSG_PTN_FIRST, windas::IDC_CSG_INVERT, &CControlSgDlg::OnRadio)
END_MESSAGE_MAP()

CControlSgDlg::CControlSgDlg(CWnd* pParent) : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {}

BOOL CControlSgDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CControlSgDlg::OnOK() { m_logic.OnOK(); }
BOOL CControlSgDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_logic.PreTranslateMessage(pMsg->message, (unsigned)pMsg->wParam)) return TRUE;
    return CDialog::PreTranslateMessage(pMsg);
}
HBRUSH CControlSgDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH def = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    return ApplyCtlColor(pDC, def, m_logic.OnCtlColor(pWnd ? pWnd->GetDlgCtrlID() : 0, (int)nCtlColor));
}
void CControlSgDlg::OnDblclkTiming() { m_logic.OnDblclkTiming(); }
void CControlSgDlg::OnRadio(UINT id) { m_logic.OnCommand((int)id, BN_CLICKED); }

// ======================================================================== CContSgPatternDlg (102)

BEGIN_MESSAGE_MAP(CContSgPatternDlg, CDialog)   // 0x44fe90: Patn1..Patn30 = 129..158
    ON_CONTROL_RANGE(BN_CLICKED, windas::IDC_CONTSG_PATN1, windas::IDC_CONTSG_PATN1 + 29,
                     &CContSgPatternDlg::OnPatn)
END_MESSAGE_MAP()

CContSgPatternDlg::CContSgPatternDlg(CWnd* pParent)
    : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {}

BOOL CContSgPatternDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CContSgPatternDlg::OnPatn(UINT id) { m_logic.OnCommand((int)id, BN_CLICKED); }

// ======================================================================== CManualSgDlg (141)

BEGIN_MESSAGE_MAP(CManualSgDlg, CDialog)   // empty map (only the base)
END_MESSAGE_MAP()

CManualSgDlg::CManualSgDlg(CWnd* pParent) : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {}

void CManualSgDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, windas::IDC_MSG_GRID, m_grid);
}
BOOL CManualSgDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}

// ======================================================================== CUmtInitDlg (111)

BEGIN_MESSAGE_MAP(CUmtInitDlg, CDialog)   // 0x452018
    ON_BN_CLICKED(windas::IDC_UMT_GO, &CUmtInitDlg::OnGo)   // 129 -> 0x43ff90
END_MESSAGE_MAP()

CUmtInitDlg::CUmtInitDlg(CWnd* pParent) : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {}

void CUmtInitDlg::OnGo() { m_logic.OnGo(); }
void CUmtInitDlg::SetProgressPos(int id, int pos) { SendDlgItemMessage(id, PBM_SETPOS, (WPARAM)pos, 0); }

// ======================================================================== CDownloadTimingDlg (144)

BEGIN_MESSAGE_MAP(CDownloadTimingDlg, CDialog)   // 0x4504a0
    ON_BN_CLICKED(windas::IDC_DT_GO, &CDownloadTimingDlg::OnGo)                 // 1039 -> 0x40b5a6
    ON_BN_CLICKED(windas::IDC_DT_DISPLAY, &CDownloadTimingDlg::OnDisplayData)   // 1040 -> 0x40b5b9
END_MESSAGE_MAP()

CDownloadTimingDlg::CDownloadTimingDlg(CWnd* pParent)
    : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this) {
    m_dlView.dlg = this;
    UiHost().SetDownloadView(&m_dlView);
}
CDownloadTimingDlg::~CDownloadTimingDlg() { UiHost().SetDownloadView(nullptr); }

BOOL CDownloadTimingDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CDownloadTimingDlg::OnOK() { m_logic.OnOK(); }
void CDownloadTimingDlg::OnGo() { m_logic.OnGo(); }
void CDownloadTimingDlg::OnDisplayData() { m_logic.OnDisplayData(); }
void CDownloadTimingDlg::SetProgressRange(int id, int lo, int hi) {
    SendDlgItemMessage(id, PBM_SETRANGE32, (WPARAM)lo, (LPARAM)hi);
}

void CDownloadTimingDlg::DownloadView::SetProgress(int pos) {
    dlg->SendDlgItemMessage(windas::IDC_DLT_PROGRESS, PBM_SETPOS, (WPARAM)pos, 0);
}
void CDownloadTimingDlg::DownloadView::ShowControl(int id, bool show) {
    if (CWnd* w = dlg->GetDlgItem(id)) w->ShowWindow(show ? SW_SHOW : SW_HIDE);
}
void CDownloadTimingDlg::DownloadView::AddLog(const std::string& line) {
    dlg->SendDlgItemMessage(windas::IDC_DLT_LIST, LB_INSERTSTRING, (WPARAM)-1, (LPARAM)line.c_str());
}

// ======================================================================== CDcnvPointDlg (153)

BEGIN_MESSAGE_MAP(CDcnvPointDlg, CDialog)   // 0x450260
    ON_BN_CLICKED(windas::IDC_DCNV_SAVE, &CDcnvPointDlg::OnSave)   // 1026 -> 0x40ab9a
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDcnvPointDlg, CDialog)   // 0x450298
    ON_EVENT(CDcnvPointDlg, windas::IDC_DCNV_GRID, DISPID_CLICK, CDcnvPointDlg::OnClickGrid, VTS_NONE) // 0x40ac6a
END_EVENTSINK_MAP()

CDcnvPointDlg::CDcnvPointDlg(CWnd* pParent, CWnd* notifyTarget)
    : CPresetDlgBase(IDD, pParent), m_logic(Env(), *this, g_dcnv), m_notify(notifyTarget) {}

void CDcnvPointDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, windas::IDC_DCNV_GRID, m_grid);
}
BOOL CDcnvPointDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return m_logic.OnInitDialog();
}
void CDcnvPointDlg::OnSave() { m_logic.OnSave(); }
void CDcnvPointDlg::OnClickGrid() { m_logic.OnClickGrid(); }
void CDcnvPointDlg::NotifyStepDialog(unsigned message) {
    if (m_notify && m_notify->m_hWnd) m_notify->SendMessage(message, 0, 0);
}

// ======================================================================== entry points (dlg_run.h)

// Rebuild guard (DEVIATION): every logic class dereferences the loaded model objects.
static bool Ready() {
    if (UiHost().ModelReady()) return true;
    UiNoModelMessage();
    return false;
}

void RunFactPresetDlg(CWnd* parent, int mode) {
    if (!Ready()) return;
    CFactPresetDlg dlg(parent, mode);
    DoModalChecked(dlg);
}
void RunFactPresetSimpleDlg(CWnd* parent) {
    if (!Ready()) return;
    CFactPresetSimpleDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunContSgPatternDlg(CWnd* parent) {
    if (!Ready()) return;
    CContSgPatternDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunControlSgDlg(CWnd* parent) {
    if (!Ready()) return;
    CControlSgDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunManualSgDlg(CWnd* parent) {
    if (!Ready()) return;
    CManualSgDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunManualSgDlg(CWnd* parent, bool ireMode, const std::string& ireText) {
    windas::ManualSgTable& t = windas::g_manualSgLabels();
    t.infoFlag = ireMode ? 1 : 0;
    t.infoText = ireText;
    RunManualSgDlg(parent);
}
void RunUmtInitDlg(CWnd* parent) {
    if (!Ready()) return;
    CUmtInitDlg dlg(parent);
    DoModalChecked(dlg);
}
void RunDownloadTimingDlg(CWnd* parent) {
    if (!Ready()) return;
    CDownloadTimingDlg dlg(parent);
    DoModalChecked(dlg);
}

CDcnvPointDlg* CreateDcnvPointDlg(CWnd* parent, CWnd* notifyTarget) {
    if (!UiHost().ModelReady()) return nullptr;   // no message here: CStepDlg's own check reports it
    CDcnvPointDlg* dlg = new CDcnvPointDlg(parent, notifyTarget);
    // If the MSFlexGrid control is not registered Create fails; the DCnv grid is then unavailable.
    if (!dlg->Create(CDcnvPointDlg::IDD, parent))
        TRACE("CDcnvPointDlg::Create failed (MSFLXGRD.OCX not registered?)\n");
    return dlg;
}
void DestroyDcnvPointDlg(CDcnvPointDlg* dlg) {
    if (!dlg) return;
    if (dlg->m_hWnd) dlg->DestroyWindow();
    delete dlg;
}
void DcnvShowGrid(CDcnvPointDlg* dlg, int cols, int rows, int saveReg) {
    if (!dlg || !dlg->m_hWnd) return;
    dlg->ShowWindow(SW_SHOW);
    g_dcnv.cols = (short)cols;
    g_dcnv.rows = (short)rows;
    g_dcnv.saveReg = (short)saveReg;
    dlg->m_logic.DrawGrid();
}
void DcnvMarkPoint(CDcnvPointDlg* dlg, int col, int row) {
    if (!dlg || !dlg->m_hWnd) return;
    dlg->m_logic.MarkPoint((short)col, (short)row);
}
void DcnvClickResult(int& row, int& colsMinus1, int& col) {
    row = g_dcnv.clickRow;
    colsMinus1 = g_dcnv.colsMinus1;
    col = g_dcnv.clickCol;
}
