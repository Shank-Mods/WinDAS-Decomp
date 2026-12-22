// CProcSelDlg logic (dialog 142 "Procedure Select"): the procedure list and the run/re-list cycle.
// Portable (no MFC): the window is reached through IProcSelView. Lives in src/ui because no core area
// owns it; it only uses src/core/app globals (g_app.mdlBlock, g_app.chsBlock) and monitor_ops.
#pragma once
#include <string>

extern short g_procMode;         // 0x46058c g_procMode: 1 Procedure, 2 Touch up, 3 DCnv
extern std::string g_strPrcDir;  // 0x460650 <exe dir>\WINDAS\<chassis name>
extern std::string g_strPrcPath; // 0x460654 the .PRC the step dialog opens

class IProcSelView {
public:
    virtual ~IProcSelView() = default;
    virtual void ResetContent() = 0;                       // FUN_00408790 (LB_RESETCONTENT)
    virtual void AddLine(const std::string& text) = 0;     // LogList_Add(list, -1, text) (LB_INSERTSTRING)
    virtual void SetCurSel(int i) = 0;                     // FUN_00408730
    virtual int GetCurSel() = 0;                           // FUN_00408700 (LB_ERR = -1)
    virtual void MessageBox(const std::string& text) = 0;  // AfxMessageBox(text, 0, 0)
    virtual void Cancel() = 0;                             // vtable+0xd0 = OnCancel
    virtual void BeginWaitCursor() = 0;
    virtual void EndWaitCursor() = 0;
    // CStepDlg(this) + DoModal with g_strPrcPath already set.
    virtual void RunStepDialog() = 0;
};

class CProcSelLogic {
public:
    explicit CProcSelLogic(IProcSelView& view) : m_view(view) {}

    // Original: 0x42abbe CProcSelDlg::OnInitDialog (after CDialog::OnInitDialog and the list font)
    // exeDir: the program folder without the trailing '\'.
    void OnInitDialog(const std::string& exeDir);
    // Original: 0x42b8f2 CProcSelDlg::RunSelectedProcedure (SEL, double-click)
    void RunSelectedProcedure();
    // Original: 0x42d197 CProcSelDlg::OnOK
    void OnOK();
    // Original: 0x42d1bc CProcSelDlg::OnCancel (the part before CDialog::OnCancel). `sgInit` = SgInit.
    template <class SgInitFn> void OnCancel(SgInitFn sgInit) {
        OnCancelExitService();
        sgInit();
    }
    void OnCancelExitService();

    // List bookkeeping, globals in the original. kSlots: DEVIATION, see procsel_logic.cpp.
    static constexpr int kSlots = 35;
    int index[kSlots];    // 0x45ff20 list row -> procedure index (-1 = separator line)
    int status[kSlots];   // 0x45ffac per procedure: 0 listed, -1 file missing, 1 adjusted

private:
    // Name of procedure i of the current mode's table (mode 1: mdl+0x7ed8, else mdl+0x80bc).
    std::string Name(int i) const;
    int Count() const;
    bool ReadTitle(const std::string& path, std::string& title) const;
    void SetIndex(int row, int value);
    IProcSelView& m_view;
};
