// DcnvPointDlg.cpp : implementation file (CDcnvPointDlg)
//
// Matching source, TU #11 (0x40a630-0x40ae7f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "ProcStepDlg.h"		// CStepDlg (g_nDcnv4f4), g_nGridCols/Rows, g_nDcnv*
#include "DcnvPointDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDcnvPointDlg dialog


// Original: 0x40a630 164
CDcnvPointDlg::CDcnvPointDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDcnvPointDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDcnvPointDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pSelf = this;
}


// Original: 0x40a6d4 117
void CDcnvPointDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDcnvPointDlg)
	DDX_Control(pDX, IDC_STATIC_1028, m_btnClear);
	DDX_Control(pDX, IDC_RESTORE, m_btnJump);
	DDX_Control(pDX, IDC_SAVE, m_btnSave);
	DDX_Control(pDX, IDC_FLEXGRID, m_grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDcnvPointDlg, CDialog)
	//{{AFX_MSG_MAP(CDcnvPointDlg)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x450260, entries 0x450268) emits, at its position:
// Original: 0x40a749 10  CDcnvPointDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x40a753 16  CDcnvPointDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CDcnvPointDlg message handlers

// Original: 0x40a763 101
BOOL CDcnvPointDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_nMarkCol = 0;
	m_nMarkRow = 0;
	m_btnSave.ShowWindow(SW_HIDE);
	m_btnJump.ShowWindow(SW_HIDE);
	m_btnClear.ShowWindow(SW_HIDE);
	DrawGrid();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x40a7c8 678
BOOL CDcnvPointDlg::DrawGrid()
{
	short i;							// [ebp-0x14]
	short j;							// [ebp-0x18]
	// frame temporary: return value [ebp-0x1c]

	m_pSelf->MoveWindow(400, 100, 400, 350, TRUE);
	CString str;						// [ebp-0x10]  EH state 0 (FuncInfo 0x453868, maxState 1)

	m_nCellW = 4800 / (g_nGridCols + 1);
	m_nCellH = 3600 / (g_nGridRows + 1);
	m_grid.SetCols(g_nGridCols + 1);
	m_grid.SetRows(g_nGridRows + 1);
	m_grid.SetColWidth(0, m_nCellW);
	for (i = 0; i < g_nGridCols + 1; i++) {
		for (j = 0; j < g_nGridRows + 1; j++) {
			m_grid.SetCol(i);
			m_grid.SetRow(j);
			m_grid.SetCellAlignment(4);
		}
	}
	for (i = 1; i < g_nGridCols + 1; i++) {
		m_grid.SetColWidth(i, m_nCellW);
		m_grid.SetRow(0);
		m_grid.SetCol(i);
		str.Format("%02d", i);
		m_grid.SetText(str);
	}
	for (i = 1; i < g_nGridRows + 1; i++) {
		m_grid.SetRowHeight(i, m_nCellH);
		m_grid.SetCol(0);
		m_grid.SetRow(i);
		str.Format("%c", i + '@');		// rows "A", "B", ...
		m_grid.SetText(str);
	}

	return TRUE;
}

// Original: 0x40aa6e 300
void CDcnvPointDlg::MarkPoint(short nCol, short nRow)
{
	CString str;						// [ebp-0x10]  EH state 0

	if (m_nMarkCol != 0 && m_nMarkRow != 0) {
		m_grid.SetCol(m_nMarkCol);
		m_grid.SetRow(m_nMarkRow);
		str.Format("  ");
		m_grid.SetText(str);
	}
	m_nMarkCol = nCol;
	m_nMarkRow = nRow;
	m_grid.SetCol(nCol);
	m_grid.SetRow(nRow);
	str.Format("**");
	m_grid.SetText(str);
}

// Original: 0x40ab9a 182
void CDcnvPointDlg::OnSave()
{
	int nRet;							// [ebp-0x14]
	CString str;						// [ebp-0x10]  EH state 0

	if (g_bDebug) {
		str.Format("Dcnv Save ? -> %-10s done", g_pEcs->GetRegName(g_nDcnvResetReg));
		AfxMessageBox(str);
	}
	nRet = g_pEcs->WriteReg(g_nDcnvResetReg, 0, 1);
	m_btnSave.ShowWindow(SW_HIDE);
}

BEGIN_EVENTSINK_MAP(CDcnvPointDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CDcnvPointDlg)
	ON_EVENT(CDcnvPointDlg, IDC_FLEXGRID, -600 /* Click */, OnClickGrid, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()
// The event sink map above (0x450298, entries 0x4502a8, count 0x459918) emits, at its position:
// Original: 0x40ac50 10  CDcnvPointDlg::_GetBaseEventSinkMap (BEGIN_EVENTSINK_MAP)
// Original: 0x40ac5a 16  CDcnvPointDlg::GetEventSinkMap (BEGIN_EVENTSINK_MAP)

// Original: 0x40ac6a 91
void CDcnvPointDlg::OnClickGrid()
{
	g_nDcnv4f0 = m_grid.GetRow();
	g_nDcnv4ec = m_grid.GetCol();
	g_nDcnv4e8 = m_grid.GetCols() - 1;
	g_nDcnv4f4->SendMessage(WM_USER + 100, 0, 0);
}

// Original: 0x40acd0 43  CDcnvPointDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x40ad00 31  CMSFlexGrid::CMSFlexGrid (implicit, COMDAT)
// Original: 0x40ad20 56  CMSFlexGrid::Create (msflexgrid.h inline virtual, COMDAT)
// Original: 0x40ad60 16  CMSFlexGrid::GetClsid (msflexgrid.h inline, COMDAT)
// Original: 0x40ad70 129 CDcnvPointDlg::~CDcnvPointDlg (implicit, COMDAT)
// Original: 0x40ae00 19  CMSFlexGrid::~CMSFlexGrid (implicit, COMDAT)
// Original: 0x40ae20 43  CMSFlexGrid::`scalar deleting destructor' (COMDAT)
// Original: 0x40ae50 38  CWnd::SendMessage (afxwin2.inl inline, COMDAT)
