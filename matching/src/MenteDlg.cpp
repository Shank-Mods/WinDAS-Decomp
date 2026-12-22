// MenteDlg.cpp : implementation file (CMaintenanceDlg)
//
// Matching source, TU #26 (0x420510-0x4215af). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "SgCtrl.h"
#include "ManualSgDlg.h"
#include "MenteDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// UNSURE: definition order (VC6 laid .data out in reverse order of definition elsewhere).
int		g_nAgingState = 0;				// aging register value (0 = aging running)
int		g_nPowerState = 0;				// SG type 9: 2/3, otherwise 0/1 (1 = off)
CBrush*	g_pMenteBrush68 = NULL;
CBrush*	g_pMenteBrush6c = NULL;
CBrush*	g_pMenteBrush70 = NULL;
CBrush*	g_pMenteBrush74 = NULL;
CBrush*	g_pMenteBrush78 = NULL;
CBrush*	g_pMenteBrush7c = NULL;

/////////////////////////////////////////////////////////////////////////////
// CMaintenanceDlg dialog


// Original: 0x420510 576
CMaintenanceDlg::CMaintenanceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMaintenanceDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMaintenanceDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// new-expression temporaries [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38], EH states 7..12
	g_pMenteBrush7c = new CBrush(RGB(200, 140, 180));
	g_pMenteBrush78 = new CBrush(RGB(100, 220, 220));
	g_pMenteBrush74 = new CBrush(RGB(240, 180, 220));
	g_pMenteBrush70 = new CBrush(RGB(240, 180, 220));
	g_pMenteBrush6c = new CBrush(RGB(200, 250, 200));
	g_pMenteBrush68 = new CBrush(RGB(200, 220, 240));
}

// Original: 0x420750 453
CMaintenanceDlg::~CMaintenanceDlg()
{
	delete g_pMenteBrush7c;
	delete g_pMenteBrush78;
	delete g_pMenteBrush74;
	delete g_pMenteBrush70;
	delete g_pMenteBrush6c;
	delete g_pMenteBrush68;
}


// Original: 0x420915 164
void CMaintenanceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMaintenanceDlg)
	DDX_Control(pDX, IDC_MUST_DISCONNECT_SIGNAL_G, m_stWarning);
	DDX_Control(pDX, IDC_FACTORY_ID, m_stFactoryId);
	DDX_Control(pDX, IDC_MONITOR_ID, m_stMonitorId);
	DDX_Control(pDX, IDC_AGING, m_btnAging);
	DDX_Control(pDX, IDC_DEGAUSS, m_btnDegauss);
	DDX_Control(pDX, IDC_LISTBOX_1035, m_btnPower);	// resource.h names ID 1035 after a list box
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMaintenanceDlg, CDialog)
	//{{AFX_MSG_MAP(CMaintenanceDlg)
	ON_BN_CLICKED(IDC_DEGAUSS, OnDegauss)
	ON_BN_CLICKED(IDC_LISTBOX_1035, OnPower)
	ON_BN_CLICKED(IDC_AGING, OnAging)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x451640, entries 0x451648) emits, at its position:
// Original: 0x4209b9 10  CMaintenanceDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x4209c3 16  CMaintenanceDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CMaintenanceDlg message handlers

// Original: 0x4209d3 1633
BOOL CMaintenanceDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString str;						// [ebp-0x1c]  EH state 0
	CString strSer;					// [ebp-0xe8]  EH state 1
	int nFactory3;							// [ebp-0xd4]
	CString strBuf2;					// [ebp-0xd0]  EH state 2
	CString strMonth;					// [ebp-0x18]  EH state 3
	CManualSgDlg dlgManual(this);				// [ebp-0xcc]  EH state 4
	CSgCtrl sg;							// [ebp-0xd8]  EH state 5
	CGlobals globals;					// [ebp-0x2c]  EH state 6
	SG_TIMING* pSg;					// [ebp-0x10]
	int nValue;							// [ebp-0x24]
	short nNo;						// [ebp-0xe4]
	int nResult;							// [ebp-0xe0]
	int nFac0;							// [ebp-0x20]
	int nFact1;							// [ebp-0x14]
	int nId2;							// [ebp-0xdc]
	// frame temporaries: operator+ results [ebp-0xec]/[ebp-0xf0]/
	// [ebp-0xf4] (EH states 7..9) with their pointer copies [ebp-0x100]..[ebp-0x114],
	// return value [ebp-0xf8]

	pSg = sg.SgGetTiming();
	if (sg.GetSgType() == 8) {
		nNo = g_mdlBlock->nDefaultPre;
		g_pMdl->SelectTiming(nNo);
		globals.SgLoadTimingFromModel();
		pSg->nModeNo = 201;
		sg.SgApply();
		dlgManual.DoModal();
	}

	// UNSURE (header fix): byMaint is loaded with movsx, so it is char in the original, not BYTE.
	if ((char)g_chsBlock->byMaint[0])
		m_btnDegauss.ShowWindow(SW_SHOW);
	else
		m_btnDegauss.ShowWindow(SW_HIDE);
	if ((char)g_chsBlock->byMaint[1])
		m_btnAging.ShowWindow(SW_SHOW);
	else
		m_btnAging.ShowWindow(SW_HIDE);
	if ((char)g_chsBlock->byMaint[2])
		m_btnPower.ShowWindow(SW_SHOW);
	else
		m_btnPower.ShowWindow(SW_HIDE);

	globals.MonitorEnterService();

	if (g_bEcsLinkFailed) {
		OnOK();
	} else {
		nResult = g_pEcs->ReadReg(g_chsItems[40], &nValue, 1);
		str.Format("Monitor ID : %4X", nValue);
		m_stMonitorId.SetWindowText(str);

		if (g_chsItems[41] == 0) {
			m_stFactoryId.ShowWindow(SW_HIDE);
		} else {
			nResult = g_pEcs->ReadReg(g_chsItems[41], &nFac0, 1);
			nResult = g_pEcs->ReadReg(g_chsItems[41] + 1, &nFact1, 1);
			nResult = g_pEcs->ReadReg(g_chsItems[41] + 2, &nId2, 1);
			nResult = g_pEcs->ReadReg(g_chsItems[41] + 3, &nFactory3, 1);
			strSer.Format("%1c%1c%1c%1c", nFac0 >> 8, nFac0, nFact1 >> 8, nFact1);
			strBuf2.Format("%1C", nFactory3 & 0xff);
			strMonth.Format("%1d%1d%1d", nId2 >> 8, nId2 & 0xff, nFactory3 >> 8);
			str = "Factory ID : " + strSer + strBuf2 + strMonth;
			m_stFactoryId.SetWindowText(str);
		}

		if (g_chsItems[50] == 0) {
			m_btnPower.ShowWindow(SW_HIDE);
		} else {
			nResult = g_pEcs->ReadReg(g_chsItems[50], &nValue, 1);
			if (sg.GetSgType() == 9) {
				g_nPowerState = nValue & 3;
				if (g_nPowerState == 2)
					m_btnPower.SetWindowText("POWER OFF");
				else
					m_btnPower.SetWindowText("POWER ON");
			} else {
				g_nPowerState = nValue & 1;
				if (g_nPowerState != 0)
					m_btnPower.SetWindowText("POWER OFF");
				else
					m_btnPower.SetWindowText("POWER ON");
			}
		}

		if (g_chsItems[54] == 0) {
			m_btnAging.ShowWindow(SW_HIDE);
		} else {
			nResult = g_pEcs->ReadReg(g_chsItems[54], &nValue, 1);
			g_nAgingState = nValue;
			if (g_nAgingState != 0)
				m_btnAging.SetWindowText("Aging OFF");
			else
				m_btnAging.SetWindowText("Aging ON");
		}

		if (sg.GetSgType() == 9)
			m_stWarning.ShowWindow(SW_HIDE);
		else
			m_stWarning.ShowWindow(SW_SHOW);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x421034 51
void CMaintenanceDlg::OnDegauss()
{
	int nValue;							// [ebp-0x4]
	int nRet;							// [ebp-0x8]

	nValue = 1;
	nRet = g_pEcs->WriteReg(g_chsItems[53], nValue, 1);
}

// Original: 0x421067 441
void CMaintenanceDlg::OnPower()
{
	CGlobals globals;					// [ebp-0x14]  EH state 0
	CSgCtrl sg3;							// [ebp-0x34]  EH state 1
	int nResult;							// [ebp-0x38]
	MSG msg;							// [ebp-0x30]

	BeginWaitCursor();
	if (sg3.GetSgType() == 9) {
		if (g_nPowerState == 2) {
			nResult = globals.MonitorPowerOff();
			if (nResult == 1) {
				Sleep(1000);
				m_btnPower.SetWindowText("POWER ON");
				g_nPowerState = 3;
			}
		} else {
			nResult = globals.MonitorPowerOn();
			if (nResult == 1) {
				Sleep(1000);
				m_btnPower.SetWindowText("POWER OFF");
				g_nPowerState = 2;
			}
			Sleep(1000);
		}
	} else {
		if (g_nPowerState != 0) {
			nResult = globals.MonitorPowerOff();
			if (nResult == 1) {
				Sleep(1000);
				m_btnPower.SetWindowText("POWER ON");
				g_nPowerState = 0;
			}
		} else {
			nResult = globals.MonitorPowerOn();
			if (nResult == 1) {
				Sleep(1000);
				m_btnPower.SetWindowText("POWER OFF");
				g_nPowerState = 1;
			}
			Sleep(1000);
		}
	}
	// drop the keystrokes typed meanwhile (0x108 = VC6's WM_KEYLAST)
	while (PeekMessage(&msg, NULL, WM_KEYFIRST, 0x108, PM_REMOVE))
		;
	EndWaitCursor();
}

// Original: 0x421220 379
void CMaintenanceDlg::OnAging()
{
	int nRetry;							// [ebp-0x4]
	int nValue;							// [ebp-0x8]
	int nRet;							// [ebp-0xc]

	nRetry = 3;
	BeginWaitCursor();
	// UNSURE: the original tests the name's first character and does nothing with it (an emptied
	// "if"); the generated code keeps only the call, but the test shows in the register order.
	if (*g_pEcs->GetRegName(g_chsItems[54])) {
	}
	Sleep(1000);
	if (g_nAgingState != 0) {
		while (nRetry--) {
			nValue = 0;
			nRet = g_pEcs->WriteReg(g_chsItems[54], nValue, 1);
			Sleep(200);
			nRet = g_pEcs->ReadReg(g_chsItems[54], &nValue, 1);
			if (nRet == 1 && nValue == 0) {
				m_btnAging.SetWindowText("Aging ON");
				g_nAgingState = nValue;
				break;
			}
		}
	} else {
		while (nRetry--) {
			nValue = 1;
			nRet = g_pEcs->WriteReg(g_chsItems[54], nValue, 1);
			Sleep(200);
			nRet = g_pEcs->ReadReg(g_chsItems[54], &nValue, 1);
			if (nRet == 1 && nValue == 1) {
				m_btnAging.SetWindowText("Aging OFF");
				g_nAgingState = nValue;
				break;
			}
		}
		Sleep(3000);
	}
	EndWaitCursor();
}

// Original: 0x42139b 128
HBRUSH CMaintenanceDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pMenteBrush7c->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_BTN) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pMenteBrush78->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pMenteBrush68->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x42141b 267
// Leaving the dialog switches aging back on (register value 0) before leaving service mode.
void CMaintenanceDlg::OnOK()
{
	int nRetry;							// [ebp-0x10]
	int nValue;							// [ebp-0x14]
	int nRet;							// [ebp-0x18]

	nRetry = 3;
	if (!g_bEcsLinkFailed) {
		if (g_nAgingState != 0) {
			while (nRetry--) {
				nValue = 0;
				nRet = g_pEcs->WriteReg(g_chsItems[54], nValue, 1);
				Sleep(200);
				nRet = g_pEcs->ReadReg(g_chsItems[54], &nValue, 1);
				if (nRet == 1 && nValue == 0) {
					m_btnAging.SetWindowText("Aging ON");
					g_nAgingState = nValue;
					break;
				}
			}
		}
		CGlobals globals;				// [ebp-0x20]  EH state 0
		globals.MonitorExitService();
	}
	CDialog::OnOK();
}

// Original: 0x421526 77
BOOL CMaintenanceDlg::PreTranslateMessage(MSG* pMsg)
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

// Original: 0x421580 43  CMaintenanceDlg::`scalar deleting destructor' (COMDAT)
