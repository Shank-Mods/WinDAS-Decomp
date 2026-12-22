// WINDASView.cpp : implementation of the CWINDASView class
//
// Matching source, TU #53 (0x445b90-0x44674a). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "hasp_pass.h"		// HASP_PASS1/2: written by build_vc6.py from the owner's windas.exe, never committed
#include "resource.h"
#include "Service.h"
#include "WINDAS.h"
#include "ConfigDlg.h"
#include "ControlSgDlg.h"
#include "ContSgPatternDlg.h"
#include "FactPresetDlg.h"
#include "ModelSelDlg.h"

#include "WINDASDoc.h"
#include "WINDASView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CWINDASView*	g_pView;
// g_nHaspViewCheck (0x46058a): defined in Service.cpp now (integration.md 3.3).

/////////////////////////////////////////////////////////////////////////////
// CWINDASView

IMPLEMENT_DYNCREATE(CWINDASView, CFormView)

BEGIN_MESSAGE_MAP(CWINDASView, CFormView)
	//{{AFX_MSG_MAP(CWINDASView)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_129, OnButton1)
	ON_WM_KEYDOWN()
	ON_WM_HELPINFO()
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CFormView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CFormView::OnFilePrintPreview)
END_MESSAGE_MAP()
// IMPLEMENT_DYNCREATE above (CRuntimeClass classCWINDASView 0x4525b8) emits, at its position:
// Original: 0x445b90 103 CWINDASView::CreateObject (IMPLEMENT_DYNCREATE)
// Original: 0x445bf7 10  CWINDASView::_GetBaseClass (IMPLEMENT_DYNCREATE)
// Original: 0x445c01 16  CWINDASView::GetRuntimeClass (IMPLEMENT_DYNCREATE)
// The message map above (msgmap 0x4525d0, entries 0x4525d8) emits, at its position:
// Original: 0x445c11 10  CWINDASView::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x445c1b 16  CWINDASView::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CWINDASView construction/destruction

// Original: 0x445c2b 184
CWINDASView::CWINDASView()
	: CFormView(CWINDASView::IDD)
{
	//{{AFX_DATA_INIT(CWINDASView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// TODO: add construction code here
	m_pSelf = this;
	g_pView = this;
}

// Original: 0x445ce3 159
CWINDASView::~CWINDASView()
{
}

// Original: 0x445d82 143
void CWINDASView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWINDASView)
	DDX_Control(pDX, IDC_ANIMATE1, m_animate);
	DDX_Control(pDX, IDC_FILE_NAME, m_stFileName);
	DDX_Control(pDX, IDC_FILE_NAME_LABEL, m_stFileLabel);
	DDX_Control(pDX, IDC_VIEW_BACKGROUND, m_stBackground);
	DDX_Control(pDX, IDC_MODEL_NAME, m_stModelName);
	//}}AFX_DATA_MAP
}

// Original: 0x445e11 25
BOOL CWINDASView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

// Original: 0x445e2a 727
void CWINDASView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

	CGlobals globals;					// [ebp-0x28]  EH state 0
	globals.SetEcs(GetDocument()->m_pEcs);
	globals.SetStd(GetDocument()->m_pStd);
	globals.SetChs(GetDocument()->m_pChs);
	globals.SetMdl(GetDocument()->m_pMdl);

	m_stModelName.SetWindowText(g_strModelName);
	if (g_bDebug) {
		m_stFileLabel.SetWindowText("File Name    :");
		m_stFileName.SetWindowText(g_strMdlFile);
	} else {
		m_stFileLabel.SetWindowText("");
		m_stFileName.SetWindowText("");
	}

	// center an 800x575 (at 96 dpi) frame on the screen
	short xDpi;						// [ebp-0x10]
	short nDpiY;						// [ebp-0x1c]
	short sx;							// [ebp-0x44]
	short viewY;							// [ebp-0x34]
	short cxWin;							// [ebp-0x50]
	short cyFrm;							// [ebp-0x54]
	short screenW;						// [ebp-0x4c]
	short scrheight;						// [ebp-0x30]
	xDpi = GetDeviceCaps(::GetDC(NULL), LOGPIXELSX);
	nDpiY = GetDeviceCaps(::GetDC(NULL), LOGPIXELSY);
	sx = 0;
	viewY = 0;
	cxWin = 800;
	cyFrm = 575;
	cxWin = cxWin * xDpi / 96;
	cyFrm = cyFrm * nDpiY / 96;
	screenW = GetSystemMetrics(SM_CXFULLSCREEN);
	scrheight = GetSystemMetrics(SM_CYFULLSCREEN);
	if (screenW - cxWin > 0) {
		sx = (screenW - cxWin) / 2;
		viewY = (scrheight - cyFrm) / 2;
	}
	GetParent()->MoveWindow(sx, viewY, cxWin, cyFrm, TRUE);
	if (screenW <= 800 && xDpi > 96)
		AfxMessageBox("Resolution is under 800*600.or System Font is not Normal.\nThis condition can't use this program.Please change condition!");

	// HASP key check (service 2 = HASPCODE)
	int pass1;							// [ebp-0x18]
	int pass2;							// [ebp-0x20]
	int nLptNr;						// [ebp-0x48]
	int p1;							// [ebp-0x2c]
	int p2;							// [ebp-0x38]
	int p3;							// [ebp-0x3c]
	int p4;							// [ebp-0x40]
	pass1 = 0x3c39;
	pass2 = 0x25a0;
	pass1 = HASP_PASS1;
	pass2 = HASP_PASS2;
	nLptNr = 0;
	CString str2;						// [ebp-0x14]  EH state 1  UNSURE: never used
	hasp(2, 0x3039, nLptNr, pass1, pass2, &p1, &p2, &p3, &p4);
	p1++;
	g_nHaspViewCheck = p2 * p3;
	p4--;
	g_nHaspViewCheck = (p4 & 0xff) / 2 - 0x67;
}

/////////////////////////////////////////////////////////////////////////////
// CWINDASView printing

// Original: 0x446101 25
BOOL CWINDASView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

// Original: 0x44611a 13
void CWINDASView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

// Original: 0x446127 13
void CWINDASView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

// Original: 0x446134 13
void CWINDASView::OnPrint(CDC* pDC, CPrintInfo* /*pInfo*/)
{
	// TODO: add customized printing code here
}

/////////////////////////////////////////////////////////////////////////////
// CWINDASView diagnostics

#ifdef _DEBUG
void CWINDASView::AssertValid() const
{
	CFormView::AssertValid();
}

void CWINDASView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CWINDASDoc* CWINDASView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CWINDASDoc)));
	return (CWINDASDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWINDASView message handlers

// Original: 0x446141 20
CWINDASView* CWINDASView::GetSelf()
{
	return m_pSelf;
}

// Original: 0x446155 115
void CWINDASView::LoadModel(CString strMdlFile)
{
	GetDocument()->LoadModel(strMdlFile);	// argument copy [ebp-0x10]
}

// Original: 0x4461c8 133
void CWINDASView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	m_stModelName.SetWindowText(g_strModelName);
	if (g_bDebug) {
		m_stFileLabel.SetWindowText("File Name    :");
		m_stFileName.SetWindowText(g_strMdlFile);
	} else {
		m_stFileLabel.SetWindowText("");
		m_stFileName.SetWindowText("");
	}
}

// Original: 0x44624d 108
HBRUSH CWINDASView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]
	
	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return CreateSolidBrush(RGB(240, 220, 180));	// UNSURE (original): a new brush every call
	}
	if (nCtlColor == CTLCOLOR_STATIC && TRUE) {		// UNSURE: constant second operand
		pDC->SetBkMode(TRANSPARENT);
		return CreateSolidBrush(RGB(200, 220, 240));
	}
	return hbr;
}

// Original: 0x4462b9 13
void CWINDASView::OnDraw(CDC* pDC) 
{
	// TODO: Add your specialized code here and/or call the base class
}

// Original: 0x4462c6 11
void CWINDASView::OnButton1() 
{
	// TODO: Add your control notification handler code here
}

// Original: 0x4462d1 77
// Debug leftover: "KEYDOWN he kita." / "Tadashii F2 kii desu." (Shift-JIS)
void CWINDASView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	AfxMessageBox("KEYDOWN\x82\xd6\x97\x88\x82\xbd\x81" "B");
	switch (nChar) {					// switch temporary [ebp-0x8]
	case VK_F2:
		AfxMessageBox("\x90\xb3\x82\xb5\x82\xa2\x81@F2\x83L\x81[ \x82\xc5\x82\xb7\x81" "B");
	}
	CFormView::OnKeyDown(nChar, nRepCnt, nFlags);
}

// Original: 0x44631e 311
BOOL CWINDASView::PreTranslateMessage(MSG* pMsg) 
{
	CString str;						// [ebp-0x10]  EH state 0  UNSURE: never used
	// frame temporaries: switch value [ebp-0x2c], return values [ebp-0x14]..[ebp-0x24]

	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_F2:
			OnKeyF2ModelSel();
			return TRUE;
		case VK_F3:
			OnKeyF3Config();
			return TRUE;
		case VK_F5:
			OnKeyF5FactPreset();
			return TRUE;
		case VK_F6:
			OnKeyF6ContSg();
			return TRUE;
		}
	}
	return CFormView::PreTranslateMessage(pMsg);
}

// Original: 0x446455 104
void CWINDASView::OnKeyF2ModelSel()
{
	CModelSelDlg dlg(this);				// [ebp-0x16c]  EH state 0
	dlg.DoModal();
}

// Original: 0x4464bd 104
void CWINDASView::OnKeyF3Config()
{
	CConfigDlg dlg(this);				// [ebp-0x16c]  EH state 0
	dlg.DoModal();
}

// Original: 0x446525 104
void CWINDASView::OnKeyF5FactPreset()
{
	CFactPresetDlg dlg(this);			// [ebp-0xc70]  EH state 0
	dlg.DoModal();
}

// Original: 0x44658d 194
void CWINDASView::OnKeyF6ContSg()
{
	CSgCtrl sg;							// [ebp-0x10]  EH state 0

	if (sg.GetSgType() == 9) {
		CContSgPatternDlg dlg(this);	// [ebp-0x7f0]  EH state 1
		dlg.DoModal();
	} else {
		CControlSgDlg dlg(this);		// [ebp-0x950]  EH state 2
		dlg.DoModal();
	}
}

// Original: 0x44664f 25
BOOL CWINDASView::OnHelpInfo(HELPINFO* pHelpInfo) 
{
	return CFormView::OnHelpInfo(pHelpInfo);
}

// Original: 0x446670 43  CWINDASView::`scalar deleting destructor' (COMDAT)
// Original: 0x4466a0 19  CFormView::~CFormView (afxext.h inline, COMDAT)
// Original: 0x4466c0 17  CWINDASView::GetDocument (inline, COMDAT)
// Original: 0x4466e0 30  CWnd::GetParent (afxwin2.inl inline, COMDAT)
// Original: 0x446700 31  CAnimateCtrl::CAnimateCtrl (afxcmn.inl inline, COMDAT)
// Original: 0x446720 43  CAnimateCtrl::`scalar deleting destructor' (COMDAT)
