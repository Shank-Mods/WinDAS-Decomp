// Shared pieces of the preset / timing / SG dialogs (dlgpreset area):
// CFactPresetDlg, CFactPresetSimpleDlg, CDownloadTimingDlg, CUmtInitDlg, CDcnvPointDlg,
// CContSgPatternDlg, CControlSgDlg, CManualSgDlg.
//
// Every dialog is split into a portable logic class (state + behaviour, tagged with the original
// handler addresses) and an I<Name>View interface (what the dialog shows or asks). The MFC shell,
// written later, implements the view and forwards messages to the logic class.
//
// The original dialogs reach the rest of the program through globals (g_pEcs, the chs/std/mdl blocks,
// g_ecsType, g_bDebug ...) and through helpers of other areas (CGlobals::MonitorEnterService, the
// MdlEnter/ExitSgMode pair, CModel::SelectTiming, DownloadPresetTimings). Here they are passed in:
// PresetDlgEnv holds the objects, IPresetHost the helpers (implemented by the app layer).
#pragma once
#include "common/types.h"
#include "dlgdata/ctl_color.h"
#include <string>
#include <vector>

namespace windas {

class CEcsBus;
class IRegisterIO;
class CMdlData;
class CChsData;
class CStdData;
class CSgCtrl;
struct SgState;
struct MdlBlock;
struct ChsBlock;

// MFC / Win32 constants the dialogs use, with their Win32 values.
enum : int {
    kIDOK = 1, kIDCANCEL = 2, kIDYES = 6,
    kMB_OK = 0, kMB_YESNO_ICONQUESTION = 0x24,
    kSW_HIDE = 0, kSW_SHOW = 5,
    kCTLCOLOR_MSGBOX = 0, kCTLCOLOR_EDIT = 1, kCTLCOLOR_LISTBOX = 2, kCTLCOLOR_BTN = 3,
    kCTLCOLOR_DLG = 4, kCTLCOLOR_SCROLLBAR = 5, kCTLCOLOR_STATIC = 6,
    kWM_KEYDOWN = 0x100, kWM_KEYUP = 0x101, kWM_CHAR = 0x102, kWM_SYSKEYUP = 0x105,
    kWM_COMMAND = 0x111, kWM_HSCROLL = 0x114, kWM_CTLCOLOR = 0x19,
    kWM_USER = 0x400,
    kSB_LINELEFT = 0, kSB_LINERIGHT = 1, kSB_PAGELEFT = 2, kSB_PAGERIGHT = 3,
    kSB_THUMBPOSITION = 4, kSB_THUMBTRACK = 5, kSB_ENDSCROLL = 8,
    kLBN_DBLCLK = 2,
    kVK_TAB = 9, kVK_RETURN = 0x0d, kVK_SHIFT = 0x10, kVK_ESCAPE = 0x1b,
    kVK_PRIOR = 0x21, kVK_NEXT = 0x22, kVK_END = 0x23, kVK_HOME = 0x24,
    kVK_UP = 0x26, kVK_DOWN = 0x28,
    kECS_ERR_LINE = 0x20000001,   // CEcsBus result the UMT Init loop checks ("Check RS232C line")
};

// Helpers of other areas that these dialogs call. The app layer implements them (app/monitor_ops.h has
// the rebuilt bodies); tests record the calls.
class IPresetHost {
public:
    virtual ~IPresetHost() = default;
    virtual void MonitorEnterService() = 0;        // 0x43dab2 (sets g_bEcsLinkFailed on failure)
    virtual void MonitorExitService() = 0;         // 0x43ded7
    virtual void MonitorPowerOn() = 0;             // 0x43e21d
    virtual void MonitorPowerOff() = 0;            // 0x43e299
    virtual void MonitorUmtOnOffA() = 0;           // 0x43e42c
    virtual void RunStdSequenceA() = 0;            // 0x43e540
    virtual void RunStdSequenceB() = 0;            // 0x43e69b
    virtual void MdlEnterSgMode(short which) = 0;  // 0x43f69b
    virtual void MdlExitSgMode(short which) = 0;   // 0x43f820
    virtual int  ModelSelectTiming(short timingNo) = 0;   // 0x420190 CModel::SelectTiming (on g_pMdl)
    // 0x40b074 DownloadPresetTimings (CDownloadTimingDlg method, rebuilt in app/monitor_ops.cpp with
    // its own view; the shell passes the dialog's controls to it).
    virtual int  DownloadPresetTimings() = 0;
    virtual void Sleep(int ms) = 0;                // Win32 Sleep
    virtual void AfxMessageBox(const std::string& text) = 0;   // AfxMessageBox(text, 0, 0) without a dialog view

    // Globals read by the dialogs.
    virtual int  EcsType() const = 0;              // 0x45f930 g_ecsType (EcsGetType): 2 = ECS2
    virtual bool EcsLinkFailed() const = 0;        // 0x460698 g_bEcsLinkFailed
    virtual bool UnrelatedStateFlag() const = 0;   // 0x46058e (skip MonitorEnter/ExitService when set)
    virtual bool DebugMode() const = 0;            // 0x460696 g_bDebug
    virtual std::string ModelName() const = 0;     // 0x46065c g_strModelName
};

// The global objects the dialogs use (all non-owning).
struct PresetDlgEnv {
    CEcsBus*     bus = nullptr;    // 0x460690 g_pEcs: register tables (names, groups, ranges)
    IRegisterIO* io = nullptr;     // 0x460690 g_pEcs: ReadReg / WriteReg
    CMdlData*    mdl = nullptr;    // 0x460680 g_pMdl (block 0x46067c)
    CChsData*    chs = nullptr;    // 0x460684 g_pChs (block 0x460674; items 0x46066c, timing 0x460670)
    CStdData*    std = nullptr;    // 0x460688 g_pStd (block 0x460660)
    CSgCtrl*     sg = nullptr;     // CSgCtrl (stack object in the original)
    SgState*     sgState = nullptr;// the SG globals CSgCtrl works on (0x4606d0 / 0x4606d4 flags)
    IPresetHost* host = nullptr;

    MdlBlock* Mdl() const;
    ChsBlock* Chs() const;
    // chs item table (DAT_0046066c) entry at byte offset `off` (the CHS_ITEM_* values are byte offsets).
    short Item(int off) const;
    // chs timing table (DAT_00460670): slider handle i (DAT_00460670 + 2 + i*2).
    short TimingHandle(int i) const;
    std::string RegName(int handle) const;     // CEcsBus::GetRegName (empty string if unknown)
};

// Things every dialog view can do (CWnd calls on child controls by ID, and on the dialog).
class IPresetDlgView {
public:
    virtual ~IPresetDlgView() = default;
    virtual void ShowControl(int id, int nCmdShow) = 0;                // CWnd::ShowWindow
    virtual void SetControlText(int id, const std::string& text) = 0;  // CWnd::SetWindowText
    virtual std::string GetControlText(int id) = 0;                    // CWnd::GetWindowText
    virtual void SetFocusControl(int id) = 0;                          // CWnd::SetFocus
    virtual int  GetFocusControl() = 0;                                // CWnd::GetFocus -> its ID (0 = none)
    virtual int  MessageBox(const std::string& text, int type) = 0;    // AfxMessageBox(text, type, 0)
    virtual void EndDialog(int result) = 0;                            // CDialog::OnOK (IDOK)
};

// List box calls (CListBox).
class IListView {
public:
    virtual ~IListView() = default;
    virtual void ListReset(int id) = 0;                          // ResetContent
    virtual void ListAdd(int id, const std::string& text) = 0;   // AddString / InsertString(-1)
    virtual int  ListGetCurSel(int id) = 0;                      // GetCurSel (-1 = none)
    virtual void ListSetCurSel(int id, int index) = 0;           // SetCurSel
};

// MSFlexGrid calls (CMSFlexGrid wrapper methods 0x4282f6 ...).
class IFlexGridView {
public:
    virtual ~IFlexGridView() = default;
    virtual void GridSetCols(int id, int n) = 0;
    virtual void GridSetRows(int id, int n) = 0;
    virtual void GridSetCol(int id, int c) = 0;
    virtual void GridSetRow(int id, int r) = 0;
    virtual void GridSetColWidth(int id, int col, int twips) = 0;
    virtual void GridSetRowHeight(int id, int row, int twips) = 0;
    virtual void GridSetCellAlignment(int id, int align) = 0;
    virtual void GridSetText(int id, const std::string& text) = 0;   // current cell
    virtual int  GridGetRow(int id) = 0;
    virtual int  GridGetCol(int id) = 0;
    virtual int  GridGetCols(int id) = 0;
};

// Result of an OnCtlColor handler: windas::CtlColorResult from dlgdata/ctl_color.h (one type for both
// dialog areas). custom = false: the CDialog::OnCtlColor result is returned unchanged; otherwise the brush
// colour (COLORREF 0x00bbggrr), SetBkMode(TRANSPARENT) and SetTextColor if the original sets them.
// MakeCtlColor(transparent, textColor or -1, brush) builds a custom one.

// Static form of an AFX_MSGMAP_ENTRY (nMessage, nCode, nID, nLastID, nSig, handler address).
struct PresetMsgMapEntry {
    unsigned message;
    unsigned code;
    unsigned id;
    unsigned lastId;
    unsigned sig;
    DWORD handler;      // original address of the handler
    const char* name;   // handler name
};
// A message map: base map name ("CDialog") and the entries, terminated by an all-zero entry.
struct PresetMsgMap {
    const char* baseMap;
    const PresetMsgMapEntry* entries;
};

// A control binding of DoDataExchange (DDX_Control(pDX, id, member)).
struct DdxBinding {
    int id;
    unsigned memberOffset;   // offset of the CWnd member in the original object
    const char* what;
};

// CString::Format equivalent.
std::string PFmt(const char* fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 1, 2)))
#endif
    ;

// Original: 0x413939 SignExtend8
// `if (v & 0x80) v = (v & 0x7f) - 0x80`. Identical copies: 0x416e60 (FactPresetSimpleDlg.cpp, below) and
// 0x43510b (prc/PrcButtonLabels.h).
int SignExtend8(int v);

// FactPresetSimpleDlg.cpp's own copy (0x416e60), used by CFactPresetSimpleDlg::ReadAllValues.
namespace fact_preset_simple {
int SignExtend8(int v);
}

} // namespace windas
