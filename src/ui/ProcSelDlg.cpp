#include "stdafx.h"
#include "ProcSelDlg.h"
#include "StepDlg.h"
#include "WINDAS.h"

// GDI objects the constructor creates into globals (never deleted in the original; created once here).
// static-init glue of g_fontProcSel ($E1 init = $E2 + $E3, $E2 CFont::CFont, $E3 atexit($E4), $E4 CFont::~CFont):
// Original: 0x42a7b0 (compiler-generated: $E1 _StaticInit_g_fontProcSel)
// Original: 0x42a7bf (compiler-generated: $E2 _StaticCtor_g_fontProcSel)
// Original: 0x42a7ce (compiler-generated: $E3 _StaticAtexit_g_fontProcSel)
// Original: 0x42a7e0 (compiler-generated: $E4 _StaticDtor_g_fontProcSel)
static CFont g_procSelFont;                    // 0x460040 Courier 15/3
static CBrush g_brProcSelDlg;                  // 0x460038 0xc8c8fa
static CBrush g_brProcSelList;                 // 0x460028 0xc8fac8
static CBrush g_brProcSelStatic;               // 0x460024 0xfabe96
static CBrush g_brProcSelUnused1, g_brProcSelUnused2, g_brProcSelUnused3;   // 0x460034/30/2c 0xdcb4f0

// Message map 0x451b98
// Original: 0x42abae CProcSelDlg::GetMessageMap
// Original: 0x42aba4 CProcSelDlg::_GetBaseMessageMap
BEGIN_MESSAGE_MAP(CProcSelDlg, CDialog)
    ON_LBN_DBLCLK(IDC_LIST_1069, &CProcSelDlg::OnDblclkList)   // -> 0x42b8f2
    ON_WM_CTLCOLOR()                                          // -> 0x42d247
END_MESSAGE_MAP()

// Original: 0x42a7ef CProcSelDlg::CProcSelDlg
CProcSelDlg::CProcSelDlg(CWnd* pParent) : CDialog(IDD_PROC_SEL, pParent), m_logic(*this) {
    // DEVIATION: the original creates a new font and six new brushes on every construction and never
    // deletes them (the globals are overwritten); they are created once here.
    if (!g_procSelFont.m_hObject) {
        g_procSelFont.CreateFont(15, 3, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0x30, "Courier");
        g_brProcSelDlg.CreateSolidBrush(0xc8c8fa);
        g_brProcSelUnused1.CreateSolidBrush(0xdcb4f0);
        g_brProcSelUnused2.CreateSolidBrush(0xdcb4f0);
        g_brProcSelUnused3.CreateSolidBrush(0xdcb4f0);
        g_brProcSelList.CreateSolidBrush(0xc8fac8);
        g_brProcSelStatic.CreateSolidBrush(0xfabe96);
    }
}

// Original: 0x42aa01 CProcSelDlg::~CProcSelDlg
// Original: 0x42d2e0 (compiler-generated: CProcSelDlg scalar deleting destructor: call ~CProcSelDlg; if (flags & 1) CObject::operator delete 0x406d40)
CProcSelDlg::~CProcSelDlg() {}

// Original: 0x42ab76 CProcSelDlg::DoDataExchange
void CProcSelDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_1069, m_list);
}

// Original: 0x42abbe CProcSelDlg::OnInitDialog
BOOL CProcSelDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    m_list.SetFont(&g_procSelFont);
    m_logic.OnInitDialog(UiModuleDir());
    return TRUE;
}

void CProcSelDlg::RunStepDialog() {
    CStepDlg dlg(this);
    dlg.DoModal();
}

// Original: 0x42b8f2 CProcSelDlg::RunSelectedProcedure (LBN_DBLCLK)
void CProcSelDlg::OnDblclkList() { m_logic.RunSelectedProcedure(); }

// Original: 0x42d197 CProcSelDlg::OnOK
void CProcSelDlg::OnOK() { m_logic.OnOK(); }

// Original: 0x42d1bc CProcSelDlg::OnCancel
void CProcSelDlg::OnCancel() {
    m_logic.OnCancel([] { theApp.Sg().SgInit(); });
    CDialog::OnCancel();
}

// Original: 0x42d247 CProcSelDlg::OnCtlColor
HBRUSH CProcSelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
    switch (nCtlColor) {
    case CTLCOLOR_DLG:
        pDC->SetBkMode(TRANSPARENT);
        return (HBRUSH)g_brProcSelDlg.m_hObject;
    case CTLCOLOR_LISTBOX:
        pDC->SetBkMode(TRANSPARENT);
        pDC->SetTextColor(0);   // UNSURE: CDC vtable +0x38 called with 0 (read as SetTextColor)
        return (HBRUSH)g_brProcSelList.m_hObject;
    case CTLCOLOR_STATIC:
        pDC->SetBkMode(TRANSPARENT);
        return (HBRUSH)g_brProcSelStatic.m_hObject;
    default:
        return hbr;
    }
}
