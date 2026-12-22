// WINDAS.cpp : Defines the class behaviors for the application.
//
// Matching source, TU #51 (0x443d30-0x444c6f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "SgCtrl.h"
#include "Release.h"
#include "PasswordDlg.h"
#include "EtiDlg.h"
#include "WINDAS.h"

#include "MainFrm.h"
#include "WINDASDoc.h"
#include "WINDASView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

short g_nAboutSwitchBits;

/////////////////////////////////////////////////////////////////////////////
// CWINDASApp

BEGIN_MESSAGE_MAP(CWINDASApp, CWinApp)
	//{{AFX_MSG_MAP(CWINDASApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()
// The message map above (msgmap 0x452258, entries 0x452260) emits, at its position:
// Original: 0x443d30 10  CWINDASApp::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x443d3a 16  CWINDASApp::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CWINDASApp construction

// Original: 0x443d4a 33
CWINDASApp::CWINDASApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CWINDASApp object

CWINDASApp theApp;
// The definition above emits (VC6 dynamic initialisation of theApp):
// Original: 0x443d6b 15  _StaticInit_theApp ($E: ctor + atexit registration)
// Original: 0x443d7a 15  _StaticCtor_theApp
// Original: 0x443d89 18  _StaticAtexit_theApp
// Original: 0x443d9b 15  _StaticDtor_theApp

/////////////////////////////////////////////////////////////////////////////
// CWINDASApp initialization

// Original: 0x443daa 607
BOOL CWINDASApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
#if _MSC_VER < 1300
	Enable3dControls();			// Call this when using MFC in a shared DLL
#endif
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("WINDAS"));

	LoadStdProfileSettings(4);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CSingleDocTemplate* pDocTemplate;	// [ebp-0x2c]  (new temporaries [ebp-0x74]/[ebp-0x70], EH state 0)
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CWINDASDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CWINDASView));
	AddDocTemplate(pDocTemplate);

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;			// [ebp-0x50]  EH state 1
	ParseCommandLine(cmdInfo);

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The one and only window has been initialized, so show and update it.
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();

	CReleaseFile relFile;					// [ebp-0x24]  EH state 2
	CString strVer;					// [ebp-0x68]  EH state 3
	short size;						// [ebp-0x28]
	REL_REC* p;						// [ebp-0x20]

	size = relFile.GetCount(REL_KIND_WINDAS);
	p = (REL_REC*)calloc(sizeof(REL_REC), size);
	relFile.Read(p, REL_KIND_WINDAS, size);
	strVer = "  New Window DAS Program                                 Release Ver ";
	strVer += (p + size - 1)->szVersion;
	m_pMainWnd->SetWindowText(strVer);

	if (relFile.CheckExpertFile() == 1)
		g_bExpert = 1;
	else
		g_bExpert = 0;

	CFile fserv;							// [ebp-0x1c]  EH state 4
	CFileException e;					// [ebp-0x64]  EH state 5
	LPCTSTR pFname;					// [ebp-0x6c]
	pFname = "C:\\Windows\\System\\srvkey.key";
	if (fserv.Open(pFname, CFile::modeRead, &e))
		g_bExpert = 1;

	free(p);
	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	~CAboutDlg();

	/*0x060*/ REL_REC* m_pRel;			// calloc'd in OnInitDialog, freed in the dtor

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	/*0x064*/ CStatic	m_stIcon;
	/*0x0a4*/ CStatic	m_stVersion;
	/*0x0e4*/ CStatic	m_stSw2;
	/*0x124*/ CStatic	m_stSw1;
	/*0x164*/ CButton	m_btnLog;
	/*0x1a4*/ CButton	m_btnDeb;
	/*0x1e4*/ CStatic	m_stDeb;
	/*0x224*/ CStatic	m_stLog;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDeb();
	afx_msg void OnLog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

// Original: 0x444009 217
CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

// Original: 0x4440e2 226
CAboutDlg::~CAboutDlg()
{
	free(m_pRel);
}

// Original: 0x4441c4 211
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	DDX_Control(pDX, IDC_ABOUT_ICON, m_stIcon);
	DDX_Control(pDX, IDC_VERSION_TEXT, m_stVersion);
	DDX_Control(pDX, IDC_SW2, m_stSw2);
	DDX_Control(pDX, IDC_SW1, m_stSw1);
	DDX_Control(pDX, IDC_LOG, m_btnLog);
	DDX_Control(pDX, IDC_DEB, m_btnDeb);
	DDX_Control(pDX, IDC_DEB_1084, m_stDeb);
	DDX_Control(pDX, IDC_LOG_1066, m_stLog);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
	ON_BN_CLICKED(IDC_DEB, OnDeb)
	ON_BN_CLICKED(IDC_LOG, OnLog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x4522d8, entries 0x4522e0) emits, at its position:
// Original: 0x444297 10  CAboutDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x4442a1 16  CAboutDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

// App command to run the dialog
// Original: 0x4442b1 97
void CWINDASApp::OnAppAbout()
{
	CAboutDlg aboutDlg;					// [ebp-0x270]  EH state 0
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CWINDASApp message handlers


// Original: 0x444312 333
BOOL CAboutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CReleaseFile relFile;					// [ebp-0x14]  EH state 0
	CString strVer;					// [ebp-0x18]  EH state 1
	short nRel;						// [ebp-0x10]
	// frame temporary: return value [ebp-0x1c]

	nRel = relFile.GetCount(REL_KIND_WINDAS);
	m_pRel = (REL_REC*)calloc(sizeof(REL_REC), nRel);
	relFile.Read(m_pRel, REL_KIND_WINDAS, nRel);
	strVer = "WinDAS Version ";
	strVer += m_pRel[nRel - 1].szVersion;
	m_stVersion.SetWindowText(strVer);

	m_stSw1.ShowWindow(SW_HIDE);
	m_stSw2.ShowWindow(SW_HIDE);
	m_stDeb.ShowWindow(SW_HIDE);
	m_btnDeb.ShowWindow(SW_HIDE);
	m_stLog.ShowWindow(SW_HIDE);
	m_btnLog.ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x44445f 40
void CAboutDlg::OnOK()
{
	if (g_nAboutSwitchBits != 3)
		g_nAboutSwitchBits = 0;
	CDialog::OnOK();
}

// Original: 0x444487 177
void CAboutDlg::OnDeb()
{
	if (g_nAboutSwitchBits != 3)
		return;

	CSgCtrl sg;							// [ebp-0x10]  EH state 0
	if (g_bDebug) {
		g_bDebug = 0;
		sg.SgSetDebug(0);
		m_stDeb.SetWindowText("Debug OFF");
	} else {
		g_bDebug = 1;
		sg.SgSetDebug(1);
		m_stDeb.SetWindowText("Debug ON");
	}
}

// Original: 0x444538 102
void CAboutDlg::OnLog()
{
	if (g_nAboutSwitchBits != 3)
		return;

	if (g_pEcs->IsLogging()) {
		g_pEcs->CloseLog();
		m_stLog.SetWindowText("Log close");
	} else {
		g_pEcs->OpenLog();
		m_stLog.SetWindowText("Log open ");
	}
}

// Original: 0x44459e 1579
// Right clicks on the hidden SW1 and SW2 areas unlock the Deb/Log switches; a right click on the
// icon asks for the password ("GET_ETI") and shows the elapsed time meter (ETI) in hours.
BOOL CAboutDlg::PreTranslateMessage(MSG* pMsg)
{
	CRect rcSw3;						// [ebp-0xdc]
	CRect rcSw5;						// [ebp-0x194]
	CRect rcIcon;						// [ebp-0xcc]
	CString strBuf;						// [ebp-0xbc]  EH state 0  UNSURE: never used
	CPasswordDlg dlgPass;				// [ebp-0x184] EH state 1
	CEtiDlg dlgEti;						// [ebp-0xb4]  EH state 2
	int hourHigh;							// [ebp-0x198]
	int hourLo;							// [ebp-0xb8]
	int status;						// [ebp-0xe0]
	float fHours;						// [ebp-0x10]
	// frame temporaries: return values [ebp-0x1a4], [ebp-0x1a8], [ebp-0x1ac], [ebp-0x1b0]

	m_stSw1.GetWindowRect(&rcSw3);
	m_stSw2.GetWindowRect(&rcSw5);
	m_stIcon.GetWindowRect(&rcIcon);

	if (pMsg->message == WM_RBUTTONDOWN) {
		if (rcSw3.left <= pMsg->pt.x && pMsg->pt.x <= rcSw3.right &&
			rcSw3.top <= pMsg->pt.y && pMsg->pt.y <= rcSw3.bottom) {
			g_nAboutSwitchBits |= 1;
			m_stSw1.ShowWindow(SW_HIDE);
			if (g_nAboutSwitchBits == 3) {
				m_stDeb.ShowWindow(SW_SHOW);
				m_btnDeb.ShowWindow(SW_SHOW);
				m_stLog.ShowWindow(SW_SHOW);
				m_btnLog.ShowWindow(SW_SHOW);
				if (g_bDebug)
					m_stDeb.SetWindowText("Debug ON");
				else
					m_stDeb.SetWindowText("Debug OFF");
				if (g_pEcs->IsLogging())
					m_stLog.SetWindowText("Log open");
				else
					m_stLog.SetWindowText("Log close ");
			}
			return TRUE;
		}
		if (rcSw5.left <= pMsg->pt.x && pMsg->pt.x <= rcSw5.right &&
			rcSw5.top <= pMsg->pt.y && pMsg->pt.y <= rcSw5.bottom) {
			g_nAboutSwitchBits |= 2;
			m_stSw2.ShowWindow(SW_HIDE);
			if (g_nAboutSwitchBits == 3) {
				m_stDeb.ShowWindow(SW_SHOW);
				m_btnDeb.ShowWindow(SW_SHOW);
				m_stLog.ShowWindow(SW_SHOW);
				m_btnLog.ShowWindow(SW_SHOW);
				if (g_bDebug)
					m_stDeb.SetWindowText("Debug ON");
				else
					m_stDeb.SetWindowText("Debug OFF");
				if (g_pEcs->IsLogging())
					m_stLog.SetWindowText("Log open");
				else
					m_stLog.SetWindowText("Log close ");
			}
			return TRUE;
		}
		if (rcIcon.left <= pMsg->pt.x && pMsg->pt.x <= rcIcon.right &&
			rcIcon.top <= pMsg->pt.y && pMsg->pt.y <= rcIcon.bottom) {
			dlgPass.m_bOk = 0;
			dlgPass.DoModal();
			if (dlgPass.m_bOk == 1) {
				hourHigh = 0;
				hourLo = 0;
				if (g_nEcsType == 2) {
					status = g_pEcs->ReadReg(g_chsItems[26], &hourHigh, 1);
					status = g_pEcs->ReadReg(g_chsItems[27], &hourLo, 1);
					hourHigh <<= 16;
					hourHigh |= hourLo;
				} else {
					CGlobals globals;	// [ebp-0x1a0]  EH state 3
					globals.MonitorEnterService();
					status = g_pEcs->ReadReg(g_chsItems[26], &hourHigh, 1);
					status = g_pEcs->ReadReg(g_chsItems[27], &hourLo, 1);
					globals.MonitorExitService();
					hourHigh <<= 8;
					hourHigh |= hourLo;
				}
				fHours = 0;
				fHours = (float)(hourHigh / 2.0);	// the meter counts half hours
				dlgEti.m_fHours = fHours;
				dlgEti.DoModal();
			}
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x444bd0 43  CWINDASApp::`scalar deleting destructor' (COMDAT)
// Original: 0x444c00 19  CWINDASApp::~CWINDASApp (implicit, COMDAT)
// Original: 0x444c20 43  CAboutDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x444c50 24  CWnd::UpdateWindow (afxwin2.inl inline, COMDAT)
