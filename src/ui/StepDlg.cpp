#include "stdafx.h"
#include "StepDlg.h"
#include "WINDAS.h"
#include "dialogs.h"
#include "procsel_logic.h"
#include <cstring>

using windas::prc::PrcFocusKind;

// ============================================================================ IPrcHost

std::string CPrcHostImpl::GetRegName(windas::WORD handle) { return windas::AppRegName(handle); }

short CPrcHostImpl::GetRegMax(windas::WORD handle) {
    return windas::g_app.pEcs ? windas::g_app.pEcs->GetRegMax(handle) : 0;
}

short CPrcHostImpl::GetRegMin(windas::WORD handle) {
    return windas::g_app.pEcs ? windas::g_app.pEcs->GetRegMin(handle) : 0;
}

void CPrcHostImpl::ClearCache() {
    if (windas::g_app.pEcs) windas::g_app.pEcs->ClearCache();
}

// The group loop inside JobPolaritySweep 0x437ea5 / JobPolarityShow 0x4383da: every group whose
// dword at +0x10 is nonzero gets arg B (+0x16) = mode index, written back with SetGroup.
void CPrcHostImpl::SetGroupModeIndex(int modeIndex) {
    windas::CEcsMonitor* ecs = windas::g_app.pEcs;
    if (!ecs) return;
    const int n = ecs->GetGroupCount();
    for (int g = 0; g < n; ++g) {
        windas::EcsGroup grp = ecs->GetGroup(g);
        if (grp.ArgBSource() != 0) {
            grp.raw[0x16] = (windas::BYTE)modeIndex;
            ecs->SetGroup(g, grp);
        }
    }
}

void CPrcHostImpl::RunStdSequenceA() { windas::RunStdSequenceA(); }
void CPrcHostImpl::RunStdSequenceB() { windas::RunStdSequenceB(); }

int CPrcHostImpl::GetSgType() { return theApp.Sg().GetSgType(); }

void CPrcHostImpl::SgSelectTiming(int signal) {
    if (windas::g_app.pMdl) windas::ModelSelectTiming(*windas::g_app.pMdl, (short)signal);
}

void CPrcHostImpl::SgCopyTiming() {
    const windas::MdlBlock* m = windas::g_app.mdlBlock;
    if (!m) return;
    windas::SgModelTiming t;
    std::memcpy(&t, m->curTiming, sizeof t);
    theApp.Sg().SgLoadTimingFromModel(t);
}

void CPrcHostImpl::SgSend() { theApp.Sg().SgOutput(); }

void CPrcHostImpl::SgSetIreWindow(int ire, int boxPct) {
    theApp.m_sgState.ireLevel = (short)ire;
    theApp.m_sgState.ireArea = (short)boxPct;
}

windas::prc::PrcChassisData BuildPrcChassisData() {
    windas::prc::PrcChassisData d;
    const windas::AppGlobals& a = windas::g_app;
    if (a.chsBlock) {
        d.regModeCount = (windas::WORD)a.Item(0x0c);
        d.regServiceSave = (windas::WORD)a.Item(0x14);
        d.regUserSave = (windas::WORD)a.Item(0x16);
        d.regAudioSave = (windas::WORD)a.Item(0x18);
        d.regColorSave = (windas::WORD)a.Item(0x22);
        d.regAbl = (windas::WORD)a.Item(0x28);
        d.regHFreq = (windas::WORD)a.Item(0x2a);
        d.regVFreq = (windas::WORD)a.Item(0x2c);
        d.regSyncStatus = (windas::WORD)a.Item(0x2e);
        d.regMode = (windas::WORD)a.Item(0x32);
        int n = a.chsBlock->sliderCount;
        if (n < 0) n = 0;
        if (n > 50) n = 50;   // DEVIATION: capped at the 50-entry tables
        d.linkFrom.assign(a.chsBlock->sliderA, a.chsBlock->sliderA + n);
        d.linkTo.assign(a.chsBlock->sliderB, a.chsBlock->sliderB + n);
        d.sgSettleCount = a.chsBlock->sgWait;
    }
    if (a.mdlBlock) {
        d.presetTimings = a.mdlBlock->nPre;
        d.userTimings = a.mdlBlock->nAdj;
        d.defaultTiming = a.mdlBlock->defaultPre;
        d.umtNo = (windas::WORD)a.mdlBlock->umtNo;
    }
    if (a.stdBlock) {
        int n = a.stdBlock->count;
        if (n < 0) n = 0;
        if (n > 30) n = 30;
        for (int i = 0; i < n; ++i) {
            const windas::StdMpuBlock& b = a.stdBlock->blocks[i];
            windas::prc::PrcStdModeEntry e;
            e.enabled = b.rows != 0;
            e.block = b.block;
            e.indices.assign(b.idx, b.idx + b.n);
            e.resetReg = b.postReg;
            d.stdModes.push_back(e);
        }
    }
    d.debug = a.bDebug != 0;
    return d;
}

// ============================================================================ GDI objects
// Created by the constructor into globals in the original, on every construction, never deleted.
// DEVIATION: created once.
// static-init glue of g_stepFonts ($E1 init = $E2 + $E3, $E2 5 x CFont::CFont (0x4602d0..0x4602b0), $E3 atexit($E4), $E4 5 x CFont::~CFont):
// Original: 0x42d310 (compiler-generated: $E1 _StaticInit_g_stepFonts)
// Original: 0x42d31f (compiler-generated: $E2 _StaticCtor_g_stepFonts)
// Original: 0x42d356 (compiler-generated: $E3 _StaticAtexit_g_stepFonts)
// Original: 0x42d368 (compiler-generated: $E4 _StaticDtor_g_stepFonts)
static CFont g_fLog;        // 0x4602b0 Century 18/6
static CFont g_fValue;      // 0x4602d0 Century 15/4
static CFont g_fName;       // 0x4602c8 Century 15/5
static CFont g_fButton;     // 0x4602c0 Century 15/5
static CFont g_fSignal;     // 0x4602b8 Courier 15/3
// static-init glue of g_fontStepBig ($E1 init = $E2 + $E3, $E2 CFont::CFont, $E3 atexit($E4), $E4 CFont::~CFont):
// Original: 0x42d39f (compiler-generated: $E1 _StaticInit_g_fontStepBig)
// Original: 0x42d3ae (compiler-generated: $E2 _StaticCtor_g_fontStepBig)
// Original: 0x42d3bd (compiler-generated: $E3 _StaticAtexit_g_fontStepBig)
// Original: 0x42d3cf (compiler-generated: $E4 _StaticDtor_g_fontStepBig)
static CFont g_fRbName;     // 0x4602a8 Century 15/6
static CBrush g_bDlg, g_bBtn, g_bUnused1, g_bUnused2, g_bList, g_bStatic, g_bSelScroll;

static void CreateStepGdi() {
    if (g_fLog.m_hObject) return;
    auto century = [](CFont& f, int h, int w) {
        f.CreateFont(h, w, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, "Century");
    };
    century(g_fLog, 18, 6);
    century(g_fValue, 15, 4);
    century(g_fName, 15, 5);
    century(g_fButton, 15, 5);
    g_fSignal.CreateFont(15, 3, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0x30, "Courier");
    century(g_fRbName, 15, 6);
    g_bDlg.CreateSolidBrush(0xbe8cc8);       // 0x460070
    g_bBtn.CreateSolidBrush(0xfafa32);       // 0x46006c
    g_bUnused1.CreateSolidBrush(0xdcb4f0);   // 0x460068
    g_bUnused2.CreateSolidBrush(0xdcb4f0);   // 0x460064
    g_bList.CreateSolidBrush(0xc8fafa);      // 0x460060
    g_bStatic.CreateSolidBrush(0xc8fac8);    // 0x46005c
    g_bSelScroll.CreateSolidBrush(0xfac832); // 0x460058
}

// ============================================================================ CStepDlg

// Original: 0x42e3d7 CStepDlg::GetMessageMap
// Original: 0x42e3cd CStepDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CStepDlg, CDialog)   // 0x451c98
    ON_WM_CTLCOLOR()                                 // 0x435152
    ON_WM_HSCROLL()                                  // 0x435b80
    ON_BN_CLICKED(0x81, &CStepDlg::OnButton1)        // 0x434d26
    ON_BN_CLICKED(0x82, &CStepDlg::OnButton2)
    ON_BN_CLICKED(0x83, &CStepDlg::OnButton3)
    ON_BN_CLICKED(0x84, &CStepDlg::OnButton4)
    ON_BN_CLICKED(0x85, &CStepDlg::OnButton5)        // 0x434d7a
    ON_WM_TIMER()                                    // 0x42f05b
    ON_MESSAGE(WM_USER + 0x64, &CStepDlg::OnGotoStep) // 0x434c47
END_MESSAGE_MAP()

// Original: 0x42d584 CStepDlg::CStepDlg
CStepDlg::CStepDlg(CWnd* pParent)
    : CDialog(IDD_STEP, pParent), m_msgs(UiModuleDir() + "\\WINDAS\\MSG\\"),
      m_chs(BuildPrcChassisData()) {
    CreateStepGdi();
    for (int i = 0; i < 5; ++i) { m_btn[i] = new CButton; m_jump[i] = new CEdit; }
    for (int i = 0; i < 8; ++i) {
        m_scroll[i] = new CScrollBar;
        m_value[i] = new CEdit;
        m_name[i] = new CStatic;
        m_rbValue[i] = new CStatic;
        m_rbName[i] = new CStatic;
    }
    for (int i = 0; i < 3; ++i) m_product[i] = new CEdit;
    // The modeless "Dcnv Adjustment Point" dialog, created hidden-or-not as its template says.
    // If the MSFlexGrid control is not registered Create fails; the DCnv grid is then unavailable.
    m_pDcnv = CreateDcnvPointDlg(pParent, this);
    windas::g_app.unrelatedStateFlag = 1;   // gUnrelatedStateFlag
    windas::IRegisterIO* regs = windas::g_app.pEcs;
    if (regs)
        m_runner.reset(new windas::prc::CProcedureRunner(*regs, m_pg, m_host, *this, m_msgs,
                                                         theApp.m_prcGlobals, m_chs));
}

// Original: 0x42dd67 CStepDlg::~CStepDlg
CStepDlg::~CStepDlg() {
    m_runner.reset();
    DestroyDcnvPointDlg(m_pDcnv);
    m_pDcnv = nullptr;
    windas::g_app.unrelatedStateFlag = 0;   // gUnrelatedStateFlag (procOpen = 0, as the runner's dtor)
    for (int i = 0; i < 5; ++i) { delete m_btn[i]; delete m_jump[i]; }
    for (int i = 0; i < 8; ++i) {
        delete m_scroll[i]; delete m_value[i]; delete m_name[i]; delete m_rbValue[i]; delete m_rbName[i];
    }
    for (int i = 0; i < 3; ++i) delete m_product[i];
}

// Original: 0x42e341 CStepDlg::DoDataExchange
void CStepDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_STEP_EDIT, m_signal);
    DDX_Control(pDX, IDC_STEP_NAME, m_stepName);
    DDX_Control(pDX, IDC_LIST_1069, m_log);
    DDX_Control(pDX, IDC_STEP_NO, m_stepNo);
    DDX_Control(pDX, IDOK, m_ok);
}

// Original: 0x42e3e7 CStepDlg::OnInitDialog
BOOL CStepDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    m_signal.SetFont(&g_fSignal);
    m_log.SetFont(&g_fLog);
    CRect rc;
    GetClientRect(&rc);
    const int W = rc.right;
    auto sx = [W](int v) { return v * W / 654; };
    const int dy = sx(30);

    // Step buttons B1..B5 and their jump-label edits.
    int y1 = W * 67 / 100 - 158;
    for (int i = 0; i < 5; ++i) {
        CString t;
        t.Format("B%1d", i + 1);
        m_btn[i]->Create(t, 0x10010000, CRect(sx(110), y1, sx(210), y1 + 22), this, 0x81 + i);
        m_btn[i]->SetFont(&g_fButton);
        m_jump[i]->Create(0x10810000, CRect(sx(240), y1, sx(285), y1 + 22), this, 0xa1 + i);
        y1 += dy;
    }
    // Sliders: scroll bar, value edit, name static.
    const int sy0 = sx(50), sy1 = sx(65);
    for (int i = 0; i < 8; ++i) {
        const int t = sy0 + i * dy, b = sy1 + i * dy;
        m_scroll[i]->Create(0x10110000, CRect(sx(420), t, sx(560), b), this, 0x89 + i);
        m_value[i]->Create(0x10810000, CRect(sx(570), t, sx(615), b), this, 0x91 + i);
        m_value[i]->SetFont(&g_fValue);
        m_name[i]->Create("1234567", 0x1000000b, CRect(sx(345), t, sx(415), b), this, 0x99 + i);
        // UNSURE: the decompiled font arguments are garbled; value edits 0x4602d0, names 0x4602c8.
        m_name[i]->SetFont(&g_fName);
    }
    // Read-back rows (4), one free row apart.
    for (int i = 0; i < 4; ++i) {
        const int t = sy0 + dy + i * 2 * dy, b = sy1 + dy + i * 2 * dy;
        m_rbName[i]->Create("1234567", 0x1000000b, CRect(sx(345), t, sx(415), b), this, 0x99 + i);
        m_rbName[i]->SetFont(&g_fRbName);
        m_rbValue[i]->Create("1234567", 0x1000000b, CRect(sx(420), t, sx(560), b), this, 0x99 + i);
        m_rbValue[i]->SetFont(&g_fValue);
    }
    // Product information edits (YEAR / WEEK / SERIAL), ids 0x9a..0x9c (they share ids with name
    // statics, as in the original).
    for (int i = 0; i < 3; ++i) {
        const int t = sy0 + i * dy, b = sy1 + i * dy;
        m_product[i]->Create(0x10810000, CRect(sx(420), t, sx(500), b), this, 0x9a + i);
        m_product[i]->SetFont(&g_fName);
    }
    m_log.ShowWindow(SW_SHOW);

    // The procedure: preset slots, clear V flags, load g_strPrcPath, run the first steps.
    if (m_runner) {
        // UNSURE: what the original does when the .PRC cannot be read (CPrcFile::LoadPrc); the dialog
        // stays open with nothing loaded.
        m_runner->OnInitDialog(g_strPrcPath);
    }
    return TRUE;
}

// Original: 0x435134 CStepDlg::OnOK
void CStepDlg::OnOK() { CDialog::OnOK(); }

// Original: 0x435147 CStepDlg::OnCancel (empty: Esc is handled by PreTranslateMessage)
void CStepDlg::OnCancel() {}

// Original: 0x437a15 CStepDlg::PreTranslateMessage
BOOL CStepDlg::PreTranslateMessage(MSG* pMsg) {
    if (m_runner && (pMsg->message == WM_KEYDOWN || pMsg->message == WM_KEYUP)) {
        if (m_runner->PreTranslateMessage(pMsg->message == WM_KEYDOWN, (unsigned)pMsg->wParam))
            return TRUE;
    }
    return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x435152 CStepDlg::OnCtlColor
HBRUSH CStepDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    switch (nCtlColor) {
    case CTLCOLOR_DLG: pDC->SetBkMode(TRANSPARENT); return (HBRUSH)g_bDlg.m_hObject;
    case CTLCOLOR_BTN: pDC->SetBkMode(TRANSPARENT); return (HBRUSH)g_bBtn.m_hObject;
    case CTLCOLOR_STATIC: pDC->SetBkMode(TRANSPARENT); return (HBRUSH)g_bStatic.m_hObject;
    case CTLCOLOR_LISTBOX: pDC->SetBkMode(TRANSPARENT); return (HBRUSH)g_bList.m_hObject;
    case CTLCOLOR_SCROLLBAR: {
        const short sel = theApp.m_prcGlobals.sel;
        if (sel >= 0 && sel < 8 && pWnd && m_scroll[sel] && pWnd->m_hWnd == m_scroll[sel]->m_hWnd) {
            pDC->SetBkMode(TRANSPARENT);
            return (HBRUSH)g_bSelScroll.m_hObject;
        }
        return hbr;
    }
    default: return hbr;
    }
}

// Original: 0x435b80 CStepDlg::OnHScroll
void CStepDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) {
    if (m_runner && pScrollBar) {
        for (int i = 0; i < 8; ++i) {
            if (m_scroll[i] && m_scroll[i]->m_hWnd == pScrollBar->m_hWnd) {
                m_runner->OnHScroll(nSBCode, nPos, i);
                break;
            }
        }
    }
    CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

// Original: 0x434d26..0x434d7a (BN_CLICKED 0x81..0x85 -> OnStepButton(1..5))
void CStepDlg::OnButton1() { if (m_runner) m_runner->OnButton1(); }
void CStepDlg::OnButton2() { if (m_runner) m_runner->OnButton2(); }
void CStepDlg::OnButton3() { if (m_runner) m_runner->OnButton3(); }
void CStepDlg::OnButton4() { if (m_runner) m_runner->OnButton4(); }
void CStepDlg::OnButton5() { if (m_runner) m_runner->OnButton5(); }

// Original: 0x42f05b CStepDlg::OnTimer (Default)
void CStepDlg::OnTimer(UINT_PTR) { Default(); }

// Original: 0x434c47 CStepDlg::OnGotoStep (WM_USER+0x64 from the DCnv grid)
LRESULT CStepDlg::OnGotoStep(WPARAM, LPARAM) {
    int row = 0, cols = 0, col = 0;
    DcnvClickResult(row, cols, col);
    if (m_runner) m_runner->OnGotoStep(row, cols, col);
    return 0;
}

// ---------------------------------------------------------------------------- IProcedureUI

void CStepDlg::SetWindowTitle(const std::string& text) { SetWindowText(text.c_str()); }
void CStepDlg::SetStepNoText(const std::string& text) { m_stepNo.SetWindowText(text.c_str()); }
void CStepDlg::SetStepNameText(const std::string& text) { m_stepName.SetWindowText(text.c_str()); }
void CStepDlg::ShowDebugPanel(bool show) { m_ok.ShowWindow(show ? SW_SHOW : SW_HIDE); }
void CStepDlg::ClearLog() { m_log.ResetContent(); }
void CStepDlg::Log(const std::string& line) { m_log.InsertString(-1, line.c_str()); }
void CStepDlg::SetLogVisible(bool visible) { m_log.ShowWindow(visible ? SW_SHOW : SW_HIDE); }
void CStepDlg::SetSignalStatus(const std::string& text) { m_signal.SetWindowText(text.c_str()); }
void CStepDlg::ShowMessageBox(const std::string& text, unsigned type) {
    AfxMessageBox(text.c_str(), type, 0);
}
void CStepDlg::CloseDialog() { CDialog::OnOK(); }

void CStepDlg::SetFocus(PrcFocusKind kind, int index) {
    CWnd* w = nullptr;
    switch (kind) {
    case windas::prc::PRC_FOCUS_LOG: w = &m_log; break;
    case windas::prc::PRC_FOCUS_BUTTON:
        // UNSURE: index 0 reads this+0x5c (the CDialog member before the button table) in the original.
        if (index >= 1 && index <= 5) w = m_btn[index - 1];
        break;
    case windas::prc::PRC_FOCUS_SLIDER: if (index >= 0 && index < 8) w = m_value[index]; break;
    case windas::prc::PRC_FOCUS_PRODUCT: if (index >= 0 && index < 3) w = m_product[index]; break;
    }
    if (w && w->m_hWnd) w->SetFocus();
}

void CStepDlg::Sleep(int ms) { ::Sleep(ms < 0 ? 0 : (DWORD)ms); }
void CStepDlg::BeginWaitCursor() { CCmdTarget::BeginWaitCursor(); }
void CStepDlg::EndWaitCursor() { CCmdTarget::EndWaitCursor(); }

// The runner numbers the buttons and jump labels 0..4 (ProcedureUI.h); only SetFocus and OnStepButton
// count from 1.
void CStepDlg::ShowButton(int slot, const std::string& label) {
    if (slot < 0 || slot >= 5) return;
    m_btn[slot]->SetWindowText(label.c_str());
    m_btn[slot]->ShowWindow(SW_SHOW);
}
void CStepDlg::HideButton(int slot) {
    if (slot >= 0 && slot < 5) m_btn[slot]->ShowWindow(SW_HIDE);
}
void CStepDlg::ShowDebugLabel(int slot, const std::string& text) {
    if (slot < 0 || slot >= 5) return;
    m_jump[slot]->SetWindowText(text.c_str());
    m_jump[slot]->ShowWindow(SW_SHOW);
}
void CStepDlg::HideDebugLabel(int slot) {
    if (slot >= 0 && slot < 5) m_jump[slot]->ShowWindow(SW_HIDE);
}

void CStepDlg::ShowSlider(int i, const std::string& name, int minPos, int maxPos, int pos,
                          const std::string& valueText) {
    if (i < 0 || i >= 8) return;
    m_name[i]->SetWindowText(name.c_str());
    m_scroll[i]->SetScrollRange(minPos, maxPos, FALSE);
    m_scroll[i]->SetScrollPos(pos, TRUE);
    m_value[i]->SetWindowText(valueText.c_str());
    m_name[i]->ShowWindow(SW_SHOW);
    m_scroll[i]->ShowWindow(SW_SHOW);
    m_value[i]->ShowWindow(SW_SHOW);
}
void CStepDlg::HideSlider(int i) {
    if (i < 0 || i >= 8) return;
    m_name[i]->ShowWindow(SW_HIDE);
    m_scroll[i]->ShowWindow(SW_HIDE);
    m_value[i]->ShowWindow(SW_HIDE);
}
void CStepDlg::SetSliderPos(int i, int pos) { if (i >= 0 && i < 8) m_scroll[i]->SetScrollPos(pos, TRUE); }
void CStepDlg::SetSliderText(int i, const std::string& text) {
    if (i >= 0 && i < 8) m_value[i]->SetWindowText(text.c_str());
}
int CStepDlg::GetSliderPos(int i) { return (i >= 0 && i < 8) ? m_scroll[i]->GetScrollPos() : 0; }
std::string CStepDlg::GetSliderText(int i) {
    if (i < 0 || i >= 8) return std::string();
    CString s;
    m_value[i]->GetWindowText(s);
    return std::string((LPCSTR)s);
}

void CStepDlg::ShowReadbackName(int i, const std::string& name) {
    if (i < 0 || i >= 4) return;
    m_rbName[i]->SetWindowText(name.c_str());
    m_rbName[i]->ShowWindow(SW_SHOW);
}
void CStepDlg::ShowReadbackValue(int i, const std::string& text) {
    if (i < 0 || i >= 4) return;
    m_rbValue[i]->SetWindowText(text.c_str());
    m_rbValue[i]->ShowWindow(SW_SHOW);
}
void CStepDlg::HideReadback(int i) {
    if (i < 0 || i >= 4) return;
    m_rbName[i]->ShowWindow(SW_HIDE);
    m_rbValue[i]->ShowWindow(SW_HIDE);
}

// Original: 0x43456f CPrcRunDlg::ShowProductInfo (the window part)
void CStepDlg::ShowProductInfo() {
    m_name[0]->SetWindowText("YEAR");
    m_name[1]->SetWindowText("WEEK");
    m_name[2]->SetWindowText("SERIAL");
    for (int i = 0; i < 3; ++i) {
        m_product[i]->ShowWindow(SW_SHOW);
        m_name[i]->ShowWindow(SW_SHOW);
    }
}
// Original: 0x434615 CPrcRunDlg::HideProductInfo (the window part)
void CStepDlg::HideProductInfo() {
    for (int i = 0; i < 3; ++i) {
        m_product[i]->ShowWindow(SW_HIDE);
        m_name[i]->ShowWindow(SW_HIDE);
    }
}
std::string CStepDlg::GetProductInfoText(int field) {
    if (field < 0 || field >= 3) return std::string();
    CString s;
    m_product[field]->GetWindowText(s);
    return std::string((LPCSTR)s);
}

// JOB_DCNV_COND (ExecStep 0x43324b): ShowWindow(+0x128, SW_SHOW), grid size and save register globals,
// CDcnvPointDlg::DrawGrid 0x40a7c8.
void CStepDlg::ShowDcnvDialog(int cols, int rows, int resetReg) { DcnvShowGrid(m_pDcnv, cols, rows, resetReg); }
// CDcnvPointDlg::MarkPoint 0x40aa6e (x = column, y = row).
void CStepDlg::SelectDcnvPoint(int x, int y) { DcnvMarkPoint(m_pDcnv, x, y); }

void CStepDlg::RunFactoryDialog(bool simple) {
    if (simple) {
        RunFactPresetSimpleDlg(this);
    } else {
        RunFactPresetDlg(this, 0);
    }
}
void CStepDlg::RunFailureDialog() { RunFailureDlg(this); }
void CStepDlg::RunManualSgDialog(bool ireMode, const std::string& ireText) {
    RunManualSgDlg(this, ireMode, ireText);
}
