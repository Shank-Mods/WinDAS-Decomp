// ModelSelDlg.cpp : implementation file (CModelSelDlg)
//
// Matching source, TU #30 (0x422960-0x42472f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// The model list comes from mdlsel.sel (CModelDb) and the four lookup files mdlsel.cya / .cus /
// .cmm / .mai; the grid shows the joined rows built by CModelDisplayTable.

#include "stdafx.h"
#include "resource.h"		// src/ui/resource.h (read only; /I src\ui in pilot_build_misc.ps1)
#include "Service.h"		// CGlobals, g_pEcs, g_strModelName, g_strMdlFile
#include "ModelSelDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// .data order is the reverse of the definition order (as for the other TUs' globals).
// Original: 0x422960 15  $E (static init: calls the next two) (compiler-generated)
// Original: 0x42296f 125  $E (8 CString(LPCTSTR) ctor calls) (compiler-generated)
// Original: 0x4229ec 18  $E (atexit of the next) (compiler-generated)
// Original: 0x4229fe 24  $E (`eh vector destructor iterator'(g_unusedModelNames, 4, 8, ~CString))
// UNSURE: name; the table is never read (an old built-in model list, "END" terminated twice).
CString g_unusedModelNames[8] = {					// 0x45fef4
	"CPD-G200(U/C)  D99     Ver1.0  SONY ",
	"CPD-G200(AEP)  D99     Ver1.0  SONY ",
	"CPD-G500       G1      Ver1.0  SONY ",
	"CPD-G400       F99     Ver1.0  SONY ",
	"END",
	"CPD-E200       D99C    Ver1.0  SONY ",
	"OEM-MODEL      D99     Ver1.0  OEM  ",
	"END"
};
// Original: 0x422a16 15  $E (static init: calls the next two) (compiler-generated)
// Original: 0x422a25 15  $E (CModelDisplayTable::CModelDisplayTable) (compiler-generated)
// Original: 0x422a34 18  $E (atexit of the next) (compiler-generated)
// Original: 0x422a46 15  $E (CModelDisplayTable::~CModelDisplayTable) (compiler-generated)
CModelDisplayTable	g_modelDisplayTableObj;		// 0x45fef0
MODEL_ROW*			g_modelDisplayTable;	// 0x45feec
short				g_nModelGridRows;		// 0x45fee8  UNSURE: name; written only by FillGrid

/////////////////////////////////////////////////////////////////////////////
// CModelSelDlg dialog


// Original: 0x422a55 894
CModelSelDlg::CModelSelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CModelSelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModelSelDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// new-expression temporaries [ebp-0x20]/[ebp-0x1c] .. [ebp-0x48]/[ebp-0x44], EH states 4..9
	g_pBrush580 = new CBrush(RGB(200, 220, 230));
	g_pBrush57c = new CBrush(RGB(240, 180, 220));
	g_pBrush578 = new CBrush(RGB(240, 180, 220));
	g_pBrush574 = new CBrush(RGB(240, 180, 220));
	g_pBrush570 = new CBrush(RGB(255, 240, 180));
	g_pBrush56c = new CBrush(RGB(255, 200, 180));

	CModelDb db;						// [ebp-0x14]  EH state 10
	CNibbleCodec codec;					// [ebp-0x10]  EH state 11

	m_nModels = db.GetCount(1);
	m_pModels = (MODEL_REC*)calloc(m_nModels, sizeof(MODEL_REC));
	m_pOrder = (short*)calloc(m_nModels, sizeof(short));
	m_pOrderCur = m_pOrder;
	m_nRows = m_nModels;
	db.Read(m_pModels, m_nModels, 1);
	for (short i = 0; i < m_nModels; i++) {			// i: [ebp-0x18]
		codec.Decode(m_pModels[i].szName, 0x13);
		codec.Decode(m_pModels[i].szMdlFile, 9);
		codec.Decode(m_pModels[i].szCatsProc, 9);
		codec.Decode(m_pModels[i].szDesc, 0x27);
		m_pOrder[i] = i + 1;
	}
	LoadLookups(0);
}

// Original: 0x422dd3 581
CModelSelDlg::~CModelSelDlg()
{
	// delete temporaries [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38]
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
	if (m_pModels != NULL)
		free(m_pModels);
	if (m_pCya != NULL)
		free(m_pCya);
	if (m_pCus != NULL)
		free(m_pCus);
	if (m_pMai != NULL)
		free(m_pMai);
	if (m_pCmm != NULL)
		free(m_pCmm);
	if (m_pOrder != NULL)
		free(m_pOrder);
	g_modelDisplayTableObj.FreeTable(g_modelDisplayTable);
}

// Original: 0x423018 96
void CModelSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModelSelDlg)
	DDX_Control(pDX, IDC_STATIC_1047, m_stcModel);
	DDX_Control(pDX, IDC_LISTBOX_1046, m_list);
	DDX_Control(pDX, IDC_FLEXGRID, m_grid);
	//}}AFX_DATA_MAP
}

// Original: 0x423078 10 CModelSelDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x423082 16 CModelSelDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
// (padding: keeps the macro line outside pilot_compare's 5-line tag window)
//
//
//
//
BEGIN_MESSAGE_MAP(CModelSelDlg, CDialog)
	//{{AFX_MSG_MAP(CModelSelDlg)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModelSelDlg message handlers

// Original: 0x423092 157
BOOL CModelSelDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	int nUnused = 0;					// [ebp-0x14]  UNSURE: never read
	CString str;						// [ebp-0x10]  EH state 0, never used

	FillGrid(0, 0);
	m_grid.SetRow(1);
	m_grid.SetCol(1);
	m_grid.SetFocus();

	return FALSE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x42312f 1594
// nMode 0: set up the grid and rebuild the display table; else redraw nCount rows after a sort.
void CModelSelDlg::FillGrid(short nMode, short nCount)
{
	short i;							// [ebp-0x4]
	char szNum4[8];						// [ebp-0xc]

	if (nMode == 0) {
		m_grid.SetCols(9);
		m_grid.SetRows(m_nModels + 1);
		if (m_nModels < 20)
			m_grid.SetRows(21);
		m_grid.SetColWidth(0, 600);
		m_grid.SetColWidth(1, 2400);
		m_grid.SetColWidth(2, 900);
		m_grid.SetColWidth(3, 0);
		m_grid.SetColWidth(4, 0);
		m_grid.SetColWidth(5, 1680);
		m_grid.SetColWidth(6, 0);
		m_grid.SetColWidth(7, 900);
		m_grid.SetColWidth(8, 4650);
		m_grid.SetCol(0);
		// The value of the conditional is stored to [ebp-0x12] and never read.
		(m_nModels < 20) ? (g_nModelGridRows = 20) : (g_nModelGridRows = m_nModels);
		for (i = 1; i <= g_nModelGridRows; i++) {
			m_grid.SetRowHeight(i, 300);
			m_grid.SetRow(i);
			sprintf(szNum4, "%d", i);
			m_grid.SetText(szNum4);
		}
		m_grid.SetRow(0);
		m_grid.SetCol(1);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("MODEL NAME");
		m_grid.SetCol(2);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("CH");
		m_grid.SetCol(3);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("MODEL FILE");
		m_grid.SetCol(4);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("CATS PROC");
		m_grid.SetCol(5);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("CUSTOMER");
		m_grid.SetCol(6);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("COM TYPE");
		m_grid.SetCol(7);
		m_grid.SetCellAlignment(4);
		m_grid.SetText(" VER ");
		m_grid.SetCol(8);
		m_grid.SetCellAlignment(4);
		m_grid.SetText("DESCRIPTION");
	}

	if (nMode == 0) {
		g_modelDisplayTable = NULL;
		m_nDisplay = g_modelDisplayTableObj.BuildTable(&g_modelDisplayTable, 1);
	}
	else
		m_nDisplay = nCount;

	m_grid.SetRedraw(FALSE);
	for (i = 0; i <= m_nDisplay - 1; i++) {
		m_grid.SetRow(i + 1);
		m_grid.SetCol(1);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szName);
		m_grid.SetCol(2);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szChassis);
		m_grid.SetCol(3);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szMdlFile);
		m_grid.SetCol(4);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szCatsProc);
		m_grid.SetCol(5);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szCustomer);
		m_grid.SetCol(6);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szComType);
		m_grid.SetCol(7);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szVersion);
		m_grid.SetCol(8);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_modelDisplayTable[i].szDesc);
	}
	m_grid.SetRedraw(TRUE);
}

// Original: 0x423769 141
HBRUSH CModelSelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrush580->GetSafeHandle();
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

// Original: 0x4237f6 19
void CModelSelDlg::OnCancel()
{
	CDialog::OnCancel();
}

// Original: 0x423809 19
void CModelSelDlg::OnOK()
{
	CDialog::OnOK();
}

// Original: 0x42381c 688
// nKind 0 = all, 1 = .cya, 2 = .cus, 3 = .cmm, 4 = .mai. Ten spare records are allocated.
void CModelSelDlg::LoadLookups(short nKind)
{
	CMdlSelCya cya;						// [ebp-0x18]  EH state 0
	CMdlSelCus cus;						// [ebp-0x1c]  EH state 1
	CMdlSelCmm cmm;						// [ebp-0x14]  EH state 2
	CMdlSelMai mai;						// [ebp-0x10]  EH state 3

	if (nKind == 0 || nKind == 1) {
		m_pCya = NULL;
		m_nCya = cya.GetCount();
		if (m_nCya > 0) {
			m_pCya = (LOOKUP_REC*)calloc(m_nCya + 10, sizeof(LOOKUP_REC));
			cya.Read(m_pCya, m_nCya);
		}
		else
			m_pCya = (LOOKUP_REC*)calloc(10, sizeof(LOOKUP_REC));
	}
	if (nKind == 0 || nKind == 2) {
		m_pCus = NULL;
		m_nCus = cus.GetCount();
		if (m_nCus > 0) {
			m_pCus = (CUSTOMER_REC*)calloc(m_nCus + 10, sizeof(CUSTOMER_REC));
			cus.Read(m_pCus, m_nCus);
		}
		else
			m_pCus = (CUSTOMER_REC*)calloc(10, sizeof(CUSTOMER_REC));
	}
	if (nKind == 0 || nKind == 3) {
		m_pCmm = NULL;
		m_nCmm = cmm.GetCount();
		if (m_nCmm > 0) {
			m_pCmm = (LOOKUP_REC*)calloc(m_nCmm + 10, sizeof(LOOKUP_REC));
			cmm.Read(m_pCmm, m_nCmm);
		}
		else
			m_pCmm = (LOOKUP_REC*)calloc(10, sizeof(LOOKUP_REC));
	}
	if (nKind == 0 || nKind == 4) {
		m_pMai = NULL;
		m_nMai = mai.GetCount();
		if (m_nMai > 0) {
			m_pMai = (LOOKUP_REC*)calloc(m_nMai + 10, sizeof(LOOKUP_REC));
			mai.Read(m_pMai, m_nMai);
		}
		else
			m_pMai = (LOOKUP_REC*)calloc(10, sizeof(LOOKUP_REC));
	}
}

// Original: 0x423acc 367  (no callers in the binary)
void CModelSelDlg::SaveLookups(short nKind)
{
	CMdlSelCya cya;						// [ebp-0x18]  EH state 0
	CMdlSelCus cus;						// [ebp-0x1c]  EH state 1
	CMdlSelCmm cmm;						// [ebp-0x14]  EH state 2
	CMdlSelMai mai;						// [ebp-0x10]  EH state 3

	if ((nKind == 0 || nKind == 1) && m_nCya > 0)
		cya.Write(m_pCya, m_nCya);
	if ((nKind == 0 || nKind == 2) && m_nCus > 0)
		cus.Write(m_pCus, m_nCus);
	if ((nKind == 0 || nKind == 3) && m_nCmm > 0)
		cmm.Write(m_pCmm, m_nCmm);
	if ((nKind == 0 || nKind == 4) && m_nMai > 0)
		mai.Write(m_pMai, m_nMai);
}

// Original: 0x423c3b 10 CModelSelDlg::_GetBaseEventSinkMap (BEGIN_EVENTSINK_MAP)
// Original: 0x423c45 16 CModelSelDlg::GetEventSinkMap (BEGIN_EVENTSINK_MAP)
// (padding: keeps the macro line outside pilot_compare's 5-line tag window)
//
//
//
//
BEGIN_EVENTSINK_MAP(CModelSelDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CModelSelDlg)
	ON_EVENT(CModelSelDlg, IDC_FLEXGRID, -600 /* Click */, OnClickGrid, VTS_NONE)
	ON_EVENT(CModelSelDlg, IDC_FLEXGRID, -601 /* DblClick */, OnDblClickGrid, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

// Original: 0x423c55 630
// Bubble sort of the display rows by model name; the model records and the order array follow.
void CModelSelDlg::SortByName()
{
	MODEL_ROW row;						// [ebp-0xac]
	MODEL_REC rec;						// [ebp-0x12c]
	short i;							// [ebp-0x130]
	short j;							// [ebp-0x134]
	short nOrder1;						// [ebp-0x138]

	for (i = 0; i < m_nDisplay - 1; i++) {
		for (j = i + 1; j < m_nDisplay; j++) {
			if (strcmp(g_modelDisplayTable[i].szName, g_modelDisplayTable[j].szName) > 0) {
				memcpy(&row, &g_modelDisplayTable[i], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[i], &g_modelDisplayTable[j], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[j], &row, sizeof(MODEL_ROW));
				memcpy(&rec, &m_pModels[i], sizeof(MODEL_REC));
				memcpy(&m_pModels[i], &m_pModels[j], sizeof(MODEL_REC));
				memcpy(&m_pModels[j], &rec, sizeof(MODEL_REC));
				nOrder1 = m_pOrder[i];
				m_pOrder[i] = m_pOrder[j];
				m_pOrder[j] = nOrder1;
			}
		}
	}
	FillGrid(1, m_nDisplay);
}

// Original: 0x423ecb 633
void CModelSelDlg::SortByChassis()
{
	MODEL_ROW row;						// [ebp-0xac]
	MODEL_REC rec;						// [ebp-0x12c]
	short i;							// [ebp-0x130]
	short j;							// [ebp-0x134]
	short nOrder1;						// [ebp-0x138]

	for (i = 0; i < m_nDisplay - 1; i++) {
		for (j = i + 1; j < m_nDisplay; j++) {
			if (strcmp(g_modelDisplayTable[i].szChassis, g_modelDisplayTable[j].szChassis) > 0) {
				memcpy(&row, &g_modelDisplayTable[i], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[i], &g_modelDisplayTable[j], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[j], &row, sizeof(MODEL_ROW));
				memcpy(&rec, &m_pModels[i], sizeof(MODEL_REC));
				memcpy(&m_pModels[i], &m_pModels[j], sizeof(MODEL_REC));
				memcpy(&m_pModels[j], &rec, sizeof(MODEL_REC));
				nOrder1 = m_pOrder[i];
				m_pOrder[i] = m_pOrder[j];
				m_pOrder[j] = nOrder1;
			}
		}
	}
	FillGrid(1, m_nDisplay);
}

// Original: 0x424144 633
void CModelSelDlg::SortByCustomer()
{
	MODEL_ROW row;						// [ebp-0xac]
	MODEL_REC rec;						// [ebp-0x12c]
	short i;							// [ebp-0x130]
	short j;							// [ebp-0x134]
	short nOrder1;						// [ebp-0x138]

	for (i = 0; i < m_nDisplay - 1; i++) {
		for (j = i + 1; j < m_nDisplay; j++) {
			if (strcmp(g_modelDisplayTable[i].szCustomer, g_modelDisplayTable[j].szCustomer) > 0) {
				memcpy(&row, &g_modelDisplayTable[i], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[i], &g_modelDisplayTable[j], sizeof(MODEL_ROW));
				memcpy(&g_modelDisplayTable[j], &row, sizeof(MODEL_ROW));
				memcpy(&rec, &m_pModels[i], sizeof(MODEL_REC));
				memcpy(&m_pModels[i], &m_pModels[j], sizeof(MODEL_REC));
				memcpy(&m_pModels[j], &rec, sizeof(MODEL_REC));
				nOrder1 = m_pOrder[i];
				m_pOrder[i] = m_pOrder[j];
				m_pOrder[j] = nOrder1;
			}
		}
	}
	FillGrid(1, m_nDisplay);
}

// Original: 0x4243bd 251
// A click on the header row sorts by that column (1 name, 2 chassis, 5 customer).
void CModelSelDlg::OnClickGrid()
{
	CGlobals g0;							// [ebp-0x18]  EH state 0, never used
	int nRow = m_grid.GetRow() - 1;		// [ebp-0x20]
	int nCol = m_grid.GetCol();			// [ebp-0x10]
	int nStr = m_grid.GetRowSel() - 1;	// [ebp-0x1c]

	// UNSURE: 'nRow == 0' as in the binary (the header row would give -1).
	if (nRow == 0 && nRow < nStr) {
		switch (nCol) {					// switch temp [ebp-0x28]
		case 1:
			SortByName();
			break;
		case 2:
			SortByChassis();
			break;
		case 5:
			SortByCustomer();
			break;
		}
	}
	if (nRow < -1)
		return;
	if (nRow >= m_nModels)
		return;
	// UNSURE: nothing follows the range checks (removed code?).
}

// Original: 0x4244b8 340  (names.tsv: "ECS_TYPE"; event sink DblClick, also VK_RETURN)
void CModelSelDlg::OnDblClickGrid()
{
	CGlobals g;							// [ebp-0x14]  EH state 0
	int nNo = m_grid.GetRow() - 1;		// [ebp-0x20]

	if (nNo < -1)
		return;
	if (nNo >= m_nModels)
		return;

	// UNSURE: nRow == -1 (header row) passes the check and indexes record -1, as in the binary.
	short nTypeNum = m_pModels[nNo].nComType;	// [ebp-0x1c]
	g_pEcs->SetType(nTypeNum);
	CWinApp* pApp = AfxGetApp();		// [ebp-0x18]
	pApp->WriteProfileInt("WINDAS", "ECS_TYPE", nTypeNum);
	m_stcModel.SetWindowText(g_modelDisplayTable[nNo].szName);
	g_strModelName = g_modelDisplayTable[nNo].szName;
	g_strMdlFile = g_modelDisplayTable[nNo].szMdlFile;
	g_strMdlFile += ".mdl";
	g.SaveLastModelToRegistry();
	g.ReloadCurrentModel();
}

// Original: 0x42460c 244  (+ switch tables 0x4246be / 0x4246d6)
// Every key except Tab, PgUp, PgDn, Up and Down is eaten; Enter in the grid selects the model.
BOOL CModelSelDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		switch (pMsg->wParam) {			// switch temp [ebp-0x8]
		case VK_TAB:
		case VK_PRIOR:
		case VK_NEXT:
		case VK_UP:
		case VK_DOWN:
			break;
		case VK_HOME:
			return TRUE;
		case VK_END:
			return TRUE;
		case VK_RETURN:
			if (GetFocus() == &m_grid)
				OnDblClickGrid();
			else
				OnOK();
			return TRUE;
		case VK_ESCAPE:
			OnCancel();
			return TRUE;
		default:
			return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

// Original: 0x424700 41  CModelSelDlg::`scalar deleting destructor' (compiler-generated COMDAT, no source)
