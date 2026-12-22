// ContSgPatternDlg.cpp : implementation of the CContSgPatternDlg class (Cont_SG pattern buttons, IDD 102)
//
// Matching source, TU #9 (0x4087c0-0x40a01f). Functions are in original address order.
// Each button writes 1 to the thunk register of the current chassis (g_chsThunkRegs[N-1]);
// a button whose register is not positive is hidden.
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// Behaviour reference: src/core/dlgpreset/sg_dlgs.cpp (same addresses).

#include "stdafx.h"
#include "ContSgPatternDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CContSgPatternDlg dialog

// Original: 0x4087c0 617
CContSgPatternDlg::CContSgPatternDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CContSgPatternDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CContSgPatternDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

// Original: 0x408a29 732
void CContSgPatternDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CContSgPatternDlg)
	DDX_Control(pDX, IDC_PATN4, m_btnPatn4);
	DDX_Control(pDX, IDC_PATN9, m_btnPatn9);
	DDX_Control(pDX, IDC_PATN8, m_btnPatn8);
	DDX_Control(pDX, IDC_PATN7, m_btnPatn7);
	DDX_Control(pDX, IDC_PATN6, m_btnPatn6);
	DDX_Control(pDX, IDC_PATN5, m_btnPatn5);
	DDX_Control(pDX, IDC_PATN30, m_btnPatn30);
	DDX_Control(pDX, IDC_PATN3, m_btnPatn3);
	DDX_Control(pDX, IDC_PATN29, m_btnPatn29);
	DDX_Control(pDX, IDC_PATN28, m_btnPatn28);
	DDX_Control(pDX, IDC_PATN27, m_btnPatn27);
	DDX_Control(pDX, IDC_PATN26, m_btnPatn26);
	DDX_Control(pDX, IDC_PATN25, m_btnPatn25);
	DDX_Control(pDX, IDC_PATN24, m_btnPatn24);
	DDX_Control(pDX, IDC_PATN23, m_btnPatn23);
	DDX_Control(pDX, IDC_PATN22, m_btnPatn22);
	DDX_Control(pDX, IDC_PATN21, m_btnPatn21);
	DDX_Control(pDX, IDC_PATN20, m_btnPatn20);
	DDX_Control(pDX, IDC_PATN2, m_btnPatn2);
	DDX_Control(pDX, IDC_PATN19, m_btnPatn19);
	DDX_Control(pDX, IDC_PATN18, m_btnPatn18);
	DDX_Control(pDX, IDC_PATN17, m_btnPatn17);
	DDX_Control(pDX, IDC_PATN16, m_btnPatn16);
	DDX_Control(pDX, IDC_PATN15, m_btnPatn15);
	DDX_Control(pDX, IDC_PATN14, m_btnPatn14);
	DDX_Control(pDX, IDC_PATN13, m_btnPatn13);
	DDX_Control(pDX, IDC_PATN12, m_btnPatn12);
	DDX_Control(pDX, IDC_PATN11, m_btnPatn11);
	DDX_Control(pDX, IDC_PATN10, m_btnPatn10);
	DDX_Control(pDX, IDC_BUTTON_129, m_btnPatn1);
	//}}AFX_DATA_MAP
}

// Original: 0x408d05 10 CContSgPatternDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x408d0f 16 CContSgPatternDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
BEGIN_MESSAGE_MAP(CContSgPatternDlg, CDialog)
	//{{AFX_MSG_MAP(CContSgPatternDlg)
	ON_BN_CLICKED(IDC_BUTTON_129, OnPatn1)
	ON_BN_CLICKED(IDC_PATN10, OnPatn10)
	ON_BN_CLICKED(IDC_PATN11, OnPatn11)
	ON_BN_CLICKED(IDC_PATN12, OnPatn12)
	ON_BN_CLICKED(IDC_PATN13, OnPatn13)
	ON_BN_CLICKED(IDC_PATN14, OnPatn14)
	ON_BN_CLICKED(IDC_PATN15, OnPatn15)
	ON_BN_CLICKED(IDC_PATN16, OnPatn16)
	ON_BN_CLICKED(IDC_PATN17, OnPatn17)
	ON_BN_CLICKED(IDC_PATN18, OnPatn18)
	ON_BN_CLICKED(IDC_PATN19, OnPatn19)
	ON_BN_CLICKED(IDC_PATN2, OnPatn2)
	ON_BN_CLICKED(IDC_PATN20, OnPatn20)
	ON_BN_CLICKED(IDC_PATN21, OnPatn21)
	ON_BN_CLICKED(IDC_PATN22, OnPatn22)
	ON_BN_CLICKED(IDC_PATN23, OnPatn23)
	ON_BN_CLICKED(IDC_PATN24, OnPatn24)
	ON_BN_CLICKED(IDC_PATN25, OnPatn25)
	ON_BN_CLICKED(IDC_PATN26, OnPatn26)
	ON_BN_CLICKED(IDC_PATN27, OnPatn27)
	ON_BN_CLICKED(IDC_PATN28, OnPatn28)
	ON_BN_CLICKED(IDC_PATN29, OnPatn29)
	ON_BN_CLICKED(IDC_PATN3, OnPatn3)
	ON_BN_CLICKED(IDC_PATN30, OnPatn30)
	ON_BN_CLICKED(IDC_PATN4, OnPatn4)
	ON_BN_CLICKED(IDC_PATN5, OnPatn5)
	ON_BN_CLICKED(IDC_PATN6, OnPatn6)
	ON_BN_CLICKED(IDC_PATN7, OnPatn7)
	ON_BN_CLICKED(IDC_PATN8, OnPatn8)
	ON_BN_CLICKED(IDC_PATN9, OnPatn9)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CContSgPatternDlg message handlers

// Original: 0x408d1f 2668
BOOL CContSgPatternDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CGlobals glob;						// [ebp-0x14]  never used
	CString strMsg;						// [ebp-0x18]
	// return-value temporary [ebp-0x1c]; `this` [ebp-0x20]

	// A non-positive register (0 or uninitialised 0xcdcd, which is negative) hides the button.
	if (g_chsThunkRegs[0] <= 0)
		m_btnPatn1.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[0]);
		m_btnPatn1.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[1] <= 0)
		m_btnPatn2.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[1]);
		m_btnPatn2.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[2] <= 0)
		m_btnPatn3.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[2]);
		m_btnPatn3.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[3] <= 0)
		m_btnPatn4.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[3]);
		m_btnPatn4.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[4] <= 0)
		m_btnPatn5.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[4]);
		m_btnPatn5.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[5] <= 0)
		m_btnPatn6.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[5]);
		m_btnPatn6.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[6] <= 0)
		m_btnPatn7.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[6]);
		m_btnPatn7.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[7] <= 0)
		m_btnPatn8.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[7]);
		m_btnPatn8.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[8] <= 0)
		m_btnPatn9.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[8]);
		m_btnPatn9.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[9] <= 0)
		m_btnPatn10.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[9]);
		m_btnPatn10.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[10] <= 0)
		m_btnPatn11.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[10]);
		m_btnPatn11.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[11] <= 0)
		m_btnPatn12.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[11]);
		m_btnPatn12.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[12] <= 0)
		m_btnPatn13.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[12]);
		m_btnPatn13.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[13] <= 0)
		m_btnPatn14.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[13]);
		m_btnPatn14.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[14] <= 0)
		m_btnPatn15.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[14]);
		m_btnPatn15.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[15] <= 0)
		m_btnPatn16.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[15]);
		m_btnPatn16.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[16] <= 0)
		m_btnPatn17.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[16]);
		m_btnPatn17.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[17] <= 0)
		m_btnPatn18.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[17]);
		m_btnPatn18.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[18] <= 0)
		m_btnPatn19.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[18]);
		m_btnPatn19.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[19] <= 0)
		m_btnPatn20.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[19]);
		m_btnPatn20.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[20] <= 0)
		m_btnPatn21.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[20]);
		m_btnPatn21.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[21] <= 0)
		m_btnPatn22.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[21]);
		m_btnPatn22.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[22] <= 0)
		m_btnPatn23.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[22]);
		m_btnPatn23.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[23] <= 0)
		m_btnPatn24.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[23]);
		m_btnPatn24.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[24] <= 0)
		m_btnPatn25.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[24]);
		m_btnPatn25.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[25] <= 0)
		m_btnPatn26.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[25]);
		m_btnPatn26.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[26] <= 0)
		m_btnPatn27.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[26]);
		m_btnPatn27.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[27] <= 0)
		m_btnPatn28.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[27]);
		m_btnPatn28.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[28] <= 0)
		m_btnPatn29.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[28]);
		m_btnPatn29.SetWindowText(strMsg);
	}
	if (g_chsThunkRegs[29] <= 0)
		m_btnPatn30.ShowWindow(SW_HIDE);
	else {
		strMsg = g_pEcs->GetRegName(g_chsThunkRegs[29]);
		m_btnPatn30.SetWindowText(strMsg);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x40978b 50
void CContSgPatternDlg::OnPatn1()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[0], nValue, 1);
}

// Original: 0x4097bd 51
void CContSgPatternDlg::OnPatn10()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[9], nValue, 1);
}

// Original: 0x4097f0 51
void CContSgPatternDlg::OnPatn11()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[10], nValue, 1);
}

// Original: 0x409823 51
void CContSgPatternDlg::OnPatn12()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[11], nValue, 1);
}

// Original: 0x409856 51
void CContSgPatternDlg::OnPatn13()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[12], nValue, 1);
}

// Original: 0x409889 51
void CContSgPatternDlg::OnPatn14()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[13], nValue, 1);
}

// Original: 0x4098bc 51
void CContSgPatternDlg::OnPatn15()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[14], nValue, 1);
}

// Original: 0x4098ef 51
void CContSgPatternDlg::OnPatn16()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[15], nValue, 1);
}

// Original: 0x409922 51
void CContSgPatternDlg::OnPatn17()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[16], nValue, 1);
}

// Original: 0x409955 51
void CContSgPatternDlg::OnPatn18()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[17], nValue, 1);
}

// Original: 0x409988 51
void CContSgPatternDlg::OnPatn19()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[18], nValue, 1);
}

// Original: 0x4099bb 51
void CContSgPatternDlg::OnPatn2()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[1], nValue, 1);
}

// Original: 0x4099ee 51
void CContSgPatternDlg::OnPatn20()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[19], nValue, 1);
}

// Original: 0x409a21 51
void CContSgPatternDlg::OnPatn21()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[20], nValue, 1);
}

// Original: 0x409a54 51
void CContSgPatternDlg::OnPatn22()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[21], nValue, 1);
}

// Original: 0x409a87 51
void CContSgPatternDlg::OnPatn23()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[22], nValue, 1);
}

// Original: 0x409aba 51
void CContSgPatternDlg::OnPatn24()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[23], nValue, 1);
}

// Original: 0x409aed 51
void CContSgPatternDlg::OnPatn25()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[24], nValue, 1);
}

// Original: 0x409b20 51
void CContSgPatternDlg::OnPatn26()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[25], nValue, 1);
}

// Original: 0x409b53 51
void CContSgPatternDlg::OnPatn27()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[26], nValue, 1);
}

// Original: 0x409b86 51
void CContSgPatternDlg::OnPatn28()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[27], nValue, 1);
}

// Original: 0x409bb9 51
void CContSgPatternDlg::OnPatn29()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[28], nValue, 1);
}

// Original: 0x409bec 51
void CContSgPatternDlg::OnPatn3()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[2], nValue, 1);
}

// Original: 0x409c1f 51
void CContSgPatternDlg::OnPatn30()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[29], nValue, 1);
}

// Original: 0x409c52 51
void CContSgPatternDlg::OnPatn4()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[3], nValue, 1);
}

// Original: 0x409c85 51
void CContSgPatternDlg::OnPatn5()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[4], nValue, 1);
}

// Original: 0x409cb8 51
void CContSgPatternDlg::OnPatn6()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[5], nValue, 1);
}

// Original: 0x409ceb 51
void CContSgPatternDlg::OnPatn7()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[6], nValue, 1);
}

// Original: 0x409d1e 51
void CContSgPatternDlg::OnPatn8()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[7], nValue, 1);
}

// Original: 0x409d51 63
void CContSgPatternDlg::OnPatn9()
{
	int nValue = 1;						// [ebp-0x4]
	int nRet;							// [ebp-0x8]  never used
	// `this` [ebp-0xc]
	nRet = g_pEcs->WriteReg(g_chsThunkRegs[8], nValue, 1);
}

// Original: 0x409d90 43 CContSgPatternDlg::`scalar deleting destructor' (compiler-generated COMDAT)
// Original: 0x409dc0 608 CContSgPatternDlg::~CContSgPatternDlg (compiler-generated COMDAT: 30 ~CButton, ~CDialog)
