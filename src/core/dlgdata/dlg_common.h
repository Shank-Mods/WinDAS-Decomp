// Shared pieces of the data and service dialogs (Load/Save/MPU/Viewer/Expert/Maintenance/Failure/
// About/Config/Model Sel/Procedure Select).
//
// Every dialog is split into a portable logic class (holds the state and behaviour, tagged with the
// original handler addresses) and an I<Name>View interface (what the dialog shows or asks). The MFC
// shell, written later, implements the view and forwards every message to the logic class.
//
// The original dialogs reach the rest of the program through globals (g_pEcs, the chs/std/mdl
// blocks, g_bDebug ...) and through the stack helper CGlobals (MonitorEnterService ...). Here they are
// passed in explicitly: DlgGlobals holds the globals, IMonitorOps the CGlobals helpers that belong to
// another area (they are implemented by the app layer).
#pragma once
#include "common/settings.h"
#include "common/types.h"
#include "dlgdata/ctl_color.h"
#include <cstdarg>
#include <functional>
#include <string>
#include <vector>

namespace windas {

class CEcsBus;
class CStdData;
class CChsData;
class CMdlData;
class CSgCtrl;

// MFC constants the dialogs use, with their Win32 values.
enum : int {
    kIDOK = 1, kIDCANCEL = 2, kIDYES = 6, kIDNO = 7,
    kMB_OK = 0, kMB_YESNO = 4,
    kSW_HIDE = 0, kSW_SHOW = 5,
    kCTLCOLOR_MSGBOX = 0, kCTLCOLOR_EDIT = 1, kCTLCOLOR_LISTBOX = 2, kCTLCOLOR_BTN = 3,
    kCTLCOLOR_DLG = 4, kCTLCOLOR_SCROLLBAR = 5, kCTLCOLOR_STATIC = 6,
    kWM_RBUTTONDOWN = 0x204, kWM_KEYDOWN = 0x100,
    kWM_COMMAND = 0x111, kWM_CTLCOLOR = 0x19,
    kBN_CLICKED = 0, kCBN_SELCHANGE = 1, kLBN_DBLCLK = 2,
    kAfxSig_vv = 0xc, kAfxSig_hDWw = 0x4,
    kVK_TAB = 9, kVK_RETURN = 0xd, kVK_ESCAPE = 0x1b, kVK_PRIOR = 0x21, kVK_NEXT = 0x22, kVK_END = 0x23,
    kVK_HOME = 0x24, kVK_UP = 0x26, kVK_DOWN = 0x28, kVK_BACK = 8,
    kDISPID_CLICK = -600, kDISPID_DBLCLICK = -601, kDISPID_KEYDOWN = -602, kDISPID_KEYPRESS = -603,
};

// Static form of an AFX_MSGMAP_ENTRY (nMessage, nCode, nID, nLastID, nSig, handler address) and of the
// AFX_MSGMAP {base map, entries}; the entry list ends with an all-zero entry. GetMessageMap returns it.
struct DlgMsgMapEntry {
    unsigned message, code, id, lastId, sig;
    DWORD handler;          // original address of the handler
    const char* name;
};
struct DlgMsgMap {
    const char* baseMap;    // "CDialog" (the _GetBaseMessageMap target)
    const DlgMsgMapEntry* entries;
};
// AFX_EVENTSINKMAP_ENTRY of the FlexGrid dialogs (control id, DISPID, VTS_ params, handler).
struct DlgEventSinkEntry {
    int ctrlId;
    long dispId;
    const char* params;     // "" = VTS_NONE, "VTS_PI2 VTS_I2" ...
    DWORD handler;
    const char* name;
};
struct DlgEventSinkMap {
    const char* baseMap;    // "CDialog"
    const DlgEventSinkEntry* entries;   // ends with ctrlId 0
};


// The CGlobals helpers the dialogs call (stack object CGlobals 0x43d912; the methods use the globals,
// not the object). They live in the app area; the dialogs only need to call them in the right place.
class IMonitorOps {
public:
    virtual ~IMonitorOps() = default;
    virtual void MonitorEnterService() = 0;   // 0x43dab2 (sets g_bEcsLinkFailed on failure)
    virtual void MonitorExitService() = 0;    // 0x43ded7
    virtual void RunStdSequenceA() = 0;       // 0x43e540
    virtual void RunStdSequenceB() = 0;       // 0x43e69b
    virtual void MonitorPowerOn() = 0;        // 0x43e21d (name: guess which is on and which off)
    virtual void MonitorPowerOff() = 0;       // 0x43e299
    // The same calls when the caller uses the result (CMaintenanceDlg::OnPower: 1 = done). Default: 1.
    virtual int MonitorPowerOnResult() { MonitorPowerOn(); return 1; }
    virtual int MonitorPowerOffResult() { MonitorPowerOff(); return 1; }
};

// What CFailureDlg / CMaintenanceDlg::OnInitDialog do when the SG type is 8 (MANUAL): select the model's
// default PRE timing, load it into the SG timing block, set the block's mode number to 0xC9 and output it,
// then show CManualSgDlg so the operator can set the generator by hand. These live in the sg / app /
// dlgpreset areas; the dialogs only call them in this order.
class IServiceSgOps {
public:
    virtual ~IServiceSgOps() = default;
    virtual short GetSgType() = 0;                     // CSgCtrl::GetSgType 0x43eb6b
    virtual void ModelSelectTiming(short timingNo) = 0;// CModel::SelectTiming(g_pMdl, n) 0x420190
    virtual void SgLoadTimingFromModel() = 0;          // 0x43e95b
    virtual void SgSetTimingModeNo(int modeNo) = 0;    // *(int*)(SgGetTiming() + 0x20) = modeNo (0x43ebfa)
    virtual void SgOutput() = 0;                       // 0x43efa8
    virtual void RunManualSgDlg() = 0;                 // CManualSgDlg(parent) DoModal
};

// Globals of the original that these dialogs read or write. Addresses as in NAMES.md / map.md.
struct DlgGlobals {
    CEcsBus*  ecs = nullptr;            // 0x460690 g_pEcs (CEcsMonitor)
    CStdData* std = nullptr;            // 0x460688 g_pStd (block 0x460660)
    CChsData* chs = nullptr;            // 0x460684 g_pChs (block 0x460674)
    CMdlData* mdl = nullptr;            // 0x460680 g_pMdl
    CSgCtrl*  sg = nullptr;             // CSgCtrl (stack object in the original)
    ISettingsStore* settings = nullptr; // CWinApp::GetProfile*/WriteProfile*
    IMonitorOps* monitor = nullptr;     // CGlobals helpers
    std::function<void(int ms)> sleepMs;// Win32 Sleep (tests record it)

    std::string modelName;              // 0x46065c g_strModelName
    std::string mdlFile;                // 0x460658 g_strMdlFile
    short bDebug = 0;                   // 0x460696 g_bDebug
    short bExpert = 0;                  // 0x460694 g_bExpert
    short bEcsLinkFailed = 0;           // 0x460698 g_bEcsLinkFailed
    short stateFlag46058e = 0;          // 0x46058e gUnrelatedStateFlag (Failure dialog skips Enter/ExitService if set)
    int   aboutSwitchBits = 0;          // 0x4607a4 g_aboutSwitchBits

    // Shared by CLoadDataDlg / CSaveDataDlg / CMpuDlg (one set of globals in the original). The two
    // CStrings are globals of SaveDataDlg.cpp with one VC6 static-init quartet for both:
    // Original: 0x43ab80 (compiler-generated: $E1 _StaticInit_g_strDataFile = $E2 + $E3)
    // Original: 0x43ab8f (compiler-generated: $E2 _StaticCtor_g_strDataFile = CString(0x460560), CString(0x46055c))
    // Original: 0x43aba8 (compiler-generated: $E3 _StaticAtexit_g_strDataFile = atexit($E4))
    // Original: 0x43abba (compiler-generated: $E4 _StaticDtor_g_strDataFile = ~CString x 2)
    std::string dataFilePath;           // 0x46055c full path picked in the file dialog
    std::string dataFileName;           // 0x460560 file name only
    int logShown = 0;                   // 0x460548 "Display Data" toggle state
    int blockCount = 0;                 // 0x460558 std block count (CStdData::GetCount)
    int regCount = 0;                   // 0x460554 registers in the current std block
    int rowCount = 0;                   // 0x460550 rows of the current std block
    int groupCount = 0;                 // 0x46054c CEcsBus::GetGroupCount

    void Sleep(int ms) const { if (sleepMs) sleepMs(ms); }
};

// What every dialog view can do (CWnd calls on child controls, by control ID, and the dialog itself).
class IDlgView {
public:
    virtual ~IDlgView() = default;
    virtual void ShowControl(int id, int nCmdShow) = 0;              // CWnd::ShowWindow
    virtual void EnableControl(int id, bool enable) = 0;             // CWnd::EnableWindow
    virtual void SetControlText(int id, const std::string& text) = 0;// CWnd::SetWindowText
    virtual int  MessageBox(const std::string& text, int type) = 0;  // AfxMessageBox(text, type, 0)
    virtual void EndDialog(int result) = 0;                          // CDialog::OnOK / OnCancel
};

// A dialog's list box used as a log (LogList_Add 0x408760 = AddString/InsertString(-1), 0x408790 =
// ResetContent).
class ILogListView {
public:
    virtual ~ILogListView() = default;
    virtual void LogAdd(int listId, const std::string& text) = 0;
    virtual void LogReset(int listId) = 0;
};

// Progress bar (CProgressCtrl::SetRange 0x40b800 / SetPos 0x40b840).
class IProgressView {
public:
    virtual ~IProgressView() = default;
    virtual void SetProgressRange(int id, int lo, int hi) = 0;
    virtual void SetProgressPos(int id, int pos) = 0;
};

// CFileDialog (MFC ord 355 ctor + DoModal). Result: IDOK with the names, or IDCANCEL.
struct FileDialogRequest {
    bool open = true;           // TRUE = Open, FALSE = Save As
    std::string defExt;         // "*.dat"
    unsigned flags = 0;         // OFN_* flags as the original passes them
    std::string filter;         // "FILE(*.dat)|*.dat|ALL FILES|*.*||"
    std::string initialDir;     // m_ofn.lpstrInitialDir
    std::string title;          // m_ofn.lpstrTitle
};
struct FileDialogResult {
    int result = kIDCANCEL;
    std::string fileName;       // GetFileName
    std::string pathName;       // GetPathName
};
class IFileDialogView {
public:
    virtual ~IFileDialogView() = default;
    virtual FileDialogResult RunFileDialog(const FileDialogRequest& req) = 0;
};

// OnCtlColor decisions: CtlColorResult, dlgdata/ctl_color.h (shared with dlgpreset). UNSURE: the CDC
// vtable +0x38 call with 0 in the list-box branches is taken as SetTextColor(0) (black).

// The file the Load/Save/Viewer dialogs use (a CFile member at dlg+0x1a0). Mirrors CFile:
// Open(path, mode) returns 0 on failure, Read returns the byte count, Write writes everything.
class IDlgFile {
public:
    virtual ~IDlgFile() = default;
    enum : unsigned { modeRead = 0, modeWrite = 1, shareDenyWrite = 0x20, modeCreate = 0x1000 };
    virtual int Open(const std::string& path, unsigned mode) = 0;
    virtual unsigned Read(void* buf, unsigned n) = 0;
    virtual void Write(const void* buf, unsigned n) = 0;
    virtual void Close() = 0;
    virtual bool IsOpen() const = 0;
};

// IDlgFile over <cstdio>, for the real program.
class StdioDlgFile : public IDlgFile {
public:
    ~StdioDlgFile() override;
    int Open(const std::string& path, unsigned mode) override;
    unsigned Read(void* buf, unsigned n) override;
    void Write(const void* buf, unsigned n) override;
    void Close() override;
    bool IsOpen() const override { return m_fp != nullptr; }
private:
    void* m_fp = nullptr;   // FILE*
};

// IDlgFile in memory, for tests and previews. Open for write truncates `data`; open for read reads it.
class MemoryDlgFile : public IDlgFile {
public:
    Bytes data;
    std::string openedPath;
    bool failOpen = false;
    int Open(const std::string& path, unsigned mode) override;
    unsigned Read(void* buf, unsigned n) override;
    void Write(const void* buf, unsigned n) override;
    void Close() override { m_open = false; ++closeCount; }
    bool IsOpen() const override { return m_open; }
    int closeCount = 0;
private:
    bool m_open = false;
    std::size_t m_pos = 0;
};

// The three-case OnCtlColor of most dialogs (DLG / LISTBOX with black text / STATIC, all transparent).
CtlColorResult DlgCtlColor3(int nCtlColor, DWORD dlgBrush, DWORD listBrush, DWORD staticBrush);

// CString::Format / sprintf into a std::string (printf semantics, as MSVCRT).
std::string StrFormat(const char* fmt, ...);

// strcpy of src into a fixed buffer of `size` bytes, as the original's strcpy into a stack buffer,
// but bounded (DEVIATION where noted by the callers: the original has no bound).
void BoundedStrcpy(char* dst, std::size_t size, const std::string& src);

} // namespace windas
