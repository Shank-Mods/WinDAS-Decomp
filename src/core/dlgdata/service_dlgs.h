// CAboutDlg (hidden Debug/Log switches), CConfigDlg (ports, SG type, hidden expert unlock) and
// CExpertDlg (preset timing table editor). Logic classes + views; see dlg_common.h for the split.
#pragma once
#include "dlgdata/dlg_common.h"
#include <string>
#include <vector>

namespace windas {

// ============================================================================================
// CAboutDlg (IDD 100)
// ============================================================================================
struct DlgRect { int left = 0, top = 0, right = 0, bottom = 0; };

class IAboutView : public IDlgView {
public:
    virtual DlgRect GetControlRect(int id) = 0;   // CWnd::GetWindowRect (screen coordinates)
    // CPasswordDlg (IDD ?) DoModal; returns its "ok" flag (the original reads dlg+0x60 == 1).
    virtual bool RunPasswordDlg() = 0;
    // CEtiDlg DoModal with its hours field (dlg+0x5c, a float) set.
    virtual void RunEtiDlg(float hours) = 0;
};

// Release-history records (GetReleaseCount / 0x439d7b, 0x33-byte records); other area.
// One 0x33-byte windas.rls record as CExpertDlg::OnReleaseVer shows it: version +0, editor +0xf, date +0x1f.
struct ReleaseRecord {
    std::string version, editor, date;
};

class IReleaseInfo {
public:
    virtual ~IReleaseInfo() = default;
    virtual std::string LastReleaseText() = 0;   // text of record [count-1]
    // GetReleaseCount(1) + ReadReleaseRecords(buf, 1, count) (app area 0x439fbb / 0x439d7b), all records.
    virtual std::vector<ReleaseRecord> ReadRecords() { return {}; }
};

class CAboutDlg {
public:
    enum { IDD = 100, IDC_ICON = 1107, IDC_VERSION = 1101, IDC_SW2 = 1081, IDC_SW1 = 1080,
           IDC_LOG_BTN = 1083, IDC_DEB_BTN = 1082, IDC_DEB_STATUS = 1084, IDC_LOG_STATUS = 1066 };

    CAboutDlg(DlgGlobals& g, IAboutView& view, IReleaseInfo& rel);
    static std::vector<int> DdxControls();
    int OnInitDialog();
    // Returns 1 if handled (the message is eaten), 0 if CDialog::PreTranslateMessage should run.
    int PreTranslateMessage(int message, int x, int y);
    void OnDeb();
    void OnLog();
    void OnOK();

private:
    static bool InRect(const DlgRect& r, int x, int y);
    void ShowSwitchPanel(const char* debOn, const char* debOff, const char* logOpen, const char* logClose);
    DlgGlobals& m_g;
    IAboutView& m_view;
    IReleaseInfo& m_rel;
};

// ============================================================================================
// CConfigDlg (IDD 131)
// ============================================================================================

// Globals 0x45f7f0..0x45f80c: saved (registry) and current selections.
struct ConfigGlobals {
    int ecsPortSaved = 0;   // 0x45f80c
    int sgNameSaved = 0;    // 0x45f808
    int sgPortSaved = 0;    // 0x45f804
    int sgIsaCur = 0;       // 0x45f7f0 (the only ISA value; written on selection and to SG_ISANO)
    int ecsPortCur = 0;     // 0x45f7fc
    int sgNameCur = 0;      // 0x45f7f8
    int sgPortCur = 0;      // 0x45f7f4
    int sgIsaSaved = 0;     // 0x45f800 (copied from 0x45f7f0 at init, used for the combo text)
};

class IConfigView : public IDlgView {
public:
    virtual void ComboReset(int id) = 0;                       // CComboBox::ResetContent (0x406f30)
    virtual void ComboAdd(int id, const std::string& s) = 0;   // InsertString(-1, s) (0x406f00)
    virtual int  ComboGetSel(int id) = 0;                      // GetCurSel (0x406ed0)
    virtual void BeginWaitCursor() {}
    virtual void EndWaitCursor() {}
};

// What OnOK needs from other areas.
class IConfigOps {
public:
    virtual ~IConfigOps() = default;
    virtual void SgReopen(int sgName, int sgPort, int sgIsa) = 0;  // SgClose, SetSgName/Port/IsaNo, SgOpen, SgInit
    virtual void ReopenEcsPort(int port) = 0;                      // CWINDASDoc 0x445308
};

class CConfigDlg {
public:
    enum { IDD = 131, IDC_SG_NAME = 1001, IDC_SG_PORT = 1002, IDC_SG_ISANO = 1003, IDC_ECS_PORT = 1000 };
    static const char* const kEcsPorts[10];   // 0x45f810
    static const char* const kSgNames[15];    // 0x45f888
    static const char* const kSgPorts[10];    // 0x45f860
    static const char* const kSgIsa[10];      // 0x45f838

    CConfigDlg(DlgGlobals& g, ConfigGlobals& cfg, IConfigView& view, IConfigOps& ops);
    static std::vector<int> DdxControls();
    int OnInitDialog();
    void OnSelchangeEcsPort();
    void OnSelchangeSgName();
    void OnSelchangeSgPort();
    void OnSelchangeSgIsaNo();
    void OnOK();
    void OnCancel();

private:
    void EnableForSgType(int type, bool hasCase10);
    DlgGlobals& m_g;
    ConfigGlobals& m_c;
    IConfigView& m_view;
    IConfigOps& m_ops;
};

// ============================================================================================
// CExpertDlg (IDD 143): preset timing table (5 registers per user mode) in a FlexGrid
// ============================================================================================

// Globals: table 0x45f940 int[5][30] (stride 0x78), selected mode 0x45fb98 (-1 = none).
// Also 0x45f934 / 0x45f938 grid row / col of the last key event, 0x45f93c the key code (short), 0x459b24 the
// Sync press counter (starts at -1, never read).
struct ExpertGlobals {
    int table[5][30] = {};
    int selMode = -1;
    int keyRow = 0;          // 0x45f934
    int keyCol = 0;          // 0x45f938
    short keyCode = 0;       // 0x45f93c
    int syncCount = -1;      // 0x459b24
};

class IExpertView : public IDlgView {
public:
    // CMSFlexGrid wrapper calls (InvokeHelper dispids: Row 10, Col 11, Text 0, Rows 4, ColWidth 0x39,
    // RowHeight 0x3a).
    virtual void GridSetRow(int row) = 0;
    virtual int  GridGetRow() = 0;
    virtual void GridSetCol(int col) = 0;
    virtual void GridSetText(const std::string& s) = 0;
    virtual void GridSetRows(int n) = 0;
    virtual void GridSetColWidth(int col, int w) = 0;
    virtual void GridSetRowHeight(int row, int h) = 0;
    // Further wrappers used by OnReleaseVer / the key handlers / OnSync (defaulted so existing views build).
    virtual void GridSetCellAlignment(int a) { (void)a; }   // 0x429371 (dispid 0x28)
    virtual int  GridGetCol() { return 0; }                  // 0x4285de
    virtual std::string GridGetText() { return {}; }         // 0x4286d4
    virtual void GridSetRowSel(int row) { (void)row; }       // 0x428658
    virtual void BeginWaitCursor() {}
    virtual void EndWaitCursor() {}
    virtual void RunViewerDlg() = 0;          // CViewerDlg DoModal (0x40ef59)
    virtual void RunDownloadTimingDlg() = 0;  // CDownloadTimingDlg DoModal (0x40efcc)
};

class CExpertDlg {
public:
    enum { IDD = 143, IDC_MODE = 1099, IDC_GRID = 1089 };
    static const int kEditButtons[9];   // DDX 1098,1095,1093,1092,1096,1094,1091,1090,1097

    CExpertDlg(DlgGlobals& g, ExpertGlobals& ex, IExpertView& view, int ecsType, IReleaseInfo* rel = nullptr);
    static std::vector<int> DdxControls();
    int OnInitDialog();
    void OnOK();
    void OnViewer();
    void OnDownTiming();
    void OnTimingEdit();
    void OnClickGrid();
    void OnRead();
    void OnWrite();
    void OnReleaseVer();
    void OnKeyDownGrid(short* key, short shift);
    void OnKeyPressGrid(short* key);
    void OnHPlus();
    void OnHMinus();
    void OnVPlus();
    void OnVMinus();
    void OnHPolarity();
    void OnVPolarity();
    void OnSync();
    void HideTimingEdit();
    void ShowTimingEdit();
    void ShowGrid();

private:
    std::string CellText(int i, int value) const;
    void SelectRow(int row);
    void StepSelected(int reg, int delta);
    void TogglePolarity(int reg);
    bool KeyCellOk();
    DlgGlobals& m_g;
    ExpertGlobals& m_x;
    IExpertView& m_view;
    int m_ecsType;
    IReleaseInfo* m_rel;
};

} // namespace windas
