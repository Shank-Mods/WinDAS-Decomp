// ControlSgDlg.cpp : implementation of the CControlSgDlg class (Cont_SG dialog, IDD 139)
//
// Matching source, TU #8 (0x406f60-0x4087bf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], disassembly / matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// Behaviour reference: src/core/dlgpreset/sg_dlgs.cpp (same addresses).

#include "stdafx.h"
#include "ControlSgDlg.h"

/////////////////////////////////////////////////////////////////////////////
// Globals

// .data 0x45f908 (initial 0). UNSURE: name; `= NULL` because it is in .data, not .bss.
SG_PATTERN* g_pSgPattern = NULL;
// 0x45f8f8, 16 bytes, used only by CSgModeGuard (SgMode.cpp, which saves a PRE timing name here).
// Integration (integration.md group E): defined nowhere before. It lies between ConfigDlg's last
// items (its "" literals 0x45f8f0 / 0x45f8f4, which VC6 places after a TU's own variables) and
// g_pSgPattern, so it is taken as this TU's, defined after g_pSgPattern (reverse address order,
// integration.md 3.3). UNSURE: owner (ConfigDlg.cpp, TU #7, is the alternative), size (<= 0x18)
// and name.
char g_savedTimingName[16];

/////////////////////////////////////////////////////////////////////////////
// CControlSgDlg dialog

// Original: 0x406f60 577
CControlSgDlg::CControlSgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CControlSgDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CControlSgDlg)
	//}}AFX_DATA_INIT
	// Frame temporaries: the six `new CBrush` results [ebp-0x18]/[ebp-0x14] .. [ebp-0x40]/[ebp-0x3c]
	// and [ebp-0x48] .. [ebp-0x5c]; `this` [ebp-0x44].
	// The brushes are program globals shared with CConfigDlg, which also creates them (and leaks
	// the previous ones, as in the original).
	g_pBrush580 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush57c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush578 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush574 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush570 = new CBrush(RGB(0xc8, 0xff, 0xff));
	g_pBrush56c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	CSgCtrl sg;							// [ebp-0x10]
	g_pSgPattern = sg.SgGetPatternState();
}

// Original: 0x4071a1 417
CControlSgDlg::~CControlSgDlg()
{
	// Frame temporaries: per delete the pointer copies [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38]
	// and the scalar deleting dtor result [ebp-0x44] .. [ebp-0x58]; `this` [ebp-0x40].
	// UNSURE (original behaviour, reproduced): the pointers are not cleared after the delete.
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}

// Original: 0x407342 114
void CControlSgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CControlSgDlg)
	DDX_Control(pDX, IDOK, m_btnOk);
	DDX_Control(pDX, IDC_STATIC_1051, m_stModel);
	DDX_Control(pDX, IDC_STATIC_1029, m_stSigNo);
	DDX_Control(pDX, IDC_COMBOBOX_1001, m_listTiming);
	//}}AFX_DATA_MAP
}

// Original: 0x4073b4 10 CControlSgDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x4073be 16 CControlSgDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
BEGIN_MESSAGE_MAP(CControlSgDlg, CDialog)
	//{{AFX_MSG_MAP(CControlSgDlg)
	ON_WM_CTLCOLOR()
	ON_LBN_DBLCLK(IDC_COMBOBOX_1001, OnDblclkTiming)
	ON_BN_CLICKED(IDC_CROSSHATCH, OnPatternCrosshatch)		// "Crosshatch"
	ON_BN_CLICKED(IDC_EXT, OnPatternMeme)		// "MEME"
	ON_BN_CLICKED(IDC_GRAYSCALE, OnPatternGrayscale)		// "Grayscale"
	ON_BN_CLICKED(IDC_LOG_1066, OnPatternWhite)		// "White"
	ON_BN_CLICKED(IDC_MONITOR_ID, OnPatternUser1)		// "User Patt 1"
	ON_BN_CLICKED(IDC_FACTORY_ID, OnPatternChecker)		// "Checker"
	ON_BN_CLICKED(IDC_LIST_1069, OnPattern4x3Hatch)		// "4x3 Hatch"
	ON_BN_CLICKED(IDC_STEP_NO, OnPattern5x4Hatch)		// "5x4 Hatch"
	ON_BN_CLICKED(IDC_STEP_EDIT, OnPatternSmallHatch)		// "Small Hatch"
	ON_BN_CLICKED(IDC_STEP_NAME, OnPatternGray30Ire)		// "Gray(30IRE)"
	ON_BN_CLICKED(IDC_STATIC_1073, OnPatternBlack)		// "Black"
	ON_BN_CLICKED(IDC_SAVE_1074, OnPattern6PctWhite)		// "6% White"
	ON_BN_CLICKED(IDC_RESTORE_1075, OnColorRgb)		// "RGB"
	ON_BN_CLICKED(IDC_OK, OnColorR)		// "R"
	ON_BN_CLICKED(IDC_G, OnColorG)		// "G"
	ON_BN_CLICKED(IDC_TIMING, OnColorB)		// "B"
	ON_BN_CLICKED(IDC_RB, OnColorRB)		// "RB"
	ON_BN_CLICKED(IDC_SW1, OnColorRG)		// "RG"
	ON_BN_CLICKED(IDC_SW2, OnColorBG)		// "BG"
	ON_BN_CLICKED(IDC_DEB, OnNormal)		// "Normal"
	ON_BN_CLICKED(IDC_LOG, OnInvert)		// "Invert"
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CControlSgDlg message handlers

// Original: 0x4073ce 383
BOOL CControlSgDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CGlobals globals;						// [ebp-0x18]  never used
	CSgModeGuard mode;				// [ebp-0x30]
	int nPreCnt;							// [ebp-0x28]
	int i;								// [ebp-0x1c]
	CButton* pPattern;					// [ebp-0x20]
	CButton* pRGB;					// [ebp-0x24]
	CButton* pInvert;					// [ebp-0x2c]
	// return-value temporary [ebp-0x34]; `this` [ebp-0x38]

	m_stModel.SetWindowText(g_strModelName);
	CString str;						// [ebp-0x10]  (EH state 2 after its ctor)
	mode.EnterSgMode(1);
	m_listTiming.ResetContent();
	nPreCnt = g_mdlBlock->nPre;
	for (i = 0; i < nPreCnt; i++) {
		str.Format("%2d : %-15s", i + 1, g_mdlBlock->pre[i].szName);
		m_listTiming.InsertString(-1, str);
	}
	g_nCurTiming = -1;
	pPattern = (CButton*)GetDlgItem(IDC_CROSSHATCH);
	pPattern->SetCheck(1);
	pRGB = (CButton*)GetDlgItem(IDC_RESTORE_1075);		// "RGB"
	pRGB->SetCheck(1);
	pInvert = (CButton*)GetDlgItem(IDC_DEB);				// "Normal"
	pInvert->SetCheck(1);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x40754d 344
void CControlSgDlg::OnDblclkTiming()
{
	CString str;						// [ebp-0x14]  never used
	CGlobals glob;						// [ebp-0x1c]
	CSgCtrl sg0;							// [ebp-0x20]
	int nSel;							// [ebp-0x10]
	// `this` [ebp-0x24]

	nSel = m_listTiming.GetCurSel();
	// UNSURE (original behaviour, reproduced): no check for LB_ERR (-1) before indexing.
	if (strcmp(g_mdlBlock->pre[nSel].szName, "Can not use") == 0)
		return;
	if (nSel == g_nCurTiming)
		return;
	g_nCurTiming = nSel;
	ShowTimingName(nSel);
	g_jobState = 0;
	g_jobColorState = 0;
	g_pMdl->SelectTiming(nSel + 1);
	glob.SgLoadTimingFromModel();
	sg0.SgApply();
}

// Original: 0x4076a5 126
void CControlSgDlg::OnPatternCrosshatch()
{
	if (g_pSgPattern->nPattern == 0)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 0;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407723 126
void CControlSgDlg::OnPatternMeme()
{
	if (g_pSgPattern->nPattern == 1)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 1;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x4077a1 126
void CControlSgDlg::OnPatternGrayscale()
{
	if (g_pSgPattern->nPattern == 2)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 2;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40781f 126
void CControlSgDlg::OnPatternWhite()
{
	if (g_pSgPattern->nPattern == 3)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 3;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40789d 126
void CControlSgDlg::OnPatternUser1()
{
	if (g_pSgPattern->nPattern == 4)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 4;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40791b 126
void CControlSgDlg::OnPatternChecker()
{
	if (g_pSgPattern->nPattern == 5)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 5;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407999 126
void CControlSgDlg::OnPattern4x3Hatch()
{
	if (g_pSgPattern->nPattern == 6)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 6;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407a17 126
void CControlSgDlg::OnPattern5x4Hatch()
{
	if (g_pSgPattern->nPattern == 7)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 7;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407a95 126
void CControlSgDlg::OnPatternSmallHatch()
{
	if (g_pSgPattern->nPattern == 8)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 8;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407b13 126
void CControlSgDlg::OnPatternGray30Ire()
{
	if (g_pSgPattern->nPattern == 9)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 9;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407b91 126
void CControlSgDlg::OnPatternBlack()
{
	if (g_pSgPattern->nPattern == 10)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 10;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407c0f 126
void CControlSgDlg::OnPattern6PctWhite()
{
	if (g_pSgPattern->nPattern == 11)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nPattern = 11;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407c8d 128
void CControlSgDlg::OnColorRgb()
{
	if (g_pSgPattern->nColor == 3)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 3;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407d0d 128
void CControlSgDlg::OnColorR()
{
	if (g_pSgPattern->nColor == 0)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 0;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407d8d 128
void CControlSgDlg::OnColorG()
{
	if (g_pSgPattern->nColor == 1)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 1;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407e0d 128
void CControlSgDlg::OnColorB()
{
	if (g_pSgPattern->nColor == 2)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 2;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407e8d 128
void CControlSgDlg::OnColorRB()
{
	if (g_pSgPattern->nColor == 4)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 4;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407f0d 128
void CControlSgDlg::OnColorRG()
{
	if (g_pSgPattern->nColor == 5)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 5;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x407f8d 128
void CControlSgDlg::OnColorBG()
{
	if (g_pSgPattern->nColor == 6)
		return;
	g_jobState = 1;
	g_jobColorState = 0;
	g_pSgPattern->nColor = 6;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40800d 128
void CControlSgDlg::OnNormal()
{
	if (g_pSgPattern->nInvert == 0)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nInvert = 0;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40808d 128
void CControlSgDlg::OnInvert()
{
	if (g_pSgPattern->nInvert == 1)
		return;
	g_jobState = 1;
	g_jobColorState = 1;
	g_pSgPattern->nInvert = 1;
	CSgCtrl sg;							// [ebp-0x10]  (EH state 0 after its ctor; `this` [ebp-0x14])
	sg.SgApply();
}

// Original: 0x40810d 147
void CControlSgDlg::ShowTimingName(int nIndex)
{
	CString str;						// [ebp-0x10]
	CString str2;						// [ebp-0x14]  never used
	// `this` [ebp-0x18]

	str.Format("%-2d", nIndex + 1);
	m_stSigNo.SetWindowText(str);
}

// Original: 0x4081a0 183
HBRUSH CControlSgDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush580->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_EDIT) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(RGB(0, 0, 0));
		return (HBRUSH)g_pBrush574->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(RGB(0, 0, 0));
		return (HBRUSH)g_pBrush570->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush56c->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x408257 124
void CControlSgDlg::OnOK()
{
	CSgCtrl sg;							// [ebp-0x10]
	CSgModeGuard sgMode0;				// [ebp-0x14]
	// `this` [ebp-0x18]

	sgMode0.ExitSgMode(1);
	sg.SgReset();
	CDialog::OnOK();
}

// Original: 0x4082d3 506
BOOL CControlSgDlg::PreTranslateMessage(MSG* pMsg)
{
	// switch index temporary [ebp-0x8]; `this` [ebp-0x4]
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_RETURN:
			if (GetFocus() == &m_listTiming)
				OnDblclkTiming();
			if (GetFocus() == &m_btnOk)
				OnOK();
			return TRUE;
		case VK_ESCAPE:
			OnOK();
			return TRUE;
		// 1..9, 0 (main keys or keypad) select timing 1..10
		case '1':
		case VK_NUMPAD1:
			m_listTiming.SetCurSel(0);
			OnDblclkTiming();
			return TRUE;
		case '2':
		case VK_NUMPAD2:
			m_listTiming.SetCurSel(1);
			OnDblclkTiming();
			return TRUE;
		case '3':
		case VK_NUMPAD3:
			m_listTiming.SetCurSel(2);
			OnDblclkTiming();
			return TRUE;
		case '4':
		case VK_NUMPAD4:
			m_listTiming.SetCurSel(3);
			OnDblclkTiming();
			return TRUE;
		case '5':
		case VK_NUMPAD5:
			m_listTiming.SetCurSel(4);
			OnDblclkTiming();
			return TRUE;
		case '6':
		case VK_NUMPAD6:
			m_listTiming.SetCurSel(5);
			OnDblclkTiming();
			return TRUE;
		case '7':
		case VK_NUMPAD7:
			m_listTiming.SetCurSel(6);
			OnDblclkTiming();
			return TRUE;
		case '8':
		case VK_NUMPAD8:
			m_listTiming.SetCurSel(7);
			OnDblclkTiming();
			return TRUE;
		case '9':
		case VK_NUMPAD9:
			m_listTiming.SetCurSel(8);
			OnDblclkTiming();
			return TRUE;
		case '0':
		case VK_NUMPAD0:
			m_listTiming.SetCurSel(9);
			OnDblclkTiming();
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x408560 43 CControlSgDlg::`scalar deleting destructor' (compiler-generated COMDAT)
// COMDATs emitted with this TU (MFC 4.2 inline functions, not written here):
// Original: 0x408590 40 CGdiObject::GetSafeHandle (MFC inline)
// Original: 0x4085c0 17 CWnd::GetFocus (MFC inline)
// Original: 0x4085e0 31 CStatic::CStatic (MFC inline)
// Original: 0x408600 43 CStatic::`scalar deleting destructor'
// Original: 0x408630 31 CButton::CButton (MFC inline)
// Original: 0x408650 43 CButton::`scalar deleting destructor'
// Original: 0x408680 37 CButton::SetCheck (MFC inline)
// Original: 0x4086b0 31 CListBox::CListBox (MFC inline)
// Original: 0x4086d0 43 CListBox::`scalar deleting destructor'
// Original: 0x408700 33 CListBox::GetCurSel (MFC inline)
// Original: 0x408730 37 CListBox::SetCurSel (MFC inline)
// Original: 0x408760 39 CListBox::InsertString (MFC inline, LB_INSERTSTRING; names.tsv: LogList_Add)
// Original: 0x408790 33 CListBox::ResetContent (MFC inline)
