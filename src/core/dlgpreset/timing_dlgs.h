// Timing download / UMT init / DCNV point dialogs:
//   CDownloadTimingDlg (dialog 144, "Download Timing Data"; from CExpertDlg::OnDownTiming 0x40efcc)
//   CUmtInitDlg        (dialog 111, "UMT INIT"; File > UMT Init 0x41d975)
//   CDcnvPointDlg      (dialog 153, "Dcnv Adjustment Point"; a member of CStepDlg)
#pragma once
#include "dlgpreset/preset_dlg_common.h"
#include <functional>
#include <string>

namespace windas {

// ---------------------------------------------------------------------------------------------
// CDownloadTimingDlg

enum DownloadTimingDlgCtl : int {
    IDC_DT_LIST     = 0x40e,   // LISTBOX log (1038)
    IDC_DT_GO       = 0x40f,   // "Go" (1039)
    IDC_DT_DISPLAY  = 0x410,   // "Display Data" (1040)
    IDC_DT_PROGRESS = 0x43e,   // progress bar (1086)
};

class IDownloadTimingDlgView : public IPresetDlgView, public IListView {
public:
    virtual void SetProgressRange(int id, int lo, int hi) = 0;   // CProgressCtrl::SetRange
};

class CDownloadTimingDlg {
public:
    // Original: 0x40ae80 CDownloadTimingDlg::CDownloadTimingDlg
    CDownloadTimingDlg(const PresetDlgEnv& env, IDownloadTimingDlgView& view);
    // Original: 0x40b720 CDownloadTimingDlg::~CDownloadTimingDlg
    ~CDownloadTimingDlg();
    // Original: 0x40af97 CDownloadTimingDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x40af8d CDownloadTimingDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x40af18 CDownloadTimingDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x40afa7 CDownloadTimingDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x40b5a6 CDownloadTimingDlg::OnGo
    // Calls DownloadPresetTimings 0x40b074 (rebuilt in app/monitor_ops.cpp; reached through the host).
    void OnGo();
    // Original: 0x40b5b9 CDownloadTimingDlg::OnDisplayData
    void OnDisplayData();
    // Original: 0x40b603 CDownloadTimingDlg::OnOK
    void OnOK();

    int DisplayFlag() const { return m_displayFlag; }

private:
    PresetDlgEnv m_env;
    IDownloadTimingDlgView& m_view;
    int m_displayFlag = 0;   // 0x460548 (the same global CLoadDataDlg / CSaveDataDlg use)
};

// ---------------------------------------------------------------------------------------------
// CUmtInitDlg

enum UmtInitCtl : int {
    IDC_UMT_GO       = 0x81,    // "Go" (129)
    IDC_UMT_PROGRESS = 0x457,   // progress bar (1111)
};

class IUmtInitView : public IPresetDlgView {
public:
    virtual void SetProgressPos(int id, int pos) = 0;   // CProgressCtrl::SetPos
};

class CUmtInitDlg {
public:
    // Original: 0x43fec0 CUmtInitDlg::CUmtInitDlg
    CUmtInitDlg(const PresetDlgEnv& env, IUmtInitView& view);
    // Original: 0x41da60 CUmtInitDlg::~CUmtInitDlg
    ~CUmtInitDlg();
    // Original: 0x43ff80 CUmtInitDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x43ff76 CUmtInitDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x43ff31 CUmtInitDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x43ff90 CUmtInitDlg::OnGo
    void OnGo();

private:
    PresetDlgEnv m_env;
    IUmtInitView& m_view;
};

// ---------------------------------------------------------------------------------------------
// CDcnvPointDlg

enum DcnvPointCtl : int {
    IDC_DCNV_SAVE  = 0x402,   // "Save" (WM_COMMAND 1026)
    IDC_DCNV_JUMP  = 0x403,
    IDC_DCNV_CLEAR = 0x404,
    IDC_DCNV_GRID  = 0x44e,   // MSFlexGrid (event Click, DISPID -600)
};

class IDcnvPointView : public IPresetDlgView, public IFlexGridView {
public:
    virtual void MoveWindow(int x, int y, int w, int h, bool repaint) = 0;   // CWnd::MoveWindow
    // SendMessage(stepDlg (0x4604f4), WM_USER + 0x64, 0, 0): tells the owning CStepDlg a point was
    // clicked; it reads ClickRow()/ClickCol()/ColsMinus1().
    virtual void NotifyStepDialog(unsigned message) = 0;
};

// State the original keeps in globals and shares with CStepDlg (prc area).
struct DcnvShared {
    short cols = 3;          // 0x45bab4 (initial 3; set by the procedure step)
    short rows = 3;          // 0x45bab6 (initial 3)
    short saveReg = 0;       // 0x46050c register written by Save
    int clickRow = 0;        // 0x4604f0
    int clickCol = 0;        // 0x4604ec
    int colsMinus1 = 0;      // 0x4604e8
};

class CDcnvPointDlg {
public:
    // Original: 0x40a630 CDcnvPointDlg::CDcnvPointDlg
    CDcnvPointDlg(const PresetDlgEnv& env, IDcnvPointView& view, DcnvShared& shared);
    // Original: 0x40ad70 CDcnvPointDlg::~CDcnvPointDlg
    ~CDcnvPointDlg();
    // Original: 0x40a753 CDcnvPointDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x40a749 CDcnvPointDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x40ac5a CDcnvPointDlg::GetEventSinkMap
    static const PresetMsgMap* GetEventSinkMap();
    // Original: 0x40ac50 CDcnvPointDlg::_GetBaseEventSinkMap
    static const char* _GetBaseEventSinkMap();
    // Original: 0x40a6d4 CDcnvPointDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x40a763 CDcnvPointDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x40a7c8 CDcnvPointDlg::DrawGrid
    int DrawGrid();
    // Original: 0x40aa6e CDcnvPointDlg::MarkPoint
    void MarkPoint(short col, short row);
    // Original: 0x40ab9a CDcnvPointDlg::OnSave
    void OnSave();
    // Original: 0x40ac6a CDcnvPointDlg::OnClickGrid
    void OnClickGrid();

    short CellW() const { return m_cellW; }
    short CellH() const { return m_cellH; }

private:
    PresetDlgEnv m_env;
    IDcnvPointView& m_view;
    DcnvShared& m_sh;
    short m_cellW = 0;     // this+0x60
    short m_cellH = 0;     // this+0x62
    short m_markCol = 0;   // this+0x168
    short m_markRow = 0;   // this+0x16a
};

} // namespace windas
