// LoadDataDlg.cpp : implementation file (CLoadDataDlg)
//
// Matching source, TU #23 (0x419970-0x41cb1f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// Local names satisfy the VC6 slot-hash rule (matching/HOWTO.md); they are not proven to be the original names.
// Behaviour reference: src/core/dlgdata/data_dlgs.cpp (the portable rebuild; its DEVIATION (SAFETY
// SWITCH) code is not reproduced here).

#include "stdafx.h"
#include "LoadDataDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLoadDataDlg dialog


// Original: 0x419970 576
CLoadDataDlg::CLoadDataDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLoadDataDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLoadDataDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// frame temporaries as in CSaveDataDlg::CSaveDataDlg (EH states 7..12)
	g_pBrush580 = new CBrush(RGB(0xc8, 0xe6, 0xc8));
	g_pBrush57c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush578 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush574 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush570 = new CBrush(RGB(0xff, 0xff, 0xb4));
	g_pBrush56c = new CBrush(RGB(0xc8, 0xff, 0xff));
}

// Original: 0x419bb0 453
CLoadDataDlg::~CLoadDataDlg()
{
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}


// Original: 0x419d75 140
void CLoadDataDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLoadDataDlg)
	DDX_Control(pDX, IDC_GO, m_btnGo);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_btnDisplay);
	DDX_Control(pDX, IDC_REG6, m_stFileName);
	DDX_Control(pDX, IDC_REG5, m_progress);
	DDX_Control(pDX, IDC_DATA_LIST, m_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLoadDataDlg, CDialog)
	//{{AFX_MSG_MAP(CLoadDataDlg)
	ON_BN_CLICKED(IDC_GO, OnGo)
	ON_BN_CLICKED(IDC_DISPLAY_DATA, OnDisplayData)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x4510a0, entries 0x4510a8) emits, at its position:
// Original: 0x419e01 10  CLoadDataDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x419e0b 16  CLoadDataDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CLoadDataDlg message handlers

// Original: 0x419e1b 960
BOOL CLoadDataDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_bDataListShown = FALSE;
	CGlobals glob;						// [ebp-0x14]  EH state 0 (maxState 9)
	glob.MonitorEnterService();
	if (g_bEcsLinkFailed) {
		OnOK();
	} else {
		m_progress.SetRange(0, 100);
		m_list.ShowWindow(SW_HIDE);
		m_btnDisplay.ShowWindow(SW_HIDE);
		CString str;						// [ebp-0x214] state 1
		CWinApp* pApp = AfxGetApp();		// [ebp-0x218]
		CString strPathName;					// [ebp-0x21c] state 2
		// frame temporaries: GetProfileString result [ebp-0x220] (state 3), [ebp-0x23c]/[ebp-0x240]
		strPathName = pApp->GetProfileString("WINDAS", "SAVE_PATH", NULL);
		g_nDataBlockCount = g_pStd->GetBlockCount();
		g_nGroupCount = g_pEcs->GetGroupCount();
		m_list.ResetContent();
		str.Format(" === Load Data List ===");
		m_list.InsertString(-1, str);

		CFileDialog fileDlg(TRUE, "*.dat", NULL, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,
			"FILE(*.dat)|*.dat|ALL FILES|*.*||", NULL);	// [ebp-0x210] state 4
		fileDlg.m_ofn.lpstrInitialDir = strPathName;
		fileDlg.m_ofn.lpstrTitle = "Load the data from File to monitor";
		if (fileDlg.DoModal() == IDOK) {
			// frame temporaries: GetFileName [ebp-0x224] (state 5), GetPathName [ebp-0x228] (6),
			// Left [ebp-0x22c] (7), copies [ebp-0x244]..[ebp-0x258]
			g_strDataFileName = fileDlg.GetFileName();
			g_strDataFilePath = fileDlg.GetPathName();
			strPathName = g_strDataFilePath.Left(g_strDataFilePath.GetLength() - g_strDataFileName.GetLength());
			pApp->WriteProfileString("WINDAS", "SAVE_PATH", strPathName);
		} else {
			OnCancel();
		}
		// frame temporary: operator+ result [ebp-0x230] (state 8), [ebp-0x25c]/[ebp-0x260]
		m_stFileName.SetWindowText("Load File :" + g_strDataFileName);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
	// frame temporary: return value [ebp-0x234]
}

// Original: 0x41a1db 1370
// Handle 0 selects rows 0..byRows-1; registers 1..n-1 are written per row, then the post register;
// handle 0 gets its old value back at the end.
void CLoadDataDlg::LoadBlockType4(short nBlock)
{
	CString strMsg;						// [ebp-0xa0]  EH state 0 (maxState 2)
	CGlobals gbl;						// [ebp-0xa8]  state 1 (never used)
	BYTE byHigh;						// [ebp-0xd8]
	char szErr[8];						// [ebp-0x14]  never used after the strcpy
	int iValue;							// [ebp-0xd4]  UNSURE: keeps the previous value when sscanf fails
	short i;							// [ebp-0x98]
	int nHnd[30];					// [ebp-0x8c]  UNSURE: size
	char szGap[4];						// [ebp-0xd0]
	short nNo;							// [ebp-0xcc]  never used
	int nResult;							// [ebp-0xc8]
	int nSaved;							// [ebp-0xac]
	BYTE byRegister;						// [ebp-0xc4]
	short j;						// [ebp-0x9c]
	char szBuff[8];						// [ebp-0x94]  UNSURE: byte 5 is never set (reproduced)
	char szBlkName[20];					// [ebp-0xc0]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlkName, 16);
	if (strncmp(szBlkName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_list.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, MB_OK, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	g_pEcs->ClearCache();
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);
	for (j = 0; j < g_nUserModes; j++) {
		nResult = g_pEcs->WriteReg(nHnd[0], j, 1);
		Sleep(1000);
		for (i = 1; i < g_nDataRegCount; i++) {
			m_file.Read(szBuff, 5);
			m_file.Read(szGap, 2);
			sscanf(szBuff, "%d", &iValue);
			g_pEcs->ClearCache();
			nResult = g_pEcs->WriteReg(nHnd[i], iValue, 1);
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", MB_OK, 0);
				return;
			}
			if (nResult == ECS_OK) {
				strMsg.Format("%3d:%-15s:%-5d :%4xH", i + 1, g_pEcs->GetRegName(nHnd[i]), iValue,
					(short)iValue);
				m_list.InsertString(-1, strMsg);
			} else {
				strMsg.Format("%3d:%-15s:Write =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
				m_list.InsertString(-1, strMsg);
			}
		}
		if (g_stdBlock->block[nBlock].nPostReg != 0) {
			nResult = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
			Sleep(1000);
			strMsg.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
			m_list.InsertString(-1, strMsg);
		}
	}
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x41a735 1479
// Handle 0 selects rows 1..byRows (inclusive); registers 2..n-1 are written per row, then the post
// register and handle 1 (written with 0); handle 0 gets its old value back at the end.
void CLoadDataDlg::LoadBlockType3(short nBlock)
{
	CString strMsg;						// [ebp-0xa0]  EH state 0 (maxState 2)
	CGlobals gbl;						// [ebp-0xa8]  state 1 (never used)
	BYTE byHigh;						// [ebp-0xd8]
	char szErr[8];						// [ebp-0x14]
	int iValue;							// [ebp-0xd4]
	short i;							// [ebp-0x98]
	int nHnd[30];					// [ebp-0x8c]
	char szGap[4];						// [ebp-0xd0]
	short nNo;							// [ebp-0xcc]  never used
	int nResult;							// [ebp-0xc8]
	int nSaved;							// [ebp-0xac]
	BYTE byRegister;						// [ebp-0xc4]
	short j;						// [ebp-0x9c]
	char szBuff[8];						// [ebp-0x94]
	char szBlkName[20];					// [ebp-0xc0]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlkName, 16);
	if (strncmp(szBlkName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_list.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, MB_OK, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	g_pEcs->ClearCache();
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);
	for (j = 1; j <= g_nUserModes; j++) {
		nResult = g_pEcs->WriteReg(nHnd[0], j, 1);
		Sleep(1000);
		for (i = 2; i < g_nDataRegCount; i++) {
			m_file.Read(szBuff, 5);
			m_file.Read(szGap, 2);
			sscanf(szBuff, "%d", &iValue);
			g_pEcs->ClearCache();
			nResult = g_pEcs->WriteReg(nHnd[i], iValue, 1);
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", MB_OK, 0);
				return;
			}
			if (nResult == ECS_OK) {
				strMsg.Format("%3d:%-15s:%-5d :%4xH", i + 1, g_pEcs->GetRegName(nHnd[i]), iValue,
					(short)iValue);
				m_list.InsertString(-1, strMsg);
			} else {
				strMsg.Format("%3d:%-15s:Write =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
				m_list.InsertString(-1, strMsg);
			}
		}
		if (g_stdBlock->block[nBlock].nPostReg != 0) {
			nResult = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
			Sleep(1000);
			strMsg.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
			m_list.InsertString(-1, strMsg);
		}
		nResult = g_pEcs->WriteReg(nHnd[1], 0, 1);
		Sleep(1000);
		strMsg.Format("===== %s =====", g_pEcs->GetRegName(nHnd[1]));
		m_list.InsertString(-1, strMsg);
	}
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x41acfc 1320
// Handle 0 is set to cFlag[0], the monitor is power cycled, registers 1..n-1 are written once,
// then the post register; handle 0 gets its old value back at the end.
void CLoadDataDlg::LoadBlockType2(short nBlock)
{
	CString strMsg;						// [ebp-0x9c]  EH state 0 (maxState 2)
	CGlobals gbl;						// [ebp-0xa4]  state 1
	BYTE byHigh;						// [ebp-0xd4]
	char szErr[8];						// [ebp-0x14]
	int iValue;							// [ebp-0xd0]
	short i;							// [ebp-0x98]
	int nHnd[30];					// [ebp-0x8c]
	char szGap[4];						// [ebp-0xcc]
	short nNo;							// [ebp-0xc8]
	int nResult;							// [ebp-0xc4]
	int nSaved;							// [ebp-0xa8]
	BYTE byRegister;						// [ebp-0xc0]
	char szBuff[8];						// [ebp-0x94]
	char szBlkName[20];					// [ebp-0xbc]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlkName, 16);
	if (strncmp(szBlkName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_list.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, MB_OK, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);		// no ClearCache here (as in the original)
	nResult = g_pEcs->WriteReg(nHnd[0], nNo, 1);
	Sleep(3000);
	gbl.MonitorPowerOn();
	Sleep(2000);
	gbl.MonitorPowerOff();
	Sleep(2000);
	for (i = 1; i < g_nDataRegCount; i++) {
		m_file.Read(szBuff, 5);
		m_file.Read(szGap, 2);
		sscanf(szBuff, "%d", &iValue);
		g_pEcs->ClearCache();
		nResult = g_pEcs->WriteReg(nHnd[i], iValue, 1);
		if (nResult == ECS_ERR_LINK) {
			AfxMessageBox("Check RS232C line", MB_OK, 0);
			return;
		}
		if (nResult == ECS_OK) {
			strMsg.Format("%3d:%-15s:%-5d :%4xH", i + 1, g_pEcs->GetRegName(nHnd[i]), iValue,
				(short)iValue);
			m_list.InsertString(-1, strMsg);
		} else {
			strMsg.Format("%3d:%-15s:Write =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
			m_list.InsertString(-1, strMsg);
		}
	}
	if (g_stdBlock->block[nBlock].nPostReg != 0) {
		nResult = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
		Sleep(2000);
		strMsg.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
		m_list.InsertString(-1, strMsg);
	}
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x41b224 988
// Two nested selector registers (handles 0 and 1, 0..cFlag[0] and 0..cFlag[1] inclusive), then
// registers 2..n-1 are written for every combination. No CGlobals here; the post register is
// written by LoadBlock.
void CLoadDataDlg::LoadBlockType1(short nBlock)
{
	short k;							// [ebp-0x58]
	BYTE byHigh;						// [ebp-0x84]
	char szErr[8];						// [ebp-0x14]
	char szBlockName[20];					// [ebp-0x6c]
	short i;							// [ebp-0x4c]
	short nMax;						// [ebp-0x40]
	int iValue;							// [ebp-0x80]
	char szGap[4];						// [ebp-0x7c]
	int nHnd[10];					// [ebp-0x3c]  UNSURE: size
	short nMaxJ;						// [ebp-0x70]
	short j;							// [ebp-0x50]
	int nResult;							// [ebp-0x78]
	CString strMsg;						// [ebp-0x54]  EH state 0 (maxState 1)
	char szBuff[8];						// [ebp-0x48]
	BYTE byRegister;						// [ebp-0x74]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	m_file.Read(szBlockName, 16);
	if (strncmp(szBlockName, "=", 1) != 0) {
		strMsg = "Label data different";
		m_list.InsertString(-1, strMsg);
		AfxMessageBox(strMsg, MB_OK, 0);
		return;
	}
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nMax = g_stdBlock->block[nBlock].cFlag[0];
	nMaxJ = g_stdBlock->block[nBlock].cFlag[1];
	for (i = 0; i <= nMax; i++) {
		g_pEcs->ClearCache();
		nResult = g_pEcs->WriteReg(nHnd[0], i, 1);
		Sleep(3000);
		for (j = 0; j <= nMaxJ; j++) {
			g_pEcs->ClearCache();
			nResult = g_pEcs->WriteReg(nHnd[1], j, 1);
			for (k = 2; k < g_nDataRegCount; k++) {
				g_pEcs->ClearCache();
				m_file.Read(szBuff, 5);
				m_file.Read(szGap, 2);
				sscanf(szBuff, "%d", &iValue);
				g_pEcs->ClearCache();
				nResult = g_pEcs->WriteReg(nHnd[k], iValue, 1);
				if (nResult == ECS_ERR_LINK) {
					AfxMessageBox("Check RS232C line", MB_OK, 0);
					return;
				}
				if (nResult == ECS_OK) {
					strMsg.Format("%3d:%-15s:%-5d :%4xH", k + 1, g_pEcs->GetRegName(nHnd[k]), iValue,
						(short)iValue);
					m_list.InsertString(-1, strMsg);
				} else {
					strMsg.Format("%3d:%-15s:Write =err= ", k + 1, g_pEcs->GetRegName(nHnd[k]));
					m_list.InsertString(-1, strMsg);
				}
			}
		}
	}
}

// Original: 0x41b600 584
// "SPn..." block: n (the third character) selects the writer; type 1 also writes the post register.
void CLoadDataDlg::LoadBlock(short nBlock)
{
	CString strBlk;					// [ebp-0x18]  EH state 0 (maxState 6)
	CString strTmp;					// [ebp-0x24]  state 1
	CString strNum;					// [ebp-0x1c]  state 2
	CString str;						// [ebp-0x10]  state 3
	char szType[4];						// [ebp-0x14]
	short nKind;						// [ebp-0x20]
	int nResult;							// [ebp-0x28]
	// frame temporaries: Left [ebp-0x2c] (state 4), Right [ebp-0x30] (state 5), copies
	// [ebp-0x38]..[ebp-0x44], switch value [ebp-0x48]

	strBlk = g_stdBlock->block[nBlock].szName;
	strTmp = strBlk.Left(3);
	strNum = strTmp.Right(1);
	strcpy(szType, strNum);
	// UNSURE: short* passed to "%d" (reproduced); nType is uninitialised if there is no digit.
	sscanf(szType, "%d", &nKind);
	switch (nKind) {
	case 1:
		LoadBlockType1(nBlock);
		if (g_stdBlock->block[nBlock].nPostReg != 0) {
			nResult = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
			Sleep(2000);
			str.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
			m_list.InsertString(-1, str);
		}
		break;
	case 2:
		LoadBlockType2(nBlock);
		break;
	case 3:
		LoadBlockType3(nBlock);
		break;
	case 4:
		LoadBlockType4(nBlock);
		break;
	}
}

// Original: 0x41b858 4248
int CLoadDataDlg::LoadToMonitor()
{
	int nBar = 0;					// [ebp-0x90]
	int ans;						// [ebp-0x44]
	int rtn;							// [ebp-0x8c]
	CString str;						// [ebp-0x40]  EH state 0 (maxState 7)
	CString strItem;					// [ebp-0x88]  state 1
	BYTE byHigh;						// [ebp-0xd0]
	char szValue[8];						// [ebp-0x1c]  UNSURE: byte 5 never set (reproduced)
	BYTE byReg;						// [ebp-0x80]
	char szFileName[16];						// [ebp-0x2c]  .mdl name in the file (never checked)
	char szStdFile[16];						// [ebp-0x5c]  .std name in the file
	int iValue;							// [ebp-0xcc]  UNSURE: uninitialised if nothing is written
	char szName[16];					// [ebp-0x3c]  model name in the file
	int i;							// [ebp-0x4c]
	char szLabelName[20];					// [ebp-0x70]
	int m;								// [ebp-0x7c]
	ECS_GROUP group1;					// [ebp-0xc8]
	char szEqual[8];						// [ebp-0x78]  "====", never used
	int nHandle;						// [ebp-0x48]
	char szErr0[8];						// [ebp-0x14]
	char szGap[4];						// [ebp-0xa8]
	int nMode;							// [ebp-0x84]
	char szCmp[16];						// [ebp-0xa4]
	int nGroupNo;								// [ebp-0x94]
	// frame temporaries: Left(15) [ebp-0xdc] (state 3), Left(2) [ebp-0xec] (4) / [ebp-0xf4] (5),
	// "SP"/"sp" test [ebp-0xe8]/[ebp-0xf0]/[ebp-0x14c], operator+ [ebp-0x100] (6), GetGroup
	// result [ebp-0x124], return values [ebp-0xe0]/[ebp-0xe4]/[ebp-0xf8]/[ebp-0xfc]/[ebp-0x104]/
	// [ebp-0x128]/[ebp-0x12c], copies [ebp-0x134]..[ebp-0x154]

	m_progress.SetPos(nBar);
	rtn = m_file.Open(g_strDataFilePath, CFile::modeRead, NULL);
	if (rtn) {
		CGlobals glob;					// [ebp-0xd8]  state 2
		glob.RunStdSequenceA();
		strcpy(szGap, "  ");
		strcpy(szErr0, "=err=");
		strcpy(szEqual, "====");
		m_file.Read(szName, 16);
		m_file.Read(szFileName, 16);
		m_file.Read(szStdFile, 16);

		str.Format("%-15s", g_strModelName);
		if (str.GetLength() > 15)
			str = str.Left(15);
		strcpy(szCmp, str);
		if (strcmp(szName, szCmp) != 0) {
			str.Format("Now  model = %-15s\nSave model = %-15s\n\nLoad OK?", szCmp, szName);
			ans = AfxMessageBox(str, MB_YESNO, 0);
			if (ans == IDNO)
				return 0;				// the file stays open
		}
		str.Format("%-15s", g_chsBlock);	// = g_chsBlock->szStdName
		strcpy(szCmp, str);
		if (strcmp(szStdFile, szCmp) != 0) {
			str.Format("Now using std = %-15s\nSave data std = %-15s\n\nSave format is different !",
				szCmp, szStdFile);
			AfxMessageBox(str, MB_OK, 0);
			return 0;					// the file stays open
		}
		m_list.ShowWindow(SW_HIDE);
		m_progress.ShowWindow(SW_SHOW);

		for (i = 0; i < g_nDataBlockCount; i++) {
			nBar += 4;
			if (nBar > 80)
				nBar = 80;
			m_progress.SetPos(nBar);
			g_nDataRegCount = g_stdBlock->block[i].byCount;
			str.Format("LABEL = %-15s", g_stdBlock->block[i].szName);
			m_list.InsertString(-1, str);
			strItem = g_stdBlock->block[i].szName;
			if (strItem.Left(2) == "SP" || strItem.Left(2) == "sp") {
				LoadBlock(i);
				continue;
			}
			// only the first character of the label is checked
			m_file.Read(szLabelName, 16);
			if (strncmp(szLabelName, "=", 1) != 0) {
				str = "Label data different";
				m_list.InsertString(-1, str);
				AfxMessageBox(str, MB_OK, 0);
				return 0;
			}
			g_nUserModes = g_stdBlock->block[i].byRows;
			if (g_nUserModes < 1) {
				for (m = 0; m < g_nDataRegCount; m++) {
					byHigh = g_stdBlock->block[i].byBlock;
					byReg = g_stdBlock->block[i].byIndex[m];
					nHandle = (byHigh << 8) + byReg;
					if (g_stdBlock->block[i].cFlag[m] == -1) {
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						iValue = 0;
						str.Format("%3d:%-15s:SKIP", m + 1, g_pEcs->GetRegName(nHandle));
						m_list.InsertString(-1, str);
						continue;
					}
					if (g_stdBlock->block[i].cFlag[m] == -99) {
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						iValue = 1;
						str.Format("%3d:%-15s:%-5d", m + 1, g_pEcs->GetRegName(nHandle), iValue);
						m_list.InsertString(-1, str);
						continue;
					}
					m_file.Read(szValue, 5);
					m_file.Read(szGap, 2);
					if (strcmp(szValue, "=err=") == 0) {
						str.Format("%3d:%-15s:=err= Pass", m + 1, g_pEcs->GetRegName(nHandle));
						m_list.InsertString(-1, str);
						continue;
					}
					iValue = atoi(szValue);
					rtn = g_pEcs->WriteReg(nHandle, iValue, 0);	// deferred write
					if (rtn == ECS_ERR_LINK) {
						AfxMessageBox("Check RS232C line", MB_OK, 0);
						return 0;
					}
					if (rtn == ECS_OK) {
						str.Format("%3d:%-15s:%-5d :%4xH", m + 1, g_pEcs->GetRegName(nHandle),
							iValue, (short)iValue);
						m_list.InsertString(-1, str);
					} else {
						str.Format("%3d:%-15s:Write =err= ", m + 1, g_pEcs->GetRegName(nHandle));
						m_list.InsertString(-1, str);
					}
				}
			} else {
				for (nMode = 0; nMode < g_nUserModes; nMode++) {
					nBar++;
					if (nBar > 80)
						nBar = 80;
					m_progress.SetPos(nBar);
					str.Format("Mode = %-5d", nMode);
					m_list.InsertString(-1, str);
					str = "=" + str;
					m_file.Read(szLabelName, 16);
					// only "=Mod" is compared
					if (strncmp(szLabelName, str, 4) != 0) {
						str = "Mode data different";
						m_list.InsertString(-1, str);
						AfxMessageBox(str, MB_OK, 0);
						return 0;
					}
					for (nGroupNo = 0; nGroupNo < g_nGroupCount; nGroupNo++) {
						group1 = g_pEcs->GetGroup(nGroupNo);
						if (group1.nArgBSource == 0)
							continue;
						group1.cArgB = (char)nMode;
						g_pEcs->SetGroup(nGroupNo, group1);
					}
					for (m = 0; m < g_nDataRegCount; m++) {
						byHigh = g_stdBlock->block[i].byBlock;
						byReg = g_stdBlock->block[i].byIndex[m];
						nHandle = (byHigh << 8) + byReg;
						m_file.Read(szValue, 5);
						m_file.Read(szGap, 2);
						if (strcmp(szValue, "=err=") == 0) {
							str.Format("%-15s:=err= Pass", g_pEcs->GetRegName(nHandle));
							m_list.InsertString(-1, str);
							continue;
						}
						if (g_stdBlock->block[i].cFlag[m] == -1) {
							iValue = 0;
							str.Format("%-15s:SKIP", g_pEcs->GetRegName(nHandle));
							m_list.InsertString(-1, str);
							continue;
						}
						iValue = atoi(szValue);
						rtn = g_pEcs->WriteReg(nHandle, iValue, 0);
						if (rtn == ECS_ERR_LINK) {
							AfxMessageBox("Check RS232C line", MB_OK, 0);
							return 0;
						}
						if (rtn == ECS_OK) {
							str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(nHandle), iValue, iValue);
							m_list.InsertString(-1, str);
						} else {
							str.Format("%-15s:Write =err= ", g_pEcs->GetRegName(nHandle));
							m_list.InsertString(-1, str);
						}
					}
				}
			}
			if (g_stdBlock->block[i].nPostReg != 0) {
				rtn = g_pEcs->WriteReg(g_stdBlock->block[i].nPostReg, 0, 1);
				Sleep(2000);
				str.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[i].nPostReg));
				m_list.InsertString(-1, str);
			}
		}
		nHandle = 1;					// register 0x0001 "FRUSH": sends the last deferred write
		rtn = g_pEcs->WriteReg(nHandle, iValue, 1);
		g_pEcs->ClearCache();
		m_progress.SetPos(90);
		m_file.Close();
		glob.RunStdSequenceB();
		m_progress.SetPos(95);
		Sleep(100);
		m_progress.SetPos(100);
		Sleep(100);
		m_progress.ShowWindow(SW_HIDE);
		m_btnGo.ShowWindow(SW_HIDE);
		if (g_bDebug)
			m_btnDisplay.ShowWindow(SW_SHOW);
		else
			m_btnDisplay.ShowWindow(SW_HIDE);
	}
	// UNSURE: original returns 1 without a message when the file cannot be opened.
	return 1;
}

// Original: 0x41c8f0 19
void CLoadDataDlg::OnGo()
{
	LoadToMonitor();
}

// Original: 0x41c903 19
void CLoadDataDlg::OnCancel()
{
	CDialog::OnCancel();
}

// Original: 0x41c916 74
void CLoadDataDlg::OnDisplayData()
{
	if (g_bDataListShown) {
		m_list.ShowWindow(SW_HIDE);
		g_bDataListShown = FALSE;
	} else {
		m_list.ShowWindow(SW_SHOW);
		g_bDataListShown = TRUE;
	}
}

// Original: 0x41c960 141
HBRUSH CLoadDataDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

// Original: 0x41c9ed 101
void CLoadDataDlg::OnOK()
{
	if (!g_bEcsLinkFailed) {
		CGlobals glob;					// [ebp-0x14]  EH state 0
		glob.MonitorExitService();
	}

	CDialog::OnOK();
}

// Original: 0x41ca60 43  CLoadDataDlg::`scalar deleting destructor' (COMDAT)
// Original: 0x41ca90 78  CFileDialog::~CFileDialog (afxdlgs.h implicit, COMDAT)
// Original: 0x41cae0 19  CCommonDialog::~CCommonDialog (implicit, COMDAT)
