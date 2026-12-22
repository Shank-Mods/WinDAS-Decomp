// ProcStepDlg.cpp : implementation of the CStepDlg class (procedure step dialog / .prc runner)
//
// Matching source, TU #39 (0x42d310-0x43892f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): local names are not proven. VC6 lays locals out by a hash of the name
// (matching/tools/slots.py), so they were chosen to give the original slots.

#include "stdafx.h"
#include "resource.h"
#include "Service.h"			// CGlobals, program globals, MdlData.h / StdData.h / ChsData.h / Ecs.h
#include "SgCtrl.h"				// CSgCtrl, SG_PATTERN, g_jobState, g_nSgIreLevel/Box
#include "Message.h"			// CMsgFile
#include "DcnvPointDlg.h"
#include "FailureDlg.h"
#include "FactPresetDlg.h"
#include "FactPresetDlg2.h"
#include "ManualSgDlg.h"		// CManualSgDlg, g_manualSgText, g_bManualSgInfo
#include "ProcStepDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// .data globals (integration.md group D; see ProcStepDlg.h). UNSURE: owner TU.
short	g_nGridCols = 3;				// 0x45bab4
short	g_nGridRows = 3;				// 0x45bab6

/////////////////////////////////////////////////////////////////////////////
// Globals (.bss 0x460058-0x460533), in reverse address order (see ProcStepDlg.h).
// The three definitions with constructors produce the $E functions at the top of the TU:
// Original: 0x42d310 15  $E (static init: calls the next two)
// Original: 0x42d31f 55  $E (g_stepFont1..5 CFont::CFont, in declaration order 0x4602d0 -> 0x4602b0)
// Original: 0x42d356 18  $E (atexit of the next)
// Original: 0x42d368 55  $E (g_stepFont5..1 CFont::~CFont)
// Original: 0x42d39f 15  $E (static init)
// Original: 0x42d3ae 15  $E (g_fontStepBig.CFont::CFont())
// Original: 0x42d3bd 18  $E (atexit)
// Original: 0x42d3cf 15  $E (g_fontStepBig.CFont::~CFont())
// Original: 0x42d3de 15  $E (static init)
// Original: 0x42d3ed 365 $E (g_prcButtonLabels[0..23] CString(LPCTSTR); NAMES.md InitPrcButtonLabels)
// Original: 0x42d55a 18  $E (atexit)
// Original: 0x42d56c 24  $E (`eh vector destructor iterator'(g_prcButtonLabels, 4, 24, ~CString))

// (0x460514..0x460533: "" string literals of ExecStep / JobMath, not globals; see ProcStepDlg.h)
short	g_nDcnvX;
short	g_nDcnvY;
short	g_nDcnvResetReg;
BYTE	g_byRowJumps[16];
CStepDlg*	g_pStepDlg;
CStepDlg*	g_nDcnv4f4;
int		g_nDcnv4f0;
int		g_nDcnv4ec;
int		g_nDcnv4e8;
short	g_nDcnvTable[48][4];
short	g_nSgCacheSignal;
short	g_nSgCachePattern;
short	g_nSgCacheRgb;
short	g_nSgCache360;
short	g_nAutoAdvance;
short	g_nCurStep;
short	g_nStepCount;
short	g_nBtnIds[5];
short	g_nJumps[5];
short	g_nMsgIds[8];
short	g_nAdjRegs[8];
short	g_nMonRegs[8];
short	g_nMonDelays[8];
short	g_nMonVals[4];
short	g_nProductRegs[6];
short	g_nLinked[8];
short	g_nButtonsShown;
short	g_nSlidersShown;
short	g_nReadbacksShown;
CFont	g_stepFont1, g_stepFont2, g_stepFont3, g_stepFont4, g_stepFont5;
CFont	g_fontStepBig;
short	g_nV[104];
char	g_byVSet[104];
short	g_nRsvRegs[26];
short	g_nRsvVals[26];
char	g_byRsvValid;
short	g_nRgbVals[3];
short	g_nDcnvCond;
// Button label per .prc button id (ShowButtons 0x433f40).
CString	g_prcButtonLabels[24] = {
	"NON", "OK", "CANCEL", "READJUST", "FAIL_INFO", "TEST", "BYPASS", "CONTINUE",
	"VERIFY", "MAGENTA", "WHITE", "PIN", "KEY", "TILT", "OTHER", "LCC",
	"ADJUST", "PREVIOUS", "RED", "GREEN", "BLUE", "NEXT", "HIGH", "LOW"
};
// Control layout of the run-time created controls (OnInitDialog 0x42e3e7), 0x46009a down to 0x460074.
short	g_nBtnLeft, g_nBtnTop, g_nBtnRight, g_nBtnBottom, g_nBtnDx, g_nBtnDy, g_nJmpLeft, g_nJmpRight,
		g_nSldLeft, g_nSldTop, g_nSldRight, g_nSldBottom, g_nSldDx, g_nSldDy, g_nEdtLeft, g_nEdtRight,
		g_nNameLeft, g_nNameRight, g_nPrdLeft, g_nPrdRight;
CBrush*	g_pBrush1;
CBrush*	g_pBrush2;
CBrush*	g_pBrush3;
CBrush*	g_pBrush4;
CBrush*	g_pBrush5;
CBrush*	g_pBrush6;
CBrush*	g_pBrush7;

/////////////////////////////////////////////////////////////////////////////
// CStepDlg dialog

/////////////////////////////////////////////////////////////////////////////
// CStepDlg dialog

// Original: 0x42d584 2019
CStepDlg::CStepDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStepDlg::IDD, pParent)
{
	int i;								// [ebp-0x10]
	// this [ebp-0xa4]; per `new`: raw pointer / result pairs [ebp-0x18]/[ebp-0x14] .. [ebp-0xa0]/[ebp-0x9c]
	// and the ?: temporaries [ebp-0xa8] .. [ebp-0xec] (EH states 7..24 around each constructor call)

	//{{AFX_DATA_INIT(CStepDlg)
	//}}AFX_DATA_INIT

	g_pStepDlg = this;
	for (i = 0; i < 5; i++) {
		m_pButton[i] = new CButton;
		m_pJumpLabel[i] = new CEdit;
	}
	for (i = 0; i < 8; i++) {
		m_pSlider[i] = new CScrollBar;
		m_pSliderEdit[i] = new CEdit;
		m_pSliderName[i] = new CStatic;
		m_pReadbackValue[i] = new CStatic;
		m_pReadbackName[i] = new CStatic;
	}
	m_pProductEdit[0] = new CEdit;
	m_pProductEdit[1] = new CEdit;
	m_pProductEdit[2] = new CEdit;

	g_bProcOpen = 1;

	g_stepFont5.CreateFont(18, 6, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Century");
	g_stepFont1.CreateFont(15, 4, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Century");
	g_stepFont2.CreateFont(15, 5, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Century");
	g_stepFont3.CreateFont(15, 5, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Century");
	g_stepFont4.CreateFont(15, 3, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, FF_MODERN, "Courier");
	g_fontStepBig.CreateFont(15, 6, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Century");

	g_pBrush1 = new CBrush(RGB(0xc8, 0x8c, 0xbe));
	g_pBrush2 = new CBrush(RGB(0x32, 0xfa, 0xfa));
	g_pBrush3 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush4 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush5 = new CBrush(RGB(0xfa, 0xfa, 0xc8));
	g_pBrush6 = new CBrush(RGB(0xc8, 0xfa, 0xc8));
	g_pBrush7 = new CBrush(RGB(0x32, 0xc8, 0xfa));

	// The D-conversion point grid is a modeless child dialog, created hidden with the step dialog.
	m_pDcnvDlg = new CDcnvPointDlg(pParent);
	m_pDcnvDlg->Create(IDD_DCNV_POINT, pParent);
}

// Original: 0x42dd67 1498
CStepDlg::~CStepDlg()
{
	int i;								// [ebp-0x10]
	// this [ebp-0xa4]; per `delete`: pointer copies [ebp-0x18]/[ebp-0x14] .. [ebp-0xa0]/[ebp-0x9c],
	// ?: temporaries [ebp-0xa8] .. [ebp-0xec]

	for (i = 0; i < 5; i++) {
		delete m_pButton[i];
		delete m_pJumpLabel[i];
	}
	for (i = 0; i < 8; i++) {
		delete m_pSlider[i];
		delete m_pSliderEdit[i];
		delete m_pSliderName[i];
	}
	// ORIGINAL BUG (kept): the constructor allocates 8 of each, only [0..3] are deleted.
	for (i = 0; i < 4; i++) {
		delete m_pReadbackValue[i];
		delete m_pReadbackName[i];
	}

	g_bProcOpen = 0;

	g_stepFont5.DeleteObject();
	g_stepFont1.DeleteObject();
	g_stepFont2.DeleteObject();
	g_stepFont3.DeleteObject();
	g_stepFont4.DeleteObject();
	g_fontStepBig.DeleteObject();

	delete g_pBrush1;
	delete g_pBrush2;
	delete g_pBrush3;
	delete g_pBrush4;
	delete g_pBrush5;
	delete g_pBrush6;
	delete g_pBrush7;

	delete m_pProductEdit[0];
	delete m_pProductEdit[1];
	delete m_pProductEdit[2];

	m_pDcnvDlg->DestroyWindow();
	delete m_pDcnvDlg;
}

// Original: 0x42e341 140
void CStepDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStepDlg)
	DDX_Control(pDX, IDC_STEP_EDIT, m_editSignal);
	DDX_Control(pDX, IDC_STEP_NAME, m_staticStepName);
	DDX_Control(pDX, IDC_LIST_1069, m_listLog);
	DDX_Control(pDX, IDC_STEP_NO, m_staticStepNo);
	DDX_Control(pDX, IDOK, m_btnDebug);
	//}}AFX_DATA_MAP
}

// Original: 0x42e3cd 10  CStepDlg::_GetBaseMessageMap (generated by BEGIN_MESSAGE_MAP below)
// Original: 0x42e3d7 16  CStepDlg::GetMessageMap (generated by BEGIN_MESSAGE_MAP below)
//
// Message map 0x451cc0 (entries 0x451cc8, 9 entries), in the original entry order
// (msgmaps_ordered.md): OnCtlColor, OnHScroll, OnButton1..5 (ON_COMMAND 129..133),
// OnTimer, then OnGotoStep (ON_MESSAGE WM_USER+0x64), a user message outside the
// ClassWizard block.
//
BEGIN_MESSAGE_MAP(CStepDlg, CDialog)
	//{{AFX_MSG_MAP(CStepDlg)
	ON_WM_CTLCOLOR()
	ON_WM_HSCROLL()
	ON_COMMAND(IDC_STEP_BUTTON1, OnButton1)
	ON_COMMAND(IDC_STEP_BUTTON2, OnButton2)
	ON_COMMAND(IDC_STEP_BUTTON3, OnButton3)
	ON_COMMAND(IDC_STEP_BUTTON4, OnButton4)
	ON_COMMAND(IDC_STEP_BUTTON5, OnButton5)
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
#if _MSC_VER > 1200	// MFC 14's ON_MESSAGE static_casts the handler; VC6's C-style cast took the void handler
	{ WM_STEP_GOTO, 0, 0, 0, AfxSig_lwl,
		(AFX_PMSG)(AFX_PMSGW)(LRESULT (AFX_MSG_CALL CWnd::*)(WPARAM, LPARAM))(&CStepDlg::OnGotoStep) },
#else
	ON_MESSAGE(WM_STEP_GOTO, OnGotoStep)
#endif
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStepDlg message handlers

// Original: 0x42e3e7 3188
BOOL CStepDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString str;						// [ebp-0x18]  EH state 0 (debug text only, never shown)
	CRect cRect;						// [ebp-0x28]
	CRect wRect;						// [ebp-0x3c]
	short width;					// [ebp-0x14]
	int i;								// [ebp-0x2c]
	short idx;							// [ebp-0x10]
	// this [ebp-0xe4]; CRect temporaries [ebp-0x4c] .. [ebp-0xdc] (11, in call order); return [ebp-0xe0]

	g_nAutoAdvance = 0;
	m_editSignal.SetFont(&g_stepFont4);
	m_listLog.SetFont(&g_stepFont5);
	m_n8368 = 1;
	m_nProductMode = 0;

	GetClientRect(&cRect);
	str.Format("Cli Left = %4d , Right = %4d", cRect.left, cRect.right);
	GetWindowRect(&wRect);
	str.Format("Win Left = %4d , Right = %4d", wRect.left, wRect.right);

	// ---- F1..F5 buttons and their debug jump labels; positions are for a 654-pixel client width ----
	g_nBtnLeft = 110;
	g_nBtnTop = 280;
	g_nBtnRight = g_nBtnLeft + 100;
	g_nBtnBottom = g_nBtnTop + 22;
	g_nBtnDx = 0;
	g_nBtnDy = 30;
	g_nJmpLeft = g_nBtnLeft + 130;
	g_nJmpRight = g_nJmpLeft + 45;

	width = 654;
	g_nBtnLeft = g_nBtnLeft * cRect.right / width;
	g_nBtnTop = cRect.right * 67 / 100 - 158;
	g_nBtnBottom = g_nBtnTop + 22;
	g_nBtnRight = g_nBtnRight * cRect.right / width;
	g_nBtnDx = g_nBtnDx * cRect.right / width;
	g_nBtnDy = g_nBtnDy * cRect.right / width;
	g_nJmpLeft = g_nJmpLeft * cRect.right / width;
	g_nJmpRight = g_nJmpRight * cRect.right / width;

	for (i = 0; i < 5; i++) {
		str.Format("B%1d", i + 1);
		m_pButton[i]->Create(str, WS_VISIBLE | WS_TABSTOP,
			CRect(g_nBtnLeft, g_nBtnTop, g_nBtnRight, g_nBtnBottom), this, IDC_STEP_BUTTON1 + i);
		m_pJumpLabel[i]->Create(WS_VISIBLE | WS_BORDER | WS_TABSTOP,
			CRect(g_nJmpLeft, g_nBtnTop, g_nJmpRight, g_nBtnBottom), this, 0xa1 + i);
		g_nBtnTop += g_nBtnDy;
		g_nBtnBottom += g_nBtnDy;
		m_pButton[i]->SetFont(&g_stepFont3);
	}

	// ---- slider rows: scroll bar, value edit, register name ----
	g_nSldLeft = 420;
	g_nSldTop = 50;
	g_nSldRight = g_nSldLeft + 140;
	g_nSldBottom = g_nSldTop + 15;
	g_nSldDx = 0;
	g_nSldDy = 30;
	g_nEdtLeft = g_nSldRight + 10;
	g_nEdtRight = g_nEdtLeft + 45;
	g_nNameLeft = g_nSldLeft - 75;
	g_nNameRight = g_nNameLeft + 70;
	g_nPrdLeft = 420;
	g_nPrdRight = g_nPrdLeft + 80;

	g_nSldLeft = g_nSldLeft * cRect.right / width;
	g_nSldTop = g_nSldTop * cRect.right / width;
	g_nSldRight = g_nSldRight * cRect.right / width;
	g_nSldBottom = g_nSldBottom * cRect.right / width;
	g_nSldDx = g_nSldDx * cRect.right / width;
	g_nSldDy = g_nSldDy * cRect.right / width;
	g_nEdtLeft = g_nEdtLeft * cRect.right / width;
	g_nEdtRight = g_nEdtRight * cRect.right / width;
	g_nNameLeft = g_nNameLeft * cRect.right / width;
	g_nNameRight = g_nNameRight * cRect.right / width;
	g_nPrdLeft = g_nPrdLeft * cRect.right / width;
	g_nPrdRight = g_nPrdRight * cRect.right / width;

	m_nLayout[0] = g_nSldLeft;
	m_nLayout[1] = g_nSldTop;
	m_nLayout[2] = g_nSldRight;
	m_nLayout[3] = g_nSldBottom;
	m_nLayout[4] = g_nSldDx;
	m_nLayout[5] = g_nSldDy;
	m_nLayout[6] = g_nEdtLeft;
	m_nLayout[7] = g_nEdtRight;
	m_nLayout[8] = g_nNameLeft;
	m_nLayout[9] = g_nNameRight;

	for (i = 0; i < 8; i++) {
		m_pSlider[i]->Create(WS_VISIBLE | WS_HSCROLL | WS_TABSTOP,
			CRect(g_nSldLeft, g_nSldTop, g_nSldRight, g_nSldBottom), this, 0x89 + i);
		m_pSliderEdit[i]->Create(WS_VISIBLE | WS_BORDER | WS_TABSTOP,
			CRect(g_nEdtLeft, g_nSldTop, g_nEdtRight, g_nSldBottom), this, 0x91 + i);
		m_pSliderName[i]->Create("1234567", WS_VISIBLE | SS_SIMPLE,
			CRect(g_nNameLeft, g_nSldTop, g_nNameRight, g_nSldBottom), this, 0x99 + i);
		g_nSldTop += g_nSldDy;
		g_nSldBottom += g_nSldDy;
		m_pSliderName[i]->SetFont(&g_stepFont1);
		m_pSliderEdit[i]->SetFont(&g_stepFont2);
	}

	// ---- read-back rows (name, value), below the slider rows ----
	g_nSldLeft = m_nLayout[0];
	g_nSldTop = m_nLayout[1];
	g_nSldRight = m_nLayout[2];
	g_nSldBottom = m_nLayout[3];
	g_nSldDx = m_nLayout[4];
	g_nSldDy = m_nLayout[5];
	g_nEdtLeft = m_nLayout[6];
	g_nEdtRight = m_nLayout[7];
	g_nNameLeft = m_nLayout[8];
	g_nNameRight = m_nLayout[9];
	g_nSldTop += g_nSldDy;
	g_nSldBottom += g_nSldDy;

	for (i = 0; i < 4; i++) {
		// UNSURE: the original gives both statics the IDs 0x99+i of the slider names (reproduced).
		m_pReadbackName[i]->Create("1234567", WS_VISIBLE | SS_SIMPLE,
			CRect(g_nNameLeft, g_nSldTop, g_nNameRight, g_nSldBottom), this, 0x99 + i);
		m_pReadbackValue[i]->Create("1234567", WS_VISIBLE | SS_SIMPLE,
			CRect(g_nSldLeft, g_nSldTop, g_nSldRight, g_nSldBottom), this, 0x99 + i);
		g_nSldTop += g_nSldDy * 2;
		g_nSldBottom += g_nSldDy * 2;
		m_pReadbackName[i]->SetFont(&g_stepFont1);
		m_pReadbackValue[i]->SetFont(&g_fontStepBig);
	}

	// ---- product-info edits (year / week / serial) ----
	g_nSldTop = m_nLayout[1];
	g_nSldRight = m_nLayout[2];
	g_nSldDy = m_nLayout[5];
	g_nSldBottom = m_nLayout[3];
	m_pProductEdit[0]->Create(WS_VISIBLE | WS_BORDER | WS_TABSTOP,
		CRect(g_nPrdLeft, g_nSldTop, g_nPrdRight, g_nSldBottom), this, 0x9a);
	m_pProductEdit[1]->Create(WS_VISIBLE | WS_BORDER | WS_TABSTOP,
		CRect(g_nPrdLeft, g_nSldTop + g_nSldDy, g_nPrdRight, g_nSldBottom + g_nSldDy), this, 0x9b);
	m_pProductEdit[2]->Create(WS_VISIBLE | WS_BORDER | WS_TABSTOP,
		CRect(g_nPrdLeft, g_nSldTop + g_nSldDy * 2, g_nPrdRight, g_nSldBottom + g_nSldDy * 2), this, 0x9c);
	m_pProductEdit[0]->SetFont(&g_stepFont2);
	m_pProductEdit[1]->SetFont(&g_stepFont2);
	m_pProductEdit[2]->SetFont(&g_stepFont2);

	m_listLog.ShowWindow(SW_SHOW);

	// ---- interpreter state ----
	m_pRec = m_byRec[0];
	for (idx = 1; idx <= 255; idx++) {
		m_byRec[idx][0x19] = 0x63;		// code 0x63 = skip / not loaded
		m_byRec[idx][0] = 0;
	}
	for (i = 0; i <= 100; i++)
		g_byVSet[i] = 0;
	for (i = 0; i < 25; i++)
		g_nRsvRegs[i] = -1;
	g_byRsvValid = 0;
	g_nDcnvCond = 0;

	LoadPrc();
	g_nStepCount = ((PRC_HEADER*)m_byRec[0])->nStepCount;
	ResetJobRegs();
	g_nCurStep = 1;
	RunSteps();
	g_nDcnv4f4 = this;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x42f05b 25
void CStepDlg::OnTimer(UINT nIDEvent)
{
	CDialog::OnTimer(nIDEvent);
}

// Original: 0x42f074 521
void CStepDlg::LoadPrc()
{
	CFile file;							// [ebp-0x44]  EH state 0
	CFileException e;					// [ebp-0x20]  state 1
	CString strTemp;					// [ebp-0x30]  state 2, never used
	CString strName;						// [ebp-0x28]  state 3
	CString strMidName;					// [ebp-0x34]  state 4
	CString strSub;					// [ebp-0x2c]  state 5
	short i;							// [ebp-0x24]
	// this [ebp-0x50]; Mid temporary [ebp-0x48] (state 6), operator+ temporary [ebp-0x4c] (state 7),
	// temp pointers [ebp-0x54]/[ebp-0x58], [ebp-0x5c]/[ebp-0x60]

	// UNSURE: the Open result is not checked in the original either.
	file.Open(g_strPrcPath, CFile::modeRead, &e);
	file.Read(m_pRec, 0x80);
	for (i = 1; i <= 255; i++) {
		if (file.Read(m_pRec + i * 0x82, 0x80) < 0x80)
			break;
	}
	file.Close();

	// Window title: " <file name from char 2, 12 wide>:<procedure title, 30 wide>"
	strName.Format("%-15s", g_strPrcPath);			// CString passed through `...` as in the original
	strSub.Format("%-30s", ((PRC_HEADER*)m_pRec)->szTitle);
	strMidName.Format(" %-12s:", strName.Mid(2));
	strName = strMidName + strSub;
	SetWindowText(strName);
}

// Original: 0x42f27d 1506
void CStepDlg::SetInternalColor(BYTE byRgb)
{
	int nRet;							// [ebp-0x4]  never read
	// this [ebp-0x8]; switch temporary [ebp-0xc] (byte)

	// SG type 9 (internal pattern generator of the monitor): the colour is a set of three on/off
	// registers m_nToggleReg[0..2]; m_nToggleFlag[] remembers what is off (1) so that only the
	// registers that change are written. UNSURE: register meaning (R/G/B cut-off?).
	switch (byRgb) {
	case 3:								// all three on
		if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		}
		m_nToggleFlag[2] = 1;
		m_nToggleFlag[1] = 1;
		m_nToggleFlag[0] = 1;
		break;
	case 0:								// only the first one
		if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
		} else if (m_nToggleFlag[0] == 0 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[0], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 0 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 0) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
		} else if (m_nToggleFlag[0] == 1 && m_nToggleFlag[1] == 1 && m_nToggleFlag[2] == 1) {
			nRet = g_pEcs->WriteReg(m_nToggleReg[1], 1, 1);
			nRet = g_pEcs->WriteReg(m_nToggleReg[2], 1, 1);
		}
		m_nToggleFlag[0] = 1;
		m_nToggleFlag[2] = 0;
		m_nToggleFlag[1] = 0;
		break;
	}
}

// Original: 0x42f85f 1370
void CStepDlg::RunSteps()
{
	int nUnused;						// [ebp-0x18]  set to 0, never read
	int nResult;							// [ebp-0x24]
	short nCol0;							// [ebp-0x1c]
	short j2;							// [ebp-0x10]
	// this [ebp-0x28]; switch temporary [ebp-0x2c]; esi is saved (used in the 0x1A copy)

	nUnused = 0;
	CString str;						// [ebp-0x14]  EH state 0
	CSgCtrl sg;							// [ebp-0x20]  EH state 1

	// Runs steps until one needs the operator (g_nAutoAdvance == 0) or the procedure ends.
	do {
		BeginWaitCursor();
		g_focusState = 1;
		m_pButton[0]->SetFocus();
		g_curItem = -1;
		m_listLog.ResetContent();
		if (g_bDebug)
			m_btnDebug.ShowWindow(SW_SHOW);
		else
			m_btnDebug.ShowWindow(SW_HIDE);

		str.Format(" Step No = %3d ", g_nCurStep);
		m_staticStepNo.SetWindowText(str);
		str.Format(" %-20s", ((PRC_REC*)m_byRec[g_nCurStep])->szName);
		m_staticStepName.SetWindowText(str);

		if (g_nStepCount <= g_nCurStep) {
			if (g_bDebug && g_nCurStep == g_nStepCount)
				AfxMessageBox(" Debug Mode : Prodedure END ! ");
			if (g_nStepCount < g_nCurStep) {
				str.Format("JUMP NO is NG \nPRC JMP NO = %3d \nPRC END NO = %3d", g_nCurStep, g_nStepCount);
				AfxMessageBox(str, MB_ICONQUESTION | MB_YESNO);	// UNSURE: answer ignored
			}
			OnOK();
			return;
		}

		if (((PRC_REC*)m_byRec[g_nCurStep])->byCode == 0x63 || ((PRC_REC*)m_byRec[g_nCurStep])->byCode == 0x0d) {
			g_nAutoAdvance = 1;
			m_listLog.InsertString(-1, " === SKIP done ===");
		} else {
			if (sg.GetSgType() != 9) {
				nResult = SgSetSignalPatternRgb(((PRC_REC*)m_byRec[g_nCurStep])->bySignal,
					((PRC_REC*)m_byRec[g_nCurStep])->byPattern, ((PRC_REC*)m_byRec[g_nCurStep])->byRgb);
				if (nResult == 0)
					AfxMessageBox(" SG set is NG -> can't set .\n Check DasEdit data ");
			} else if (m_nToggleReg[0] != -1 && m_nToggleReg[1] != -1 && m_nToggleReg[2] != -1
					&& ((PRC_REC*)m_byRec[g_nCurStep])->byRgb <= 0x16
					&& ((PRC_REC*)m_byRec[g_nCurStep])->byRgb >= 0) {
				SetInternalColor(((PRC_REC*)m_byRec[g_nCurStep])->byRgb);
			}
			PrcWait(((PRC_REC*)m_byRec[g_nCurStep])->byWait);
			ShowSignalStatus();
			HideButtons(1);
			HideSliderRows(1);
			HideMessageRows(1);
			HideProductInfo(1);

			switch (((PRC_REC*)m_byRec[g_nCurStep])->byCode) {
			case 0x01:
			case 0x02:
			case 0x19:
			case 0x1b:
			case 0x1c:
			case 0x1d:
			case 0x1e:
			case 0x1f:
				g_nAutoAdvance = 0;		// screens that wait for the operator
				break;
			case 0x1a:					// D-conversion table column
				g_nAutoAdvance = 1;
				nCol0 = ((PRC_REC*)m_byRec[g_nCurStep])->p.dcnvTable.nColumn - 1;
				for (j2 = 0; j2 < 48; j2++)
					g_nDcnvTable[j2][nCol0] = ((PRC_REC*)m_byRec[g_nCurStep])->p.dcnvTable.nRegs[j2];
				break;
			case 0x0a:
			case 0x0b:
				g_nAutoAdvance = 1;
				if (g_bDebug) {
					g_nBtnIds[0] = 1;
					g_nBtnIds[1] = 0;
					ShowButtons();
					g_nSlidersShown = 0;
					g_nAutoAdvance = 0;
				}
				break;
			default:
				g_nAutoAdvance = 1;
				if (g_bDebug) {
					g_nBtnIds[0] = 1;
					g_nBtnIds[1] = 2;
					g_nBtnIds[2] = 0;
					ShowButtons();
					g_nSlidersShown = 0;
					g_nAutoAdvance = 0;
				}
				break;
			}
			m_listLog.ShowWindow(SW_HIDE);
			ExecStep();
		}
		EndWaitCursor();
		if (g_nAutoAdvance == 0) {
			m_listLog.ShowWindow(SW_SHOW);
			break;
		}
		g_nCurStep++;
	} while (1);
}

// Original: 0x42fde8 1274
void CStepDlg::ShowSignalStatus()
{
	CString strAll;						// [ebp-0x28]  EH state 0
	CString strLine;					// [ebp-0x34]  state 1
	CString strMode;					// [ebp-0x14]  state 2
	CString strFh;						// [ebp-0x18]  state 3
	CString strFreqV;						// [ebp-0x20]  state 4
	CString strSyn;					// [ebp-0x24]  state 5
	int iRet;							// [ebp-0x30]  never read
	int dat;							// [ebp-0x3c]
	short nHSync;						// [ebp-0x2c]
	short nVSync;						// [ebp-0x38]
	short nType;						// [ebp-0x10]
	float fFre;						// [ebp-0x1c]
	// this [ebp-0x58]; switch temporaries [ebp-0x5c]/[ebp-0x60]; ?: results [ebp-0x64] .. [ebp-0x70];
	// operator+ temporaries [ebp-0x40] .. [ebp-0x54] (states 6..11) and their pointers [ebp-0x74] .. [ebp-0xa0]

	strLine = "\r\n";

	// Sync / polarity status register (chs item 0x17). Register names starting with '#' have
	// the other bit layout. UNSURE: which monitor families use '#'.
	iRet = g_pEcs->ReadReg(g_chsItems[0x17], &dat, 1);
	nHSync = dat & 1;
	nVSync = (dat & 2) >> 1;
	if (*g_pEcs->GetRegName(g_chsItems[0x17]) == '#') {
		nType = ((dat & 0x3c) >> 2) & 0xf;
		switch (nType) {
		case 10:
			strSyn = "Sync :Ext";
			break;
		case 2:
			strSyn = "Sync :Comp";
			break;
		case 0:
			strSyn = "Sync :Sync_G";
			break;
		}
	} else {
		nType = (dat & 0x0c) >> 2;
		switch (nType) {
		case 0:
			strSyn = "Sync :Ext";
			break;
		case 2:
			strSyn = "Sync :Comp";
			break;
		case 3:
			strSyn = "Sync :Sync_G";
			break;
		}
	}

	// H frequency (chs item 0x15, 0.1 kHz units)
	iRet = g_pEcs->ReadReg(g_chsItems[0x15], &dat, 1);
	fFre = dat / 10.0f;
	if (*g_pEcs->GetRegName(g_chsItems[0x15]) == '#')
		nHSync ? strFh.Format("HFre :+%3.2f[KHz]", fFre) : strFh.Format("HFre :-%3.2f[KHz]", fFre);
	else
		nHSync ? strFh.Format("HFre :-%3.2f[KHz]", fFre) : strFh.Format("HFre :+%3.2f[KHz]", fFre);

	// V frequency (chs item 0x16, 0.01 Hz units). The '#' test uses item 0x15 again (original).
	iRet = g_pEcs->ReadReg(g_chsItems[0x16], &dat, 1);
	fFre = dat / 100.0f;
	if (*g_pEcs->GetRegName(g_chsItems[0x15]) == '#')
		nVSync ? strFreqV.Format("VFre :+%3.2f[Hz]", fFre) : strFreqV.Format("VFre :-%3.2f[Hz]", fFre);
	else
		nVSync ? strFreqV.Format("VFre :-%3.2f[Hz]", fFre) : strFreqV.Format("VFre :+%3.2f[Hz]", fFre);

	// Timing mode number (chs item 0x19, shown 1-based)
	iRet = g_pEcs->ReadReg(g_chsItems[0x19], &dat, 1);
	strMode.Format("Mode :%-3d", dat + 1);

	strAll = strMode + strLine + strFh + strLine + strFreqV + strLine + strSyn;
	m_editSignal.SetWindowText(strAll);
}

// Original: 0x4302e2 14328  (jump table 0x433ada; the common exit 0x433a60 is the end of the switch)
void CStepDlg::ExecStep()
{
	int nValue = 0;						// [ebp-0xab8]  read/write buffer of every job
	CString strResult;						// [ebp-0xab4]  EH state 0
	CFailureDlg dlgFailInfo(this);			// [ebp-0xc94]  state 1
	CFactPresetDlg dlgFactPreset(this);		// [ebp-0x18f8] state 2
	CFactPresetSimpleDlg dlgFac2;		// [ebp-0xa74]  state 3
	CManualSgDlg dlgManual;				// [ebp-0xb60]  state 4
	CSgCtrl sg;							// [ebp-0xb6c]  state 5
	SG_PATTERN* pState = sg.SgGetPatternState();	// [ebp-0x10]
	CGlobals globals;						// [ebp-0xac0]  state 6  UNSURE: unused (only ctor/dtor)
	int i;								// [ebp-0xb68]
	int nStatus;							// [ebp-0xb74]
	int k;								// [ebp-0xb70]
	short table[25];					// [ebp-0xab0]  JOB_MAX_MIN
	short nVNo;							// [ebp-0xa7c]
	short nMax;							// [ebp-0xa78]
	short nMini;							// [ebp-0xb64]
	short nMaxIdx;						// [ebp-0x18]
	short nMinIdx;						// [ebp-0x14]
	// this [ebp-0x194c]; switch temporary [ebp-0x1950]; `str + "..."` temporaries [ebp-0x1940]
	// (state 7), [ebp-0x1944] (state 8), [ebp-0x1948] (state 9) with their pointer spills
	// [ebp-0x1954]/[ebp-0x1958], [ebp-0x195c]/[ebp-0x1960], [ebp-0x1964]/[ebp-0x1968].

	switch (STEPREC(g_nCurStep).byCode) {
	case 0x01:	// ADJUST
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.screen.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.screen.byJumps[i];
		}
		for (i = 0; i < 8; i++) {
			g_nAdjRegs[i] = STEPREC(g_nCurStep).p.screen.nAdjRegs[i];
			g_nMonRegs[i] = -1;
			g_nMonDelays[i] = -1;
		}
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.screen.nMsgIds[i];
		ShowButtons();
		SetupSliders(0);
		ShowMessages();
		break;

	case 0x1d:	// ADJUST with a triggered two-register result
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.result.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.result.byJumps[i];
		}
		for (i = 0; i < 8; i++) {
			g_nAdjRegs[i] = STEPREC(g_nCurStep).p.result.nAdjRegs[i];
			g_nMonRegs[i] = -1;
			g_nMonDelays[i] = -1;
		}
		g_nMonRegs[0] = STEPREC(g_nCurStep).p.result.nMonRegs[0];
		g_nMonRegs[1] = STEPREC(g_nCurStep).p.result.nMonRegs[1];
		g_nMonDelays[0] = 300;
		g_nMonDelays[1] = 300;
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.result.nMsgIds[i];
		ShowButtons();
		SetupSliders(0);
		ShowMessages();
		m_pReadbackValue[2]->SetWindowText("");
		m_pReadbackValue[2]->ShowWindow(SW_SHOW);
		ShowReadback();
		m_pReadbackName[2]->SetWindowText("Result");
		m_pReadbackName[2]->ShowWindow(SW_SHOW);
		break;

	case 0x1c:	// product year / week / serial entry
		m_nProductMode = 1;
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.product.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.product.byJumps[i];
		}
		for (i = 0; i < 6; i++)
			g_nProductRegs[i] = STEPREC(g_nCurStep).p.product.nRegs[i];
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.product.nMsgIds[i];
		ShowMessages();
		ShowButtons();
		ShowProductInfo(1);
		break;

	case 0x1b:	// ADJUST with monitored read-backs
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.screen.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.screen.byJumps[i];
		}
		for (i = 0; i < 8; i++) {
			g_nAdjRegs[i] = STEPREC(g_nCurStep).p.screen.nAdjRegs[i];
			g_nMonRegs[i] = STEPREC(g_nCurStep).p.screen.nMonRegs[i];
			g_nMonDelays[i] = STEPREC(g_nCurStep).p.screen.nMonDelays[i];
		}
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.screen.nMsgIds[i];
		ShowButtons();
		SetupSliders(1);
		ShowMessages();
		ShowReadback();
		break;

	case 0x02:	// MESSAGE
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.screen.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.screen.byJumps[i];
		}
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.screen.nMsgIds[i];
		ShowButtons();
		g_nSlidersShown = 0;
		ShowMessages();
		break;

	case 0x03:	// JOB_SERVICE_SAVE
		if (g_chsItems[10] == 0) {
			m_listLog.InsertString(-1, " JOB_SERVICE_SAVE is not registered !");
		} else {
			m_listLog.InsertString(-1, " === JOB_SERVICE_SAVE done ===");
			nStatus = g_pEcs->WriteReg(g_chsItems[10], nValue, 1);
			if (nStatus != ECS_OK)
				m_listLog.InsertString(-1, " JOB_SERVICE_SAVE is wrong!");
		}
		break;

	case 0x04:	// JOB_USER_SAVE
		if (g_chsItems[11] == 0) {
			m_listLog.InsertString(-1, " JOB_USER_SAVE is not registered !");
		} else {
			m_listLog.InsertString(-1, " === JOB_USER_SAVE done ===");
			nStatus = g_pEcs->WriteReg(g_chsItems[11], nValue, 1);
			if (nStatus != ECS_OK)
				m_listLog.InsertString(-1, " JOB_USER_SAVE is wrong!");
		}
		break;

	case 0x05:	// JOB_COLOR_SAVE
		if (g_chsItems[17] == 0) {
			m_listLog.InsertString(-1, " JOB_COLOR_SAVE is not registered !");
		} else {
			m_listLog.InsertString(-1, " === JOB_COLOR_SAVE done ===");
			nStatus = g_pEcs->WriteReg(g_chsItems[17], nValue, 1);
			if (nStatus != ECS_OK)
				m_listLog.InsertString(-1, " JOB_COLOR_SAVE is wrong!");
		}
		break;

	case 0x06:	// JOB_AUDIO_SAVE
		if (g_chsItems[12] == 0) {
			m_listLog.InsertString(-1, " JOB_AUDIO_SAVE is not registered !");
		} else {
			m_listLog.InsertString(-1, " === JOB_AUDIO_SAVE done ===");
			nStatus = g_pEcs->WriteReg(g_chsItems[12], nValue, 1);
			if (nStatus != ECS_OK)
				m_listLog.InsertString(-1, " JOB_AUDIO_SAVE is wrong!");
		}
		break;

	case 0x07:	// JOB_READ: registers -> V
		m_listLog.InsertString(-1, " === JOB_READ done ===");
		for (i = 0; i < 25; i++) {
			if (STEPREC(g_nCurStep).p.regVar.nRegs[i] == -1)
				break;
			strResult.Format("%02d:Read %-10s -> V%-3d", i + 1,
				g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regVar.nRegs[i]),
				STEPREC(g_nCurStep).p.regVar.byV[i]);
			m_listLog.InsertString(-1, strResult);
			if (STEPREC(g_nCurStep).p.regVar.byV[i] == 0 || STEPREC(g_nCurStep).p.regVar.byV[i] > 100) {
				AfxMessageBox(" V_XX data is NG  -> can't read .\n Set DasEdit data V_(1-100)");
				continue;
			}
			nStatus = g_pEcs->ReadReg(STEPREC(g_nCurStep).p.regVar.nRegs[i], &nValue, 1);
			if (nStatus != ECS_OK) {
				strResult.Format("%02d:%-10s :Read access NG !", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regVar.nRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" REG read is NG -> can't access .\n Check condition ! ");
				g_byVSet[STEPREC(g_nCurStep).p.regVar.byV[i]] = 0;
			} else {
				strResult.Format("%02d:V%-3d = %-6d", i + 1, STEPREC(g_nCurStep).p.regVar.byV[i], nValue);
				m_listLog.InsertString(-1, strResult);
				g_nV[STEPREC(g_nCurStep).p.regVar.byV[i]] = nValue;
				g_byVSet[STEPREC(g_nCurStep).p.regVar.byV[i]] = 1;
			}
		}
		break;

	case 0x08:	// JOB_WRITE: V -> registers
		m_listLog.InsertString(-1, " === JOB_WRITE done ===");
		for (i = 0; i < 25; i++) {
			if (STEPREC(g_nCurStep).p.regVar.nRegs[i] == -1)
				break;
			// UNSURE: V[idx] is read for the log before the range check (idx up to 255), as in the original.
			strResult.Format("%02d:V%-3d = %-6d -> %-10s ", i + 1, STEPREC(g_nCurStep).p.regVar.byV[i],
				g_nV[STEPREC(g_nCurStep).p.regVar.byV[i]],
				g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regVar.nRegs[i]));
			m_listLog.InsertString(-1, strResult);
			if (STEPREC(g_nCurStep).p.regVar.byV[i] == 0 || STEPREC(g_nCurStep).p.regVar.byV[i] > 100) {
				AfxMessageBox(" V_XX data is NG  -> can't write .\n Set DasEdit data V_(1-100)");
				continue;
			}
			if (g_byVSet[STEPREC(g_nCurStep).p.regVar.byV[i]] == 0) {
				strResult.Format("V%-3d does not set the value", STEPREC(g_nCurStep).p.regVar.byV[i]);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(strResult + "\n Check DasEdit data ! ");
				continue;
			}
			nValue = g_nV[STEPREC(g_nCurStep).p.regVar.byV[i]];
			nStatus = g_pEcs->WriteReg(STEPREC(g_nCurStep).p.regVar.nRegs[i], nValue, 1);
			if (nStatus != ECS_OK) {
				strResult.Format("%02d:%-10s :Write access NG !", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regVar.nRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" REG write is NG -> can't access .\n Check condition ! ");
			} else {
				strResult.Format("%02d:%-10s :Write Value = %-6d", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regVar.nRegs[i]),
					g_nV[STEPREC(g_nCurStep).p.regVar.byV[i]]);
				m_listLog.InsertString(-1, strResult);
			}
		}
		break;

	case 0x09:	// JOB_REG_WRITE: constants -> registers
		m_listLog.InsertString(-1, " === JOB_REG_WRITE done ===");
		for (i = 0; i < 25; i++) {
			if (STEPREC(g_nCurStep).p.regWrite.nRegs[i] == -1)
				break;
			nStatus = g_pEcs->WriteReg(STEPREC(g_nCurStep).p.regWrite.nRegs[i],
				STEPREC(g_nCurStep).p.regWrite.nValues[i], 1);
			if (nStatus != ECS_OK) {
				strResult.Format("%02d:%-10s :Write access NG !", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regWrite.nRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" REG write is NG -> can't access .\n Check condition ! ");
			} else {
				strResult.Format("%02d:%-10s :Write Value = %-6d", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.regWrite.nRegs[i]),
					STEPREC(g_nCurStep).p.regWrite.nValues[i]);
				m_listLog.InsertString(-1, strResult);
			}
		}
		break;

	case 0x0a:	// JOB_FACTORY
		m_listLog.InsertString(-1, " === JOB_FACTORY done ===");
		if (sg.GetSgType() == 9) {
			dlgFac2.DoModal();
		} else {
			dlgFactPreset.m_nMode = 0;
			dlgFactPreset.DoModal();
		}
		break;

	case 0x0b:	// JOB_FAIL_INFO
		m_listLog.InsertString(-1, " === JOB_FAIL_INFO done ===");
		dlgFailInfo.DoModal();
		break;

	case 0x0c:	// JOB_MATH
		m_listLog.InsertString(-1, " === JOB_MATH done ===");
		JobMath(STEPREC(g_nCurStep).p.math.szExpr);
		break;

	case 0x0e:	// JOB_ABL
		m_listLog.InsertString(-1, " === JOB_ABL done ===");
		strResult.Format("Read REG = %-10s -> V%-3d", g_pEcs->GetRegName(g_chsItems[20]),
			STEPREC(g_nCurStep).p.abl.byV);
		m_listLog.InsertString(-1, strResult);
		// The box does not stop the job (as in the original).
		if (STEPREC(g_nCurStep).p.abl.byV == 0 || STEPREC(g_nCurStep).p.abl.byV > 100)
			AfxMessageBox(" V_XX data is NG  -> can't read .\n Set DasEdit data V_(1-100)");
		nStatus = g_pEcs->ReadReg(g_chsItems[20], &nValue, 1);
		if (nStatus != ECS_OK) {
			strResult.Format("ABL read is NG -> can't read .");
			m_listLog.InsertString(-1, strResult);
			AfxMessageBox(" ABL read is NG -> can't read .\n Check the condition ! ");
		} else {
			// UNSURE (original behaviour): idx > 100 writes past V[]/Vset[].
			g_nV[STEPREC(g_nCurStep).p.abl.byV] = nValue;
			g_byVSet[STEPREC(g_nCurStep).p.abl.byV] = 1;
			strResult.Format("V%-3d = %-6d", STEPREC(g_nCurStep).p.abl.byV, nValue);
			m_listLog.InsertString(-1, strResult);
		}
		break;

	case 0x0f:	// JOB_RSV_SET
		m_listLog.InsertString(-1, " === JOB_RSV_SET done ===");
		for (i = 0; i < 25; i++) {
			g_nRsvRegs[i] = STEPREC(g_nCurStep).p.rsv.nRegs[i];
			if (g_nRsvRegs[i] == -1)
				continue;
			strResult.Format("RsvREG%-2d = %-10s ", i + 1, g_pEcs->GetRegName(g_nRsvRegs[i]));
			m_listLog.InsertString(-1, strResult);
		}
		break;

	case 0x10:	// JOB_RSV_READ
		m_listLog.InsertString(-1, " === JOB_RSV_READ done ===");
		if (g_nRsvRegs[0] == -1) {
			m_listLog.InsertString(-1, "Reserve read is NG -> not set reserve REG .");
			AfxMessageBox(" Reserve read is NG -> not set reserve REG .\n Check DasEdit data! ");
			break;
		}
		g_byRsvValid = 1;
		for (i = 0; i < 25; i++) {
			if (g_nRsvRegs[i] == -1)
				break;
			nStatus = g_pEcs->ReadReg(g_nRsvRegs[i], &nValue, 1);
			g_nRsvVals[i] = nValue;		// stored even when the read failed
			if (nStatus != ECS_OK) {
				strResult.Format("RsvREG%-2d = %-10s :Read access NG !", i + 1, g_pEcs->GetRegName(g_nRsvRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" REG read is NG -> can't read .\n Check condition ! ");
				g_byRsvValid = 0;
			} else {
				strResult.Format("RsvREG%-2d = %-10s :Read Value = %-6d", i + 1,
					g_pEcs->GetRegName(g_nRsvRegs[i]), g_nRsvVals[i]);
				m_listLog.InsertString(-1, strResult);
			}
		}
		break;

	case 0x11:	// JOB_RSV_WRITE
		m_listLog.InsertString(-1, " === JOB_RSV_WRITE done ===");
		if (g_byRsvValid == 0) {
			m_listLog.InsertString(-1, "Reserve write is NG -> not read reserve REG .");
			AfxMessageBox(" Reserve write is NG -> not read reserve REG .\n Check DasEdit data! ");
			break;
		}
		for (i = 0; i < 25; i++) {
			if (g_nRsvRegs[i] == -1)
				break;
			nValue = g_nRsvVals[i];
			nStatus = g_pEcs->WriteReg(g_nRsvRegs[i], nValue, 1);
			if (nStatus != ECS_OK) {
				strResult.Format("RsvREG%-2d = %-10s :Value = %-6d:Write access NG !", i + 1,
					g_pEcs->GetRegName(g_nRsvRegs[i]), nValue);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" REG write is NG -> can't write .\n Check condition ! ");
			} else {
				strResult.Format("RsvREG%-2d = %-10s :Write Value = %-6d", i + 1,
					g_pEcs->GetRegName(g_nRsvRegs[i]), nValue);
				m_listLog.InsertString(-1, strResult);
			}
		}
		break;

	case 0x15:	// JOB_MAX_MIN
		m_listLog.InsertString(-1, " === JOB_MAX_MIN done ===");
		if (STEPREC(g_nCurStep).p.maxMin.nMode < 1 || STEPREC(g_nCurStep).p.maxMin.nMode > 2) {
			m_listLog.InsertString(-1, "JOB_MAX_MIN is NG -> not read max_or_min .");
			AfxMessageBox(" JOB_MAX_MIN is NG -> not read max_or_min .\n Check DasEdit data! ");
			break;
		}
		nVNo = STEPREC(g_nCurStep).p.maxMin.byResultV;
		if (nVNo == 0) {
			strResult.Format("Result V is NG -> not set value data .");
			m_listLog.InsertString(-1, strResult);
			strResult = strResult + "\n Check DasEdit data! ";
			AfxMessageBox(strResult);
			break;
		}
		for (i = 0; i < 25; i++) {
			table[i] = STEPREC(g_nCurStep).p.maxMin.byV[i];
			if (table[i] == 0)
				break;
			if (g_byVSet[table[i]] == 0) {
				strResult.Format("V[%-03d] is NG -> not set value data .", table[i]);
				m_listLog.InsertString(-1, strResult);
				strResult = strResult + "\n Check DasEdit data! ";
				AfxMessageBox(strResult);
				break;
			}
			strResult.Format("V[%-3d] = %-5d ", table[i], g_nV[table[i]]);
			m_listLog.InsertString(-1, strResult);
		}
		// UNSURE (original behaviour): the loop below reads nList[] past a failed entry from
		// uninitialised stack.
		nMax = g_nV[table[0]];
		nMini = g_nV[table[0]];
		nMaxIdx = 0;
		nMinIdx = 0;
		for (i = 1; i < 25; i++) {
			if (table[i] == 0)
				break;
			if (nMax < g_nV[table[i]]) {
				nMax = g_nV[table[i]];
				nMaxIdx = i;
			}
			if (nMini > g_nV[table[i]]) {
				nMini = g_nV[table[i]];
				nMinIdx = i;
			}
		}
		m_listLog.InsertString(-1, "===== MAX MIN Data =====");
		strResult.Format("Max :V[%-03d] = %-5d ", table[nMaxIdx], nMax);
		m_listLog.InsertString(-1, strResult);
		strResult.Format("Min :V[%-03d] = %-5d ", table[nMinIdx], nMini);
		m_listLog.InsertString(-1, strResult);
		if (STEPREC(g_nCurStep).p.maxMin.nMode == 1) {
			g_nV[nVNo] = nMax;
			m_listLog.InsertString(-1, "===== Result MAX data set =====");
		} else {
			g_nV[nVNo] = nMini;
			m_listLog.InsertString(-1, "===== Result MIN Data set =====");
		}
		g_byVSet[nVNo] = 1;
		strResult.Format("Result V[%-3d] = %-5d ", nVNo, g_nV[nVNo]);
		m_listLog.InsertString(-1, strResult);
		break;

	case 0x12:	// JOB_RGB_MIN_JMP: jump to the step paired with the smallest of three registers
		short nMinV;					// [ebp-0x1914]
		m_listLog.InsertString(-1, " === JOB_RGB_MIN_JMP done ===");
		for (i = 0; i < 3; i++) {
			if (STEPREC(g_nCurStep).p.rgb.nRegs[i] == -1) {
				strResult.Format("REG%d :not registered ", i + 1);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" JOB_RGB_MIN_JMP is NG -> not registered !\n Check DasEdit data! ");
				return;
			}
			if (STEPREC(g_nCurStep).p.rgb.byJumps[i] <= 0 || STEPREC(g_nCurStep).p.rgb.byJumps[i] >= g_nStepCount) {
				strResult.Format("Jump%d is NG : %-3d ", i + 1, STEPREC(g_nCurStep).p.rgb.byJumps[i]);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" JOB_RGB_MIN_JMP is NG -> data is wrong !\n Check DasEdit data! ");
				return;
			}
			nStatus = g_pEcs->ReadReg(STEPREC(g_nCurStep).p.rgb.nRegs[i], &nValue, 1);
			if (nStatus != ECS_OK) {
				strResult.Format("%1d : %-10s :Read access NG !", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox("Read access is NG.\n Check condition ! ");
				return;
			}
			g_nRgbVals[i] = nValue;
			g_nJumps[i] = STEPREC(g_nCurStep).p.rgb.byJumps[i];
			strResult.Format("%1d : %-10s :Read Value = %-6d :Jump no = %-3d", i + 1,
				g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]), nValue, g_nJumps[i]);
			m_listLog.InsertString(-1, strResult);
		}
		if (g_nRgbVals[0] < g_nRgbVals[1]) {
			nMinV = g_nRgbVals[0];
			i = 0;
		} else {
			nMinV = g_nRgbVals[1];
			i = 1;
		}
		if (g_nRgbVals[2] < nMinV) {
			nMinV = g_nRgbVals[2];
			i = 2;
		}
		strResult.Format("MIN = %-10s :Value = %-6d :Jump no = %-3d",
			g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]), nMinV, g_nJumps[i]);
		m_listLog.InsertString(-1, strResult);
		g_nCurStep = g_nJumps[i] - 1;	// RunSteps' auto-advance adds the 1 back
		break;

	case 0x13:	// JOB_RGB_MAX_JMP
		short nMaxV;					// [ebp-0x1924]
		m_listLog.InsertString(-1, " === JOB_RGB_MAX_JMP done ===");
		for (i = 0; i < 3; i++) {
			if (STEPREC(g_nCurStep).p.rgb.nRegs[i] == -1) {
				strResult.Format("REG%d :not registered ", i + 1);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" JOB_RGB_MAX_JMP is NG -> not registered !\n Check DasEdit data! ");
				return;
			}
			if (STEPREC(g_nCurStep).p.rgb.byJumps[i] <= 0 || STEPREC(g_nCurStep).p.rgb.byJumps[i] >= g_nStepCount) {
				strResult.Format("Jump%d is NG : %-3d ", i + 1, STEPREC(g_nCurStep).p.rgb.byJumps[i]);
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox(" JOB_RGB_MAX_JMP is NG -> data is wrong !\n Check DasEdit data! ");
				return;
			}
			nStatus = g_pEcs->ReadReg(STEPREC(g_nCurStep).p.rgb.nRegs[i], &nValue, 1);
			if (nStatus != ECS_OK) {
				// The original says "Write" for this read failure.
				strResult.Format("%1d : %-10s :Write access NG !", i + 1,
					g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]));
				m_listLog.InsertString(-1, strResult);
				AfxMessageBox("Write access is NG.\n Check condition ! ");
				return;
			}
			g_nRgbVals[i] = nValue;
			g_nJumps[i] = STEPREC(g_nCurStep).p.rgb.byJumps[i];
			strResult.Format("%1d : %-10s :Read Value = %-6d :Jump no = %-3d", i + 1,
				g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]), nValue, g_nJumps[i]);
			m_listLog.InsertString(-1, strResult);
		}
		if (g_nRgbVals[0] > g_nRgbVals[1]) {
			nMaxV = g_nRgbVals[0];
			i = 0;
		} else {
			nMaxV = g_nRgbVals[1];
			i = 1;
		}
		if (g_nRgbVals[2] > nMaxV) {
			nMaxV = g_nRgbVals[2];
			i = 2;
		}
		strResult.Format("MAX_REG = %-10s :Value = %-6d :Jump no = %-3d",
			g_pEcs->GetRegName(STEPREC(g_nCurStep).p.rgb.nRegs[i]), nMaxV, g_nJumps[i]);
		m_listLog.InsertString(-1, strResult);
		g_nCurStep = g_nJumps[i] - 1;
		break;

	case 0x14:	// JOB_IRE_SET
		m_listLog.InsertString(-1, " === JOB_IRE_SET done ===");
		strResult.Format("Set IRE = %3d", STEPREC(g_nCurStep).p.ire.nIre);
		m_listLog.InsertString(-1, strResult);
		strResult.Format("Set BOX = %3d", STEPREC(g_nCurStep).p.ire.nBox);
		m_listLog.InsertString(-1, strResult);
		if (STEPREC(g_nCurStep).p.ire.nIre < 0 || STEPREC(g_nCurStep).p.ire.nIre > 100)
			AfxMessageBox(" IRE data is NG  -> can't set .\n Set DasEdit data [IRE]");
		if (STEPREC(g_nCurStep).p.ire.nBox < 0 || STEPREC(g_nCurStep).p.ire.nBox > 100)
			AfxMessageBox(" IRE data is NG  -> can't set .\n Set DasEdit data [IRE]");
		g_nSgIreBox = STEPREC(g_nCurStep).p.ire.nBox;
		g_nSgIreLevel = STEPREC(g_nCurStep).p.ire.nIre;
		pState->nPattern = 13;
		g_nSgCachePattern = 13;
		sg.SgApply();
		if (sg.GetSgType() == 8) {
			g_bManualSgInfo = 1;
			g_manualSgText[0].Format("%3d[IRE],%3d[%%]", g_nSgIreLevel, g_nSgIreBox);
			dlgManual.DoModal();
			g_bManualSgInfo = 0;
		}
		break;

	case 0x16:	// JOB_SG_SET
		m_listLog.InsertString(-1, " === JOB_SG_SET done ===");
		if (STEPREC(g_nCurStep).p.sgSet.nSetReg != -1)
			nStatus = g_pEcs->WriteReg(STEPREC(g_nCurStep).p.sgSet.nSetReg, 1, 1);
		if (STEPREC(g_nCurStep).p.sgSet.nToggleReg[0] != -1) {
			m_nToggleReg[0] = STEPREC(g_nCurStep).p.sgSet.nToggleReg[0];
			m_nToggleFlag[0] = 1;
		}
		if (STEPREC(g_nCurStep).p.sgSet.nToggleReg[1] != -1) {
			m_nToggleReg[1] = STEPREC(g_nCurStep).p.sgSet.nToggleReg[1];
			m_nToggleFlag[1] = 1;
		}
		if (STEPREC(g_nCurStep).p.sgSet.nToggleReg[2] != -1) {
			m_nToggleReg[2] = STEPREC(g_nCurStep).p.sgSet.nToggleReg[2];
			m_nToggleFlag[2] = 1;
		}
		break;

	case 0x17:	// JOB_DCNV_COND
		m_listLog.InsertString(-1, " === JOB_DCNV_COND done ===");
		g_nDcnvCond = 1;
		m_pDcnvDlg->ShowWindow(SW_SHOW);
		g_pStepDlg->MoveWindow(0, 100, 640, 480, TRUE);
		g_nGridCols = STEPREC(g_nCurStep).p.dcnvCond.byCols;
		g_nGridRows = STEPREC(g_nCurStep).p.dcnvCond.byRows;
		g_nDcnvResetReg = STEPREC(g_nCurStep).p.dcnvCond.nResetReg;
		m_pDcnvDlg->DrawGrid();
		g_nDcnvX = 0;
		g_nDcnvY = 0;
		m_pDcnvDlg->MarkPoint(g_nDcnvX, g_nDcnvY);
		for (i = 0; i < 15; i++)
			g_byRowJumps[i] = STEPREC(g_nCurStep).p.dcnvCond.byRowJumps[i];
		break;

	case 0x18:	// JOB_DCNV_RST
		short nBaseReg[11];				// [ebp-0x193c]
		short nVal[11];					// [ebp-0x1910]
		BYTE byCnt[11];				// [ebp-0x1920]
		m_listLog.InsertString(-1, " === JOB_DCNV_RST done ===");
		for (i = 0; i < 11; i++) {
			nBaseReg[i] = STEPREC(g_nCurStep).p.dcnvRst.nBaseRegs[i];
			nVal[i] = STEPREC(g_nCurStep).p.dcnvRst.nValues[i];
			byCnt[i] = STEPREC(g_nCurStep).p.dcnvRst.byCounts[i];
		}
		for (i = 0; i < 11; i++) {
			if (nBaseReg[i] == 0)
				break;
			for (k = 0; k < 0x100; k++) {
				if (byCnt[i] == k)
					break;
				nStatus = g_pEcs->WriteReg(nBaseReg[i] + k, nVal[i], 1);	// result not checked
				strResult.Format("INIT REG = %-10s :Value = %-6d ", g_pEcs->GetRegName(nBaseReg[i] + k), nVal[i]);
				m_listLog.InsertString(-1, strResult);
			}
		}
		break;

	case 0x19:	// DCNV_ADJUST
		if (g_nDcnvCond != 1) {
			m_listLog.InsertString(-1, "Dcnv Condtion (JOB) is not set .");
			AfxMessageBox("Dcnv Condtion (JOB) is not set .\n Check DasEdit data !!! ");
			for (i = 0; i < 2; i++) {
				g_nBtnIds[i] = STEPREC(g_nCurStep).p.dcnvAdj.byBtnIds[i];
				g_nJumps[i] = STEPREC(g_nCurStep).p.dcnvAdj.byJumps[i];
			}
			ShowButtons();
			break;
		}
		g_nDcnvX = STEPREC(g_nCurStep).p.dcnvAdj.byX;
		g_nDcnvY = STEPREC(g_nCurStep).p.dcnvAdj.byY;
		m_pDcnvDlg->MarkPoint(g_nDcnvX, g_nDcnvY);
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.dcnvAdj.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.dcnvAdj.byJumps[i];
		}
		g_nBtnIds[4] = 0;			// at most four buttons
		for (i = 0; i < 8; i++)
			g_nAdjRegs[i] = STEPREC(g_nCurStep).p.dcnvAdj.nAdjRegs[i];
		g_nAdjRegs[4] = 0;			// at most four sliders
		for (i = 0; i < 5; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.dcnvAdj.nMsgIds[i];
		ShowButtons();
		SetupSliders(0);
		ShowMessages();
		break;

	case 0x1e:	// polarity sweep
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.screen.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.screen.byJumps[i];
		}
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.screen.nMsgIds[i];
		JobPolaritySweep();
		ShowButtons();
		ShowMessages();
		break;

	case 0x1f:	// polarity show
		JobPolarityShow();
		for (i = 0; i < 5; i++) {
			g_nBtnIds[i] = STEPREC(g_nCurStep).p.screen.byBtnIds[i];
			g_nJumps[i] = STEPREC(g_nCurStep).p.screen.byJumps[i];
		}
		for (i = 0; i < 8; i++)
			g_nMsgIds[i] = STEPREC(g_nCurStep).p.screen.nMsgIds[i];
		ShowButtons();
		ShowMessages();
		break;
	}
	// 0x0D (SKIP), 0x1A (DCNV table, loaded by RunSteps) and unknown codes do nothing.
}

// Original: 0x433b56 648
void CStepDlg::ShowMessages()
{
	CMsgFile clsMsg;					// [ebp-0x24]  EH state 0
	CString strMsg;						// [ebp-0x28]  state 1
	CString strText;					// [ebp-0x14]  state 2
	CString strLeft;					// [ebp-0x18]  state 3
	CString strRem;					// [ebp-0x20]  state 4
	short i;							// [ebp-0x1c]
	short idx;							// [ebp-0x10]
	// this [ebp-0x40]; temporaries: Mid [ebp-0x2c] (state 5), Left(1) [ebp-0x34] (6) and its
	// bool [ebp-0x30], Left(n) [ebp-0x38] (7), Mid(n+2) [ebp-0x3c] (8); pointer spills [ebp-0x44..0x60]

	for (i = 0; i < 8; i++) {
		if (g_nMsgIds[i] == -1)
			break;
		// hi byte 'A'..'Z' = message table, lo byte = message number
		clsMsg.LoadMsg((g_nMsgIds[i] >> 8) - 'A', g_nMsgIds[i] & 0xff, &strMsg);
		idx = strMsg.Find(":");
		strMsg = strMsg.Mid(idx + 1);
		strText = strMsg;
		for (;;) {
			idx = strText.Find("\\n");			// a literal backslash-n in the .msg text
			if (strText.Left(1) == "#")
				break;
			if (idx == -1) {
				m_listLog.InsertString(-1, strText);
				break;
			}
			strLeft = strText.Left(idx);
			strRem = strText.Mid(idx + 2);
			m_listLog.InsertString(-1, strLeft);
			strText = strRem;
		}
	}
}

// Original: 0x433dde 113  (hides the read-back rows; NAMES.md HideMessageRows / HideReadbackRows)
void CStepDlg::HideMessageRows(short nFrom)
{
	short i;							// [ebp-0x4]
	// this [ebp-0x8]

	if (nFrom < 1 || nFrom > 4)
		return;
	for (i = nFrom - 1; i < 4; i++) {
		m_pReadbackValue[i]->ShowWindow(SW_HIDE);
		m_pReadbackName[i]->ShowWindow(SW_HIDE);
	}
}

// Original: 0x433e4f 134
void CStepDlg::HideSliderRows(short nFrom)
{
	short i;							// [ebp-0x4]
	// this [ebp-0x8]

	if (nFrom < 1 || nFrom > 8)
		return;
	for (i = nFrom - 1; i < 8; i++) {
		m_pSlider[i]->ShowWindow(SW_HIDE);
		m_pSliderEdit[i]->ShowWindow(SW_HIDE);
		m_pSliderName[i]->ShowWindow(SW_HIDE);
	}
}

// Original: 0x433ed5 107
void CStepDlg::HideButtons(short nFrom)
{
	short i;							// [ebp-0x4]
	// this [ebp-0x8]

	if (nFrom < 1 || nFrom > 5)
		return;
	for (i = nFrom - 1; i < 5; i++) {
		m_pButton[i]->ShowWindow(SW_HIDE);
		m_pJumpLabel[i]->ShowWindow(SW_HIDE);
	}
}

// Original: 0x433f40 893
void CStepDlg::ShowButtons()
{
	CString str;						// [ebp-0x10]  EH state 0
	short i;							// [ebp-0x14]
	// this [ebp-0x18]; switch temporary [ebp-0x1c]

	for (i = 0; i < 5; i++) {
		if (g_nBtnIds[i] == 0) {
			HideButtons(i + 1);
			return;
		}
		g_nButtonsShown = i + 1;
		m_pButton[i]->SetWindowText(g_prcButtonLabels[g_nBtnIds[i]]);
		m_pButton[i]->ShowWindow(SW_SHOW);

		switch (m_byRec[g_nCurStep][0x19]) {	// step code
		case 0x01:
		case 0x02:
		case 0x1b:
		case 0x1c:
		case 0x1d:
		case 0x1e:
		case 0x1f:
			g_nJumps[i] = m_byRec[g_nCurStep][0x2f + i];	// L_PrcScreen::jumps
			break;
		case 0x19:
			g_nJumps[i] = m_byRec[g_nCurStep][0x31 + i];	// L_PrcDcnvAdjust::jumps
			// UNSURE: button ids 0x11 / 6 / 0xe by position (PREVIOUS / BYPASS / TILT labels)
			if (i == 2 && g_nBtnIds[i] == 0x11 && g_nJumps[i] == 0) {
				g_nJumps[i] = g_nCurStep - 1;
				if (g_nDcnvX == 1)
					g_nJumps[i] = g_nCurStep;
			}
			if (i == 3 && g_nBtnIds[i] == 6 && g_nJumps[i] == 0)
				g_nJumps[i] = g_byRowJumps[g_nDcnvY - 1];
			if (i == 4 && g_nBtnIds[i] == 0xe && g_nJumps[i] == 0)
				g_nJumps[i] = g_nCurStep;
			break;
		}

		if (g_bDebug) {
			if (g_nBtnIds[i] != 1 && g_nBtnIds[i] != 2
				&& (g_nJumps[i] == 0 || g_nJumps[i] > g_nStepCount)) {
				str.Format("Jump%d :not registered ", i + 1);
				m_listLog.InsertString(-1, str);
				AfxMessageBox(" JUMP data is NG -> not registered !\n Check DasEdit data! ");
			}
			if (g_nAutoAdvance)
				g_nJumps[0] = 0;
			FixupButtonJumps();
			m_pJumpLabel[i]->ShowWindow(SW_SHOW);
			str.Format("%-5d", g_nJumps[i]);
			m_pJumpLabel[i]->SetWindowText(str);
		} else {
			m_pJumpLabel[i]->ShowWindow(SW_HIDE);
		}
	}
}

// Original: 0x4342e8 647
void CStepDlg::ShowReadback()
{
	CString str;						// [ebp-0x18]  EH state 0
	short idx;							// [ebp-0x10]
	int nRet0;							// [ebp-0x14]  stored, never read
	int nValue;							// [ebp-0x1c]
	// this [ebp-0x20]

	HideMessageRows(1);
	g_nReadbacksShown = 0;
	for (idx = 0; idx < 4; idx++)
		g_nMonVals[idx] = 0;

	for (idx = 0; idx < 4; idx++) {
		if (g_nMonRegs[idx] <= 0)
			break;
		g_nReadbacksShown = idx + 1;
		str.Format("%-6s", g_pEcs->GetRegName(g_nMonRegs[idx]));
		m_pReadbackName[idx]->SetWindowText(str);
		if (m_byRec[g_nCurStep][0x19] == 0x1d) {
			// 0x1D adjust-result screen: write the trigger register first (L_PrcAdjustResult)
			g_pEcs->WriteReg(*(short*)&m_byRec[g_nCurStep][0x4a], *(short*)&m_byRec[g_nCurStep][0x4c], 1);
		}
		nRet0 = g_pEcs->ReadReg(g_nMonRegs[idx], &nValue, 1);
		g_nMonVals[idx] = nValue;
		str.Format("%-5d", g_nMonVals[idx]);
		m_pReadbackValue[idx]->SetWindowText(str);
		m_pReadbackName[idx]->ShowWindow(SW_SHOW);
		m_pReadbackValue[idx]->ShowWindow(SW_SHOW);
	}

	if (m_byRec[g_nCurStep][0x19] == 0x1d) {
		// third value row shows the average of the two read-backs
		m_pReadbackValue[2]->ShowWindow(SW_HIDE);
		str.Format("%-5d", (g_nMonVals[0] + g_nMonVals[1]) / 2);
		m_pReadbackValue[2]->SetWindowText(str);
		m_pReadbackValue[2]->ShowWindow(SW_SHOW);
	}
}

// Original: 0x43456f 166
void CStepDlg::ShowProductInfo(int nUnused)
{
	// this [ebp-0x4]
	m_pSliderName[0]->SetWindowText("YEAR");
	m_pSliderName[1]->SetWindowText("WEEK");
	m_pSliderName[2]->SetWindowText("SERIAL");
	m_pProductEdit[0]->ShowWindow(SW_SHOW);
	m_pSliderName[0]->ShowWindow(SW_SHOW);
	m_pProductEdit[1]->ShowWindow(SW_SHOW);
	m_pSliderName[1]->ShowWindow(SW_SHOW);
	m_pProductEdit[2]->ShowWindow(SW_SHOW);
	m_pSliderName[2]->ShowWindow(SW_SHOW);
}

// Original: 0x434615 109
void CStepDlg::HideProductInfo(int nUnused)
{
	// this [ebp-0x4]
	m_pProductEdit[0]->ShowWindow(SW_HIDE);
	m_pSliderName[0]->ShowWindow(SW_HIDE);
	m_pProductEdit[1]->ShowWindow(SW_HIDE);
	m_pSliderName[1]->ShowWindow(SW_HIDE);
	m_pProductEdit[2]->ShowWindow(SW_HIDE);
	m_pSliderName[2]->ShowWindow(SW_HIDE);
}

// Original: 0x434682 1477
void CStepDlg::SetupSliders(short bWide)
{
	CString str;						// [ebp-0x14]  EH state 0
	RECT rcSlider4;						// [ebp-0x28]
	RECT rcEdit;						// [ebp-0x38]
	RECT rcName;						// [ebp-0x4c]
	short i;							// [ebp-0x18]
	short j2;							// [ebp-0x10]
	int nIndex;							// [ebp-0x3c]  stored, never read
	int nValueNum;							// [ebp-0x50]
	// this [ebp-0x54]

	rcSlider4.left = m_nLayout[0];
	rcSlider4.top = m_nLayout[1];
	rcSlider4.right = m_nLayout[2];
	rcSlider4.bottom = m_nLayout[3];
	rcEdit.left = m_nLayout[6];
	rcEdit.top = m_nLayout[1];
	rcEdit.right = m_nLayout[7];
	rcEdit.bottom = m_nLayout[3];
	rcName.left = m_nLayout[8];
	rcName.top = m_nLayout[1];
	rcName.right = m_nLayout[9];
	rcName.bottom = m_nLayout[3];

	if (!bWide) {
		for (i = 0; i < 8; i++) {
			m_pSlider[i]->MoveWindow(&rcSlider4);
			m_pSliderEdit[i]->MoveWindow(&rcEdit);
			m_pSliderName[i]->MoveWindow(&rcName);
			rcSlider4.top += m_nLayout[5];
			rcSlider4.bottom += m_nLayout[5];
			rcEdit.top += m_nLayout[5];
			rcEdit.bottom += m_nLayout[5];
			rcName.top += m_nLayout[5];
			rcName.bottom += m_nLayout[5];
		}
	} else {
		for (i = 0; i < 8; i++) {
			m_pSlider[i]->MoveWindow(&rcSlider4);
			m_pSliderEdit[i]->MoveWindow(&rcEdit);
			m_pSliderName[i]->MoveWindow(&rcName);
			rcSlider4.top += m_nLayout[5] * 2;
			rcSlider4.bottom += m_nLayout[5] * 2;
			rcEdit.top += m_nLayout[5] * 2;
			rcEdit.bottom += m_nLayout[5] * 2;
			rcName.top += m_nLayout[5] * 2;
			rcName.bottom += m_nLayout[5] * 2;
		}
	}

	// Linked sliders: chs slider pairs (A moves B along with it).
	for (i = 0; i < 8; i++)
		g_nLinked[i] = -1;
	if (g_chsBlock->slider.nCount > 0) {
		for (i = 0; i < 8; i++) {
			if (g_nAdjRegs[i] <= 0)
				break;
			for (j2 = 0; j2 < g_chsBlock->slider.nCount; j2++) {
				if (g_chsBlock->slider.nRegA[j2] == g_nAdjRegs[i]) {
					g_nLinked[i] = g_chsBlock->slider.nRegB[j2];
					g_nLinked[i + 1] = -1;	// UNSURE: original writes the next slot (i == 7 runs past the array)
					break;
				}
			}
		}
	}

	HideSliderRows(1);
	g_nSlidersShown = 0;
	for (i = 0; i < 8; i++) {
		if (g_nAdjRegs[i] <= 0)
			return;
		g_nSlidersShown = i + 1;
		str.Format("%-6s", g_pEcs->GetRegName(g_nAdjRegs[i]));
		m_pSliderName[i]->SetWindowText(str);
		g_nRegMax[i] = g_pEcs->GetRegMax(g_nAdjRegs[i]);
		g_nRegMin[i] = g_pEcs->GetRegMin(g_nAdjRegs[i]);
		m_pSlider[i]->SetScrollRange(g_nRegMin[i], g_nRegMax[i]);
		nIndex = g_pEcs->ReadReg(g_nAdjRegs[i], &nValueNum, 1);
		if (g_nRegMin[i] == 0)
			g_nSliderPos[i] = nValueNum;
		else
			g_nSliderPos[i] = SignExtend8(nValueNum);	// signed register: 8-bit two's complement
		m_pSlider[i]->SetScrollPos(g_nSliderPos[i]);
		str.Format("%-5d", g_nSliderPos[i]);
		m_pSliderEdit[i]->SetWindowText(str);
		m_pSlider[i]->ShowWindow(SW_SHOW);
		m_pSliderEdit[i]->ShowWindow(SW_SHOW);
		m_pSliderName[i]->ShowWindow(SW_SHOW);
	}
}

// Original: 0x434c47 223  (ON_MESSAGE WM_USER+0x64, posted by CDcnvPointDlg::OnClickGrid 0x40ac6a)
// UNSURE: the original sets no return value (eax is whatever RunSteps left), so the handler is
// declared void; VC6's ON_MESSAGE macro casts any member pointer. MFC 14's ON_MESSAGE checks the
// LRESULT (WPARAM, LPARAM) type, so the message-map entry needs a cast in the check build.
void CStepDlg::OnGotoStep(WPARAM wParam, LPARAM lParam)
{
	short nCol;							// [ebp-0x4]
	short nRow;							// [ebp-0x8]
	short k;							// [ebp-0xc]
	// this [ebp-0x10]

	m_n8368 = (g_nDcnv4f0 - 1) * g_nDcnv4e8 + g_nDcnv4ec;	// grid cell number, 1-based
	nCol = (m_n8368 - 1) / 48;
	nRow = (m_n8368 - 1) % 48;
	for (k = 1; k < g_nStepCount; k++) {
		if (m_byRec[k][0x19] == 0x19
			&& *(short*)&m_byRec[k][0x1c] == g_nDcnvTable[nRow][nCol]) {	// L_PrcDcnvAdjust::adjRegs[0]
			g_nCurStep = k;
			break;
		}
	}
	RunSteps();
}

// Original: 0x434d26 21
void CStepDlg::OnButton1()
{
	OnStepButton(1);
}

// Original: 0x434d3b 21
void CStepDlg::OnButton2()
{
	OnStepButton(2);
}

// Original: 0x434d50 21
void CStepDlg::OnButton3()
{
	OnStepButton(3);
}

// Original: 0x434d65 21
void CStepDlg::OnButton4()
{
	OnStepButton(4);
}

// Original: 0x434d7a 21
void CStepDlg::OnButton5()
{
	OnStepButton(5);
}

// Original: 0x434d8f 130
void CStepDlg::FixupButtonJumps()
{
	short i;							// [ebp-0x4]
	// this [ebp-0x8]

	for (i = 0; i < 5; i++) {
		if (g_nBtnIds[i] == 1 && g_nJumps[i] == 0)		// OK without a target: next step
			g_nJumps[i] = g_nCurStep + 1;
		if (g_nBtnIds[i] == 2)							// CANCEL: end
			g_nJumps[i] = 0;
	}
}

// Original: 0x434e11 250
void CStepDlg::OnStepButton(short nButton)
{
	// this [ebp-0x4]; switch temporary [ebp-0x8]

	switch (g_nBtnIds[nButton - 1]) {
	case 0:
		AfxMessageBox("Can't use F-X key! ");
		return;
	case 2:
		if (m_nProductMode == 1)
			m_nProductMode = 0;
		OnOK();
		break;
	default:
		if (g_nJumps[nButton - 1] == 0) {
			if (g_bDebug)
				m_listLog.InsertString(-1, "Jump_number is not set. -> Set jump No.(DASEdit) ");
			g_nCurStep++;
		} else {
			g_nCurStep = g_nJumps[nButton - 1];
		}
		if (m_nProductMode == 1)
			WriteProductInfo();
		break;
	}
	if (m_nProductMode == 1)
		m_nProductMode = 0;
	RunSteps();
}

// Original: 0x434f0b 512
void CStepDlg::WriteProductInfo()
{
	CString tmpStr;						// [ebp-0x30]  EH state 0
	char szBufIdx[12];						// [ebp-0x28]  UNSURE: size (12 bytes up to the next local)
	short nYear;						// [ebp-0x18]  UNSURE: sscanf "%d" into a short (as the asm reads it)
	short nWeekBuf;						// [ebp-0x34]
	long lSerial0;						// [ebp-0x1c]
	int nRet;							// [ebp-0x2c]  stored, never read
	short ii;							// [ebp-0x10]
	short nOut;						// [ebp-0x14]
	// this [ebp-0x38]

	m_pProductEdit[0]->GetWindowText(tmpStr);
	strcpy(szBufIdx, tmpStr);
	sscanf(szBufIdx, "%d", &nYear);
	m_pProductEdit[1]->GetWindowText(tmpStr);
	strcpy(szBufIdx, tmpStr);
	sscanf(szBufIdx, "%d", &nWeekBuf);
	m_pProductEdit[2]->GetWindowText(tmpStr);
	strcpy(szBufIdx, tmpStr);
	sscanf(szBufIdx, "%ld", &lSerial0);

	nYear -= 1990;
	if (nYear < 0) {
		AfxMessageBox("Product Year Err!");
		nYear = 0;
	}
	g_pEcs->ClearCache();
	nRet = g_pEcs->WriteReg(g_nProductRegs[0], nYear, 1);

	if (nWeekBuf < 0 || nWeekBuf > 53) {
		AfxMessageBox("Product Week Err!");
		nWeekBuf = 0;
	}
	g_pEcs->ClearCache();
	nRet = g_pEcs->WriteReg(g_nProductRegs[1], nWeekBuf, 1);

	for (ii = 0; ii < 4; ii++) {
		nOut = (lSerial0 >> (ii * 8)) & 0xff;
		g_pEcs->ClearCache();
		nRet = g_pEcs->WriteReg(g_nProductRegs[ii + 2], nOut, 1);
	}
}

// Original: 0x43510b 41  (NAMES.md SignExtend8 copy 3; thiscall, `this` unused)
int CStepDlg::SignExtend8(int nValue)
{
	// this [ebp-0x4]
	if (nValue & 0x80)
		return (nValue & 0x7f) - 0x80;
	return nValue;
}

// Original: 0x435134 19
void CStepDlg::OnOK()
{
	CDialog::OnOK();
}

// Original: 0x435147 11  (ESC does nothing)
void CStepDlg::OnCancel()
{
}

// Original: 0x435152 502
HBRUSH CStepDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr;							// [ebp-0x4]
	// this [ebp-0x8]

	hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush1->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush2->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush6->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush5->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_SCROLLBAR) {
		// the selected slider gets the highlight brush
		if (pWnd == m_pSlider[0] && g_curItem == 0)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[1] && g_curItem == 1)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[2] && g_curItem == 2)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[3] && g_curItem == 3)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[4] && g_curItem == 4)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[5] && g_curItem == 5)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[6] && g_curItem == 6)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
		if (pWnd == m_pSlider[7] && g_curItem == 7)
			return (HBRUSH)g_pBrush7->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x435348 57
void CStepDlg::ResetJobRegs()
{
	// this [ebp-0x4]
	g_nSgCacheSignal = -1;
	g_nSgCachePattern = -1;
	g_nSgCacheRgb = -1;
	g_nSgCache360 = -1;
	g_jobState = 0;
}

// Original: 0x435381 1254
int CStepDlg::SgSetSignalPatternRgb(short nSignal, short nPattern, short nRgb)
{
	short nChg = 0;					// [ebp-0xd0]
	CString str;						// [ebp-0x14]  EH state 0
	CGlobals globals;					// [ebp-0x1c]  state 1
	CManualSgDlg dlgManual(NULL);		// [ebp-0xc0]  state 2
	CSgCtrl sg;							// [ebp-0xc4]  state 3
	SG_PATTERN* pState;					// [ebp-0x10]
	short nInv;						// [ebp-0x20]
	short nPreNum;					// [ebp-0xc8]
	short adjMax;						// [ebp-0xcc]
	// this [ebp-0xe4]; return-value temporaries [ebp-0xd4] [ebp-0xd8] [ebp-0xdc] [ebp-0xe0]

	pState = sg.SgGetPatternState();
	g_jobState = 1;
	g_jobColorState = 1;
	nPreNum = g_mdlBlock->nPre;
	adjMax = g_mdlBlock->nAdj + 100;
	if (nSignal == 201)
		nSignal = g_mdlBlock->nDefaultPre;

	// signal: 1..nPre (PRE), 101..100+nAdj (ADJ), 201 (default), 255 (unchanged)
	if (nSignal < 1 || (nPreNum < nSignal && nSignal <= 100) || (adjMax < nSignal && nSignal <= 200)
		|| (nSignal > 201 && nSignal < 255) || nSignal > 255) {
		str.Format("SIGNAL No.[%3d] is not allowed ! \n Check the data. ", nSignal);
		AfxMessageBox(str);
		return 0;
	}
	if (nSignal != 255 && g_nSgCacheSignal != nSignal) {
		g_nSgCacheSignal = nSignal;
		g_pMdl->SelectTiming(nSignal);
		g_jobState = 0;
		nChg = 1;
	}

	if (nPattern < 0 || (nPattern > 16 && nPattern < 255) || nPattern > 255) {
		str.Format("PATTERN No.[%3d] is not allowed ! \n Check the data. ", nPattern);
		AfxMessageBox(str);
		return 0;
	}
	if (nPattern != 255) {
		if (nPattern != 14) {
			if (g_nSgCachePattern != nPattern) {
				g_nSgCachePattern = nPattern;
				pState->nPattern = nPattern;
				nChg = 1;
			}
		} else {
			// 14 = IRE window: pattern 13 at 100 IRE, 50 % area
			g_nSgIreBox = 50;
			g_nSgIreLevel = 100;
			g_nSgCachePattern = nPattern;
			pState->nPattern = 13;
			nChg = 1;
		}
	}

	if (nRgb < 0 || (nRgb > 6 && nRgb < 10) || (nRgb > 16 && nRgb < 255) || nRgb > 255) {
		str.Format("RGB No.[%3d] is not allowed ! \n Check the data. ", nRgb);
		AfxMessageBox(str);
		return 0;
	}
	if (nRgb != 255) {
		if (nRgb >= 10) {				// 10..16 = colour 0..6 inverted
			nRgb -= 10;
			nInv = 1;
		} else {
			nInv = 0;
		}
		if (g_nSgCacheRgb != nRgb) {
			g_nSgCacheRgb = nRgb;
			pState->nColor = nRgb;
			g_jobColorState = 0;
			nChg = 1;
		}
		if (g_nSgCache360 != nInv) {
			g_nSgCache360 = nInv;
			pState->nInvert = nInv;
			g_jobColorState = 0;
			nChg = 1;
		}
	}

	if (nChg) {
		globals.SgLoadTimingFromModel();
		sg.SgApply();
		if (sg.GetSgType() == 8)		// MANUAL generator: ask the operator
			dlgManual.DoModal();
		g_pChs->WaitSgSettle();
	}
	return 1;
}

// Original: 0x435867 633  (step wait code 1..40 -> Sleep)
void CStepDlg::PrcWait(BYTE byCode)
{
	// this [ebp-0x4]; switch temporary [ebp-0x8]

	switch (byCode) {
	case 1:		Sleep(10);		break;
	case 2:		Sleep(20);		break;
	case 3:		Sleep(30);		break;
	case 4:		Sleep(40);		break;
	case 5:		Sleep(50);		break;
	case 6:		Sleep(60);		break;
	case 7:		Sleep(70);		break;
	case 8:		Sleep(80);		break;
	case 9:		Sleep(90);		break;
	case 10:	Sleep(100);		break;
	case 11:	Sleep(150);		break;
	case 12:	Sleep(200);		break;
	case 13:	Sleep(250);		break;
	case 14:	Sleep(300);		break;
	case 15:	Sleep(350);		break;
	case 16:	Sleep(400);		break;
	case 17:	Sleep(450);		break;
	case 18:	Sleep(500);		break;
	case 19:	Sleep(600);		break;
	case 20:	Sleep(700);		break;
	case 21:	Sleep(800);		break;
	case 22:	Sleep(900);		break;
	case 23:	Sleep(1000);	break;
	case 24:	Sleep(1500);	break;
	case 25:	Sleep(2000);	break;
	case 26:	Sleep(2500);	break;
	case 27:	Sleep(3000);	break;
	case 28:	Sleep(3500);	break;
	case 29:	Sleep(4000);	break;
	case 30:	Sleep(4500);	break;
	case 31:	Sleep(5000);	break;
	case 32:	Sleep(6000);	break;
	case 33:	Sleep(7000);	break;
	case 34:	Sleep(8000);	break;
	case 35:	Sleep(9000);	break;
	case 36:	Sleep(10000);	break;
	case 37:	Sleep(15000);	break;
	case 38:	Sleep(20000);	break;
	case 39:	Sleep(25000);	break;
	case 40:	Sleep(30000);	break;
	}
}

// Original: 0x435b80 583
void CStepDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString str;						// [ebp-0x10]  EH state 0
	short nNewPos4;						// [ebp-0x18]
	short i;							// [ebp-0x14]
	// this [ebp-0x1c]; switch temporary [ebp-0x20]

	if (nSBCode == SB_ENDSCROLL)
		return;
	nNewPos4 = pScrollBar->GetScrollPos();
	for (i = 0; i < 8; i++) {
		if (pScrollBar == m_pSlider[i]) {
			g_curItem = i;
			g_focusState = i + 6;
			break;
		}
	}
	switch (nSBCode) {
	case SB_LINELEFT:
		nNewPos4 = nNewPos4 - 1;
		break;
	case SB_LINERIGHT:
		nNewPos4 = nNewPos4 + 1;
		break;
	case SB_PAGELEFT:
		nNewPos4 = nNewPos4 - 20;
		break;
	case SB_PAGERIGHT:
		nNewPos4 = nNewPos4 + 20;
		break;
	case SB_THUMBPOSITION:
		nNewPos4 = nPos;
		break;
	case SB_THUMBTRACK:
		nNewPos4 = nPos;
		break;
	}
	if (nNewPos4 < g_nRegMin[g_curItem])
		nNewPos4 = g_nRegMin[g_curItem];
	if (nNewPos4 > g_nRegMax[g_curItem])
		nNewPos4 = g_nRegMax[g_curItem];
	g_nNewValue = nNewPos4;
	g_pEcs->WriteReg(g_nAdjRegs[g_curItem], g_nNewValue, 1);
	g_nSliderPos[g_curItem] = g_nNewValue;
	str.Format("%-5d", g_nNewValue);
	m_pSliderEdit[g_curItem]->SetWindowText(str);
	pScrollBar->SetScrollPos(g_nNewValue);
	if (g_focusState == 6)
		g_focusState = g_nButtonsShown;
	else
		g_focusState--;
	HandleTabKey();

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

// JobMath token / operator-stack element (8 bytes: CString + type + priority). Its compiler-made
// constructor and destructor are the COMDATs 0x438820 / 0x438840 (NAMES.md ConstructElement /
// DestructElement) passed to the `eh vector constructor iterator'.
// UNSURE: struct and member names.
struct JOBTOKEN
{
	CString	str;						/*0x0*/
	short	nType;						/*0x4*/	// 1 name, 2 operator, 3 number
	short	nPrio;						/*0x6*/	// 1 '(' .. 5 operand / ')'
};

// Original: 0x435ddf 3655
void CStepDlg::JobMath(char* pszExpr)
{
	// Evaluates "Vn=expr" (.prc code 0x0C): tokenise, replace Vn by its value, convert to postfix
	// (shunting yard) and evaluate in float; the result goes to the left-hand Vn.
	JOBTOKEN srcTok[30];					// [ebp-0x3e8]  EH state 0 (FuncInfo 0x456808, maxState 12)
	CString strCode = "";				// [ebp-0x14c]  state 1
	CString strVNo = "";				// [ebp-0x474]  state 2
	JOBTOKEN stack[30];					// [ebp-0x148]  state 3  operator stack ([1] = "BOTTOM")
	CString polish[30];					// [ebp-0x460]  state 4  postfix output
	CString strMsg;						// [ebp-0x164]  state 5
	char szExpr[60];					// [ebp-0x48]
	short i;							// [ebp-0x15c]
	short nCnt;							// [ebp-0x50]   token count (1-based)
	int length;							// [ebp-0x54]
	char dat[12];					// [ebp-0x470]  UNSURE: size
	char szTop[4];						// [ebp-0x464]  UNSURE: size (only [0], [1] used)
	char szVar[12];					// [ebp-0x158]  UNSURE: size
	short no;							// [ebp-0x2f8]
	short nStkPtr;							// [ebp-0x58]   operator stack pointer
	short nOut;							// [ebp-0x4c]
	short nPos;							// [ebp-0x160]  value stack pointer
	float fStk[100];					// [ebp-0x2f4]  value stack ([0] unused)  UNSURE: size
	// Temporaries: CString [ebp-0x478], [ebp-0x47c] (operator+, states 6/7), [ebp-0x480],
	// [ebp-0x484], [ebp-0x48c], [ebp-0x490] (Mid, states 8..11); bool [ebp-0x488]; switch temps
	// [ebp-0x4ac], [ebp-0x4b0], [ebp-0x4bc], [ebp-0x4c8], [ebp-0x4dc]; ftol temp [ebp-0x4e0];
	// __iscsym result [ebp-0x498]; this [ebp-0x494].
	// The "" literals are the zero dwords 0x460518..0x460530 (VC6 put all-zero string literals in .bss).

	strcpy(szExpr, pszExpr);
	for (i = 0; i < 30; i++)
		srcTok[i].nType = 0;
	strMsg.Format("%-40s ", pszExpr);
	m_listLog.InsertString(-1, strMsg);

	// ---- tokenise ----
	nCnt = 1;
	length = strlen(szExpr);
	for (i = 0; i < length; i++) {
		// The original materialises this condition as 0/1 in a temp and compares it with 0 (a plain
		// `if (a || b)` branches directly, as the isalpha test below does): the || value is an
		// operand of a comparison. UNSURE: `!= 0` vs `? 1 : 0` vs __iscsym(c) != 0 (same code).
		if ((isalnum(szExpr[i]) || szExpr[i] == '_') != 0) {
			if (isalpha(szExpr[i]) || szExpr[i] == '_') {
				srcTok[nCnt].nType = 1;
				strCode = strCode + szExpr[i];
			} else if (isdigit(szExpr[i])) {
				if (srcTok[nCnt].nType == 0)
					srcTok[nCnt].nType = 3;
				strCode = strCode + szExpr[i];
			}
		} else {
			switch (szExpr[i]) {
			case '&':
			case '(':
			case ')':
			case '*':
			case '+':
			case '-':
			case '/':
				if ("" != strCode) {
					srcTok[nCnt].str = strCode;
					srcTok[nCnt + 1].str = szExpr[i];
					srcTok[nCnt + 1].nType = 2;
					strCode = "";
					nCnt = nCnt + 2;
				} else {
					srcTok[nCnt].str = szExpr[i];
					srcTok[nCnt].nType = 2;
					strCode = "";
					nCnt++;
				}
				break;
			case '=':
				strVNo = strCode;
				strCode = "";
				break;
			}
		}
	}
	if ("" != strCode)
		srcTok[nCnt].str = strCode;
	else
		nCnt--;

	// ---- priorities ----
	for (i = 1; i <= nCnt; i++) {
		switch (srcTok[i].nType) {
		case 1:
		case 3:
			srcTok[i].nPrio = 5;
			break;
		case 2:
			strncpy(szTop, srcTok[i].str.Mid(0, 1), 1);
			szTop[1] = 0;
			switch (szTop[0]) {
			case ')':
				srcTok[i].nPrio = 5;
				break;
			case '^':					// never produced by the tokeniser
				srcTok[i].nPrio = 4;
				break;
			case '*':
			case '/':
				srcTok[i].nPrio = 3;
				break;
			case '+':
			case '-':
			case '&':
				srcTok[i].nPrio = 2;
				break;
			case '(':
				srcTok[i].nPrio = 1;
				break;
			}
			break;
		}
	}

	// ---- variables ----
	for (i = 1; i <= nCnt; i++) {
		if (srcTok[i].nType == 1 && srcTok[i].str.GetAt(0) == 'V') {
			strcpy(szVar, srcTok[i].str);
			no = atoi(szVar + 1);
			if (no > 0 && no <= 100) {
				if (g_byVSet[no]) {
					srcTok[i].str.Format("%d", g_nV[no]);
					strMsg.Format("V%-3d:Value = %-6d", no, g_nV[no]);
					m_listLog.InsertString(-1, strMsg);
				} else {
					srcTok[i].str.Format("%d", 0);
					strMsg.Format("V%-3d:Value is not set. ( =0 )", no);
					m_listLog.InsertString(-1, strMsg);
				}
			}
		}
	}

	// ---- infix to postfix ----
	nStkPtr = 1;
	nOut = 1;
	stack[1].str = "BOTTOM";
	stack[1].nPrio = 0;
	for (i = 1; i <= nCnt; i++) {
		strncpy(szTop, srcTok[i].str.Mid(0, 1), 1);
		szTop[1] = 0;
		switch (szTop[0]) {
		case '(':
			nStkPtr++;
			stack[nStkPtr].str = srcTok[i].str;
			stack[nStkPtr].nPrio = srcTok[i].nPrio;
			break;
		case ')':
			do {
				polish[nOut] = stack[nStkPtr].str;
				nOut++;
				nStkPtr--;
			} while ("(" != stack[nStkPtr].str.Mid(0, 1));
			nStkPtr--;
			break;
		default:
			while (nStkPtr - 1) {
				if (srcTok[i].nPrio <= stack[nStkPtr].nPrio) {
					polish[nOut] = stack[nStkPtr].str;
					nOut++;
					nStkPtr--;
				} else
					break;
			}
			nStkPtr++;
			stack[nStkPtr].str = srcTok[i].str;
			stack[nStkPtr].nPrio = srcTok[i].nPrio;
			break;
		}
	}
	while (nStkPtr - 1) {
		polish[nOut] = stack[nStkPtr].str;
		nOut++;
		nStkPtr--;
	}

	// ---- evaluate ----
	// UNSURE: ORIGINAL quirk kept: the loop runs to n (token count), not nOut; parentheses make
	// n > nOut - 1 and the extra out[] entries are empty strings (parsed by sscanf as nothing).
	nPos = 1;
	for (i = 1; i <= nCnt; i++) {
		strncpy(szTop, polish[i].Mid(0, 1), 1);
		szTop[1] = 0;
		switch (szTop[0]) {
		case '+':
			fStk[nPos - 2] = fStk[nPos - 2] + fStk[nPos - 1];
			nPos--;
			break;
		case '-':
			fStk[nPos - 2] = fStk[nPos - 2] - fStk[nPos - 1];
			nPos--;
			break;
		case '*':
			fStk[nPos - 2] = fStk[nPos - 2] * fStk[nPos - 1];
			nPos--;
			break;
		case '/':
			fStk[nPos - 2] = fStk[nPos - 2] / fStk[nPos - 1];
			nPos--;
			break;
		case '&':
			fStk[nPos - 2] = (float)((short)fStk[nPos - 2] & (short)fStk[nPos - 1]);
			nPos--;
			break;
		default:
			strcpy(dat, polish[i]);
			sscanf(dat, "%f", &fStk[nPos]);
			nPos++;
			break;
		}
	}

	// ---- store ----
	if (strVNo.GetAt(0) == 'V') {
		strcpy(szVar, strVNo);
		no = atoi(szVar + 1);
		if (no > 0 && no < 100) {		// UNSURE: ORIGINAL asymmetry kept (reads allow V100, the store does not)
			g_nV[no] = (short)fStk[1];
			g_byVSet[no] = 1;
			strMsg.Format("V%-3d:Value = %-6d", no, g_nV[no]);
			m_listLog.InsertString(-1, strMsg);
		}
	}
}

// Original: 0x436cc3 1408
int CStepDlg::ApplySliderStep()
{
	CString str;						// [ebp-0x10]  EH state 0 (FuncInfo 0x456888, maxState 2)
	CString strMon1;						// [ebp-0x1c]  state 1
	int i;								// [ebp-0x14]
	int iRet;							// [ebp-0x18]  ReadReg result, not used
	int nValueNum;							// [ebp-0x20]
	// return-value temps [ebp-0x24], [ebp-0x28], [ebp-0x2c], [ebp-0x30]; switch temp [ebp-0x38];
	// this [ebp-0x34]

	if (g_curItem == -1) {
		// no slider selected: only redraw the thumbs
		for (i = 0; i < 8; i++) {
			if (g_nAdjRegs[i] == -1)
				return 1;
			m_pSlider[i]->SetScrollPos(g_nSliderPos[i]);
		}
		return 0;
	}

	switch (g_nStep) {
	case 32000:							// Home
		g_nNewValue = g_nRegMax[g_curItem];
		break;
	case -32000:						// End
		g_nNewValue = g_nRegMin[g_curItem];
		break;
	case 20:							// Page Up
		g_nNewValue = g_nSliderPos[g_curItem] + 20;
		break;
	case -20:							// Page Down
		g_nNewValue = g_nSliderPos[g_curItem] - 20;
		break;
	case 1:
		g_nNewValue = g_nSliderPos[g_curItem] + 1;
		break;
	case -1:
		g_nNewValue = g_nSliderPos[g_curItem] - 1;
		break;
	case 0:
		g_nNewValue = g_nSliderPos[g_curItem];
		break;
	default:
		return 0;
	}
	if (g_nNewValue < g_nRegMin[g_curItem])
		g_nNewValue = g_nRegMin[g_curItem];
	if (g_nNewValue > g_nRegMax[g_curItem])
		g_nNewValue = g_nRegMax[g_curItem];

	g_pEcs->WriteReg(g_nAdjRegs[g_curItem], g_nNewValue, 1);
	if (g_nLinked[g_curItem] != -1)
		g_pEcs->WriteReg(g_nLinked[g_curItem], g_nNewValue, 1);
	g_nSliderPos[g_curItem] = g_nNewValue;

	for (i = 0; i < 8; i++) {
		if (g_nAdjRegs[i] == -1)
			break;
		m_pSlider[i]->SetScrollPos(g_nSliderPos[i]);
		str.Format("%-5d", g_nSliderPos[i]);
		m_pSliderEdit[i]->SetWindowText(str);
	}

	for (i = 0; i < 4; i++) {
		if (g_nMonRegs[i] == -1)
			break;
		if (g_nMonDelays[i] > 0)
			Sleep(g_nMonDelays[i]);
		if (m_byRec[g_nCurStep][0x19] == 0x1d) {
			// 0x1D: pulse the trigger register before each read-back
			g_pEcs->WriteReg(*(short*)&m_byRec[g_nCurStep][0x4a], *(short*)&m_byRec[g_nCurStep][0x4c], 1);
			Sleep(g_nMonDelays[i]);
		}
		iRet = g_pEcs->ReadReg(g_nMonRegs[i], &nValueNum, 1);
		g_nMonVals[i] = nValueNum;
		m_pReadbackValue[i]->ShowWindow(SW_HIDE);
		strMon1.Format("%-5d", g_nMonVals[i]);
		m_pReadbackValue[i]->SetWindowText(strMon1);
		m_pReadbackValue[i]->ShowWindow(SW_SHOW);
	}

	if (m_byRec[g_nCurStep][0x19] == 0x1d) {
		// third read-back field = average of the first two
		m_pReadbackValue[2]->ShowWindow(SW_HIDE);
		strMon1.Format("%-5d", (g_nMonVals[0] + g_nMonVals[1]) / 2);
		m_pReadbackValue[2]->SetWindowText(strMon1);
		m_pReadbackValue[2]->ShowWindow(SW_SHOW);
	}
	return 1;
}

// Original: 0x437243 373
void CStepDlg::ApplySliderEdit()
{
	CString str;						// [ebp-0x10]  EH state 0 (FuncInfo 0x4568b8, maxState 2)
	int nValue;							// [ebp-0x14]
	// temps: Left() CString [ebp-0x1c] (state 1), bool [ebp-0x18], [ebp-0x24]/[ebp-0x28]; this [ebp-0x20]

	m_pSliderEdit[g_curItem]->GetWindowText(str);
	nValue = atoi(str);
	if (str.Left(2) == "0 ") {
		nValue = 0;
	} else if (nValue == 0) {
		// not a number: restore the edit
		str.Format("%-5d", g_nSliderPos[g_curItem]);
		m_pSliderEdit[g_curItem]->SetWindowText(str);
		return;
	}
	g_nSliderPos[g_curItem] = nValue;
	g_nStep = 0;
	ApplySliderStep();
	if (g_focusState == 6)
		g_focusState = g_nButtonsShown;
	else
		g_focusState--;
	HandleTabKey();
}

// Original: 0x4373b8 1555
void CStepDlg::HandleTabKey()
{
	// Focus order: 0 = log list, 1..5 = F1..F5 buttons, 6..13 = slider edits, 14..16 = product edits.
	CString str;						// [ebp-0x10]  EH state 0 (FuncInfo 0x4568e8, maxState 1); never used
	// switch temps [ebp-0x18], [ebp-0x1c]; this [ebp-0x14]

	if (g_bShiftDown == 0) {
		switch (g_focusState) {
		case 0:
			g_focusState = 1;
			m_pButton[0]->SetFocus();
			return;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			if (g_focusState < g_nButtonsShown) {
				m_pButton[g_focusState]->SetFocus();
				g_focusState++;
				return;
			}
			if (g_focusState == g_nButtonsShown && g_nSlidersShown != 0) {
				m_pSliderEdit[0]->SetFocus();
				g_curItem = 0;
				g_nStep = 0;
				ApplySliderStep();
				g_focusState = 6;
				return;
			}
			if (g_focusState == g_nButtonsShown && g_nSlidersShown == 0) {
				if (m_nProductMode == 1) {
					g_focusState = 14;
					m_pProductEdit[0]->SetFocus();
					return;
				}
				g_focusState = 0;
				g_curItem = -1;
				g_nStep = 0;
				ApplySliderStep();
				m_listLog.SetFocus();
				return;
			}
			// fall through (ORIGINAL: no break)
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
			if (g_focusState < g_nSlidersShown + 5) {
				m_pSliderEdit[g_focusState - 5]->SetFocus();
				g_curItem = g_focusState - 5;
				g_nStep = 0;
				ApplySliderStep();
				g_focusState++;
				return;
			}
			if (g_focusState >= g_nSlidersShown + 5) {
				m_listLog.SetFocus();
				g_focusState = 0;
				g_curItem = -1;
				g_nStep = 0;
				ApplySliderStep();
				return;
			}
			// fall through
		case 14:
		case 15:
		case 16:
			if (g_focusState < 16) {
				g_focusState++;
				m_pProductEdit[g_focusState - 14]->SetFocus();
				return;
			}
			m_listLog.SetFocus();
			g_focusState = 0;
			g_curItem = -1;
			g_nStep = 0;
			ApplySliderStep();
			return;
		}
		return;
	}

	// Shift+Tab: backwards
	switch (g_focusState) {
	case 0:
		if (g_nSlidersShown == 0) {
			if (m_nProductMode == 0) {
				g_focusState = g_nButtonsShown;
				m_pButton[g_focusState - 1]->SetFocus();
			} else {
				g_focusState = 16;
				m_pProductEdit[2]->SetFocus();
				return;
			}
			return;
		}
		g_focusState = g_nSlidersShown + 5;
		m_pSliderEdit[g_focusState - 6]->SetFocus();
		g_curItem = g_focusState - 6;
		g_nStep = 0;
		ApplySliderStep();
		return;
	case 1:
		m_listLog.SetFocus();
		g_focusState = 0;
		g_curItem = -1;
		g_nStep = 0;
		ApplySliderStep();
		return;
	case 2:
	case 3:
	case 4:
	case 5:
		g_focusState--;
		m_pButton[g_focusState - 1]->SetFocus();
		return;
	case 6:
		g_focusState = g_nButtonsShown;
		m_pButton[g_focusState - 1]->SetFocus();
		g_curItem = -1;
		g_nStep = 0;
		ApplySliderStep();
		return;
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
		g_focusState--;
		m_pSliderEdit[g_focusState - 6]->SetFocus();
		g_curItem = g_focusState - 6;
		g_nStep = 0;
		ApplySliderStep();
		return;
	case 14:
	case 15:
	case 16:
		if (g_focusState > 14) {
			g_focusState--;
			m_pProductEdit[g_focusState - 14]->SetFocus();
			return;
		}
		g_focusState = g_nButtonsShown;
		m_pButton[g_focusState - 1]->SetFocus();
		g_curItem = -1;
		g_nStep = 0;
		ApplySliderStep();
		return;
	}
}

// Original: 0x437a15 930
BOOL CStepDlg::PreTranslateMessage(MSG* pMsg)
{
	int i;								// [ebp-0x4]
	// switch temps [ebp-0xc] (wParam), [ebp-0x10] (focus); this [ebp-0x8]

	if (pMsg->message == WM_KEYUP && pMsg->wParam == VK_SHIFT)
		g_bShiftDown = 0;
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_SHIFT)
			g_bShiftDown = 1;
		switch (pMsg->wParam) {
		case VK_TAB:
			HandleTabKey();
			return TRUE;
		case VK_F1:
			OnStepButton(1);
			return TRUE;
		case VK_F2:
			OnStepButton(2);
			return TRUE;
		case VK_F3:
			OnStepButton(3);
			return TRUE;
		case VK_F4:
			OnStepButton(4);
			return TRUE;
		case VK_F5:
			OnStepButton(5);
			return TRUE;
		case 'K':						// the button labelled OK (id 1)
			for (i = 0; i < 5; i++) {
				if (g_nBtnIds[i] == 1)
					OnStepButton(i + 1);
			}
			return TRUE;
		case 'C':						// CANCEL (id 2)
			for (i = 0; i < 5; i++) {
				if (g_nBtnIds[i] == 2)
					OnStepButton(i + 1);
			}
			return TRUE;
		case 'J':						// READJUST (id 3)
			for (i = 0; i < 5; i++) {
				if (g_nBtnIds[i] == 3)
					OnStepButton(i + 1);
			}
			return TRUE;
		case 'Q':						// Q..I: jump to slider 1..8
			g_focusState = 5;
			HandleTabKey();
			return TRUE;
		case 'W':
			g_focusState = 6;
			HandleTabKey();
			return TRUE;
		case 'E':
			g_focusState = 7;
			HandleTabKey();
			return TRUE;
		case 'R':
			g_focusState = 8;
			HandleTabKey();
			return TRUE;
		case 'T':
			g_focusState = 9;
			HandleTabKey();
			return TRUE;
		case 'Y':
			g_focusState = 10;
			HandleTabKey();
			return TRUE;
		case 'U':
			g_focusState = 11;
			HandleTabKey();
			return TRUE;
		case 'I':
			g_focusState = 12;
			HandleTabKey();
			return TRUE;
		case VK_HOME:
			g_nStep = 32000;
			ApplySliderStep();
			return TRUE;
		case VK_END:
			g_nStep = -32000;
			ApplySliderStep();
			return TRUE;
		case VK_PRIOR:
			g_nStep = 20;
			ApplySliderStep();
			return TRUE;
		case VK_NEXT:
			g_nStep = -20;
			ApplySliderStep();
			return TRUE;
		case VK_UP:
			g_nStep = 1;
			ApplySliderStep();
			return TRUE;
		case VK_DOWN:
			g_nStep = -1;
			ApplySliderStep();
			return TRUE;
		case VK_ESCAPE:
			OnOK();
			return TRUE;
		case VK_RETURN:
			switch (g_focusState) {
			case 0:
				return TRUE;
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
				OnStepButton(g_focusState);
				return TRUE;
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
				ApplySliderEdit();
				return TRUE;
			}
			break;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x437ea5 1333
void CStepDlg::JobPolaritySweep()
{
	// For the std MPU block selected by the model's UMT_NO: in every user mode, toggle the second
	// register of the block (polarity), then pulse the block's post register.
	// UNSURE: the three ints zeroed first and the three extra CStrings are unused (copied code).
	int i;								// [ebp-0x34]
	int j;								// [ebp-0x40]
	int l;								// [ebp-0x50]
	int m;								// [ebp-0x60]
	int nNum = 0;					// [ebp-0x5c]
	int nCount = 0;					// [ebp-0x3c]
	int nMax = 0;					// [ebp-0x28]
	int nErrCode;							// [ebp-0x58]
	BYTE block;						// [ebp-0x88]
	BYTE index;						// [ebp-0x4c]
	int dat;							// [ebp-0x84]
	ECS_GROUP stGroup;					// [ebp-0x80]
	CString str;						// [ebp-0x14]  EH state 0 (FuncInfo 0x456910, maxState 5); formatted, never shown
	CString strPol;						// [ebp-0x54]  state 1
	CString strMsg;						// [ebp-0x48]  state 2
	CString strVal;						// [ebp-0x38]  state 3
	CGlobals gb;						// [ebp-0x1c]  state 4
	int nBlockCnt;						// [ebp-0x44]
	int nGroup;						// [ebp-0x24]
	int nModes;							// [ebp-0x30]
	short nUmt;							// [ebp-0x2c]
	int nBytes;							// [ebp-0x10]
	int regCode;							// [ebp-0x20]
	// GetGroup() return temp [ebp-0xa8]; this [ebp-0xac]

	nBlockCnt = g_pStd->GetBlockCount();
	nGroup = g_pEcs->GetGroupCount();
	g_pEcs->ClearCache();
	gb.RunStdSequenceA();
	nUmt = 0;
	for (i = 0; i < nBlockCnt; i++) {
		if (g_stdBlock->block[i].byRows >= 1) {
			nUmt++;
			if ((WORD)g_mdlBlock->nUmtNo == nUmt) {
				nErrCode = g_pEcs->ReadReg(g_chsItems[6], &nModes, 1);
				nBytes = g_stdBlock->block[i].byCount;
				for (l = 0; l < nModes; l++) {
					// select user mode m in every group that has an arg-B source
					for (m = 0; m < nGroup; m++) {
						stGroup = g_pEcs->GetGroup(m);
						if (stGroup.nArgBSource == 0)
							continue;
						stGroup.cArgB = l;
						g_pEcs->SetGroup(m, stGroup);
					}
					for (j = 0; j < nBytes; j++) {
						block = g_stdBlock->block[i].byBlock;
						index = g_stdBlock->block[i].byIndex[j];
						regCode = (block << 8) + index;
						g_pEcs->ClearCache();
						nErrCode = g_pEcs->ReadReg(regCode, &dat, 0);
						if (nErrCode == ECS_ERR_COMM) {
							AfxMessageBox("Check RS232C line");
							return;
						}
						if (nErrCode == ECS_OK) {
							str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(regCode), dat, (short)dat);
							if (j == 1) {
								if (dat == 0)
									dat = 1;
								else
									dat = 0;
								nErrCode = g_pEcs->WriteReg(regCode, dat, 1);
								if (nErrCode == ECS_ERR_COMM) {
									AfxMessageBox("Check RS232C line");
									return;
								}
								if (nErrCode == ECS_OK)
									str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(regCode), dat, (short)dat);
								else
									str.Format("%-15s:Read =err= ", g_pEcs->GetRegName(regCode));
							}
						} else {
							str.Format("%-15s:Read =err= ", g_pEcs->GetRegName(regCode));
						}
					}
				}
				if (g_stdBlock->block[i].nPostReg != 0) {
					nErrCode = g_pEcs->WriteReg(g_stdBlock->block[i].nPostReg, 0, 1);
					Sleep(2000);
					str.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[i].nPostReg));
				}
				// UNSURE: ORIGINAL: writes register code 1 with the last value read (looks like a
				// leftover; kept as in the binary)
				regCode = 1;
				nErrCode = g_pEcs->WriteReg(regCode, dat, 1);
				g_pEcs->ClearCache();
				gb.RunStdSequenceB();
				break;
			}
		}
	}
}

// Original: 0x4383da 964
void CStepDlg::JobPolarityShow()
{
	// Same walk as JobPolaritySweep, read only: logs mode 1's polarity register.
	int i;								// [ebp-0x34]
	int j;								// [ebp-0x40]
	int l;								// [ebp-0x50]
	int m;								// [ebp-0x60]
	int nNum = 0;					// [ebp-0x5c]
	int nCount = 0;					// [ebp-0x3c]
	int nMax = 0;					// [ebp-0x28]
	int nErrCode;							// [ebp-0x58]
	BYTE block;						// [ebp-0x8c]
	BYTE index;						// [ebp-0x4c]
	int dat;							// [ebp-0x88]
	ECS_GROUP stGroup;					// [ebp-0x84]
	CString str;						// [ebp-0x14]  EH state 0 (FuncInfo 0x456958, maxState 6)
	CString strTmp;						// [ebp-0x64]  state 1
	CString strPol;						// [ebp-0x54]  state 2
	CString strMsg;						// [ebp-0x48]  state 3
	CString strVal;						// [ebp-0x38]  state 4
	CGlobals gb;						// [ebp-0x1c]  state 5
	int nBlockCnt;						// [ebp-0x44]
	int nGroup;						// [ebp-0x24]
	int nModes;							// [ebp-0x30]
	short nUmt;							// [ebp-0x2c]
	int nBytes;							// [ebp-0x10]
	int regCode;							// [ebp-0x20]
	// GetGroup() return temp [ebp-0xac]; this [ebp-0xb0]

	nBlockCnt = g_pStd->GetBlockCount();
	nGroup = g_pEcs->GetGroupCount();
	g_pEcs->ClearCache();
	gb.RunStdSequenceA();
	nUmt = 0;
	for (i = 0; i < nBlockCnt; i++) {
		if (g_stdBlock->block[i].byRows >= 1) {
			nUmt++;
			if ((WORD)g_mdlBlock->nUmtNo == nUmt) {
				nErrCode = g_pEcs->ReadReg(g_chsItems[6], &nModes, 1);
				nBytes = g_stdBlock->block[i].byCount;
				for (l = 0; l < nModes; l++) {
					for (m = 0; m < nGroup; m++) {
						stGroup = g_pEcs->GetGroup(m);
						if (stGroup.nArgBSource == 0)
							continue;
						stGroup.cArgB = l;
						g_pEcs->SetGroup(m, stGroup);
					}
					for (j = 0; j < nBytes; j++) {
						block = g_stdBlock->block[i].byBlock;
						index = g_stdBlock->block[i].byIndex[j];
						regCode = (block << 8) + index;
						g_pEcs->ClearCache();
						nErrCode = g_pEcs->ReadReg(regCode, &dat, 0);
						if (nErrCode == ECS_ERR_COMM) {
							AfxMessageBox("Check RS232C line");
							return;
						}
						if (nErrCode == ECS_OK) {
							if (l == 0 && j == 1) {
								str.Format("Mode1 Polality(H) : %-5d", dat);
								m_listLog.InsertString(-1, str);
							}
						} else {
							str.Format("%-15s:Read =err= ", g_pEcs->GetRegName(regCode));
						}
					}
				}
				break;
			}
		}
	}
	gb.RunStdSequenceB();
}

// Compiler-generated / MFC-inline COMDATs emitted with this TU (no source; tags only):
// Original: 0x4387a0 43 CStepDlg::`scalar deleting destructor' (vtable slot 1)
// Original: 0x4387d0 14 CRect::operator LPRECT() (afxwin1.inl; from a CRect passed as LPRECT)
// Original: 0x4387e0 24 CString::GetAt(int) (afx.inl; JobMath's GetAt(0))
// Original: 0x438800 25 operator!=(LPCTSTR, const CString&) (afx.inl; JobMath's `"" != strCur`)
// Original: 0x438820 22 JOBTOKEN::JOBTOKEN() (implicit; NAMES.md "ConstructElement"; JobMath's arrays)
// Original: 0x438840 19 JOBTOKEN::~JOBTOKEN() (implicit; NAMES.md "DestructElement")
// Original: 0x438860 63 CWnd::MoveWindow(LPCRECT, BOOL) (afxwin2.inl)
// Original: 0x4388a0 30 CWnd::GetWindowRect(LPRECT) (afxwin2.inl)
// Original: 0x4388c0 30 CWnd::GetClientRect(LPRECT) (afxwin2.inl)
// Original: 0x4388e0 21 CWnd::OnTimer(UINT) (afxwin2.inl; CStepDlg::OnTimer's base call)
// Original: 0x438900 35 CDialog::Create(UINT, CWnd*) (afxwin2.inl; the CDcnvPointDlg in the ctor)

