// ProcSelDlg.cpp : implementation file (CProcSelDlg)
//
// Matching source, TU #38 (0x42a7b0-0x42d30f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// Behaviour reference: src/ui/procsel_logic.cpp (portable rebuild; its DEVIATIONs are not
// reproduced: no bounds on the index tables, LB_ERR indexes the table, exe name assumed 10 chars).

#include "stdafx.h"
#include "ProcSelDlg.h"
#include "SgCtrl.h"
#include "ProcStepDlg.h"		// CStepDlg (was a stand-in in ProcSelDlg.h)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Original: 0x42a7b0 15  $E (g_fontProcSel: ctor + atexit)
// Original: 0x42a7bf 15  $E (g_fontProcSel ctor)
// Original: 0x42a7ce 18  $E (g_fontProcSel atexit)
// Original: 0x42a7e0 15  $E (g_fontProcSel dtor)
CFont	g_fontProcSel;
CBrush*	g_pBrushPs038;
CBrush*	g_pBrushPs034;
CBrush*	g_pBrushPs030;
CBrush*	g_pBrushPs02c;
CBrush*	g_pBrushPs028;
CBrush*	g_pBrushPs024;
// UNSURE: definition order of the two tables (they are not next to the others in .bss).
int		g_nPrcStatus[30];
int		g_nPrcIndex[35];

/////////////////////////////////////////////////////////////////////////////
// CProcSelDlg dialog


// Original: 0x42a7ef 530
// A new font handle and six new brushes on every construction (the previous ones leak).
CProcSelDlg::CProcSelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProcSelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProcSelDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_fontProcSel.CreateFont(15, 3, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0x30, "Courier");
	// frame temporaries [ebp-0x10]..[ebp-0x58] (EH states 1..6)
	g_pBrushPs038 = new CBrush(RGB(0xfa, 0xc8, 0xc8));
	g_pBrushPs034 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrushPs030 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrushPs02c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrushPs028 = new CBrush(RGB(0xc8, 0xfa, 0xc8));
	g_pBrushPs024 = new CBrush(RGB(0x96, 0xbe, 0xfa));
}

// Original: 0x42aa01 373
CProcSelDlg::~CProcSelDlg()
{
	g_fontProcSel.DeleteObject();
	delete g_pBrushPs038;
	delete g_pBrushPs034;
	delete g_pBrushPs030;
	delete g_pBrushPs02c;
	delete g_pBrushPs028;
	delete g_pBrushPs024;
}


// Original: 0x42ab76 46
void CProcSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProcSelDlg)
	DDX_Control(pDX, IDC_LIST_1069, m_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProcSelDlg, CDialog)
	//{{AFX_MSG_MAP(CProcSelDlg)
	ON_LBN_DBLCLK(IDC_LIST_1069, RunSelectedProcedure)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x451b98, entries 0x451ba0) emits, at its position:
// Original: 0x42aba4 10  CProcSelDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x42abae 16  CProcSelDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CProcSelDlg message handlers

// Original: 0x42abbe 3380
// Each listed line is "%2d:%-12s:" + the .prc title (header +0x0c, "%-30s").
// UNSURE: the CString is passed to Format's "%s" by value, as in the original (VC6 pushes its
// data pointer).
BOOL CProcSelDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString strBuf;						// [ebp-0x1a8]  EH state 0 (maxState 0x11)
	CString strNo;					// [ebp-0x1c4]  state 1
	CString strName;					// [ebp-0x1b4]  state 2
	CGlobals glob;						// [ebp-0x1b0]  state 3
	short nNo;							// [ebp-0x1d8]  path length, then the list number
	CFile file;							// [ebp-0x1d4]  state 4
	char szHeader[0x81];				// [ebp-0xa4]   .prc header, title at +0x0c
	CFileException mes;					// [ebp-0x20]   state 5

	m_list.SetFont(&g_fontProcSel);
	CString strExe0;						// [ebp-0x1c0]  state 6
	CString strRoot;					// [ebp-0x1bc]  state 7
	char szModule[0x100];				// [ebp-0x1a4]
	int n;								// [ebp-0x1b8]
	GetModuleFileName(NULL, szModule, 0xff);
	nNo = strlen(szModule);
	strExe0 = szModule;
	// "...\windas.exe" minus 10 characters = the exe folder (assumes the exe name)
	strRoot = strExe0.Left(nNo - 10);
	g_strPrcDir = strRoot + "WINDAS\\" + g_chsBlock->szName;
	glob.MonitorEnterService();
	if (g_bEcsLinkFailed) {
		OnCancel();
	} else {
		m_list.ResetContent();
		switch (g_nProcMode) {				// switch value [ebp-0x248]
		case 1:
			for (n = 0; n < g_mdlBlock->nPrc; n++) {
				strBuf.Format("%s", g_mdlBlock->szPrc[n]);
				g_strPrcPath = g_strPrcDir + "\\" + strBuf + ".PRC";
				if (file.Open(g_strPrcPath, CFile::modeRead, &mes)) {
					file.Read(szHeader, 0x80);
					strName.Format("%-30s", szHeader + 0x0c);
					file.Close();
					strNo.Format("%2d:%-12s:", n + 1, strBuf);
					strBuf = strNo + strName;
					m_list.InsertString(-1, strBuf);
					g_nPrcStatus[n] = 0;
				} else {
					strBuf.Format("%s file is not opend.\n\n Please check file and directory!", g_strPrcPath);
					AfxMessageBox(strBuf, MB_OK, 0);
					strBuf.Format("%2d: [ %s.prc file is nothing ! ]", n + 1, g_mdlBlock->szPrc[n]);
					m_list.InsertString(-1, strBuf);
					g_nPrcStatus[n] = -1;
				}
				g_nPrcIndex[n] = n;
			}
			m_list.SetCurSel(0);
			break;
		case 2:
			if (g_mdlBlock->nTup == 0) {
				strBuf = " [ Touch up procedure is nothing ! ]";
				m_list.InsertString(-1, strBuf);
				break;
			}
			nNo = -1;
			for (n = 0; n < g_mdlBlock->nTup; n++) {
				strBuf.Format("%s", g_mdlBlock->szTup[n]);
				g_strPrcPath = g_strPrcDir + "\\" + strBuf + ".PRC";
				if (g_strPrcPath.Right(8) != "dcnv.PRC") {
					nNo++;
					if (file.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						file.Read(szHeader, 0x80);
						strName.Format("%-30s", szHeader + 0x0c);
						file.Close();
						strNo.Format("%2d:%-12s:", nNo + 1, strBuf);
						strBuf = strNo + strName;
						m_list.InsertString(-1, strBuf);
						g_nPrcStatus[nNo] = 0;
					} else {
						strBuf.Format("%s.prc file is not opend.\n\n Please check file and directory!",
							g_strPrcPath);
						AfxMessageBox(strBuf, MB_OK, 0);
						strBuf.Format("%2d: [ %s.prc file is nothing ! ]", n + 1, g_mdlBlock->szTup[n]);
						m_list.InsertString(-1, strBuf);
						g_nPrcStatus[nNo] = -1;
					}
					g_nPrcIndex[nNo] = n;
				}
			}
			m_list.SetCurSel(0);
			break;
		case 3:
			nNo = 0;
			if (g_mdlBlock->nTup == 0) {
				strBuf = " [ Touch up procedure is nothing ! ]";
				m_list.InsertString(-1, strBuf);
				break;
			}
			for (n = 0; n < g_mdlBlock->nTup; n++) {
				strBuf.Format("%s", g_mdlBlock->szTup[n]);
				g_strPrcPath = g_strPrcDir + "\\" + strBuf + ".PRC";
				if (g_strPrcPath.Right(8) == "dcnv.PRC") {
					if (file.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						file.Read(szHeader, 0x80);
						strName.Format("%-30s", szHeader + 0x0c);
						file.Close();
						strNo.Format("%2d:%-12s:", nNo + 1, strBuf);
						strBuf = strNo + strName;
						m_list.InsertString(-1, strBuf);
						g_nPrcStatus[nNo] = 0;
					} else {
						strBuf.Format("%s.prc file is not opend.\n\n Please check file and directory!",
							g_strPrcPath);
						AfxMessageBox(strBuf, MB_OK, 0);
						strBuf.Format("%2d: [ %s.prc file is nothing ! ]", n + 1, g_mdlBlock->szTup[n]);
						m_list.InsertString(-1, strBuf);
						g_nPrcStatus[nNo] = -1;
					}
					g_nPrcIndex[nNo] = n;
					break;
				}
			}
			m_list.SetCurSel(0);
			break;
		default:
			AfxMessageBox("PRC_index is not selected !", MB_OK, 0);
			break;
		}
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
	// frame temporaries [ebp-0x1dc]..[ebp-0x2ac]: Left, operator+ results and copies, Right
	// results, the != / == bytes, return value [ebp-0x228]
}

// Original: 0x42b8f2 6309
// LBN_DBLCLK handler (also called by OnOK): runs the selected .prc in CStepDlg, marks it adjusted
// and rebuilds the list: open ones first, then a header and the adjusted ones.
// The selection indexes g_nPrcIndex unchecked (LB_ERR = -1 reads the word before the table).
void CProcSelDlg::RunSelectedProcedure()
{
	CString str;						// [ebp-0x8558]  EH state 0
	CString strLine;					// [ebp-0x8570]  state 1
	CString strHead;					// [ebp-0x8564]  state 2
	CGlobals globals;						// [ebp-0x8560]  state 3, never used
	CFile fp;							// [ebp-0x8580]  state 4
	char szHeader[0x81];				// [ebp-0xa4]
	CFileException mes;					// [ebp-0x20]    state 5
	int nCount = 0;							// [ebp-0x856c]  list row
	CStepDlg stepDlg(this);					// [ebp-0x8554]  state 6
	short nNo;							// [ebp-0x8588]  DCnv list number
	short sel = m_list.GetCurSel();	// [ebp-0x8584]
	int i = g_nPrcIndex[sel];			// [ebp-0x8568]  selected .prc, then the loop index
	if (i == -1)
		return;

	BeginWaitCursor();
	switch (g_nProcMode) {				// switch value [ebp-0x8634]
	case 1:
		str.Format("%s", g_mdlBlock->szPrc[i]);
		g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
		stepDlg.DoModal();
		g_nPrcStatus[i] = 1;
		m_list.ResetContent();
		for (i = 0; i < g_mdlBlock->nPrc; i++) {
			if (g_nPrcStatus[i] != 1) {
				str.Format("%s", g_mdlBlock->szPrc[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
					fp.Read(szHeader, 0x80);
					strHead.Format("%-30s", szHeader + 0x0c);
					fp.Close();
					strLine.Format("%2d:%-12s:", i + 1, str);
					str = strLine + strHead;
					m_list.InsertString(-1, str);
				} else {
					str.Format("%2d: [ %s.prc file is nothing ! ]", i + 1, g_mdlBlock->szPrc[i]);
					m_list.InsertString(-1, str);
				}
				g_nPrcIndex[nCount] = i;
				nCount++;
			}
		}
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "              Adjusted procedure              ");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		for (i = 0; i < g_mdlBlock->nPrc; i++) {
			if (g_nPrcStatus[i] == 1) {
				str.Format("%s", g_mdlBlock->szPrc[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
					fp.Read(szHeader, 0x80);
					strHead.Format("%-30s", szHeader + 0x0c);
					fp.Close();
					strLine.Format("%2d:%-12s:", i + 1, str);
					str = strLine + strHead;
					m_list.InsertString(-1, str);
				}
				// the row is counted even when nothing was added (later rows shift)
				g_nPrcIndex[nCount] = i;
				nCount++;
			}
		}
		m_list.SetCurSel(0);
		break;
	case 2:
		str.Format("%s", g_mdlBlock->szTup[i]);
		g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
		stepDlg.DoModal();
		g_nPrcStatus[i] = 1;
		m_list.ResetContent();
		for (i = 0; i < g_mdlBlock->nTup; i++) {
			if (g_nPrcStatus[i] != 1) {
				str.Format("%s", g_mdlBlock->szTup[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (g_strPrcPath.Right(8) != "dcnv.PRC") {
					if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						fp.Read(szHeader, 0x80);
						strHead.Format("%-30s", szHeader + 0x0c);
						fp.Close();
						strLine.Format("%2d:%-12s:", i + 1, str);
						str = strLine + strHead;
						m_list.InsertString(-1, str);
					} else {
						str.Format("%2d: [ %s.prc file is nothing ! ]", i + 1, g_mdlBlock->szTup[i]);
						m_list.InsertString(-1, str);
					}
					g_nPrcIndex[nCount] = i;
					nCount++;
				}
			}
		}
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "             Adjusted touch up                ");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		for (i = 0; i < g_mdlBlock->nTup; i++) {
			if (g_nPrcStatus[i] == 1) {
				str.Format("%s", g_mdlBlock->szTup[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (g_strPrcPath.Right(8) != "dcnv.PRC") {
					if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						fp.Read(szHeader, 0x80);
						strHead.Format("%-30s", szHeader + 0x0c);
						fp.Close();
						strLine.Format("%2d:%-12s:", i + 1, str);
						str = strLine + strHead;
						m_list.InsertString(-1, str);
					}
					g_nPrcIndex[nCount] = i;
					nCount++;
				}
			}
		}
		m_list.SetCurSel(0);
		break;
	case 3:
		str.Format("%s", g_mdlBlock->szTup[i]);
		g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
		stepDlg.DoModal();
		g_nPrcStatus[i] = 1;
		m_list.ResetContent();
		nNo = 1;
		for (i = 0; i < g_mdlBlock->nTup; i++) {
			if (g_nPrcStatus[i] != 1) {
				str.Format("%s", g_mdlBlock->szTup[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (g_strPrcPath.Right(8) == "dcnv.PRC") {
					if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						fp.Read(szHeader, 0x80);
						strHead.Format("%-30s", szHeader + 0x0c);
						fp.Close();
						strLine.Format("%2d:%-12s:", nNo, str);
						str = strLine + strHead;
						m_list.InsertString(-1, str);
					} else {
						str.Format("%2d: [ %s.prc file is nothing ! ]", i + 1, g_mdlBlock->szTup[i]);
						m_list.InsertString(-1, str);
					}
					g_nPrcIndex[nCount] = i;
					nCount++;
					break;
				}
			}
		}
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "             Adjusted DCnv                ");
		g_nPrcIndex[nCount] = -1;
		nCount++;
		m_list.InsertString(-1, "----------------------------------------------");
		for (i = 0; i < g_mdlBlock->nTup; i++) {
			if (g_nPrcStatus[i] == 1) {
				str.Format("%s", g_mdlBlock->szTup[i]);
				g_strPrcPath = g_strPrcDir + "\\" + str + ".PRC";
				if (g_strPrcPath.Right(8) == "dcnv.PRC") {
					if (fp.Open(g_strPrcPath, CFile::modeRead, &mes)) {
						fp.Read(szHeader, 0x80);
						strHead.Format("%-30s", szHeader + 0x0c);
						fp.Close();
						strLine.Format("%2d:%-12s:", nNo, str);
						str = strLine + strHead;
						m_list.InsertString(-1, str);
					}
					g_nPrcIndex[nCount] = i;
					nCount++;
					break;
				}
			}
		}
		m_list.SetCurSel(0);
		break;
	default:
		AfxMessageBox("PRC_index is not selected !", MB_OK, 0);
		break;
	}
	EndWaitCursor();
	// frame temporaries [ebp-0x858c]..[ebp-0x8750] (operator+ / Right results, copies, bytes)
}

// Original: 0x42d197 37
void CProcSelDlg::OnOK()
{
	if (m_list.GetCurSel() == -1)
		return;
	RunSelectedProcedure();
}

// Original: 0x42d1bc 139
void CProcSelDlg::OnCancel()
{
	if (!g_bEcsLinkFailed) {
		CGlobals glob;					// [ebp-0x18]  EH state 0
		glob.MonitorExitService();
	}
	CSgCtrl sg;							// [ebp-0x10]  state 1
	sg.SgReset();

	CDialog::OnCancel();
}

// Original: 0x42d247 153
HBRUSH CProcSelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);	// [ebp-0x4]

	if (nCtlColor == CTLCOLOR_DLG) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrushPs038->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_LISTBOX) {
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(RGB(0, 0, 0));
		return (HBRUSH)g_pBrushPs028->GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)g_pBrushPs024->GetSafeHandle();
	}
	return hbr;
}

// Original: 0x42d2e0 43  CProcSelDlg::`scalar deleting destructor' (COMDAT)
