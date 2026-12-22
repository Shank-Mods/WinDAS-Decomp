// MainFrm.cpp : implementation of the CMainFrame class
//
// Matching source, TU #23 (0x41cb00-0x41dbbf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "hasp_pass.h"		// HASP_PASS1/2: written by build_vc6.py from the owner's windas.exe, never committed
#include "resource.h"
#include "Service.h"
#include "WINDAS.h"
#include "ConfigDlg.h"
#include "ControlSgDlg.h"
#include "ContSgPatternDlg.h"
#include "ExpertDlg.h"
#include "FactPresetDlg.h"
#include "FactPresetDlg2.h"
#include "LoadDataDlg.h"
#include "ModelSelDlg.h"
#include "MpuDlg.h"
#include "ProcSelDlg.h"
#include "SaveDataDlg.h"
#include "ViewerDlg.h"
#include "FailureDlg.h"
#include "MenteDlg.h"
#include "UmtInitDlg.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// g_nHaspFrameCheck (0x460588): defined in Service.cpp now (integration.md 3.3).

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_COMMAND(ID_MODEL_SEL, OnModelSel)
	ON_COMMAND(ID_CONFIG, OnConfig)
	ON_COMMAND(ID_FACT_PRESET, OnFactPreset)
	ON_COMMAND(ID_CONT_SG, OnContSg)
	ON_COMMAND(ID_FAILURE, OnFailure)
	ON_COMMAND(ID_MAINTENANCE, OnMaintenance)
	ON_COMMAND(ID_PROCEDURE, OnProcedure)
	ON_COMMAND(ID_LOAD_DATA, OnLoadData)
	ON_COMMAND(ID_SAVE_DATA, OnSaveData)
	ON_COMMAND(ID_VIEWER, OnViewer)
	ON_COMMAND(ID_MPU, OnMpu)
	ON_COMMAND(ID_TOUCH_UP, OnTouchUp)
	ON_COMMAND(ID_EXPERT, OnExpert)
	ON_UPDATE_COMMAND_UI(ID_EXPERT, OnUpdateExpert)
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_DCNV, OnDcnv)
	ON_UPDATE_COMMAND_UI(ID_DCNV, OnUpdateDcnv)
	ON_UPDATE_COMMAND_UI(ID_FAILURE, OnUpdateFailure)
	ON_UPDATE_COMMAND_UI(ID_FACT_PRESET, OnUpdateFactPreset)
	ON_UPDATE_COMMAND_UI(ID_MAINTENANCE, OnUpdateMaintenance)
	ON_COMMAND(ID_UMT_INIT, OnUmtInit)
	ON_UPDATE_COMMAND_UI(ID_UMT_INIT, OnUpdateUmtInit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// Initialised data at 0x45a514 and 0x45a51c; no code reads either any more (data_map.csv).
static int g_haspPasswords[2] = { HASP_PASS1, HASP_PASS2 };
static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};
// IMPLEMENT_DYNCREATE above (CRuntimeClass classCMainFrame 0x4511e0) emits, at its position:
// Original: 0x41cb00 103 CMainFrame::CreateObject (IMPLEMENT_DYNCREATE)
// Original: 0x41cb67 10  CMainFrame::_GetBaseClass (IMPLEMENT_DYNCREATE)
// Original: 0x41cb71 16  CMainFrame::GetRuntimeClass (IMPLEMENT_DYNCREATE)
// The message map above (msgmap 0x4511f8, entries 0x451200) emits, at its position:
// Original: 0x41cb81 10  CMainFrame::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x41cb8b 16  CMainFrame::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

// Original: 0x41cb9b 381
CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	int nPassNo;							// [ebp-0x10]
	int nIdx;							// [ebp-0x14]
	int nLptNum4;						// [ebp-0x28]
	int nPar1;							// [ebp-0x18]
	int nPar2;							// [ebp-0x1c]
	int nPar3;							// [ebp-0x20]
	int nPar4;							// [ebp-0x24]

	// HASP key check (service 2 = HASPCODE)
	nPassNo = HASP_PASS1;
	nIdx = HASP_PASS2;
	nLptNum4 = 0;
	hasp(2, 0x4e23, nLptNum4, nPassNo, nIdx, &nPar1, &nPar2, &nPar3, &nPar4);
	nPar4 = nPar1 + nPar3;
	g_nHaspFrameCheck = nPar2 * nPar3;
	g_nHaspFrameCheck = ((nPar2 / 255 / 30 * 222) >> 4) - 16;

	m_nHelpCount = m_helpFile.GetCount(HELP_KIND_DAS);
	if (m_nHelpCount > 0) {
		m_pHelpRecs = (HELP_REC*)calloc(m_nHelpCount, sizeof(HELP_REC));
		m_helpFile.Read(m_pHelpRecs, m_nHelpCount, HELP_KIND_DAS);
	} else {
		m_pHelpRecs = NULL;
	}
}

// Original: 0x41cd18 154
CMainFrame::~CMainFrame()
{
	if (m_pHelpRecs != NULL)
		free(m_pHelpRecs);
}

// Original: 0x41cdb2 200
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// frame temporary: CRect argument [ebp-0x14]
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	// The status bar is never created; Help > (items 4 and 5) are removed.
	CMenu* pMenu;						// [ebp-0x4]
	pMenu = GetMenu()->GetSubMenu(2);
	pMenu->RemoveMenu(5, MF_BYPOSITION);
	pMenu->RemoveMenu(4, MF_BYPOSITION);

	return 0;
}

// Original: 0x41ce7a 78
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	cs.x = 0;
	cs.y = 0;
	cs.cx = 800;
	cs.cy = 600;

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


// Original: 0x41cec8 104
void CMainFrame::OnModelSel() 
{
	CModelSelDlg dlg(this);				// [ebp-0x16c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41cf30 104
void CMainFrame::OnConfig() 
{
	CConfigDlg dlg(this);				// [ebp-0x16c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41cf98 421
void CMainFrame::OnFactPreset() 
{
	CSgCtrl sg;							// [ebp-0x14]  EH state 0
	short i;							// [ebp-0x10]

	// a help text of kind 0x15 for this model replaces the dialog
	if (m_nHelpCount > 0) {
		for (i = 0; i < m_nHelpCount; i++) {
			if (m_pHelpRecs[i].nKind == 0x15 &&
				strcmp(m_pHelpRecs[i].szModel, g_strModelName) == 0) {
				MessageBox(m_pHelpRecs[i].szText, NULL, 0);
				return;
			}
		}
	}

	if (sg.GetSgType() == 9) {
		CFactPresetSimpleDlg dlg(this);	// [ebp-0xa70]  EH state 1
		dlg.DoModal();
	} else {
		CFactPresetDlg dlg(this);		// [ebp-0x16d4] EH state 2
		dlg.m_nMode = 0;
		dlg.DoModal();
	}
}

// Original: 0x41d13d 301
void CMainFrame::OnContSg() 
{
	CString str;						// [ebp-0x10]  EH state 0
	CSgCtrl sg;							// [ebp-0x14]  EH state 1

	if (sg.GetSgType() == 8) {
		str.Format("This mode lets you choose the patterns and colors generated by the Signal Generator.\nYou must select a generator first from the Setup Menu.");
		AfxMessageBox(str);
		return;
	}
	if (sg.GetSgType() == 9) {
		CContSgPatternDlg dlg(this);	// [ebp-0x7f4]  EH state 2
		dlg.DoModal();
	} else {
		CControlSgDlg dlg(this);		// [ebp-0x954]  EH state 3
		dlg.DoModal();
	}
}

// Original: 0x41d26a 104
void CMainFrame::OnFailure() 
{
	CFailureDlg dlg(this);				// [ebp-0x12c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d2d2 104
void CMainFrame::OnMaintenance() 
{
	CMaintenanceDlg dlg(this);			// [ebp-0x1ec]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d33a 113
void CMainFrame::OnProcedure() 
{
	g_nProcMode = 1;
	CProcSelDlg dlg(this);				// [ebp-0xac]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d3ab 113
void CMainFrame::OnTouchUp() 
{
	g_nProcMode = 2;
	CProcSelDlg dlg(this);				// [ebp-0xac]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d41c 104
void CMainFrame::OnLoadData() 
{
	CLoadDataDlg dlg(this);				// [ebp-0x1bc]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d484 104
void CMainFrame::OnSaveData() 
{
	CSaveDataDlg dlg(this);				// [ebp-0x1bc]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d4ec 104
void CMainFrame::OnViewer() 
{
	CViewerDlg dlg(this);				// [ebp-0x13c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d554 104
void CMainFrame::OnMpu() 
{
	CMpuDlg dlg(this);					// [ebp-0x16c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d5bc 104
void CMainFrame::OnExpert() 
{
	CExpertDlg dlg(this);				// [ebp-0x32c]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d624 50
void CMainFrame::OnUpdateExpert(CCmdUI* pCmdUI) 
{
	if (g_bExpert)
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

// Original: 0x41d656 41
void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	switch (nChar) {					// switch temporary [ebp-0x8]; UNSURE: no cases
	}
	CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

// Original: 0x41d67f 113
void CMainFrame::OnDcnv() 
{
	g_nProcMode = 3;
	CProcSelDlg dlg(this);				// [ebp-0xac]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d6f0 421
// DCnv is enabled when the model's touch-up list holds dcnv.PRC.
void CMainFrame::OnUpdateDcnv(CCmdUI* pCmdUI) 
{
	CString strName;					// [ebp-0x14]  EH state 0
	CString strPath;					// [ebp-0x10]  EH state 1
	short i2;							// [ebp-0x18]
	// frame temporaries: operator+ results [ebp-0x1c]/[ebp-0x20]/[ebp-0x24] (EH states 2..4),
	// Right() result [ebp-0x2c] (EH state 5), comparison [ebp-0x28]

	pCmdUI->Enable(FALSE);
	for (i2 = 0; i2 < g_mdlBlock->nTup; i2++) {
		strName.Format("%s", g_mdlBlock->szTup[i2]);
		strPath = g_strPrcDir + "\\" + strName + ".PRC";
		if (strPath.Right(8) == "dcnv.PRC") {
			pCmdUI->Enable(TRUE);
			break;
		}
	}
}

// Original: 0x41d895 114
void CMainFrame::OnUpdateFailure(CCmdUI* pCmdUI) 
{
	CGlobals globals;					// [ebp-0x14]  EH state 0  UNSURE: unused

	if (g_chsFailure->nReg == 0)
		pCmdUI->Enable(FALSE);
	else
		pCmdUI->Enable(TRUE);
}

// Original: 0x41d907 55
void CMainFrame::OnUpdateFactPreset(CCmdUI* pCmdUI) 
{
	// UNSURE (header fix): byMenu is loaded with movsx, so it is char in the original.
	if ((char)g_chsBlock->byMenu[1][1])
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

// Original: 0x41d93e 55
void CMainFrame::OnUpdateMaintenance(CCmdUI* pCmdUI) 
{
	if ((char)g_chsBlock->byMenu[1][2])
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

// Original: 0x41d975 99
void CMainFrame::OnUmtInit() 
{
	CUmtInitDlg dlg;					// [ebp-0xec]  EH state 0
	dlg.DoModal();
}

// Original: 0x41d9d8 77
void CMainFrame::OnUpdateUmtInit(CCmdUI* pCmdUI) 
{
	// nUmtNo is read zero-extended (unsigned short in the original; MdlData.h says short)
	if ((unsigned short)g_mdlBlock->nUmtNo > 0 && (unsigned short)g_mdlBlock->nUmtNo <= 30)
		pCmdUI->Enable(TRUE);
	else
		pCmdUI->Enable(FALSE);
}

// Original: 0x41da30 43  CMainFrame::`scalar deleting destructor' (COMDAT)
// Original: 0x41da60 93  CUmtInitDlg::~CUmtInitDlg (implicit, COMDAT)
// Original: 0x41dac0 51  CRect::CRect(int, int, int, int) (afxwin1.inl inline, COMDAT)
// Original: 0x41db00 36  CMenu::GetSubMenu (afxwin2.inl inline, COMDAT)
// Original: 0x41db30 34  CMenu::RemoveMenu (afxwin2.inl inline, COMDAT)
// Original: 0x41db60 30  CWnd::GetMenu (afxwin2.inl inline, COMDAT)
// Original: 0x41db80 21  CWnd::OnKeyDown (afxwin2.inl inline, COMDAT)
// Original: 0x41dba0 30  CToolBar::LoadToolBar(UINT) (afxext.inl inline, COMDAT)
