// ViewerDlg.cpp : implementation file (CViewerDlg)
//
// Matching source, TU #49 (0x442060-0x443d2f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// Local names satisfy the VC6 slot-hash rule (matching/HOWTO.md); they are not proven to be the original names.
// Buffer sizes are taken from the gaps between frame slots.
// Backup file layout: layouts/dlgdata.h L_BackupHeader / L_BackupLabel (3 x 16-byte names, then
// per block a 16-byte "=label" and per value 5 characters + 2 separator characters).

#include "stdafx.h"
#include "resource.h"		// src/ui/resource.h (read only; /I src\ui in pilot_build_misc.ps1)
#include "Service.h"		// g_pEcs, g_pStd, g_stdBlock, g_chsBlock, g_strModelName, g_bDebug
#include "SaveDataDlg.h"		// data-dialog globals (g_nGroupCount, g_strDataFile*, ...)
#include "ViewerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// .bss is laid out in reverse definition order.
int		g_nViewerSel;			// 0x4606dc
int		g_bViewerModelOk;		// 0x4606d8

/////////////////////////////////////////////////////////////////////////////
// CViewerDlg dialog


// Original: 0x442060 540
CViewerDlg::CViewerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CViewerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CViewerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// new-expression temporaries [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38], EH states 5..10
	g_pBrush580 = new CBrush(RGB(200, 180, 180));
	g_pBrush57c = new CBrush(RGB(240, 180, 220));
	g_pBrush578 = new CBrush(RGB(240, 180, 220));
	g_pBrush574 = new CBrush(RGB(240, 180, 220));
	g_pBrush570 = new CBrush(RGB(255, 255, 180));
	g_pBrush56c = new CBrush(RGB(200, 255, 255));
}

// Original: 0x44227c 417
CViewerDlg::~CViewerDlg()
{
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}

// Original: 0x44241d 93
void CViewerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CViewerDlg)
	DDX_Control(pDX, IDC_LISTBOX_1057, m_listBlocks);
	DDX_Control(pDX, IDC_LISTBOX_1058, m_listData);
	DDX_Control(pDX, IDC_STATIC_1059, m_stFileName);
	//}}AFX_DATA_MAP
}

// Original: 0x44247a 10 CViewerDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x442484 16 CViewerDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
// (padding: keeps the macro line outside pilot_compare's 5-line tag window)
//
//
//
//
BEGIN_MESSAGE_MAP(CViewerDlg, CDialog)
	//{{AFX_MSG_MAP(CViewerDlg)
	ON_LBN_DBLCLK(IDC_LISTBOX_1057, OnDblclkList)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CViewerDlg message handlers

// Original: 0x442494 752
BOOL CViewerDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_bViewerModelOk = 0;
	int i;								// [ebp-0x210]
	CString str;						// [ebp-0x20c]  EH state 0
	CWinApp* pApp = AfxGetApp();		// [ebp-0x214]
	CString strPathName;					// [ebp-0x218]  EH state 1
	strPathName = pApp->GetProfileString("WINDAS", "SAVE_PATH", NULL);

	g_nDataBlockCount = g_pStd->GetBlockCount();
	g_nGroupCount = g_pEcs->GetGroupCount();

	m_listBlocks.ResetContent();
	str.Format(" === Viewer List === ");
	m_listBlocks.InsertString(-1, str);

	CFileDialog fileDlg(TRUE, "*.dat", NULL, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,
		"FILE(*.dat)|*.dat|ALL FILES|*.*||", NULL);	// [ebp-0x208]  EH state 3
	fileDlg.m_ofn.lpstrInitialDir = strPathName;
	if (fileDlg.DoModal() == IDOK) {
		g_strDataFileName = fileDlg.GetFileName();
		g_strDataFilePath = fileDlg.GetPathName();
		for (i = 0; i < g_nDataBlockCount; i++) {
			str.Format("%2d:%-20s", i + 1, g_stdBlock->block[i].szName);
			m_listBlocks.InsertString(-1, str);
		}
	}
	else
		OnCancel();

	m_stFileName.SetWindowText(g_strDataFileName);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x442784 154
void CViewerDlg::OnDblclkList()
{
	CString str;						// [ebp-0x10]  EH state 0

	m_listData.ResetContent();
	str.Format(" === Data List === ");
	m_listData.InsertString(-1, str);
	g_nViewerSel = m_listBlocks.GetCurSel();
	ViewFile();
}

// Original: 0x44281e 884
// Special block of type 3: register 0 = mode (1..byRows); registers 2.. are saved per mode.
void CViewerDlg::ViewBlockType3(short nBlock)
{
	CString strMsg;						// [ebp-0xa8]  EH state 0
	BYTE byHigh;							// [ebp-0xd4]
	char szErr[8];						// [ebp-0x14]  never read
	int iValue;							// [ebp-0xd0]
	int nHnd[30];						// [ebp-0x8c]
	short i;							// [ebp-0x9c]
	char szGap[4];						// [ebp-0xcc]
	BYTE byRegister;							// [ebp-0xc8]
	int nResult;						// [ebp-0xc4]  unused
	int nSaved;							// [ebp-0xac]  unused
	short j;							// [ebp-0xa4]
	short nCount;						// [ebp-0xa0]
	char szBuff[12];						// [ebp-0x98]
	char szBlkName[20];					// [ebp-0xc0]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlkName, 16);
	if (strncmp(szBlkName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_listData.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, 0, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	nCount = 0;
	for (i = 1; i <= g_nUserModes; i++) {
		strMsg.Format("%-15s:%-5d", g_pEcs->GetRegName(nHnd[0]), i);
		m_listData.InsertString(-1, strMsg);
		for (j = 2; j < g_nDataRegCount; j++) {
			g_pEcs->ClearCache();
			m_file.Read(szBuff, 5);
			m_file.Read(szGap, 2);
			nCount++;
			sscanf(szBuff, "%d", &iValue);
			strMsg.Format("%3d:%-15s:%-5d", nCount, g_pEcs->GetRegName(nHnd[j]), iValue);
			m_listData.InsertString(-1, strMsg);
		}
	}
}

// Original: 0x442b92 882
// Special block of type 1: register 0 = outer index (0..cFlag[0]), register 1 = inner index
// (0..cFlag[1]); registers 2.. are saved per pair.
void CViewerDlg::ViewBlockType1(short nBlock)
{
	short k;							// [ebp-0x5c]
	BYTE byHigh;							// [ebp-0x84]
	char szErr[8];						// [ebp-0x14]  never read
	char szBlockName[20];					// [ebp-0x70]
	short nMax;						// [ebp-0x40]
	short i;							// [ebp-0x4c]
	int iValue;							// [ebp-0x80]
	char szGap[4];						// [ebp-0x7c]
	int nHnd[10];						// [ebp-0x3c]
	short nMaxJ;						// [ebp-0x74]
	short j;							// [ebp-0x54]
	short nCount;						// [ebp-0x50]
	CString strMsg;						// [ebp-0x58]  EH state 0
	char szBuff[8];						// [ebp-0x48]
	BYTE byRegister;							// [ebp-0x78]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlockName, 16);
	if (strncmp(szBlockName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_listData.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, 0, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nMax = g_stdBlock->block[nBlock].cFlag[0];
	nMaxJ = g_stdBlock->block[nBlock].cFlag[1];
	nCount = 0;
	for (i = 0; i <= nMax; i++) {
		strMsg.Format("%-15s:%-5d", g_pEcs->GetRegName(nHnd[0]), i);
		m_listData.InsertString(-1, strMsg);
		for (j = 0; j <= nMaxJ; j++) {
			strMsg.Format("%-15s:%-5d", g_pEcs->GetRegName(nHnd[1]), j);
			m_listData.InsertString(-1, strMsg);
			for (k = 2; k < g_nDataRegCount; k++) {
				g_pEcs->ClearCache();
				m_file.Read(szBuff, 5);
				m_file.Read(szGap, 2);
				nCount++;
				sscanf(szBuff, "%d", &iValue);
				strMsg.Format("%3d:%-15s:%-5d", nCount, g_pEcs->GetRegName(nHnd[k]), iValue);
				m_listData.InsertString(-1, strMsg);
			}
		}
	}
}

// Original: 0x442f04 440
// "SP<n>..." blocks: the third character of the name gives the layout type.
void CViewerDlg::ViewBlock(short nBlock)
{
	CString strBlk;					// [ebp-0x14]  EH state 0
	CString strTmp;					// [ebp-0x20]  EH state 1
	CString strNum;					// [ebp-0x18]  EH state 2
	CString strTitle;						// [ebp-0x24]  EH state 3
	char szType[4];						// [ebp-0x10]
	short nKind;						// [ebp-0x1c]

	strBlk = g_stdBlock->block[nBlock].szName;
	strTmp = strBlk.Left(3);
	strNum = strTmp.Right(1);
	strcpy(szType, strNum);
	// UNSURE: "%d" into a short as in the binary (sscanf writes 4 bytes; original bug).
	sscanf(szType, "%d", &nKind);
	strTitle.Format("LABEL = %-15s", g_stdBlock->block[nBlock].szName);
	m_listData.InsertString(-1, strTitle);
	switch (nKind) {					// switch temp [ebp-0x44]
	case 1:
		ViewBlockType1(nBlock);
		break;
	case 3:
		ViewBlockType3(nBlock);
		break;
	}
}

// Original: 0x4430bc 2976
// Reads the whole backup file; only the block selected in the left list is listed.
BOOL CViewerDlg::ViewFile()
{
	int ans;							// [ebp-0x44]
	BYTE byHigh;							// [ebp-0xa8]
	int iValue;							// [ebp-0xa4]
	char szValue[8];						// [ebp-0x1c]
	BYTE byReg;							// [ebp-0x80]
	CString str;						// [ebp-0x40]  EH state 0
	char szFileName[16];					// [ebp-0x2c]  never checked
	char szStdFile[16];					// [ebp-0x5c]
	char szGap[4];						// [ebp-0xa0]
	char szLabelName[20];					// [ebp-0x70]
	char szErr0[8];						// [ebp-0x14]  never read
	char szName[16];					// [ebp-0x3c]
	int i;								// [ebp-0x4c]
	int m;								// [ebp-0x7c]
	int nMode;							// [ebp-0x84]
	char szCmp[16];						// [ebp-0x9c]
	char szEqual[8];						// [ebp-0x78]  never read
	int nHandle;							// [ebp-0x48]
	BOOL nOk;							// [ebp-0x8c]
	CString strTitle;					// [ebp-0x88]  EH state 1

	strcpy(szGap, "  ");
	strcpy(szErr0, "=err=");
	strcpy(szEqual, "====");
	nOk = m_file.Open(g_strDataFilePath, CFile::modeRead, NULL);
	if (nOk) {
		m_file.Read(szName, 16);
		m_file.Read(szFileName, 16);
		m_file.Read(szStdFile, 16);

		// UNSURE: a CString passed through '...' (copies the buffer pointer), as in the binary.
		str.Format("%-15s", g_strModelName);
		if (str.GetLength() > 15)
			str = str.Left(15);
		strcpy(szCmp, str);
		if (strcmp(szName, szCmp) != 0 && g_bViewerModelOk == 0) {
			str.Format("Now  model = %-15s\nSave model = %-15s\n\nViewer OK?", szCmp, szName);
			ans = AfxMessageBox(str, MB_YESNO, 0);
			if (ans == IDNO)
				return FALSE;
			g_bViewerModelOk = 1;
		}

		str.Format("%-15s", g_chsBlock);		// CHS_DATA starts with the .std file name
		strcpy(szCmp, str);
		if (strcmp(szStdFile, szCmp) != 0) {
			str.Format("Now using std = %-15s\nSave data std  = %-15s\n\nSave format is different !",
				szCmp, szStdFile);
			AfxMessageBox(str, 0, 0);
			return FALSE;
		}

		for (i = 0; i < g_nDataBlockCount; i++) {
			g_nDataRegCount = g_stdBlock->block[i].byCount;
			strTitle = g_stdBlock->block[i].szName;
			if (strTitle.Left(2) == "SP" || strTitle.Left(2) == "sp") {
				ViewBlock(i);
				continue;
			}
			if (i == g_nViewerSel - 1) {
				str.Format("LABEL = %-15s", g_stdBlock->block[i].szName);
				m_listData.InsertString(-1, str);
			}
			m_file.Read(szLabelName, 16);
			g_nUserModes = g_stdBlock->block[i].byRows;
			if (g_nUserModes < 1) {
				for (m = 0; m < g_nDataRegCount; m++) {
					byHigh = g_stdBlock->block[i].byBlock;
					byReg = g_stdBlock->block[i].byIndex[m];
					nHandle = (byHigh << 8) + byReg;
					if (g_stdBlock->block[i].cFlag[m] == -1) {
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						if (i == g_nViewerSel - 1) {
							str.Format("%3d:%-15s:SKIP", m + 1, g_pEcs->GetRegName(nHandle));
							m_listData.InsertString(-1, str);
						}
						continue;
					}
					if (g_stdBlock->block[i].cFlag[m] == -99) {
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						iValue = 1;
						if (i == g_nViewerSel - 1) {
							str.Format("%3d:%-15s:%-5d", m + 1, g_pEcs->GetRegName(nHandle), iValue);
							m_listData.InsertString(-1, str);
						}
						continue;
					}
					m_file.Read(szValue, 5);
					m_file.Read(szGap, 2);
					if (i != g_nViewerSel - 1)
						continue;
					iValue = atoi(szValue);
					if (strcmp(szValue, "=err=") == 0) {
						str.Format("%3d:%-15s:=err= Pass", m + 1, g_pEcs->GetRegName(nHandle));
						m_listData.InsertString(-1, str);
						continue;
					}
					if (g_bDebug)
						str.Format("%3d:%-15s:%-5d :%4xH", m + 1, g_pEcs->GetRegName(nHandle), iValue, (short)iValue);
					else
						str.Format("%3d:%-15s:%-5d ", m + 1, g_pEcs->GetRegName(nHandle), iValue);
					m_listData.InsertString(-1, str);
				}
			}
			else {
				for (nMode = 0; nMode < g_nUserModes; nMode++) {
					if (i == g_nViewerSel - 1) {
						str.Format("Mode = %-5d", nMode);
						m_listData.InsertString(-1, str);
					}
					str = "=" + str;
					m_file.Read(szLabelName, 16);
					for (m = 0; m < g_nDataRegCount; m++) {
						byHigh = g_stdBlock->block[i].byBlock;
						byReg = g_stdBlock->block[i].byIndex[m];
						nHandle = (byHigh << 8) + byReg;
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						if (i != g_nViewerSel - 1)
							continue;
						if (strcmp(szValue, "=err=") == 0) {
							str.Format("%-15s:=err= Pass", g_pEcs->GetRegName(nHandle));
							m_listData.InsertString(-1, str);
							continue;
						}
						if (g_stdBlock->block[i].cFlag[m] == -1) {
							if (i == g_nViewerSel - 1) {
								str.Format("%-15s:SKIP", g_pEcs->GetRegName(nHandle));
								m_listData.InsertString(-1, str);
							}
							continue;
						}
						iValue = atoi(szValue);
						if (g_bDebug)
							str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(nHandle), iValue, (short)iValue);
						else
							str.Format("%-15s:%-5d", g_pEcs->GetRegName(nHandle), iValue);
						m_listData.InsertString(-1, str);
					}
				}
			}
		}
		m_file.Close();
	}
	return TRUE;
}

// Original: 0x443c5c 19
void CViewerDlg::OnCancel()
{
	CDialog::OnCancel();
}

// Original: 0x443c6f 141
HBRUSH CViewerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

// Original: 0x443d00 41  CViewerDlg::`scalar deleting destructor' (compiler-generated COMDAT, no source)
