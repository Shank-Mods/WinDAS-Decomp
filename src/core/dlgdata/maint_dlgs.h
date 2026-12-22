// CFailureDlg (failure log), CMaintenanceDlg (Monitor/Factory ID, Degauss, Aging, Power), CPasswordDlg and
// CEtiDlg (the About box's hidden elapsed-time display). Logic classes + views; see dlg_common.h.
// Ground truth: decomp/raw 0x4186c0..0x419040, 0x420510..0x421580, 0x42a4e0..0x42a690, 0x40eb10..0x40ec30
// and the disassembly (format strings, control IDs).
#pragma once
#include "dlgdata/dlg_common.h"
#include <string>
#include <vector>

namespace windas {

// ============================================================================================
// CFailureDlg (IDD 132): reads the chassis failure-status registers (chs+0x2b8) and lists every named bit
// as "Error" / "Normal"; Refresh clears them, power-cycles the monitor and reads again.
// ============================================================================================
class IFailureView : public IDlgView, public ILogListView {
public:
    virtual void BeginWaitCursor() {}
    virtual void EndWaitCursor() {}
};

class CFailureDlg {
public:
    enum { IDD = 132, IDC_TITLE = 1073, IDC_LIST = 1035, IDC_REFRESH = 1049 };
    // Brushes created by the ctor (globals 0x460580/7c/78/74/70/6c), COLORREF 0x00BBGGRR.
    static const DWORD kBrushDlg = 0x96f0f0, kBrush7c = 0x9696f0, kBrush78 = 0xdcb4f0, kBrushEdit = 0xb4ffc8,
                       kBrushList = 0xf0f0c8, kBrushStatic = 0x96f0f0;

    // Original: 0x4186c0 CFailureDlg::CFailureDlg
    CFailureDlg(DlgGlobals& g, IFailureView& view, IServiceSgOps& sg);
    // Original: 0x4188ca CFailureDlg::~CFailureDlg
    // Original: 0x419040 (scalar deleting destructor, vtable slot 1)
    ~CFailureDlg();
    // Original: 0x418a59 CFailureDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x418aa8 CFailureDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x418a9e CFailureDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();

    int OnInitDialog();
    void ReadFailures();
    void ClearFailures();
    void OnRefresh();
    void OnOK();
    CtlColorResult OnCtlColor(int nCtlColor) const;
    int PreTranslateMessage(int message, int wParam);

private:
    DlgGlobals& m_g;
    IFailureView& m_view;
    IServiceSgOps& m_sg;
};

// Shared steps of the two OnInitDialogs: the MANUAL SG preparation.
void ManualSgPrepare(DlgGlobals& g, IServiceSgOps& sg);

// ============================================================================================
// CMaintenanceDlg (IDD 134)
// ============================================================================================
// Globals 0x45fe64 (power state) and 0x45fe60 (aging state, the last value read from the aging register).
struct MaintGlobals {
    unsigned powerState = 0;   // 0x45fe64
    unsigned agingState = 0;   // 0x45fe60
};

class IMaintenanceView : public IDlgView {
public:
    virtual void BeginWaitCursor() {}
    virtual void EndWaitCursor() {}
    // while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) {} (key presses typed while busy)
    virtual void FlushKeyMessages() {}
};

class CMaintenanceDlg {
public:
    enum { IDD = 134, IDC_1106 = 1106, IDC_FACTORY_ID = 1068, IDC_MONITOR_ID = 1067, IDC_AGING = 1034,
           IDC_DEGAUSS = 1033, IDC_POWER = 1035 };
    // Brushes 0x45fe7c/78/74/70/6c/68.
    static const DWORD kBrushDlg = 0xb48cc8, kBrushBtn = 0xdcdc64, kBrush74 = 0xdcb4f0, kBrush70 = 0xdcb4f0,
                       kBrush6c = 0xc8fac8, kBrushStatic = 0xf0dcc8;

    // Original: 0x420510 CMaintenanceDlg::CMaintenanceDlg
    CMaintenanceDlg(DlgGlobals& g, MaintGlobals& mg, IMaintenanceView& view, IServiceSgOps& sg);
    // Original: 0x420750 CMaintenanceDlg::~CMaintenanceDlg
    // Original: 0x421580 (scalar deleting destructor, vtable slot 1)
    ~CMaintenanceDlg();
    // Original: 0x420915 CMaintenanceDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x4209c3 CMaintenanceDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x4209b9 CMaintenanceDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();

    int OnInitDialog();
    void OnDegauss();
    void OnPower();
    void OnAging();
    void OnOK();
    CtlColorResult OnCtlColor(int nCtlColor) const;
    int PreTranslateMessage(int message, int wParam);

private:
    WORD Item(int byteOffset) const;
    // Write `value` to the aging register until it reads back `value` (3 tries); true on success.
    bool SetAging(unsigned value, unsigned& readBack);
    DlgGlobals& m_g;
    MaintGlobals& m_mg;
    IMaintenanceView& m_view;
    IServiceSgOps& m_sg;
};

// ============================================================================================
// CPasswordDlg (IDD 109): one edit field; OK with "GET_ETI" sets the ok flag (dlg+0x60).
// ============================================================================================
class IPasswordView : public IDlgView {
public:
    virtual std::string GetControlText(int id) = 0;   // CWnd::GetWindowText
};

class CPasswordDlg {
public:
    enum { IDD = 109, IDC_PASSWORD = 1108 };
    // Original: 0x42a4e0 CPasswordDlg::CPasswordDlg
    explicit CPasswordDlg(IPasswordView& view);
    // Original: 0x42a53f CPasswordDlg::~CPasswordDlg
    // Original: 0x42a690 (scalar deleting destructor, vtable slot 1)
    ~CPasswordDlg();
    // Original: 0x42a593 CPasswordDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x42a5cb CPasswordDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x42a5c1 CPasswordDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    void OnOK();
    void OnCancel();
    short ok() const { return m_ok; }

private:
    IPasswordView& m_view;
    short m_ok = 0;   // dlg+0x60. DEVIATION: the ctor leaves it uninitialised; OnOK sets it only on a match.
};

// ============================================================================================
// CEtiDlg (IDD 110): shows the elapsed time (hours, float at dlg+0x60) in static 1109.
// ============================================================================================
class CEtiDlg {
public:
    enum { IDD = 110, IDC_HOURS = 1109 };
    // Original: 0x40eb10 CEtiDlg::CEtiDlg
    explicit CEtiDlg(IDlgView& view);
    // Original: 0x40ec30 CEtiDlg::~CEtiDlg
    // Original: 0x40ec00 (scalar deleting destructor, vtable slot 1)
    ~CEtiDlg();
    // Original: 0x40eb6f CEtiDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x40eba7 CEtiDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x40eb9d CEtiDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    int OnInitDialog();
    float hours = 0.0f;   // dlg+0x60, set by the caller before DoModal (CAboutDlg::PreTranslateMessage)

private:
    IDlgView& m_view;
};

} // namespace windas
