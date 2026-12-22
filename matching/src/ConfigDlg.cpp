// ConfigDlg.cpp : implementation file (CConfigDlg)
//
// Matching source, TU #7 (0x405b40-0x406f5f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "hasp_pass.h"		// HASP_PASS1/2: written by build_vc6.py from the owner's windas.exe, never committed
#include "ConfigDlg.h"
#include "SgCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// The unused trailing elements are explicit "" (VC6 puts the all-zero "" literals into the
// zero-initialised data after the TU's globals: layouts/globals.h s_emptyWords 0x45f8c4..0x45f8f4,
// 3 + 3 + 4 + 3 of them, each passed to CString(LPCTSTR)).
// Original: 0x405b40 15  $E (g_sgNames: ctor + atexit)
// Original: 0x405b4f 230  $E (g_sgNames ctor)
// Original: 0x405c35 18  $E (g_sgNames atexit)
// Original: 0x405c47 24  $E (g_sgNames dtor)
CString g_sgNames[15] = { "VG-819", "VG-819S", "VG-823", "VG-823DAS", "VG-516", "VG-530",
	"QD-801_ISA", "QD-801_232", "MANUAL", "eVilla", "VG-802_PCI", "END", "", "", "" };
// Original: 0x405c5f 15  $E (g_sgPortNames)
// Original: 0x405c6e 155  $E (g_sgPortNames ctor)
// Original: 0x405d09 18  $E (g_sgPortNames atexit)
// Original: 0x405d1b 24  $E (g_sgPortNames dtor)
CString g_sgPortNames[10] = { "NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", "" };
// Original: 0x405d33 15  $E (g_sgIsaNames)
// Original: 0x405d42 155  $E (g_sgIsaNames ctor)
// Original: 0x405ddd 18  $E (g_sgIsaNames atexit)
// Original: 0x405def 24  $E (g_sgIsaNames dtor)
CString g_sgIsaNames[10] = { "NON", "ISA1", "Default", "ISA3", "ISA4", "END", "", "", "", "" };
// Original: 0x405e07 15  $E (g_ecsPortNames)
// Original: 0x405e16 155  $E (g_ecsPortNames ctor)
// Original: 0x405eb1 18  $E (g_ecsPortNames atexit)
// Original: 0x405ec3 24  $E (g_ecsPortNames dtor)
CString g_ecsPortNames[10] = { "NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", "" };

int g_nEcsPort;
int g_nSgName;
int g_nSgPort;
int g_nSgIsaNo;
int g_nEcsPortSel;
int g_nSgNameSel;
int g_nSgPortSel;
int g_nSgIsaNoSel;

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog


// Original: 0x405edb 540
CConfigDlg::CConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CConfigDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// frame temporaries [ebp-0x10]..[ebp-0x58] (EH states 5..10)
	g_pBrush580 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush57c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush578 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush574 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush570 = new CBrush(RGB(0xc8, 0xff, 0xff));
	g_pBrush56c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
}

// Original: 0x4060f7 417
CConfigDlg::~CConfigDlg()
{
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}


// Original: 0x406298 117
void CConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConfigDlg)
	DDX_Control(pDX, IDC_COMBOBOX_1001, m_cbSgName);
	DDX_Control(pDX, IDC_SCROLLBAR_1002, m_cbSgPort);
	DDX_Control(pDX, IDC_SCROLLBAR_1003, m_cbSgIsaNo);
	DDX_Control(pDX, IDC_COMBOBOX_1000, m_cbEcsPort);
	//}}AFX_DATA_MAP
}


// UNSURE: resource.h names IDs 1002/1003 IDC_SCROLLBAR_*; in this dialog they are combo boxes.
BEGIN_MESSAGE_MAP(CConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CConfigDlg)
	ON_CBN_SELCHANGE(IDC_COMBOBOX_1000, OnSelchangeEcsPort)
	ON_CBN_SELCHANGE(IDC_COMBOBOX_1001, OnSelchangeSgName)
	ON_CBN_SELCHANGE(IDC_SCROLLBAR_1002, OnSelchangeSgPort)
	ON_CBN_SELCHANGE(IDC_SCROLLBAR_1003, OnSelchangeSgIsaNo)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x44f6d0, entries 0x44f6d8) emits, at its position:
// Original: 0x40630d 10  CConfigDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x406317 16  CConfigDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CConfigDlg message handlers

// Original: 0x406327 1471
BOOL CConfigDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// HASP key check (service 2 = HASPCODE)
	int nLptNum4;						// [ebp-0x34]
	int nPar1;							// [ebp-0x18]
	int nPar4;							// [ebp-0x24]
	int nPar5;							// [ebp-0x28]
	int nParBuf;							// [ebp-0x30]
	nLptNum4 = 0;
	hasp(2, 0x22b, nLptNum4, HASP_PASS1, HASP_PASS2, &nPar1, &nPar4, &nPar5, &nParBuf);
	g_nHaspKeyCheck = (g_nHaspDocCheck >> 1) - (g_nHaspFrameCheck + 5) * (g_nHaspViewCheck - 3);
	if (g_nHaspKeyCheck != 2 || nPar5 != 0xb0e2) {
		AfxMessageBox("WINDAS could not find your Security Key.\nCheck that it is plugged into "
			"either the\nLPT1 or LPT2 connector. ", MB_OK, 0);
		OnCancel();						// no return: the dialog is still filled in
	}

	CString strSectionCnt("WINDAS");		// [ebp-0x10]  EH state 0 (maxState 4)
	CWinApp* pApp = AfxGetApp();		// [ebp-0x2c]
	CString strFile;					// [ebp-0x20]  state 1
	// frame temporaries: GetProfileString result [ebp-0x38] (state 2), copies [ebp-0x44]/[ebp-0x48]
	strFile = pApp->GetProfileString(strSectionCnt, "INIT", NULL);
	if (strFile != "INIT_OK") {
		// first run: defaults (ECS on COM1, no SG); the Sel values stay 0
		pApp->WriteProfileString(strSectionCnt, "INIT", "INIT_OK");
		pApp->WriteProfileInt(strSectionCnt, "ECS_PORT", 1);
		pApp->WriteProfileInt(strSectionCnt, "SG_NAME", 0);
		pApp->WriteProfileInt(strSectionCnt, "SG_PORT", 0);
		pApp->WriteProfileInt(strSectionCnt, "SG_ISANO", 0);
	} else {
		g_nEcsPort = pApp->GetProfileInt(strSectionCnt, "ECS_PORT", 0);
		g_nSgName = pApp->GetProfileInt(strSectionCnt, "SG_NAME", 0);
		g_nSgPort = pApp->GetProfileInt(strSectionCnt, "SG_PORT", 0);
		g_nSgIsaNo = pApp->GetProfileInt(strSectionCnt, "SG_ISANO", 0);
		g_nEcsPortSel = g_nEcsPort;
		g_nSgNameSel = g_nSgName;
		g_nSgPortSel = g_nSgPort;
		g_nSgIsaNoSel = g_nSgIsaNo;
	}

	CString str;						// [ebp-0x14]  state 3
	int cnt;								// [ebp-0x1c]
	m_cbEcsPort.ResetContent();
	m_cbSgName.ResetContent();
	m_cbSgPort.ResetContent();
	m_cbSgIsaNo.ResetContent();
	for (cnt = 0; cnt < 10; cnt++) {
		str = g_ecsPortNames[cnt];
		if (str == "END")
			break;
		m_cbEcsPort.InsertString(-1, str);
	}
	for (cnt = 0; cnt < 15; cnt++) {
		str = g_sgNames[cnt];
		if (str == "END")
			break;
		m_cbSgName.InsertString(-1, str);
	}
	for (cnt = 0; cnt < 10; cnt++) {
		str = g_sgPortNames[cnt];
		if (str == "END")
			break;
		m_cbSgPort.InsertString(-1, str);
	}
	for (cnt = 0; cnt < 10; cnt++) {
		str = g_sgIsaNames[cnt];
		if (str == "END")
			break;
		m_cbSgIsaNo.InsertString(-1, str);
	}
	m_cbEcsPort.SetWindowText(g_ecsPortNames[g_nEcsPort]);
	m_cbSgName.SetWindowText(g_sgNames[g_nSgName]);
	m_cbSgPort.SetWindowText(g_sgPortNames[g_nSgPort]);
	m_cbSgIsaNo.SetWindowText(g_sgIsaNames[g_nSgIsaNo]);

	// serial SGs use the port, ISA cards the ISA number (switch value [ebp-0x4c])
	switch (g_nSgNameSel) {
	case 0:
	case 1:
	case 2:
	case 3:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 4:
	case 5:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 6:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(TRUE);
		break;
	case 7:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 8:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	default:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(TRUE);
		break;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
	// frame temporary: return value [ebp-0x3c]
}

// Original: 0x40690a 80
// The ECS port may not equal the SG port; on a clash the selection value is reset (the combo box
// still shows the new choice).
void CConfigDlg::OnSelchangeEcsPort()
{
	g_nEcsPortSel = m_cbEcsPort.GetCurSel();
	if (g_nEcsPortSel == 0)
		return;
	if (g_nEcsPortSel == g_nSgPortSel) {
		g_nEcsPortSel = g_nEcsPort;
		AfxMessageBox("Ecs Port is same as SG Port -> Change Port No.", MB_OK, 0);
	}
}

// Original: 0x40695a 346
void CConfigDlg::OnSelchangeSgName()
{
	g_nSgNameSel = m_cbSgName.GetCurSel();
	switch (g_nSgNameSel) {				// switch value [ebp-0x8]
	case 0:
	case 1:
	case 2:
	case 3:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 4:
	case 5:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 6:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(TRUE);
		break;
	case 7:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 8:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	case 10:
		m_cbSgPort.EnableWindow(FALSE);
		m_cbSgIsaNo.EnableWindow(FALSE);
		break;
	default:
		m_cbSgPort.EnableWindow(TRUE);
		m_cbSgIsaNo.EnableWindow(TRUE);
		break;
	}
}

// Original: 0x406ab4 80
void CConfigDlg::OnSelchangeSgPort()
{
	g_nSgPortSel = m_cbSgPort.GetCurSel();
	if (g_nSgPortSel == 0)
		return;
	if (g_nSgPortSel == g_nEcsPortSel) {
		g_nSgPortSel = g_nSgPort;
		AfxMessageBox("SG Port is same as Ecs Port -> Change Port No.", MB_OK, 0);
	}
}

// Original: 0x406b04 30
void CConfigDlg::OnSelchangeSgIsaNo()
{
	g_nSgIsaNoSel = m_cbSgIsaNo.GetCurSel();
}

// Original: 0x406b22 370
// Stores the selections and reopens the SG and the ECS port with them. The g_nEcsPort .. values
// are not updated.
void CConfigDlg::OnOK()
{
	BeginWaitCursor();
	CString strSection("WINDAS");		// [ebp-0x10]  EH state 0 (maxState 3)
	CWinApp* pApp = AfxGetApp();		// [ebp-0x24]
	pApp->WriteProfileInt(strSection, "ECS_PORT", g_nEcsPortSel);
	pApp->WriteProfileInt(strSection, "SG_NAME", g_nSgNameSel);
	pApp->WriteProfileInt(strSection, "SG_PORT", g_nSgPortSel);
	pApp->WriteProfileInt(strSection, "SG_ISANO", g_nSgIsaNoSel);

	CGlobals glob;						// [ebp-0x1c]  state 1
	CEcsMonitor* pEcs = glob.GetEcs();	// [ebp-0x14]  never used
	CSgCtrl sg0;							// [ebp-0x20]  state 2
	sg0.SgClose();
	sg0.SetSgName(g_nSgNameSel);
	sg0.SetSgPort(g_nSgPortSel);
	sg0.SetSgIsaNo(g_nSgIsaNoSel);
	sg0.SgOpen();
	sg0.SgReset();
	g_pDoc->ReopenEcsPort(g_nEcsPortSel);
	EndWaitCursor();

	CDialog::OnOK();
}

// Original: 0x406c94 55
void CConfigDlg::OnCancel()
{
	// hidden expert unlock: ECS port "NON", SG "QD-801_232", SG port "NON"
	if (g_nEcsPortSel == 0 && g_nSgNameSel == 7 && g_nSgPortSel == 0)
		g_bExpert = 1;

	CDialog::OnCancel();
}

// Original: 0x406ccb 53
HBRUSH CConfigDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	// TODO: Change any attributes of the DC here

	// TODO: Return a different brush if the default is not desired
	return hbr;
}

// Original: 0x406d00 43  CConfigDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x406d30 16  CObject::Serialize (afx.inl inline, COMDAT)
// Original: 0x406d40 32  CObject::operator delete (afx.inl inline, COMDAT)
// Original: 0x406d60 32  CObject::operator new (afx.inl inline, COMDAT)
// Original: 0x406d80 16  CObject::AssertValid (inline, COMDAT)
// Original: 0x406d90 16  CObject::Dump (inline, COMDAT)
// Original: 0x406da0 32  operator==(const CString&, LPCTSTR) (afx.inl, COMDAT)
// Original: 0x406dc0 32  CString::Compare(LPCTSTR) (afx.inl, COMDAT)
// Original: 0x406de0 32  _tcscmp (_mbscmp thunk, COMDAT)
// Original: 0x406e00 32  operator!=(const CString&, LPCTSTR) (afx.inl, COMDAT)
// Original: 0x406e20 16  AfxGetApp (afxwin1.inl, COMDAT)
// Original: 0x406e30 16  CWnd::DoDataExchange (afxwin2.inl, COMDAT)
// Original: 0x406e40 32  CWnd::BeginModalState (afxwin2.inl, COMDAT)
// Original: 0x406e60 32  CWnd::EndModalState (afxwin2.inl, COMDAT)
// Original: 0x406e80 32  CComboBox::CComboBox (afxwin2.inl, COMDAT)
// Original: 0x406ea0 48  CComboBox scalar deleting destructor (COMDAT)
// Original: 0x406ed0 48  CComboBox::GetCurSel (afxwin2.inl, COMDAT)
// Original: 0x406f00 48  CComboBox::InsertString (afxwin2.inl, COMDAT)
// Original: 0x406f30 48  CComboBox::ResetContent (afxwin2.inl, COMDAT)
