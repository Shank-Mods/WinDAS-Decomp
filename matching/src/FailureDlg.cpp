// FailureDlg.cpp : implementation file (CFailureDlg)
//
// Matching source, TU #17 (0x4186c0-0x41906f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// Shows the chassis failure registers (chs failure[5]) bit by bit.

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "SgCtrl.h"
#include "ManualSgDlg.h"
#include "FailureDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFailureDlg dialog


// Original: 0x4186c0 522
CFailureDlg::CFailureDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFailureDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFailureDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// new-expression temporaries [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38], EH states 4..9
	g_pBrush580 = new CBrush(RGB(240, 240, 150));
	g_pBrush57c = new CBrush(RGB(240, 150, 150));
	g_pBrush578 = new CBrush(RGB(240, 180, 220));
	g_pBrush574 = new CBrush(RGB(200, 255, 180));
	g_pBrush570 = new CBrush(RGB(200, 240, 240));
	g_pBrush56c = new CBrush(RGB(240, 240, 150));
}

// Original: 0x4188ca 399
CFailureDlg::~CFailureDlg()
{
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}


// Original: 0x418a59 69
void CFailureDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFailureDlg)
	DDX_Control(pDX, IDC_STATIC_1073, m_stTitle);
	DDX_Control(pDX, IDC_LISTBOX_1035, m_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFailureDlg, CDialog)
	//{{AFX_MSG_MAP(CFailureDlg)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_REFRESH, OnRefresh)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x450f38, entries 0x450f40) emits, at its position:
// Original: 0x418a9e 10  CFailureDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x418aa8 16  CFailureDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CFailureDlg message handlers

// Original: 0x418ab8 341
BOOL CFailureDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CManualSgDlg cdlg;					// [ebp-0xb8]  EH state 0
	CSgCtrl sg;							// [ebp-0xbc]  EH state 1
	CGlobals globals;					// [ebp-0x18]  EH state 2
	SG_TIMING* pTiming;					// [ebp-0x10]
	// frame temporaries: short argument copy [ebp-0xc0], return value [ebp-0xc4]

	pTiming = sg.SgGetTiming();
	if (sg.GetSgType() == 8) {
		short nPre = g_mdlBlock->nDefaultPre;	// [ebp-0xc0]
		g_pMdl->SelectTiming(nPre);
		globals.SgLoadTimingFromModel();
		pTiming->nModeNo = 201;
		sg.SgApply();
		cdlg.DoModal();
	}

	if (!g_bProcOpen)
		globals.MonitorEnterService();

	if (g_bEcsLinkFailed)
		OnOK();
	else
		ReadFailures();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x418c0d 420
void CFailureDlg::ReadFailures()
{
	char mask;							// [ebp-0x28]
	int ii;								// [ebp-0x1c]
	CHS_FAILURE* pFailure;					// [ebp-0x24]
	int val;							// [ebp-0x10]
	int nRet;							// [ebp-0x20]
	int b;								// [ebp-0x18]

	CString str;						// [ebp-0x14]  EH state 0

	mask = 1;
	ii = 0;
	m_list.ResetContent();
	pFailure = g_chsBlock->failure;
	do {
		if (pFailure->nReg == 0)
			return;
		nRet = g_pEcs->ReadReg(pFailure->nReg, &val, 1);
		str.Format("== %-6s ==", g_pEcs->GetRegName(pFailure->nReg));
		m_list.InsertString(-1, str);
		for (b = 0; b < 8; b++) {
			if (pFailure->szBit[b][0] == 0)
				continue;
			if (val & (mask << b))
				str.Format("%-15s  : Error ", pFailure->szBit[b]);
			else
				str.Format("%-15s  : Normal", pFailure->szBit[b]);
			m_list.InsertString(-1, str);
		}
		pFailure++;
		ii++;
	} while (ii < 5);
}

// Original: 0x418db1 165
void CFailureDlg::OnRefresh()
{
	CGlobals globals;					// [ebp-0x14]  EH state 0

	ClearFailures();
	BeginWaitCursor();
	globals.MonitorPowerOff();
	Sleep(1000);
	globals.MonitorPowerOn();
	Sleep(2000);
	ReadFailures();
	m_list.InsertString(-1, "=== Refresh done ===");
	EndWaitCursor();
}

// Original: 0x418e56 104
void CFailureDlg::ClearFailures()
{
	int n2;								// [ebp-0x4]  UNSURE (original bug, reproduced): never initialised
	CHS_FAILURE* pFail;					// [ebp-0xc]
	int nRet;							// [ebp-0x8]

	m_list.ResetContent();
	pFail = g_chsBlock->failure;
	do {
		if (pFail->nReg == 0)
			return;
		nRet = g_pEcs->WriteReg(pFail->nReg, 0, 1);
		pFail++;
		n2++;
	} while (n2 < 5);
}

// Original: 0x418ebe 112
void CFailureDlg::OnOK()
{
	if (!g_bEcsLinkFailed) {
		CGlobals globals;				// [ebp-0x14]  EH state 0
		if (!g_bProcOpen)
			globals.MonitorExitService();
	}
	CDialog::OnOK();
}

// Original: 0x418f2e 183
HBRUSH CFailureDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

// Original: 0x418fe5 77
BOOL CFailureDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {			// switch temporary [ebp-0x8]
		case VK_ESCAPE:
			OnOK();
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x419040 43  CFailureDlg::`scalar deleting destructor' (COMDAT)
