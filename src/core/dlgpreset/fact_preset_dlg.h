// CFactPresetDlg (dialog 133, "Factory Preset" with the timing list and 8 scroll bars) and
// CFactPresetSimpleDlg (dialog 108, the same without the timing list; used when SG = eVilla).
//
// Opened by CMainFrame::OnFactPreset 0x41cf98 (Adjustment > Fact_preset) and by F5 0x446525.
// The 8 fields are the slider registers of the chassis timing table (chs+0x16, DAT_00460670 + 2).
//
// DEVIATION: the original keeps the dialog state in globals shared by both classes (0x460590..0x4605d4,
// 0x45fbc0..0x45fbf4, 30 marker CStrings at 0x4605d8). Here every dialog object owns its copy.
#pragma once
#include "dlgpreset/preset_dlg_common.h"
#include <string>

namespace windas {

// Control IDs (dialog 133 / 108; docs/dump_rsrc.txt).
enum FactPresetCtl : int {
    IDC_FP_OK          = 1,       // DEFPUSHBUTTON "OK" (dialog 133)
    IDC_FPS_OK         = 2,       // DEFPUSHBUTTON "OK" (dialog 108; ID 2 = IDCANCEL)
    IDC_FP_TIMING_LIST = 0x3e9,   // LISTBOX (133 only)
    IDC_FP_SCROLL0     = 0x3ea,   // SCROLLBAR i = 0x3ea + i
    IDC_FP_EDIT0       = 0x3f2,   // EDIT i = 0x3f2 + 2*i
    IDC_FP_NAME0       = 0x3f3,   // STATIC register name i = 0x3f3 + 2*i
    IDC_FP_SAVE        = 0x402,   // "Save"
    IDC_FP_RESTORE     = 0x403,   // "Restore"
    IDC_FP_DISP_SIZE   = 0x404,   // display size of the timing (133)
    IDC_FP_SIG_NO      = 0x405,   // timing number (133)
    IDC_FP_HFREQ       = 0x406,   // H frequency read back (133)
    IDC_FP_VFREQ       = 0x407,   // V frequency read back (133)
    IDC_FP_MODE_NO     = 0x408,   // mode number the monitor reports (133)
    IDC_FP_MARKS       = 0x418,   // column of "*" marks beside the list (133)
    IDC_FP_MODEL       = 0x41b,   // model name (133)
    IDC_FP_SYNC        = 0x428,   // sync type read back (133)
    IDC_FP_SAVE_LBL    = 0x432,   // "Saved" style highlight label beside Save
    IDC_FP_RESTORE_LBL = 0x433,   // highlight label beside Restore
    IDC_FP_OK_LBL      = 0x434,   // highlight label beside OK
    IDC_FP_TIMING_LBL  = 0x436,   // " Timing" highlight label (133)
};

// Focus states (0x460592). CFactPresetDlg: 0 list, 1 fields, 9 Save, 10 Restore, 11 OK.
// CFactPresetSimpleDlg: 0 fields, 8 Save, 9 Restore, 10 OK (OnSave/OnRestore still store 9/10).

class IFactPresetView : public IPresetDlgView, public IListView {
public:
    virtual void SetCourierFont(int id) = 0;                      // CWnd::SetFont(the dialog's Courier font)
    virtual void SetScrollRange(int id, int min, int max) = 0;    // CScrollBar::SetScrollRange(min, max, TRUE)
    virtual void SetScrollPos(int id, int pos) = 0;               // CScrollBar::SetScrollPos(pos, TRUE)
    virtual int  GetScrollPos(int id) = 0;                        // CScrollBar::GetScrollPos
    virtual void BeginWaitCursor() = 0;
    virtual void EndWaitCursor() = 0;
    // `while (PeekMessage(&msg, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) ;` after Save / Restore.
    virtual void FlushKeyMessages() = 0;
    // CManualSgDlg dlg(this); dlg.DoModal(); (only when SG = MANUAL)
    virtual void DoModalManualSg() = 0;
};

class CFactPresetDlg {
public:
    // Original: 0x410b9f CFactPresetDlg::CFactPresetDlg
    // mode (this+0x60): 0 = PRE timings, else AVPRE timings. DEVIATION: F5 (0x446525) never sets it
    // (uninitialised heap/stack value); OnFactPreset 0x41cf98 sets 0. We default to 0.
    CFactPresetDlg(const PresetDlgEnv& env, IFactPresetView& view, int mode = 0);
    // Original: 0x41117e CFactPresetDlg::~CFactPresetDlg
    ~CFactPresetDlg();

    // Original: 0x411b29 CFactPresetDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x411b1f CFactPresetDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x41169c CFactPresetDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    // Message dispatch helpers for the shell: WM_COMMAND (id, notify code) through the message map.
    bool OnCommand(int id, int code);

    // Original: 0x411b39 CFactPresetDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x412295 CFactPresetDlg::OnDblclkTiming
    void OnDblclkTiming();
    // Original: 0x4122cb CFactPresetDlg::SelectTiming
    int SelectTiming();
    // Original: 0x41277f CFactPresetDlg::MoveTimingSelection
    void MoveTimingSelection(int dir);
    // Original: 0x41280f CFactPresetDlg::OnHScroll
    void OnHScroll(unsigned code, unsigned pos, int scrollBarId);
    // Original: 0x412a87 CFactPresetDlg::StepValue (step in m_step, 0x4605c4)
    int StepValue();
    // Original: 0x412d57 CFactPresetDlg::ApplyEditValue
    void ApplyEditValue();
    // Original: 0x41308b CFactPresetDlg::ReadAllValues
    void ReadAllValues();
    // Original: 0x413113 CFactPresetDlg::RefreshValues
    void RefreshValues();
    // Original: 0x4133da CFactPresetDlg::ShowSignalInfo
    void ShowSignalInfo();
    // Original: 0x4137c0 CFactPresetDlg::ShowTimingName
    void ShowTimingName(int n);
    // Original: 0x413962 CFactPresetDlg::OnChar
    // Only calls CWnd::Default(); returns true = "let the default window procedure handle it".
    bool OnChar(unsigned ch, unsigned repCnt, unsigned flags);
    // Original: 0x413983 CFactPresetDlg::OnCtlColor
    CtlColorResult OnCtlColor(int ctlId, int ctlType) const;
    // Original: 0x413c24 CFactPresetDlg::OnRestore
    void OnRestore();
    // Original: 0x413d98 CFactPresetDlg::OnSave
    void OnSave();
    // Original: 0x413e63 CFactPresetDlg::OnOK
    void OnOK();
    // Original: 0x413f47 CFactPresetDlg::NextField
    void NextField();
    // Original: 0x4145bc CFactPresetDlg::PreTranslateMessage
    // Returns 1 when the message was handled; 0 means CDialog::PreTranslateMessage should run
    // (the shell calls it; its result is what the original returns then).
    int PreTranslateMessage(unsigned message, unsigned wParam);

    // State, for the shell and tests.
    short Sel() const { return m_sel; }
    short State() const { return m_state; }
    int TimingIdx() const { return m_timingIdx; }
    int SelectedTiming() const { return m_selected; }
    int Modified() const { return m_modified; }
    short Value(int i) const { return m_values[i]; }
    short Min(int i) const { return m_min[i]; }
    short Max(int i) const { return m_max[i]; }
    short MonitorMode() const { return m_monitorMode; }
    const std::string& Mark(int i) const { return m_marks[i]; }
    void SetStep(short step) { m_step = step; }

private:
    std::string TimingName(int n) const;      // pre[n].name or avPre[n].name
    void SelectTimingByKey(int idx);          // digit keys: timingIdx = idx; SetCurSel; SelectTiming

    PresetDlgEnv m_env;
    IFactPresetView& m_view;
    int   m_mode = 0;             // this+0x60
    short m_sel = -1;             // 0x4605c8 selected field (-1 none)
    short m_state = 0;            // 0x460592 focus state
    short m_shift = 0;            // 0x460590 Shift held
    short m_step = 0;             // 0x4605c4 StepValue argument
    short m_newValue = 0;         // 0x4605c6
    short m_min[8] = {};          // 0x4605a4
    short m_max[8] = {};          // 0x4605b4
    short m_values[8] = {};       // 0x45fbc4
    int   m_timingIdx = -1;       // 0x4605cc list index chosen
    int   m_selected = -1;        // 0x4605d0 timing currently set
    int   m_modified = 0;         // 0x4605d4
    short m_monitorMode = 0;      // 0x45fbc0 mode number the monitor reports (+1)
    int   m_savingFromPrompt = 0; // 0x45fbf4
    std::string m_marks[30];      // 0x4605d8 "*" beside each timing that was selected
};

class CFactPresetSimpleDlg {
public:
    // Original: 0x415740 CFactPresetSimpleDlg::CFactPresetSimpleDlg
    CFactPresetSimpleDlg(const PresetDlgEnv& env, IFactPresetView& view);
    // Original: 0x415cb7 CFactPresetSimpleDlg::~CFactPresetSimpleDlg
    ~CFactPresetSimpleDlg();

    // Original: 0x41651d CFactPresetSimpleDlg::GetMessageMap
    static const PresetMsgMap* GetMessageMap();
    // Original: 0x416513 CFactPresetSimpleDlg::_GetBaseMessageMap
    static const char* _GetBaseMessageMap();
    // Original: 0x416165 CFactPresetSimpleDlg::DoDataExchange
    static const std::vector<DdxBinding>& DoDataExchange();

    bool OnCommand(int id, int code);

    // Original: 0x41652d CFactPresetSimpleDlg::OnInitDialog
    int OnInitDialog();
    // Original: 0x416aeb CFactPresetSimpleDlg::ReadAllValues
    void ReadAllValues();
    // Original: 0x416b79 CFactPresetSimpleDlg::RefreshValues
    void RefreshValues();
    // Original: 0x416e89 CFactPresetSimpleDlg::ApplyEditValue
    void ApplyEditValue();
    // Original: 0x4171c0 CFactPresetSimpleDlg::OnHScroll
    void OnHScroll(unsigned code, unsigned pos, int scrollBarId);
    // Original: 0x41741c CFactPresetSimpleDlg::StepValue
    int StepValue();
    // Original: 0x4176fb CFactPresetSimpleDlg::NextField
    void NextField();
    // Original: 0x417bc2 CFactPresetSimpleDlg::PreTranslateMessage
    int PreTranslateMessage(unsigned message, unsigned wParam);
    // Original: 0x41815a CFactPresetSimpleDlg::OnRestore
    void OnRestore();
    // Original: 0x4182a1 CFactPresetSimpleDlg::OnSave
    void OnSave();
    // Original: 0x418351 CFactPresetSimpleDlg::OnCtlColor
    CtlColorResult OnCtlColor(int ctlId, int ctlType) const;
    // Original: 0x418601 CFactPresetSimpleDlg::OnOK
    // (mapped to button ID 2; the virtual OnOK of this class is CDialog::OnOK)
    void OnOK();

    short Sel() const { return m_sel; }
    short State() const { return m_state; }
    int Modified() const { return m_modified; }
    short Value(int i) const { return m_values[i]; }
    short Min(int i) const { return m_min[i]; }
    short Max(int i) const { return m_max[i]; }
    void SetStep(short step) { m_step = step; }

private:
    PresetDlgEnv m_env;
    IFactPresetView& m_view;
    short m_sel = -1;             // 0x4605c8 (shared global in the original)
    short m_state = 0;            // 0x460592
    short m_shift = 0;            // 0x460590
    short m_step = 0;             // 0x4605c4
    short m_newValue = 0;         // 0x4605c6
    short m_min[8] = {};          // 0x4605a4
    short m_max[8] = {};          // 0x4605b4
    int   m_modified = 0;         // 0x4605d4
    short m_values[8] = {};       // this+0xa48
    short m_savingFromPrompt = 0; // this+0xa5a (set to 0 in the ctor, never set to 1)
};

} // namespace windas
