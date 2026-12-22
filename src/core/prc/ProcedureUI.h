// IProcedureUI: everything the procedure engine needs from the CStepDlg window.
// The engine (CProcedureRunner) drives it exactly where the original touched a control, so an
// MFC wrapper can map each call 1:1 onto the original control (control offsets in comments are
// CStepDlg members). All calls are synchronous; modal dialogs return when closed.
//
// Contract (see docs/rebuild_prc.md for the full table):
//  - Log/ClearLog/SetLogVisible: the list box at this+0x83ec. ShowMessages writes the step's
//    message text into the same list box, one line per "\n" segment.
//  - ShowMessageBox: AfxMessageBox(text, type); the return value is never used by the engine.
//    (Not called MessageBox because windows.h defines that as a macro.)
//  - CloseDialog: CDialog::OnOK (EndDialog(IDOK)); the engine may still be called afterwards
//    (the original keeps running until the message loop ends; see OnStepButton).
//  - Sleep: every Sleep() of the original (PrcWait, SG settle time, read-back delays, polarity
//    reset). Tests inject a fake clock.
//  - Buttons are slots 0..4 (F1..F5), sliders 0..7, read-backs 0..3, product-info fields 0..2.
#pragma once
#include <string>

namespace windas {
namespace prc {

// MessageBox types used by the original (subset of MB_*).
enum : unsigned {
    PRC_MB_OK          = 0x00,
    PRC_MB_YESNO_QUEST = 0x24,   // MB_YESNO | MB_ICONQUESTION ("JUMP NO is NG")
};

// Focus targets of the keyboard state machine (FocusNext 0x4373b8).
enum PrcFocusKind {
    PRC_FOCUS_LOG,       // this+0x83ec list box
    PRC_FOCUS_BUTTON,    // this+0x5c+4*slot1based: index = slot 1..5 (0 = the control before
                         // button 1, only reachable when no button is shown; UNSURE which)
    PRC_FOCUS_SLIDER,    // slider value edit this+0xa8+4*i: index = slider 0..7
    PRC_FOCUS_PRODUCT,   // product edits this+0x12c/0x130/0x134: index 0..2
};

class IProcedureUI {
public:
    virtual ~IProcedureUI() = default;

    // --- window, step header, log
    virtual void SetWindowTitle(const std::string& text) = 0;
    virtual void SetStepNoText(const std::string& text) = 0;      // this+0x842c
    virtual void SetStepNameText(const std::string& text) = 0;    // this+0x83ac
    virtual void ShowDebugPanel(bool show) = 0;                   // this+0x846c
    virtual void ClearLog() = 0;                                  // LB_RESETCONTENT
    virtual void Log(const std::string& line) = 0;                // LogList_Add
    virtual void SetLogVisible(bool visible) = 0;
    virtual void SetSignalStatus(const std::string& text) = 0;    // this+0x836c, "\r\n" separated
    virtual void ShowMessageBox(const std::string& text, unsigned type) = 0;
    virtual void CloseDialog() = 0;                               // OnOK
    virtual void SetFocus(PrcFocusKind kind, int index) = 0;
    virtual void Sleep(int ms) = 0;
    virtual void BeginWaitCursor() {}
    virtual void EndWaitCursor() {}

    // --- F1..F5 buttons (this+0x60+4*slot) and their debug jump labels (this+0x74+4*slot)
    virtual void ShowButton(int slot, const std::string& label) = 0;
    virtual void HideButton(int slot) = 0;
    virtual void ShowDebugLabel(int slot, const std::string& text) = 0;
    virtual void HideDebugLabel(int slot) = 0;

    // --- ADJUST sliders: scroll bar this+0x88, value edit this+0xa8, name this+0xc8 (per index)
    virtual void ShowSlider(int i, const std::string& name, int minPos, int maxPos, int pos,
                            const std::string& valueText) = 0;
    virtual void HideSlider(int i) = 0;
    virtual void SetSliderPos(int i, int pos) = 0;                     // SetScrollPos
    virtual void SetSliderText(int i, const std::string& text) = 0;   // value edit
    virtual int  GetSliderPos(int i) = 0;                              // GetScrollPos
    virtual std::string GetSliderText(int i) = 0;                      // value edit text

    // --- read-backs: name this+0x108, value this+0xe8 (per index 0..3)
    virtual void ShowReadbackName(int i, const std::string& name) = 0;
    virtual void ShowReadbackValue(int i, const std::string& text) = 0;
    virtual void HideReadback(int i) = 0;

    // --- product info (code 0x1C): labels YEAR/WEEK/SERIAL reuse slider name statics 0..2;
    //     edits this+0x12c/0x130/0x134 keep whatever the user typed.
    virtual void ShowProductInfo() = 0;
    virtual void HideProductInfo() = 0;
    virtual std::string GetProductInfoText(int field) = 0;   // 0 year, 1 week, 2 serial

    // --- sub-dialogs
    virtual void ShowDcnvDialog(int cols, int rows, int resetReg) = 0;  // show, move, draw grid
    virtual void SelectDcnvPoint(int x, int y) = 0;                     // FUN_0040aa6e
    virtual void RunFactoryDialog(bool simple) = 0;    // CFactPresetSimpleDlg (SG type 9) / CFactPresetDlg
    virtual void RunFailureDialog() = 0;               // CFailureDlg
    // CManualSgDlg (SG type 8). ireMode/ireText: 0x45fc3c flag and 0x45fc28 text set by
    // JOB_IRE_SET; otherwise ireMode is false and the dialog shows its own state.
    virtual void RunManualSgDialog(bool ireMode, const std::string& ireText) = 0;
};

} // namespace prc
} // namespace windas
