// CMpuDlg (IDD 138, "MPU": write the model's MPU default data to the monitor) and CViewerDlg (IDD 140,
// shows the contents of a backup .dat file block by block). Logic classes + views; see dlg_common.h.
// Ground truth: decomp/raw 0x425f70..0x428220 (MpuWriteDefaults 0x4264ea, MpuWriteBlock 0x427230..),
// 0x442060..0x443d00 and the disassembly (format strings and arguments).
#pragma once
#include "dlgdata/dlg_common.h"
#include <string>
#include <vector>

namespace windas {

struct StdMpuBlock;

// ============================================================================================
// CMpuDlg
// ============================================================================================
class IMpuView : public IDlgView, public ILogListView, public IProgressView {};

class CMpuDlg {
public:
    enum { IDD = 138, IDC_GO = 1039, IDC_DISPLAY = 1040, IDC_PROGRESS = 1045, IDC_LIST = 1038 };
    // Brushes (globals 0x460580/7c/78/74/70/6c).
    static const DWORD kBrushDlg = 0xb4f0dc, kBrush7c = 0xdcb4f0, kBrush78 = 0xdcb4f0, kBrush74 = 0xdcb4f0,
                       kBrushList = 0xb4ffff, kBrushStatic = 0xffffc8;

    // Original: 0x425f70 CMpuDlg::CMpuDlg
    CMpuDlg(DlgGlobals& g, IMpuView& view);
    // Original: 0x42618c CMpuDlg::~CMpuDlg
    // Original: 0x428220 (scalar deleting destructor, vtable slot 1)
    ~CMpuDlg();
    // Original: 0x42632d CMpuDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x4263ac CMpuDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x4263a2 CMpuDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();

    int OnInitDialog();
    void OnGo();
    void OnDisplayData();
    void OnOK();
    CtlColorResult OnCtlColor(int nCtlColor) const;

    // The write itself (free functions in the original that log into this dialog's list; this = ECX).
    int MpuWriteDefaults();
    void MpuWriteBlock(short blk, int page, int mode);
    void MpuWriteBlockType2(short blk, int page);
    void MpuWriteBlockType3(short blk, int mode);
    void MpuWriteBlockType4(short blk, int mode);

private:
    void Log(const std::string& s);
    std::vector<WORD> Handles(const StdMpuBlock& b) const;
    short MpuData(int page, int k) const;
    short MpuMode(int mode, int row, int k) const;
    void SelectRow(int row);
    DlgGlobals& m_g;
    IMpuView& m_view;
};

// ============================================================================================
// CViewerDlg
// ============================================================================================
class IViewerView : public IDlgView, public ILogListView, public IFileDialogView {
public:
    virtual int ListGetCurSel(int id) = 0;   // CListBox::GetCurSel (0x408700)
};

// Globals 0x4606d8 (the "model differs" question was answered Yes this session) and 0x4606dc (selected
// line of the block list).
struct ViewerGlobals {
    int modelAsked = 0;   // 0x4606d8
    int selLine = 0;      // 0x4606dc
};

class CViewerDlg {
public:
    enum { IDD = 140, IDC_BLOCKS = 1057, IDC_DATA = 1058, IDC_FILENAME = 1059 };
    static const DWORD kBrushDlg = 0xb4b4c8, kBrush7c = 0xdcb4f0, kBrush78 = 0xdcb4f0, kBrush74 = 0xdcb4f0,
                       kBrushList = 0xb4ffff, kBrushStatic = 0xffffc8;

    // Original: 0x442060 CViewerDlg::CViewerDlg
    CViewerDlg(DlgGlobals& g, ViewerGlobals& vg, IViewerView& view, IDlgFile& file);
    // Original: 0x44227c CViewerDlg::~CViewerDlg
    // Original: 0x443d00 (scalar deleting destructor, vtable slot 1)
    ~CViewerDlg();
    // Original: 0x44241d CViewerDlg::DoDataExchange
    static std::vector<int> DdxControls();
    // Original: 0x442484 CViewerDlg::GetMessageMap
    static const DlgMsgMap* GetMessageMap();
    // Original: 0x44247a CViewerDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();

    int OnInitDialog();
    void OnDblclkList();
    void OnCancel();
    CtlColorResult OnCtlColor(int nCtlColor) const;
    int ViewFile();
    void ViewBlock(short blk);
    void ViewBlockType1(short blk);
    void ViewBlockType3(short blk);

private:
    void Log(const std::string& s);
    bool Read(char* buf, unsigned n);
    DlgGlobals& m_g;
    ViewerGlobals& m_vg;
    IViewerView& m_view;
    IDlgFile& m_file;
};

} // namespace windas
