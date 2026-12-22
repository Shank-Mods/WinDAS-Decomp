// CProcedureRunner: the adjustment-procedure engine of CStepDlg (NAMES.md calls the same class
// CStepDlg for some methods and CPrcRunDlg for others; it is one dialog class, vtable 0x451db8).
// Everything that is not window plumbing lives here; the window is reached only through
// IProcedureUI, registers through IRegisterIO, the pattern generator through IPatternGenerator
// and the rest of WinDAS through IPrcHost.
//
// The interpreter's variables are globals in the original (they survive from one procedure to
// the next, e.g. V1..V100 values, the reserve registers and the DCNV table); they are kept in a
// PrcGlobals object that the caller owns and passes to every runner it creates.
#pragma once
#include "common/interfaces.h"
#include "prc/JobMath.h"
#include "prc/MsgTable.h"
#include "prc/PrcFile.h"
#include "prc/PrcHost.h"
#include "prc/ProcedureUI.h"
#include <string>

namespace windas {
namespace prc {

struct PrcGlobals {
    PrcVars vars;                 // V[0..100] 0x4601d8, Vset 0x460170
    short rsvRegs[25];            // 0x46013c
    short rsvVals[25];            // 0x460108
    BYTE  rsvValid;               // 0x460106
    short rgbVals[3];             // 0x460100 (JOB_RGB_MIN/MAX_JMP)
    short btnIds[5];              // 0x460350
    short jumps[5];               // 0x460344
    short msgIds[8];              // 0x460334
    short adjRegs[8];             // 0x460324
    short monRegs[8];             // 0x460314
    short monDelays[8];           // 0x460304
    short monVals[4];             // 0x4602fc
    short linked[8];              // 0x4602e0
    short productRegs[6];         // 0x4602f0
    short sliderPos[8];           // 0x460594
    short sliderMin[8];           // 0x4605a4
    short sliderMax[8];           // 0x4605b4
    short sel;                    // 0x4605c8 selected slider (-1 none)
    short keyDelta;               // 0x4605c4
    short newValue;               // 0x4605c6
    short focus;                  // 0x460592
    short shift;                  // 0x460590
    short buttonsShown;           // 0x4602dc
    short slidersShown;           // 0x4602da
    short readbacksShown;         // 0x4602d8
    short stepCount;              // 0x46035a
    short cur;                    // 0x46035c
    short autoAdvance;            // 0x46035e
    BYTE  dcnvCond;               // 0x4600fc
    short dcnvTable[48][4];       // 0x460368 (never cleared)
    short dcnvX;                  // 0x460510
    short dcnvY;                  // 0x46050e
    BYTE  rowJumps[15];           // 0x4604fc
    short gridCols, gridRows;     // 0x45bab4 / 0x45bab6
    short dcnvResetReg;           // 0x46050c
    short sgSignal, sgPattern, sgColor, sgColorFlag;  // 0x460366/64/62/60
    short ire, box;               // 0x4606b0 / 0x4606b2
    BYTE  sgSignalSame, sgColorSame;                  // 0x4606d0 / 0x4606d4
    // Set by the CStepDlg ctor 0x42d584, cleared by its dtor 0x42dd67. Read by other dialogs:
    // CFactPresetDlg::OnInitDialog 0x411b39 / 0x413e63 and CFailureDlg::OnOK 0x418ebe skip
    // MonitorEnterService / MonitorExitService while a procedure is open (the procedure owns the
    // service mode). NAMES.md calls it gUnrelatedStateFlag; it is really "procedure open".
    BYTE  procOpen;                                   // 0x46058e
    const void* activeRunner;                         // 0x4604f8 g_pStepDlg (ctor: = this)

    PrcGlobals();                 // all zero, like the .bss originals
};

class CProcedureRunner {
public:
    // Original: 0x42d584 CStepDlg::CStepDlg (state part: g_pStepDlg = this, procOpen = 1; the
    // controls, fonts, brushes and the CDcnvPointDlg it creates belong to the MFC shell)
    CProcedureRunner(IRegisterIO& regs, IPatternGenerator& pg, IPrcHost& host, IProcedureUI& ui,
                     const CMsgTable& msgs, PrcGlobals& g, const PrcChassisData& chs);
    // Original: 0x42dd67 CPrcRunDlg::~CPrcRunDlg (state part: procOpen = 0)
    ~CProcedureRunner();
    CProcedureRunner(const CProcedureRunner&) = delete;
    CProcedureRunner& operator=(const CProcedureRunner&) = delete;

    // Original: 0x434d26 CStepDlg::OnButton1 (BN_CLICKED of F1) -> OnStepButton(1)
    void OnButton1() { OnStepButton(1); }
    // Original: 0x434d3b CStepDlg::OnButton2
    void OnButton2() { OnStepButton(2); }
    // Original: 0x434d50 CStepDlg::OnButton3
    void OnButton3() { OnStepButton(3); }
    // Original: 0x434d65 CStepDlg::OnButton4
    void OnButton4() { OnStepButton(4); }
    // Original: 0x434d7a CStepDlg::OnButton5
    void OnButton5() { OnStepButton(5); }
    // Original: 0x435134 CStepDlg::OnOK (vtable slot 0xcc): only CDialog::OnOK, i.e. close.
    // Every "close" inside the engine (CANCEL button, END step, Esc key) is this virtual call.
    void OnOK() { m_ui.CloseDialog(); }
    // Original: 0x435147 CStepDlg::OnCancel (vtable slot 0xd0): empty, so IDCANCEL / the
    // window's close box do nothing while a procedure runs.
    void OnCancel() {}
    // Original: 0x42f05b CStepDlg::OnTimer: only the default CWnd::OnTimer. No timer is ever
    // started by the engine (all waits are Sleep), so this has no effect.
    void OnTimer(unsigned /*id*/) {}

    // --- entry points (dialog events)
    // Original: 0x42e3e7 CStepDlg::OnInitDialog (procedure part). titlePath = g_strPrcPath.
    bool OnInitDialog(const std::string& prcPath);
    void OnInitDialogFromBytes(const Bytes& prcData, const std::string& titlePath);
    void RunSteps();
    void OnStepButton(short slot);                       // 1..5
    void OnGotoStep(int row, int cols, int col);         // DCNV grid click
    void OnHScroll(unsigned code, unsigned pos, int sliderIndex);
    // PreTranslateMessage for WM_KEYDOWN (keyDown=true) / WM_KEYUP; returns true if handled.
    bool PreTranslateMessage(bool keyDown, unsigned vk);
    void OnSliderEditEnter();                            // 0x437243

    // --- state access for the wrapper/tests
    const CPrcFile& File() const { return m_file; }
    PrcGlobals& Globals() { return m_g; }
    short ProductMode() const { return m_productMode; }
    void SetSgToggleState(const short flags[3], const short regs[3]);

    // --- pieces of the original, public so they can be tested on their own
    void LoadPrc(const std::string& titlePath);
    void ExecStep();
    void ShowMessages();
    void ShowButtons();
    void FixupButtonJumps();
    void ShowReadback();
    void SetupSliders(bool wide);
    void ShowProductInfo();
    void HideProductInfo();
    void WriteProductInfo();
    int  ApplySliderStep();
    void FocusNext();
    void JobMath(const std::string& expr);
    void JobPolaritySweep();
    void JobPolarityShow();
    void SetInternalColor(char rgb);
    void ShowSignalStatus();
    int  SgSetSignalPatternRgb(short signal, short pattern, short rgb);
    void PrcWait(BYTE code);
    void ResetSgCache();

    static std::string ButtonLabel(int id);   // InitPrcButtonLabels 0x42d3ed
    static int WaitCodeToMs(BYTE code);       // PrcWait table

private:
    const PrcRecord& Rec(int i) const;
    const PrcRecord& CurRec() const { return Rec(m_g.cur); }
    std::string RegName(int handle);
    std::string LoadMsg(int table, int number);
    void HideButtonsFrom(short slot);      // 0x433ed5
    void HideSlidersFrom(short slot);      // 0x433e4f
    void HideReadbacksFrom(short slot);    // 0x433dde

    // ExecStep cases
    void ExecAdjust();            // 0x01
    void ExecMessage();           // 0x02
    void JobServiceSave(int& value);  // 0x03
    void JobUserSave(int& value);     // 0x04
    void JobColorSave(int& value);    // 0x05
    void JobAudioSave(int& value);    // 0x06
    void JobRead(int& value);     // 0x07
    void JobWrite(int& value);    // 0x08
    void JobRegWrite();           // 0x09
    void JobFactory();            // 0x0A
    void JobFailInfo();           // 0x0B
    void JobMathStep();           // 0x0C
    void JobAbl(int& value);      // 0x0E
    void JobRsvSet();             // 0x0F
    void JobRsvRead(int& value);  // 0x10
    void JobRsvWrite(int& value); // 0x11
    void JobRgbMinJmp(int& value);// 0x12
    void JobRgbMaxJmp(int& value);// 0x13
    void JobIreSet();             // 0x14
    void JobMaxMin();             // 0x15
    void JobSgSet();              // 0x16
    void JobDcnvCond();           // 0x17
    void JobDcnvRst();            // 0x18
    void ExecDcnvAdjust();        // 0x19
    void ExecAdjustMonitor();     // 0x1B
    void ExecProductInfo();       // 0x1C
    void ExecAdjustResult();      // 0x1D
    void ExecPolaritySweep();     // 0x1E
    void ExecPolarityShow();      // 0x1F
    void CopyScreenBlock(const PrcRecord& r, int nMsgs);

    IRegisterIO& m_regs;
    IPatternGenerator& m_pg;
    IPrcHost& m_host;
    IProcedureUI& m_ui;
    const CMsgTable& m_msgs;
    PrcGlobals& m_g;
    const PrcChassisData& m_chs;
    CPrcFile m_file;
    PrcRecord m_blank;            // returned for out-of-range step indices (DEVIATION)
    short m_productMode;          // this+0x84ac
    short m_toggleFlag[3];        // this+0x138/0x13a/0x13c
    short m_toggleReg[3];         // this+0x13e/0x140/0x142
};

} // namespace prc
} // namespace windas
