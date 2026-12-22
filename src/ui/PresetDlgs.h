// MFC shells of the preset / timing / SG dialogs. All state and behaviour is in src/core/dlgpreset
// (tagged there with the original addresses: ctors, dtors, DoDataExchange, GetMessageMap, handlers).
// Each class here implements the logic class's I<Name>View with CWnd calls and forwards every entry
// of the original message map to it. Nothing here is a counterpart of its own, so nothing is tagged.
//
// Include only from PresetDlgs.cpp: the dlgpreset headers clash with the dlgdata ones (see apphost.h).
// Other code opens these dialogs through dlg_run.h.
#pragma once
#include "apphost.h"
#include "msflexgrid.h"

#pragma push_macro("MessageBox")
#undef MessageBox
#include "dlgpreset/fact_preset_dlg.h"
#include "dlgpreset/sg_dlgs.h"
#include "dlgpreset/timing_dlgs.h"
#pragma pop_macro("MessageBox")
// resource.h after the core headers: it #defines names the logic classes use as enumerators
// (IDC_GO, IDC_MODE, IDC_SW1, IDC_SW2 ...). After this point use the resource.h names.
#include "resource.h"

// The view's MessageBox(text, type) is the core's name; CWnd's own member is MessageBoxA (declared
// under the windows.h macro). Keep the macro out of the shell code so the overrides get the core name.
#undef MessageBox

// CWnd helpers shared by the shells (control by ID).
class CPresetDlgBase : public CDialog {
public:
    CPresetDlgBase(UINT idd, CWnd* pParent) : CDialog(idd, pParent) {}

protected:
    void ViewShow(int id, int nCmdShow);
    void ViewSetText(int id, const std::string& text);
    std::string ViewGetText(int id);
    void ViewSetFocus(int id);
    int  ViewGetFocus();
    void ViewListReset(int id);
    void ViewListAdd(int id, const std::string& text);
    int  ViewListGetCurSel(int id);
    void ViewListSetCurSel(int id, int index);
    // WM_CTLCOLOR: the CDialog brush first (as every original handler does), then the logic's choice.
    HBRUSH ApplyCtlColor(CDC* pDC, HBRUSH def, const windas::CtlColorResult& r);
    static windas::PresetDlgEnv Env();   // g_app objects + the UiHost() adapter
};

#define WINDAS_PRESET_DLG_VIEW()                                                                        \
    void ShowControl(int id, int nCmdShow) override { ViewShow(id, nCmdShow); }                        \
    void SetControlText(int id, const std::string& text) override { ViewSetText(id, text); }           \
    std::string GetControlText(int id) override { return ViewGetText(id); }                            \
    void SetFocusControl(int id) override { ViewSetFocus(id); }                                        \
    int  GetFocusControl() override { return ViewGetFocus(); }                                         \
    int  MessageBox(const std::string& text, int type) override { return UiMessageBox(text, (unsigned)type); } \
    void EndDialog(int result) override { CDialog::EndDialog(result); }

#define WINDAS_LIST_VIEW()                                                                              \
    void ListReset(int id) override { ViewListReset(id); }                                             \
    void ListAdd(int id, const std::string& text) override { ViewListAdd(id, text); }                  \
    int  ListGetCurSel(int id) override { return ViewListGetCurSel(id); }                              \
    void ListSetCurSel(int id, int index) override { ViewListSetCurSel(id, index); }

// Every dialog has one grid; the control ID argument is the grid's own.
#define WINDAS_GRID_VIEW(grid)                                                                          \
    void GridSetCols(int, int n) override { grid.SetCols(n); }                                         \
    void GridSetRows(int, int n) override { grid.SetRows(n); }                                         \
    void GridSetCol(int, int c) override { grid.SetCol(c); }                                           \
    void GridSetRow(int, int r) override { grid.SetRow(r); }                                           \
    void GridSetColWidth(int, int col, int twips) override { grid.SetColWidth(col, twips); }           \
    void GridSetRowHeight(int, int row, int twips) override { grid.SetRowHeight(row, twips); }         \
    void GridSetCellAlignment(int, int align) override { grid.SetCellAlignment((short)align); }        \
    void GridSetText(int, const std::string& text) override { grid.SetText(text.c_str()); }            \
    int  GridGetRow(int) override { return (int)grid.GetRow(); }                                       \
    int  GridGetCol(int) override { return (int)grid.GetCol(); }                                       \
    int  GridGetCols(int) override { return (int)grid.GetCols(); }

// ---------------------------------------------------------------- 133 Factory Preset
class CFactPresetDlg : public CPresetDlgBase, public windas::IFactPresetView {
public:
    enum { IDD = IDD_FACT_PRESET };
    CFactPresetDlg(CWnd* pParent, int mode);
    windas::CFactPresetDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_LIST_VIEW()
    void SetCourierFont(int id) override;
    void SetScrollRange(int id, int min, int max) override;
    void SetScrollPos(int id, int pos) override;
    int  GetScrollPos(int id) override;
    void BeginWaitCursor() override { CCmdTarget::BeginWaitCursor(); }
    void EndWaitCursor() override { CCmdTarget::EndWaitCursor(); }
    void FlushKeyMessages() override;
    void DoModalManualSg() override;

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnDblclkTiming();                                         // 0x412295
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar); // 0x41280f
    afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);            // 0x413962
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);       // 0x413983
    afx_msg void OnRestore();                                              // 0x413c24
    afx_msg void OnSave();                                                 // 0x413d98
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 108 Factory Preset (eVilla)
class CFactPresetSimpleDlg : public CPresetDlgBase, public windas::IFactPresetView {
public:
    enum { IDD = IDD_FACT_PRESET_SIMPLE };
    explicit CFactPresetSimpleDlg(CWnd* pParent);
    windas::CFactPresetSimpleDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_LIST_VIEW()
    void SetCourierFont(int id) override;
    void SetScrollRange(int id, int min, int max) override;
    void SetScrollPos(int id, int pos) override;
    int  GetScrollPos(int id) override;
    void BeginWaitCursor() override { CCmdTarget::BeginWaitCursor(); }
    void EndWaitCursor() override { CCmdTarget::EndWaitCursor(); }
    void FlushKeyMessages() override;
    void DoModalManualSg() override;

protected:
    BOOL OnInitDialog() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar); // 0x4171c0
    afx_msg void OnRestore();                                              // 0x41815a
    afx_msg void OnSave();                                                 // 0x4182a1
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);       // 0x418351
    afx_msg void OnOKButton();                                             // ID 2 -> 0x418601
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 139 Control SG
class CControlSgDlg : public CPresetDlgBase, public windas::IControlSgView {
public:
    enum { IDD = IDD_CONTROL_SG };
    explicit CControlSgDlg(CWnd* pParent);
    windas::CControlSgDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_LIST_VIEW()
    void SetCheck(int id, int check) override { CheckDlgButton(id, (UINT)check); }

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x4081a0
    afx_msg void OnDblclkTiming();                                     // 0x40754d
    afx_msg void OnRadio(UINT id);   // 0x427..0x43b -> 0x4076a5..0x40808d (one handler per radio)
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 102 Cont SG (eVilla)
class CContSgPatternDlg : public CPresetDlgBase, public windas::IPresetDlgView {
public:
    enum { IDD = IDD_CONT_SG_PATTERN };
    explicit CContSgPatternDlg(CWnd* pParent);
    windas::CContSgPatternDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()

protected:
    BOOL OnInitDialog() override;
    afx_msg void OnPatn(UINT id);   // 129..158 -> OnPatn1..30 (0x40978b..0x409d51)
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 141 Manual SG (no message map)
class CManualSgDlg : public CPresetDlgBase, public windas::IManualSgView {
public:
    enum { IDD = IDD_MANUAL_SG };
    explicit CManualSgDlg(CWnd* pParent);
    windas::CManualSgDlg m_logic;
    CMSFlexGrid m_grid;   // 1102

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_GRID_VIEW(m_grid)

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 111 UMT INIT
class CUmtInitDlg : public CPresetDlgBase, public windas::IUmtInitView {
public:
    enum { IDD = IDD_UMT_INIT };
    explicit CUmtInitDlg(CWnd* pParent);
    windas::CUmtInitDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()
    void SetProgressPos(int id, int pos) override;

protected:
    afx_msg void OnGo();   // 129 -> 0x43ff90
    DECLARE_MESSAGE_MAP()
};

// ---------------------------------------------------------------- 144 Download Timing
class CDownloadTimingDlg : public CPresetDlgBase, public windas::IDownloadTimingDlgView {
public:
    enum { IDD = IDD_DOWNLOAD_TIMING };
    explicit CDownloadTimingDlg(CWnd* pParent);
    ~CDownloadTimingDlg() override;
    windas::CDownloadTimingDlg m_logic;

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_LIST_VIEW()
    void SetProgressRange(int id, int lo, int hi) override;

protected:
    BOOL OnInitDialog() override;
    void OnOK() override;
    afx_msg void OnGo();            // 1039 -> 0x40b5a6
    afx_msg void OnDisplayData();   // 1040 -> 0x40b5b9
    DECLARE_MESSAGE_MAP()

private:
    // The controls app/monitor_ops' DownloadPresetTimings 0x40b074 uses (same dialog).
    struct DownloadView : public windas::IDownloadTimingView {
        CDownloadTimingDlg* dlg = nullptr;
        void SetProgress(int pos) override;
        void ShowControl(int id, bool show) override;
        void AddLog(const std::string& line) override;
    } m_dlView;
};

// ---------------------------------------------------------------- 153 Dcnv Adjustment Point (modeless)
class CDcnvPointDlg : public CPresetDlgBase, public windas::IDcnvPointView {
public:
    enum { IDD = IDD_DCNV_POINT };
    CDcnvPointDlg(CWnd* pParent, CWnd* notifyTarget);
    windas::CDcnvPointDlg m_logic;
    CMSFlexGrid m_grid;          // 1102
    CWnd* m_notify = nullptr;    // the CStepDlg (global 0x4604f4 in the original)

    WINDAS_PRESET_DLG_VIEW()
    WINDAS_GRID_VIEW(m_grid)
    void MoveWindow(int x, int y, int w, int h, bool repaint) override { CWnd::MoveWindow(x, y, w, h, repaint); }
    void NotifyStepDialog(unsigned message) override;

protected:
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnInitDialog() override;
    afx_msg void OnSave();         // 1026 -> 0x40ab9a
    afx_msg void OnClickGrid();    // event sink: grid 1102, DISPID_CLICK -> 0x40ac6a
    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};
