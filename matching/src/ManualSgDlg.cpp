// ManualSgDlg.cpp : implementation file (CManualSgDlg)
//
// Matching source, TU #25 (0x41dbc0-0x41ea6f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "SgCtrl.h"
#include "ManualSgDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// .data 0x45fc28 (CString[5]), 0x45fc3c (short), 0x45fc40 (CString[87]); the 66 "" literals of
// the table follow it at 0x45fd9c..0x45fe50, one 4-byte slot each (no /GF pooling).
// UNSURE: definition order = reverse address order (as for ProcStepDlg's globals); it matches the
// $E order below (labels first). Why these sit in .data rather than .bss is not known (maybe an
// explicit "= 0" on the short).
// Original: 0x41dbc0 15   $E (static init: calls the next two)
// Original: 0x41dbcf 1310 $E (g_manualSgLabels[0..86] CString(LPCTSTR))
// Original: 0x41e0ed 18   $E (atexit of the next)
// Original: 0x41e0ff 24   $E (`eh vector destructor iterator'(g_manualSgLabels, 4, 87, ~CString))

CString g_manualSgLabels[29][3] = {
	{ "NON", "", "" },
	{ "Mode", "", "" },
	{ "Timing Name", "", "" },
	{ "Resolution", "", "" },
	{ "Interlace", "", "" },
	{ "Dot Clock", "", "[MHz]" },
	{ "H Frequency", "", "[KHz]" },
	{ "H Total", "", "[uSec]" },
	{ "H Blanking", "", "[uSec]" },
	{ "H Front ", "", "[uSec]" },
	{ "H Sync", "", "[uSec]" },
	{ "H Back", "", "[uSec]" },
	{ "H Active", "", "[uSec]" },
	{ "V Frequency", "", "[Hz]" },
	{ "V Total", "", "[Line]" },
	{ "V Blanking", "", "[Line]" },
	{ "V Front ", "", "[Line]" },
	{ "V Sync", "", "[Line]" },
	{ "V Back", "", "[Line]" },
	{ "V Active", "", "[Line]" },
	{ "Sync Type", "", "" },
	{ "H polality", "", "" },
	{ "V Polarity", "", "" },
	{ "Pattern", "", "" },
	{ "Color", "", "" },
	{ "END", "", "" },
	{ "", "", "" },
	{ "", "", "" },
	{ "", "", "" }
};
short g_bManualSgInfo;
// Original: 0x41e117 15   $E (static init: calls the next two)
// Original: 0x41e126 29   $E (`eh vector constructor iterator'(g_manualSgText, 4, 5, CString, ~CString))
// Original: 0x41e143 18   $E (atexit of the next)
// Original: 0x41e155 24   $E (`eh vector destructor iterator'(g_manualSgText, 4, 5, ~CString))
CString g_manualSgText[5];
// UNSURE: the original has 4 more bytes here (0x45fc24) that no code uses; an unused variable fits.
int g_nManualSgUnused;

/////////////////////////////////////////////////////////////////////////////
// CManualSgDlg dialog


// Original: 0x41e16d 98
CManualSgDlg::CManualSgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CManualSgDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CManualSgDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


// Original: 0x41e1cf 46
void CManualSgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CManualSgDlg)
	DDX_Control(pDX, IDC_FLEXGRID, m_grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CManualSgDlg, CDialog)
	//{{AFX_MSG_MAP(CManualSgDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x451540, no entries) emits, at its position:
// Original: 0x41e1fd 10  CManualSgDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x41e207 16  CManualSgDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CManualSgDlg message handlers

// Original: 0x41e217 2086
BOOL CManualSgDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CSgCtrl sg;							// [ebp-0x20]  EH state 0 (FuncInfo 0x4553d8, maxState 1)
	SG_TIMING* pTiming;					// [ebp-0x14]
	SG_PATTERN* pPatternNo;				// [ebp-0x10]
	short i;							// [ebp-0x1c]
	char szNoBuf[4];						// [ebp-0x18]  UNSURE: size (row numbers 1..29)
	// frame temporaries: the eight ?: results (a bitwise copy of the CString& each branch
	// returns) at [ebp-0x24] .. [ebp-0x38], switch values [ebp-0x44] / [ebp-0x48],
	// return value [ebp-0x3c].

	pTiming = sg.SgGetTiming();
	pPatternNo = sg.SgGetPatternState();

	m_grid.SetColWidth(0, 400);
	m_grid.SetColWidth(1, 2000);
	m_grid.SetColWidth(2, 2000);
	m_grid.SetColWidth(3, 1000);
	m_grid.SetRow(0);
	m_grid.SetCol(1);
	m_grid.SetText("    ITEM");
	m_grid.SetCol(2);
	m_grid.SetText("     VALUE");
	m_grid.SetCol(3);
	m_grid.SetText(" UNIT");

	if (pTiming->nModeNo > 100 && pTiming->nModeNo < 200)
		g_manualSgLabels[1][1].Format("ADJ_%-2d", pTiming->nModeNo - 100);
	else
		g_manualSgLabels[1][1].Format("%2d", pTiming->nModeNo);
	if (pTiming->nModeNo == 201)
		g_manualSgLabels[1][1] = "Prime Mode";
	g_manualSgLabels[2][1] = pTiming->szSignal;
	g_manualSgLabels[3][1] = pTiming->szResolution;
	(pTiming->nInterlace == 0) ? (g_manualSgLabels[4][1] = "NON Interlace")
	                           : (g_manualSgLabels[4][1] = "Interlace");
	g_manualSgLabels[5][1].Format("%4.3f", pTiming->fDotClock);
	g_manualSgLabels[6][1].Format("%4.3f", pTiming->fHFreq / 1000);
	g_manualSgLabels[7][1].Format("%3.3f", pTiming->fHTotal);
	g_manualSgLabels[8][1].Format(" %3.3f", pTiming->fHBlank);
	g_manualSgLabels[9][1].Format(" %3.3f", pTiming->fHFrontPorch);
	g_manualSgLabels[10][1].Format(" %3.3f", pTiming->fHSync);
	g_manualSgLabels[11][1].Format(" %3.3f", pTiming->fHBackPorch);
	g_manualSgLabels[12][1].Format(" %3.3f", pTiming->fHActive);
	g_manualSgLabels[13][1].Format("%3.3f", pTiming->fVFreq);
	g_manualSgLabels[14][1].Format("%3d", pTiming->nVTotal);
	g_manualSgLabels[15][1].Format("%3d", pTiming->nVBlank);
	g_manualSgLabels[16][1].Format("%3d", pTiming->nVFrontPorch);
	g_manualSgLabels[17][1].Format("%3d", pTiming->nVSync);
	g_manualSgLabels[18][1].Format("%3d", pTiming->nVBackPorch);
	g_manualSgLabels[19][1].Format("%3d", pTiming->nVActive);
	// UNSURE (original behaviour, reproduced): the " dummy " branches write the next row's
	// value (H polarity), which the polarity line below then overwrites.
	(pTiming->nSeparateSync == 1) ? (g_manualSgLabels[20][1] = " External")
	                              : (g_manualSgLabels[21][1] = " dummy ");
	(pTiming->nCompositeSync == 1) ? (g_manualSgLabels[20][1] = " Composite")
	                               : (g_manualSgLabels[21][1] = " dummy ");
	(pTiming->nSyncOnGreen == 1) ? (g_manualSgLabels[20][1] = " Sync on Green")
	                             : (g_manualSgLabels[21][1] = " dummy ");
	(pTiming->nHSyncNeg == 0) ? (g_manualSgLabels[21][1] = " +")
	                          : (g_manualSgLabels[21][1] = " -");
	(pTiming->nVSyncNeg == 0) ? (g_manualSgLabels[22][1] = " +")
	                          : (g_manualSgLabels[22][1] = " -");

	switch (pPatternNo->nPattern) {
	case 0:
		g_manualSgLabels[23][1] = "CROSSHATCH";
		break;
	case 1:
		g_manualSgLabels[23][1] = "PATT_MEME";
		break;
	case 2:
		g_manualSgLabels[23][1] = "GRAYSCALE";
		break;
	case 3:
		g_manualSgLabels[23][1] = "WHITE";
		break;
	case 4:
		g_manualSgLabels[23][1] = "PATT_USER_1";
		break;
	case 5:
		g_manualSgLabels[23][1] = "PATT_MOIRE";
		break;
	case 6:
		g_manualSgLabels[23][1] = "PATT_43_HATCH";
		break;
	case 7:
		g_manualSgLabels[23][1] = "PATT_54_HATCH";
		break;
	case 8:
		g_manualSgLabels[23][1] = "SMALL_HATCH";
		break;
	case 9:
		g_manualSgLabels[23][1] = "GRAY(30IRE)";
		break;
	case 10:
		g_manualSgLabels[23][1] = "BLACK";
		break;
	case 11:
		g_manualSgLabels[23][1] = "6%_WHITE";
		break;
	case 12:
		g_manualSgLabels[23][1] = "PATT_USER_2";
		break;
	case 13:
		g_manualSgLabels[23][1] = "Special WHITE";
		break;
	default:
		g_manualSgLabels[23][1] = "CROSSHATCH";
		break;
	}

	// The jump table has no case 3 (it goes to default).
	switch (pPatternNo->nColor) {
	case 0:
		g_manualSgLabels[24][1] = "GUN_R";
		break;
	case 1:
		g_manualSgLabels[24][1] = "GUN_G";
		break;
	case 2:
		g_manualSgLabels[24][1] = "GUN_B";
		break;
	case 4:
		g_manualSgLabels[24][1] = "GUN_RB";
		break;
	case 5:
		g_manualSgLabels[24][1] = "GUN_RG";
		break;
	case 6:
		g_manualSgLabels[24][1] = "GUN_BG";
		break;
	default:
		g_manualSgLabels[24][1] = "Normal(RGB)";
		break;
	}

	if (g_bManualSgInfo == 1) {
		g_manualSgLabels[25][0] = "Information";
		g_manualSgLabels[26][0] = "END";
		g_manualSgLabels[25][1] = g_manualSgText[0];
	} else {
		g_manualSgLabels[25][0] = "END";
	}

	for (i = 1; i <= 29; i++) {
		m_grid.SetRow(i);
		m_grid.SetRowHeight(i, 240);
		if (g_manualSgLabels[i][0] == "END") {
			m_grid.SetRows(i);
			break;
		}
		itoa(i, szNoBuf, 10);
		m_grid.SetCol(0);
		m_grid.SetText(szNoBuf);
		m_grid.SetCol(1);
		m_grid.SetText(g_manualSgLabels[i][0]);
		m_grid.SetCol(2);
		m_grid.SetCellAlignment(7);
		m_grid.SetText(g_manualSgLabels[i][1]);
		m_grid.SetCol(3);
		m_grid.SetCellAlignment(1);
		m_grid.SetText(g_manualSgLabels[i][2]);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x41ea40 43  CManualSgDlg::`scalar deleting destructor' (COMDAT; calls the implicit dtor 0x415370)
