// MFC shells of the dlgdata dialogs: CAboutDlg, CConfigDlg, CSaveDataDlg, CLoadDataDlg, CExpertDlg
// (wave 3), CPasswordDlg, CEtiDlg, CModelSelDlg, CFailureDlg, CMaintenanceDlg, CMpuDlg, CViewerDlg
// (wave 4). Logic and its tags: src/core/dlgdata. Each class implements its
// I<Name>View with CWnd calls and forwards the original message-map entries to the logic class.
// Tagged here only what is pure MFC and has no counterpart in the logic class (destructors with only
// member destruction, OnCtlColor that only calls CDialog's, the GetMessageMap pairs the
// BEGIN_MESSAGE_MAP macro generates, the event sink map).
//
// Include only from DataDlgs.cpp: the dlgdata headers clash with the dlgpreset ones (see apphost.h).
#pragma once
#include "apphost.h"
#include "dlg_run.h"
#include "msflexgrid.h"

// winuser.h #defines IDC_ICON (a cursor resource), which windas::CAboutDlg uses as an enumerator.
#pragma push_macro("MessageBox")
#pragma push_macro("IDC_ICON")
#undef MessageBox
#undef IDC_ICON
#include "dlgdata/data_dlgs.h"
#include "dlgdata/maint_dlgs.h"
#include "dlgdata/model_sel_dlg.h"
#include "dlgdata/mpu_viewer_dlgs.h"
#include "dlgdata/service_dlgs.h"
#pragma pop_macro("IDC_ICON")
#pragma pop_macro("MessageBox")
// resource.h after the core headers: it #defines names the logic classes use as enumerators
// (IDC_GO, IDC_MODE, IDC_SW1, IDC_SW2 ...). After this point use the resource.h names.
#include "resource.h"

// The view's MessageBox(text, type) is the core's name (see PresetDlgs.h).
#undef MessageBox

class CDataDlgBase : public CDialog {
public:
    CDataDlgBase(UINT idd, CWnd* pParent) : CDialog(idd, pParent) {}

protected:
    void ViewShow(int id, int nCmdShow);
    void ViewEnable(int id, bool enable);
    void ViewSetText(int id, const std::string& text);
    HBRUSH ApplyCtlColor(CDC* pDC, HBRUSH def, const windas::CtlColorResult& r);
    windas::FileDialogResult ViewFileDialog(const windas::FileDialogRequest& req);
};

#define WINDAS_DATA_DLG_VIEW()                                                                          \
    void ShowControl(int id, int nCmdShow) override { ViewShow(id, nCmdShow); }                        \
    void EnableControl(int id, bool enable) override { ViewEnable(id, enable); }                       \
    void SetControlText(int id, const std::string& text) override { ViewSetText(id, text); }           \
    int  MessageBox(const std::string& text, int type) override { return UiMessageBox(text, (unsigned)type); } \
    void EndDialog(int result) override { CDialog::EndDialog(result); }

// Log list (ILogListView), progress bar (IProgressView) and file dialog (IFileDialogView).
#define WINDAS_DATA_LOG_VIEW()                                                                          \
    void LogAdd(int listId, const std::string& text) override {                                        \
        SendDlgItemMessage(listId, LB_INSERTSTRING, (WPARAM)-1, (LPARAM)text.c_str()); }               \
    void LogReset(int listId) override { SendDlgItemMessage(listId, LB_RESETCONTENT, 0, 0); }
#define WINDAS_DATA_PROGRESS_VIEW()                                                                     \
    void SetProgressRange(int id, int lo, int hi) override {                                           \
        SendDlgItemMessage(id, PBM_SETRANGE32, (WPARAM)lo, (LPARAM)hi); }                              \
    void SetProgressPos(int id, int pos) override { SendDlgItemMessage(id, PBM_SETPOS, (WPARAM)pos, 0); }
#define WINDAS_DATA_FILE_VIEW()                                                                         \
    windas::FileDialogResult RunFileDialog(const windas::FileDialogRequest& req) override {            \
        return ViewFileDialog(req); }
#define WINDAS_DATA_WAIT_VIEW()                                                                         \
    void BeginWaitCursor() override { CCmdTarget::BeginWaitCursor(); }                                 \
    void EndWaitCursor() override { CCmdTarget::EndWaitCursor(); }
// Save / Load: all three.
#define WINDAS_DATA_IO_VIEW() WINDAS_DATA_LOG_VIEW() WINDAS_DATA_PROGRESS_VIEW() WINDAS_DATA_FILE_VIEW()

// IServiceSgOps for one dialog (the MANUAL SG steps of the Failure / Maintenance OnInitDialog): SG calls
// go to UiHost(), CManualSgDlg opens over the dialog that asked for it.
class CServiceSgOps : public windas::IServiceSgOps {
public:
    explicit CServiceSgOps(CWnd* parent) : m_parent(parent) {}
    short GetSgType() override { return UiHost().SgGetType(); }
    void ModelSelectTiming(short timingNo) override { UiHost().ModelSelectTiming(timingNo); }
    void SgLoadTimingFromModel() override { UiHost().SgLoadTimingFromModel(); }
    void SgSetTimingModeNo(int modeNo) override { UiHost().SgSetTimingModeNo(modeNo); }
    void SgOutput() override { UiHost().SgOutput(); }
    void RunManualSgDlg() override { ::RunManualSgDlg(m_parent); }
private:
    CWnd* m_parent;
};

// ---------------------------------------------------------------- 100 About
class CAboutDlg : public CDataDlgBase, public windas::IAboutView {
public:
    enum { IDD = IDD_ABOUTBOX };
    explicit CAboutDlg(CWnd* pParent = nullptr);
    ~CAboutDlg() override;
    windas::CAboutDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    windas::DlgRect GetControlRect(int id) override;
    bool RunPasswordDlg() override;
    void RunEtiDlg(float hours) override;

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnDeb();   // 1082 -> 0x444487
    afx_msg void OnLog();   // 1083 -> 0x444538
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 131 Configuration
class CConfigDlg : public CDataDlgBase, public windas::IConfigView {
public:
    enum { IDD = IDD_CONFIG };
    explicit CConfigDlg(CWnd* pParent);
    ~CConfigDlg() override;
    windas::CConfigDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    void ComboReset(int id) override { SendDlgItemMessage(id, CB_RESETCONTENT, 0, 0); }
    void ComboAdd(int id, const std::string& s) override {
        SendDlgItemMessage(id, CB_INSERTSTRING, (WPARAM)-1, (LPARAM)s.c_str());
    }
    int  ComboGetSel(int id) override { return (int)SendDlgItemMessage(id, CB_GETCURSEL, 0, 0); }
    void BeginWaitCursor() override { CCmdTarget::BeginWaitCursor(); }
    void EndWaitCursor() override { CCmdTarget::EndWaitCursor(); }

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    afx_msg void OnSelchangeEcsPort();   // 1000 -> 0x40690a
    afx_msg void OnSelchangeSgName();    // 1001 -> 0x40695a
    afx_msg void OnSelchangeSgPort();    // 1002 -> 0x406ab4
    afx_msg void OnSelchangeSgIsaNo();   // 1003 -> 0x406b04
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x406ccb
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 136 Save
class CSaveDataDlg : public CDataDlgBase, public windas::ISaveDataView {
public:
    enum { IDD = IDD_SAVE_DATA };
    explicit CSaveDataDlg(CWnd* pParent);
    windas::StdioDlgFile m_file;   // CFile member +0x1a0
    windas::CSaveDataDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_IO_VIEW()

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    afx_msg void OnGo();            // 1039 -> 0x43d635
    afx_msg void OnDisplayData();   // 1040 -> 0x43d648
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x43d692
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 137 Load
class CLoadDataDlg : public CDataDlgBase, public windas::ILoadDataView {
public:
    enum { IDD = IDD_LOAD_DATA };
    explicit CLoadDataDlg(CWnd* pParent);
    windas::StdioDlgFile m_file;   // CFile member +0x1a0
    windas::CLoadDataDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_IO_VIEW()

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    afx_msg void OnGo();            // 1039 -> 0x41c8f0
    afx_msg void OnDisplayData();   // 1040 -> 0x41c916
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x41c960
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 143 Expert (FlexGrid)
class CExpertDlg : public CDataDlgBase, public windas::IExpertView {
public:
    enum { IDD = IDD_EXPERT };
    explicit CExpertDlg(CWnd* pParent);
    ~CExpertDlg() override;
    windas::CExpertDlg m_logic;
    CMSFlexGrid m_grid;   // +0x2e0, 1089

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_WAIT_VIEW()
    void GridSetRow(int row) override { m_grid.SetRow(row); }
    int  GridGetRow() override { return (int)m_grid.GetRow(); }
    void GridSetCol(int col) override { m_grid.SetCol(col); }
    void GridSetText(const std::string& s) override { m_grid.SetText(s.c_str()); }
    void GridSetRows(int n) override { m_grid.SetRows(n); }
    void GridSetColWidth(int col, int w) override { m_grid.SetColWidth(col, w); }
    void GridSetRowHeight(int row, int h) override { m_grid.SetRowHeight(row, h); }
    void GridSetCellAlignment(int a) override { m_grid.SetCellAlignment((short)a); }
    int  GridGetCol() override { return (int)m_grid.GetCol(); }
    std::string GridGetText() override { return std::string((LPCSTR)m_grid.GetText()); }
    void GridSetRowSel(int row) override { m_grid.SetRowSel(row); }
    void RunViewerDlg() override;
    void RunDownloadTimingDlg() override;

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    afx_msg void OnViewer();        // 1085 -> 0x40ef59
    afx_msg void OnDownTiming();    // 1086 -> 0x40efcc
    afx_msg void OnTimingEdit();    // 1087 -> 0x40f344
    afx_msg void OnHPlus();         // 1090 -> 0x40fdbb
    afx_msg void OnHMinus();        // 1091 -> 0x40fea5
    afx_msg void OnVPlus();         // 1092 -> 0x40ff8f
    afx_msg void OnVMinus();        // 1093 -> 0x410079
    afx_msg void OnHPolarity();     // 1094 -> 0x410163
    afx_msg void OnVPolarity();     // 1095 -> 0x410260
    afx_msg void OnSync();          // 1096 -> 0x41035d
    afx_msg void OnRead();          // 1097 -> 0x40fad6
    afx_msg void OnWrite();         // 1098 -> 0x40fcbc
    afx_msg void OnReleaseVer();    // 1088 -> 0x40f03f
    afx_msg void OnClickGrid();                              // sink: 1089 Click    -> 0x40f93a
    afx_msg void OnKeyDownGrid(short* KeyCode, short Shift); // sink: 1089 KeyDown  -> 0x41067b
    afx_msg void OnKeyPressGrid(short* KeyAscii);            // sink: 1089 KeyPress -> 0x410816
    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

// ---------------------------------------------------------------- 109 Password (empty map 0x451aa0)
class CPasswordDlg : public CDataDlgBase, public windas::IPasswordView {
public:
    enum { IDD = IDD_PASSWORD };
    explicit CPasswordDlg(CWnd* pParent);
    windas::CPasswordDlg m_logic;
    short ok() const { return m_logic.ok(); }   // +0x60: 1 = "GET_ETI" entered

    WINDAS_DATA_DLG_VIEW()
    std::string GetControlText(int id) override;

protected:
    void OnOK() override;
    void OnCancel() override;
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 110 ETI (empty map 0x4506a8)
class CEtiDlg : public CDataDlgBase, public windas::IDlgView {
public:
    enum { IDD = IDD_ETI };
    explicit CEtiDlg(CWnd* pParent);
    windas::CEtiDlg m_logic;   // m_logic.hours = dlg+0x60, set before DoModal

    WINDAS_DATA_DLG_VIEW()

protected:
    BOOL OnInitDialog() override;
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 130 Model Sel (FlexGrid)
class CModelSelDlg : public CDataDlgBase, public windas::IModelSelView {
public:
    enum { IDD = IDD_MODEL_SEL };
    explicit CModelSelDlg(CWnd* pParent);
    CMSFlexGrid m_grid;   // 1102
    windas::CModelSelDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    void GridSetCols(int n) override { m_grid.SetCols(n); }
    void GridSetRows(int n) override { m_grid.SetRows(n); }
    void GridSetColWidth(int col, int w) override { m_grid.SetColWidth(col, w); }
    void GridSetRowHeight(int row, int h) override { m_grid.SetRowHeight(row, h); }
    void GridSetRow(int row) override { m_grid.SetRow(row); }
    void GridSetCol(int col) override { m_grid.SetCol(col); }
    void GridSetCellAlignment(int a) override { m_grid.SetCellAlignment((short)a); }
    void GridSetText(const std::string& s) override { m_grid.SetText(s.c_str()); }
    void GridSetRedraw(bool on) override { m_grid.SetRedraw(on ? TRUE : FALSE); }
    int  GridGetRow() override { return (int)m_grid.GetRow(); }
    int  GridGetCol() override { return (int)m_grid.GetCol(); }
    int  GridGetRowSel() override { return (int)m_grid.GetRowSel(); }
    void GridSetFocus() override { m_grid.SetFocus(); }
    bool GridHasFocus() override { return m_grid.GetSafeHwnd() && ::GetFocus() == m_grid.GetSafeHwnd(); }

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnCancel() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x423769
    afx_msg void OnClickGrid();      // sink: 1102 Click    -> 0x4243bd
    afx_msg void OnDblClickGrid();   // sink: 1102 DblClick -> 0x4244b8 (SelectModelRow)
    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

// ---------------------------------------------------------------- 132 Failure
class CFailureDlg : public CDataDlgBase, public windas::IFailureView {
public:
    enum { IDD = IDD_FAILURE };
    explicit CFailureDlg(CWnd* pParent);
    CServiceSgOps m_sgOps;
    windas::CFailureDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_LOG_VIEW()
    WINDAS_DATA_WAIT_VIEW()

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnRefresh();                                          // 1049 -> 0x418db1
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x418f2e
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 134 Maintenance
class CMaintenanceDlg : public CDataDlgBase, public windas::IMaintenanceView {
public:
    enum { IDD = IDD_MAINTENANCE };
    explicit CMaintenanceDlg(CWnd* pParent);
    CServiceSgOps m_sgOps;
    windas::CMaintenanceDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_WAIT_VIEW()
    void FlushKeyMessages() override;

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnDegauss();   // 1033 -> 0x421034
    afx_msg void OnPower();     // 1035 -> 0x421067
    afx_msg void OnAging();     // 1034 -> 0x421220
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x42139b
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 138 Mpu
class CMpuDlg : public CDataDlgBase, public windas::IMpuView {
public:
    enum { IDD = IDD_MPU };
    explicit CMpuDlg(CWnd* pParent);
    windas::CMpuDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_LOG_VIEW()
    WINDAS_DATA_PROGRESS_VIEW()

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    afx_msg void OnGo();            // 1039 -> 0x4270e1
    afx_msg void OnDisplayData();   // 1040 -> 0x4270f4
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x42713e
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 140 Viewer
class CViewerDlg : public CDataDlgBase, public windas::IViewerView {
public:
    enum { IDD = IDD_VIEWER };
    explicit CViewerDlg(CWnd* pParent);
    windas::StdioDlgFile m_file;   // CFile member +0x120 (declared first: the logic's dtor closes it)
    windas::CViewerDlg m_logic;

    WINDAS_DATA_DLG_VIEW()
    WINDAS_DATA_LOG_VIEW()
    WINDAS_DATA_FILE_VIEW()
    int ListGetCurSel(int id) override { return (int)SendDlgItemMessage(id, LB_GETCURSEL, 0, 0); }

protected:
    BOOL OnInitDialog() override;
    void OnCancel() override;
    afx_msg void OnDblclkList();   // LBN_DBLCLK 1057 -> 0x442784
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x443c6f
    DECLARE_MESSAGE_MAP()
};
