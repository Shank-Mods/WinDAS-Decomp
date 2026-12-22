// ExpertDlg.cpp : implementation file (CExpertDlg)
//
// Matching source, TU #17 (0x40ec80-0x410b5f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "ExpertDlg.h"
#include "SaveDataDlg.h"		// g_nGroupCount, g_nUserModes
#include "Release.h"			// CReleaseFile, REL_REC
#include "ViewerDlg.h"
#include "DownloadTimingDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int		g_nExpertMode;
int		g_expertTable[5][30];
short	g_nGridKey;
int		g_nGridCol;
int		g_nGridRow;

// The timing registers of the table: chs timing.nPresetReg[0..4] (CHS_DATA +0xe8).
#define EXPERT_REG(j)	(g_chsBlock->timing.nPresetReg[j])

/////////////////////////////////////////////////////////////////////////////
// CExpertDlg dialog


// Original: 0x40ec80 278
CExpertDlg::CExpertDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CExpertDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CExpertDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


// Original: 0x40ed96 282
void CExpertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CExpertDlg)
	DDX_Control(pDX, IDC_MODE, m_stMode);
	DDX_Control(pDX, IDC_WRITE, m_btnWrite);
	DDX_Control(pDX, IDC_VP, m_btnVP);
	DDX_Control(pDX, IDC_V_1093, m_btnVMinus);
	DDX_Control(pDX, IDC_V, m_btnVPlus);
	DDX_Control(pDX, IDC_SYNC, m_btnSync);
	DDX_Control(pDX, IDC_HP, m_btnHP);
	DDX_Control(pDX, IDC_H_1091, m_btnHMinus);
	DDX_Control(pDX, IDC_H, m_btnHPlus);
	DDX_Control(pDX, IDC_READ, m_btnRead);
	DDX_Control(pDX, IDC_FLEXGRID_EXPERT, m_grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CExpertDlg, CDialog)
	//{{AFX_MSG_MAP(CExpertDlg)
	ON_BN_CLICKED(IDC_VIEWER, OnViewer)
	ON_BN_CLICKED(IDC_DOWN_TIMING, OnDownTiming)
	ON_BN_CLICKED(IDC_TIMING_EDIT, OnTimingEdit)
	ON_BN_CLICKED(IDC_H, OnHPlus)
	ON_BN_CLICKED(IDC_H_1091, OnHMinus)
	ON_BN_CLICKED(IDC_V, OnVPlus)
	ON_BN_CLICKED(IDC_V_1093, OnVMinus)
	ON_BN_CLICKED(IDC_HP, OnHPolarity)
	ON_BN_CLICKED(IDC_VP, OnVPolarity)
	ON_BN_CLICKED(IDC_SYNC, OnSync)
	ON_BN_CLICKED(IDC_READ, OnRead)
	ON_BN_CLICKED(IDC_WRITE, OnWrite)
	ON_BN_CLICKED(IDC_RELEASE_VER, OnReleaseVer)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x4507a0, entries 0x4507a8) emits, at its position:
// Original: 0x40eeb0 10  CExpertDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x40eeba 16  CExpertDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CExpertDlg message handlers

// Original: 0x40eeca 143
BOOL CExpertDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_nUserModes = 0;
	HideTimingEdit();
	CGlobals glob;						// [ebp-0x14]  EH state 0
	glob.MonitorEnterService();
	if (g_bEcsLinkFailed)
		OnOK();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
	// frame temporary: return value [ebp-0x18]
}

// Original: 0x40ef59 115
void CExpertDlg::OnViewer()
{
	HideTimingEdit();
	CViewerDlg dlg(this);				// [ebp-0x13c]
	dlg.DoModal();
}

// Original: 0x40efcc 115
void CExpertDlg::OnDownTiming()
{
	HideTimingEdit();
	CDownloadTimingDlg dlg(this);		// [ebp-0x16c]
	dlg.DoModal();
}

// Original: 0x40f03f 773
// Release history (windas.rls) in the grid: No / Version / Editer / Date.
void CExpertDlg::OnReleaseVer()
{
	CReleaseFile relFile;					// [ebp-0x14]  EH state 0
	HideTimingEdit();
	short recCnt = relFile.GetCount(REL_KIND_WINDAS);			// [ebp-0x18]
	REL_REC* p = (REL_REC*)calloc(sizeof(REL_REC), recCnt);	// [ebp-0x10]
	relFile.Read(p, REL_KIND_WINDAS, recCnt);

	m_grid.SetColWidth(0, 400);
	m_grid.SetColWidth(1, 1200);
	m_grid.SetColWidth(2, 1700);
	m_grid.SetColWidth(3, 1700);
	m_grid.SetColWidth(4, 0);
	m_grid.SetColWidth(5, 0);
	m_grid.SetColWidth(6, 0);
	m_grid.SetRow(0);
	m_grid.SetCol(1);
	m_grid.SetCellAlignment(4);
	m_grid.SetText("Version");
	m_grid.SetCol(2);
	m_grid.SetCellAlignment(4);
	m_grid.SetText("Editer");
	m_grid.SetCol(3);
	m_grid.SetCellAlignment(4);
	m_grid.SetText("Date");
	m_grid.SetRows(recCnt + 1);

	char szBuf[4];						// [ebp-0x1c]  UNSURE: size (itoa of up to 3 digits overflows)
	short i;							// [ebp-0x20]
	for (i = 1; i <= recCnt; i++) {
		m_grid.SetRowHeight(i, 240);
		m_grid.SetCol(0);
		itoa(i, szBuf, 10);
		m_grid.SetRow(i);
		m_grid.SetText(szBuf);
		m_grid.SetCol(1);
		m_grid.SetCellAlignment(1);
		m_grid.SetText((p + i - 1)->szVersion);
		m_grid.SetCol(2);
		m_grid.SetText((p + i - 1)->szAuthor);
		m_grid.SetCol(3);
		m_grid.SetText((p + i - 1)->szDate);
	}
	free(p);
	ShowGrid();
}

// Original: 0x40f344 1399
// Reads the five timing registers for every user mode (NEXT_U_MODE, at most 30) into the table
// and the grid.
void CExpertDlg::OnTimingEdit()
{
	CString str;						// [ebp-0x10]  EH state 0
	BeginWaitCursor();
	HideTimingEdit();
	m_grid.SetColWidth(0, 400);
	m_grid.SetColWidth(1, 700);
	m_grid.SetColWidth(2, 500);
	m_grid.SetColWidth(3, 500);
	m_grid.SetColWidth(4, 900);
	m_grid.SetColWidth(5, 900);
	m_grid.SetColWidth(6, 900);
	m_grid.SetRow(0);
	m_grid.SetCol(1);
	m_grid.SetText(" SYNC");
	m_grid.SetCol(2);
	m_grid.SetText(" Hp");
	m_grid.SetCol(3);
	m_grid.SetText(" Vp");
	m_grid.SetCol(4);
	m_grid.SetText(" HFRE");
	m_grid.SetCol(5);
	m_grid.SetText(" VFRE");
	m_grid.SetCol(6);
	m_grid.SetText(" Mod");
	m_grid.SetRows(21);
	m_grid.SetCol(0);

	char szNum[4];						// [ebp-0x14]
	int i;								// [ebp-0x18]
	for (i = 1; i <= 20; i++) {
		itoa(i, szNum, 10);
		m_grid.SetRow(i);
		m_grid.SetText(szNum);
		m_grid.SetRowHeight(i, 240);
	}
	m_grid.SetRowHeight(g_nExpertMode + 1, 240);
	m_stMode.SetWindowText("Mode :");

	int iRet;							// [ebp-0x20]
	iRet = g_pEcs->ReadReg(g_chsItems[6], &g_nUserModes, 1);	// NEXT_U_MODE
	if (g_nUserModes < 1)
		g_nUserModes = 0;
	if (g_nUserModes > 30)
		g_nUserModes = 30;

	int lG;								// [ebp-0x24]
	ECS_GROUP group0;					// [ebp-0x44]  (GetGroup result temporary [ebp-0x64])
	int j;								// [ebp-0x1c]
	for (i = 0; i < g_nUserModes; i++) {
		str.Format("Mode = %-5d", i);
		g_nGroupCount = g_pEcs->GetGroupCount();
		for (lG = 0; lG < g_nGroupCount; lG++) {
			group0 = g_pEcs->GetGroup(lG);
			if (group0.nArgBSource == 0)
				continue;
			group0.cArgB = (char)i;
			g_pEcs->SetGroup(lG, group0);
		}
		for (j = 0; j < 5; j++) {
			iRet = g_pEcs->ReadReg(EXPERT_REG(j), &g_expertTable[j][i], 1);
			str.Format("%-15s:%-5d", g_pEcs->GetRegName(EXPERT_REG(j)), g_expertTable[j][i]);
			m_grid.SetCol(j + 1);
			m_grid.SetRow(i + 1);
			str.Format("%5d", g_expertTable[j][i]);
			if (j == 0) {
				if (g_expertTable[j][i] == 0)
					str = "EXT";
				if (g_expertTable[j][i] == 2)
					str = "COMP";
				if (g_expertTable[j][i] == 3)
					str = "SonG";
			}
			if (j == 1 || j == 2) {
				// UNSURE: VC6 stores the ternary's value in a temporary ([ebp-0x68]); a conditional
				// expression statement reproduces that.
				(g_expertTable[j][i] == 0) ? (str = "  +") : (str = "  -");
			}
			m_grid.SetText(str);
			m_grid.SetCol(6);
			m_grid.SetText("");
		}
	}
	EndWaitCursor();
	m_grid.SetRows(g_nUserModes + 1);
	g_nExpertMode = -1;
	ShowTimingEdit();
}

// Original: 0x40f8bb 101
void CExpertDlg::OnOK()
{
	if (!g_bEcsLinkFailed) {
		CGlobals glob;					// [ebp-0x14]  EH state 0
		glob.MonitorExitService();
	}

	CDialog::OnOK();
}

BEGIN_EVENTSINK_MAP(CExpertDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CExpertDlg)
	ON_EVENT(CExpertDlg, IDC_FLEXGRID_EXPERT, -600 /* Click */, OnClickGrid, VTS_NONE)
	ON_EVENT(CExpertDlg, IDC_FLEXGRID_EXPERT, -602 /* KeyDown */, OnKeyDownGrid, VTS_PI2 VTS_I2)
	ON_EVENT(CExpertDlg, IDC_FLEXGRID_EXPERT, -603 /* KeyPress */, OnKeyPressGrid, VTS_PI2)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

int		g_nSyncCount = -1;
// The event sink map above (0x4508f8, entries 0x450908, count 0x459b20) emits, at its position:
// Original: 0x40f920 10  CExpertDlg::_GetBaseEventSinkMap (BEGIN_EVENTSINK_MAP)
// Original: 0x40f92a 16  CExpertDlg::GetEventSinkMap (BEGIN_EVENTSINK_MAP)

// Original: 0x40f93a 412
// Selects a mode row (taller row, "Mode : n") and points the group arguments at it.
void CExpertDlg::OnClickGrid()
{
	CString str;						// [ebp-0x10]  EH state 0
	m_grid.SetRowHeight(g_nExpertMode + 1, 240);
	m_stMode.SetWindowText("Select Mode");
	g_nExpertMode = m_grid.GetRow() - 1;
	if (g_nExpertMode < 0 || g_nUserModes <= g_nExpertMode) {
		g_nExpertMode = -1;
		m_grid.SetRow(0);
		return;
	}
	m_grid.SetRowHeight(g_nExpertMode + 1, 500);
	str.Format("Mode : %2d", g_nExpertMode + 1);
	m_stMode.SetWindowText(str);

	g_nGroupCount = g_pEcs->GetGroupCount();
	int g;								// [ebp-0x14]
	ECS_GROUP group0;					// [ebp-0x34]  (GetGroup result temporary [ebp-0x54])
	for (g = 0; g < g_nGroupCount; g++) {
		group0 = g_pEcs->GetGroup(g);
		if (group0.nArgBSource == 0)
			continue;
		group0.cArgB = (char)g_nExpertMode;
		g_pEcs->SetGroup(g, group0);
	}
}

// Original: 0x40fad6 486
void CExpertDlg::OnRead()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	int j;								// [ebp-0x14]
	int nResult;							// [ebp-0x18]
	for (j = 0; j < 5; j++) {
		nResult = g_pEcs->ReadReg(EXPERT_REG(j), &g_expertTable[j][g_nExpertMode], 1);
		m_grid.SetCol(j + 1);
		str.Format("%5d", g_expertTable[j][g_nExpertMode]);
		if (j == 0) {
			if (g_expertTable[j][g_nExpertMode] == 0)
				str = "EXT";
			if (g_expertTable[j][g_nExpertMode] == 2)
				str = "COMP";
			if (g_expertTable[j][g_nExpertMode] == 3)
				str = "SonG";
		}
		if (j == 1 || j == 2) {
			// UNSURE: ternary value temporary [ebp-0x1c], as in OnTimingEdit
			(g_expertTable[j][g_nExpertMode] == 0) ? (str = "  +") : (str = "  -");
		}
		m_grid.SetText(str);
	}
	m_grid.SetCol(6);
	m_grid.SetText("");
}

// Original: 0x40fcbc 255
void CExpertDlg::OnWrite()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0, never used
	int j;								// [ebp-0x14]
	int nResult;							// [ebp-0x18]
	for (j = 0; j < 5; j++)
		nResult = g_pEcs->WriteReg(EXPERT_REG(j), g_expertTable[j][g_nExpertMode], 1);
	if (g_nEcsType == 2)
		nResult = g_pEcs->WriteReg(g_chsItems[13], 0, 1);
	m_grid.SetCol(6);
	m_grid.SetText(" wrt");
}

// Original: 0x40fdbb 234
void CExpertDlg::OnHPlus()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	g_expertTable[3][g_nExpertMode]++;
	str.Format("%5d", g_expertTable[3][g_nExpertMode]);
	m_grid.SetCol(4);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x40fea5 234
void CExpertDlg::OnHMinus()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	g_expertTable[3][g_nExpertMode]--;
	str.Format("%5d", g_expertTable[3][g_nExpertMode]);
	m_grid.SetCol(4);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x40ff8f 234
void CExpertDlg::OnVPlus()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	g_expertTable[4][g_nExpertMode]++;
	str.Format("%5d", g_expertTable[4][g_nExpertMode]);
	m_grid.SetCol(5);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x410079 234
void CExpertDlg::OnVMinus()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	g_expertTable[4][g_nExpertMode]--;
	str.Format("%5d", g_expertTable[4][g_nExpertMode]);
	m_grid.SetCol(5);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x410163 253
void CExpertDlg::OnHPolarity()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	if (g_expertTable[1][g_nExpertMode] == 0) {
		g_expertTable[1][g_nExpertMode] = 1;
		str = "  -";
	} else {
		g_expertTable[1][g_nExpertMode] = 0;
		str = "  +";
	}
	m_grid.SetCol(2);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x410260 253
void CExpertDlg::OnVPolarity()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	if (g_expertTable[2][g_nExpertMode] == 0) {
		g_expertTable[2][g_nExpertMode] = 1;
		str = "  -";
	} else {
		g_expertTable[2][g_nExpertMode] = 0;
		str = "  +";
	}
	m_grid.SetCol(3);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
}

// Original: 0x41035d 403
// Cycles the sync type EXT -> COMP -> SonG -> EXT (any other value is left alone).
void CExpertDlg::OnSync()
{
	if (g_nExpertMode == -1) {
		AfxMessageBox("Select Mode !", MB_OK, 0);
		return;
	}
	CString str;						// [ebp-0x10]  EH state 0
	switch (g_expertTable[0][g_nExpertMode]) {	// switch value [ebp-0x18]
	case 0:
		g_expertTable[0][g_nExpertMode] = 2;
		str = "COMP";
		break;
	case 2:
		g_expertTable[0][g_nExpertMode] = 3;
		str = "SonG";
		break;
	case 3:
		g_expertTable[0][g_nExpertMode] = 0;
		str = "EXT";
		break;
	}
	m_grid.SetCol(1);
	m_grid.SetText(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
	m_grid.SetCol(0);
	m_grid.SetRow(g_nExpertMode);
	m_grid.SetRowSel(g_nExpertMode + 2);
	m_grid.SetRow(g_nExpertMode + 1);
	g_nSyncCount++;
}

// Original: 0x4104f0 184
void CExpertDlg::HideTimingEdit()
{
	m_grid.ShowWindow(SW_HIDE);
	m_btnHPlus.ShowWindow(SW_HIDE);
	m_btnHMinus.ShowWindow(SW_HIDE);
	m_btnHP.ShowWindow(SW_HIDE);
	m_btnVPlus.ShowWindow(SW_HIDE);
	m_btnVMinus.ShowWindow(SW_HIDE);
	m_btnVP.ShowWindow(SW_HIDE);
	m_btnSync.ShowWindow(SW_HIDE);
	m_btnRead.ShowWindow(SW_HIDE);
	m_btnWrite.ShowWindow(SW_HIDE);
	m_stMode.ShowWindow(SW_HIDE);
}

// Original: 0x4105a8 184
void CExpertDlg::ShowTimingEdit()
{
	m_grid.ShowWindow(SW_SHOW);
	m_btnHPlus.ShowWindow(SW_SHOW);
	m_btnHMinus.ShowWindow(SW_SHOW);
	m_btnHP.ShowWindow(SW_SHOW);
	m_btnVPlus.ShowWindow(SW_SHOW);
	m_btnVMinus.ShowWindow(SW_SHOW);
	m_btnVP.ShowWindow(SW_SHOW);
	m_btnSync.ShowWindow(SW_SHOW);
	m_btnRead.ShowWindow(SW_SHOW);
	m_btnWrite.ShowWindow(SW_SHOW);
	m_stMode.ShowWindow(SW_SHOW);
}

// Original: 0x410660 27
void CExpertDlg::ShowGrid()
{
	m_grid.ShowWindow(SW_SHOW);
}

// Original: 0x41067b 411
// Backspace in the HFRE / VFRE cells of a mode row removes the last character.
void CExpertDlg::OnKeyDownGrid(short FAR* KeyCode, short Shift)
{
	g_nGridCol = m_grid.GetCol();
	g_nGridRow = m_grid.GetRow();
	// condition values in temporaries [ebp-0x24], [ebp-0x28]
	if ((g_nGridCol >= 4 && g_nGridCol <= 5) != TRUE)
		return;
	if ((g_nGridRow >= 1 && g_nGridRow <= g_nUserModes + 1) != TRUE)
		return;

	CString str;						// [ebp-0x10]  EH state 0
	g_nGridKey = *KeyCode;
	// frame temporaries: GetText [ebp-0x18] (state 1), Left [ebp-0x1c] (state 2), copies
	str = m_grid.GetText();
	short nLen = str.GetLength();		// [ebp-0x14]
	switch (g_nGridKey) {				// switch value [ebp-0x34]
	case VK_BACK:
		if (nLen <= 1)
			str = "";
		str = str.Left(nLen - 1);
		break;
	}
	m_grid.SetText(str);
}

// Original: 0x410816 474
// Digits (and the other characters '0'..'`') typed into an HFRE / VFRE cell are appended and the
// cell value goes into the table (row - 1 = mode, col - 1 = register).
void CExpertDlg::OnKeyPressGrid(short FAR* KeyAscii)
{
	CString str;						// [ebp-0x10]  EH state 0
	g_nGridCol = m_grid.GetCol();
	g_nGridRow = m_grid.GetRow();
	if ((g_nGridCol >= 4 && g_nGridCol <= 5) != TRUE)		// [ebp-0x1c]
		return;
	if ((g_nGridRow >= 1 && g_nGridRow <= g_nUserModes + 1) != TRUE)	// [ebp-0x20]
		return;
	// frame temporary: GetText [ebp-0x14] (state 1), copies [ebp-0x24]/[ebp-0x28]
	str = m_grid.GetText();
	g_nGridKey = *KeyAscii;
	if (g_nGridKey >= '0' && g_nGridKey < 'a') {
		str += (TCHAR)g_nGridKey;
		m_grid.SetText(str);
	}
	g_expertTable[g_nGridCol - 1][g_nGridRow - 1] = atoi(str);
	m_grid.SetCol(6);
	m_grid.SetText(" mod");
	m_grid.SetCol(g_nGridCol);
}

// Original: 0x4109f0 43  CExpertDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x410a20 256  CExpertDlg::~CExpertDlg (implicit, COMDAT)
// Original: 0x410b20 32  CString::GetLength (afx.inl, COMDAT)
// Original: 0x410b40 32  CString::GetData (afx.inl, COMDAT)
