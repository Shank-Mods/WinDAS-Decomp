// SaveDataDlg.cpp : implementation file (CSaveDataDlg)
//
// Matching source, TU #42 (0x43ab80-0x43d7bf). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// Local names satisfy the VC6 slot-hash rule (matching/HOWTO.md); they are not proven to be the original names.
// Behaviour reference: src/core/dlgdata/data_dlgs.cpp (the portable rebuild; its DEVIATION (SAFETY
// SWITCH) code is not reproduced here).

#include "stdafx.h"
#include "SaveDataDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// One $E pair constructs both CStrings (0x43ab8f: FileName, then FilePath; 0x43abba destroys them
// in reverse), so they are one declaration. Their .bss addresses run downwards (FileName 0x460560,
// FilePath 0x46055c), as for Service.cpp's globals.
// UNSURE: g_szSaveDataDir's type and that it is defined here (8 bytes of .bss directly above
// g_strDataFileName, so defined before it; its only user is SaveFromMonitor).

char	g_szSaveDataDir[8];					// 0x460564
// Original: 0x43ab80 15  $E1 (g_strDataFileName, g_strDataFilePath) (compiler-generated, no source)
// Original: 0x43ab8f 25  $E2 (CString ctors) (compiler-generated)
// Original: 0x43aba8 18  $E3 (atexit($E4)) (compiler-generated)
// Original: 0x43abba 25  $E4 (CString dtors) (compiler-generated)
CString	g_strDataFileName, g_strDataFilePath;	// 0x460560, 0x46055c
// Integration (integration.md group A + 3.3): the rest of this TU's .bss, below the CStrings and
// above QdSg's block; defined nowhere (group A) or in DownloadTimingDlg.cpp (0x460548 / 0x46054c)
// before. Reverse address order. UNSURE: owner (likely) and order.
int		g_nDataBlockCount;					// 0x460558  CStdData::GetBlockCount
int		g_nDataRegCount;					// 0x460554  registers of the current .std block (byCount)
int		g_nUserModes;						// 0x460550  rows of the current .std block (byRows)
int		g_nGroupCount;						// 0x46054c  CEcsBus::GetGroupCount
BOOL	g_bDataListShown;					// 0x460548  log list visible; dword accesses, so BOOL
											// (data_map.csv's "short, size 2" is wrong)

/////////////////////////////////////////////////////////////////////////////
// CSaveDataDlg dialog


// Original: 0x43abd3 576
CSaveDataDlg::CSaveDataDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSaveDataDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSaveDataDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// frame temporaries: new results [ebp-0x14]/[ebp-0x1c]/../[ebp-0x3c], ctor results
	// [ebp-0x44]..[ebp-0x58], expression copies [ebp-0x10]/[ebp-0x18]/../[ebp-0x38] (EH states 7..12)
	g_pBrush580 = new CBrush(RGB(0xdc, 0xc8, 0xdc));
	g_pBrush57c = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush578 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush574 = new CBrush(RGB(0xf0, 0xb4, 0xdc));
	g_pBrush570 = new CBrush(RGB(0xff, 0xff, 0xb4));
	g_pBrush56c = new CBrush(RGB(0xc8, 0xff, 0xff));
}

// Original: 0x43ae13 453
CSaveDataDlg::~CSaveDataDlg()
{
	// frame temporaries: delete operands [ebp-0x14]/[ebp-0x10] .. [ebp-0x3c]/[ebp-0x38],
	// scalar-deleting-dtor results [ebp-0x44]..[ebp-0x58]
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}


// Original: 0x43afd8 140
void CSaveDataDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSaveDataDlg)
	DDX_Control(pDX, IDC_GO, m_btnGo);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_btnDisplay);
	DDX_Control(pDX, IDC_REG8, m_progress);
	DDX_Control(pDX, IDC_REG7, m_stFileName);
	DDX_Control(pDX, IDC_DATA_LIST, m_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSaveDataDlg, CDialog)
	//{{AFX_MSG_MAP(CSaveDataDlg)
	ON_BN_CLICKED(IDC_GO, OnGo)
	ON_BN_CLICKED(IDC_DISPLAY_DATA, OnDisplayData)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x451eb8, entries 0x451ec0) emits, at its position:
// Original: 0x43b064 10  CSaveDataDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x43b06e 16  CSaveDataDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CSaveDataDlg message handlers

// Original: 0x43b07e 957
BOOL CSaveDataDlg::OnInitDialog()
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
		str.Format(" === Save Data List ===");
		m_list.InsertString(-1, str);

		CFileDialog fileDlg(FALSE, "*.dat", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
			"FILE(*.dat)|*.dat|ALL FILES|*.*||", NULL);	// [ebp-0x210] state 4
		fileDlg.m_ofn.lpstrInitialDir = strPathName;
		fileDlg.m_ofn.lpstrTitle = "Save the data from monitor to File";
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
		m_stFileName.SetWindowText("Save File :" + g_strDataFileName);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
	// frame temporary: return value [ebp-0x234]
}

// Original: 0x43b43b 1146
// Handle 0 selects rows 0..byRows-1; registers 1..n-1 are read per row, then handle 0 gets its
// old value back.
void CSaveDataDlg::SaveBlockType4(short nBlock)
{
	CString strMsg;						// [ebp-0xa0]  EH state 0 (maxState 2)
	CGlobals gbl;						// [ebp-0xa8]  state 1 (never used)
	BYTE byHigh;						// [ebp-0xd8]
	char szErr[8];						// [ebp-0x14]
	int iValue;							// [ebp-0xd4]
	short i;							// [ebp-0x98]
	int nHnd[30];					// [ebp-0x8c]  UNSURE: size (0x78 bytes up to szErr)
	char szGap[4];						// [ebp-0xd0]
	short nNo;							// [ebp-0xcc]  loaded but never used (as in the original)
	int nResult;							// [ebp-0xc8]
	int nSaved;							// [ebp-0xac]
	BYTE byRegister;						// [ebp-0xc4]
	short j;						// [ebp-0x9c]
	char szBlkName[20];					// [ebp-0xc0]
	char szBuff[8];						// [ebp-0x94]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	if (g_nDataRegCount <= 0)
		return;
	strMsg.Format("=%-14s", g_stdBlock->block[nBlock].szName);
	strcpy(szBlkName, strMsg);
	m_file.Write(szBlkName, 16);
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	g_pEcs->ClearCache();
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	for (j = 0; j < g_nUserModes; j++) {
		nResult = g_pEcs->WriteReg(nHnd[0], j, 1);
		Sleep(2000);
		for (i = 1; i < g_nDataRegCount; i++) {
			g_pEcs->ClearCache();
			nResult = g_pEcs->ReadReg(nHnd[i], &iValue, 1);
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", MB_OK, 0);
				return;
			}
			if (nResult == ECS_OK) {
				sprintf(szBuff, "%5d", (short)iValue);
				m_file.Write(szBuff, 5);
				m_file.Write(szGap, 2);
			} else {
				strMsg.Format("%3d:%-15s:Read =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
				m_file.Write(szErr, 5);
				m_file.Write(szGap, 2);
				m_list.InsertString(-1, strMsg);
			}
		}
	}
	// UNSURE: restored even when the ReadReg above failed (nSaved is then whatever ReadReg left).
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x43b8b5 1146
// Handle 0 selects rows 1..byRows (inclusive); registers 2..n-1 are read per row (handle 1 is not
// used), then handle 0 gets its old value back.
void CSaveDataDlg::SaveBlockType3(short nBlock)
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
	char szBlkName[20];					// [ebp-0xc0]
	char szBuff[8];						// [ebp-0x94]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	if (g_nDataRegCount <= 0)
		return;
	strMsg.Format("=%-14s", g_stdBlock->block[nBlock].szName);
	strcpy(szBlkName, strMsg);
	m_file.Write(szBlkName, 16);
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	g_pEcs->ClearCache();
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	for (j = 1; j <= g_nUserModes; j++) {
		nResult = g_pEcs->WriteReg(nHnd[0], j, 1);
		Sleep(2000);
		for (i = 2; i < g_nDataRegCount; i++) {
			g_pEcs->ClearCache();
			nResult = g_pEcs->ReadReg(nHnd[i], &iValue, 1);
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", MB_OK, 0);
				return;
			}
			if (nResult == ECS_OK) {
				sprintf(szBuff, "%5d", (short)iValue);
				m_file.Write(szBuff, 5);
				m_file.Write(szGap, 2);
			} else {
				strMsg.Format("%3d:%-15s:Read =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
				m_file.Write(szErr, 5);
				m_file.Write(szGap, 2);
				m_list.InsertString(-1, strMsg);
			}
		}
	}
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x43bd2f 1118
// Handle 0 is set to cFlag[0] (its old value is restored at the end), the monitor is power
// cycled, then registers 1..n-1 are read once.
void CSaveDataDlg::SaveBlockType2(short nBlock)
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
	char szBlkName[20];					// [ebp-0xbc]
	char szBuff[8];						// [ebp-0x94]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	if (g_nDataRegCount <= 0)
		return;
	strMsg.Format("=%-14s", g_stdBlock->block[nBlock].szName);
	strcpy(szBlkName, strMsg);
	m_file.Write(szBlkName, 16);
	for (i = 0; i < g_nDataRegCount; i++) {
		byHigh = g_stdBlock->block[nBlock].byBlock;
		byRegister = g_stdBlock->block[nBlock].byIndex[i];
		nHnd[i] = (byHigh << 8) + byRegister;
	}
	nNo = g_stdBlock->block[nBlock].cFlag[0];
	g_pEcs->ClearCache();
	nResult = g_pEcs->ReadReg(nHnd[0], &nSaved, 1);
	g_pEcs->ClearCache();
	nResult = g_pEcs->WriteReg(nHnd[0], nNo, 1);
	Sleep(3000);
	gbl.MonitorPowerOn();
	Sleep(2000);
	gbl.MonitorPowerOff();
	Sleep(2000);
	for (i = 1; i < g_nDataRegCount; i++) {
		g_pEcs->ClearCache();
		nResult = g_pEcs->ReadReg(nHnd[i], &iValue, 1);
		if (nResult == ECS_ERR_LINK) {
			AfxMessageBox("Check RS232C line", MB_OK, 0);
			return;					// handle 0 is not restored on this path
		}
		if (nResult == ECS_OK) {
			sprintf(szBuff, "%5d", (short)iValue);
			m_file.Write(szBuff, 5);
			m_file.Write(szGap, 2);
		} else {
			strMsg.Format("%3d:%-15s:Read =err= ", i + 1, g_pEcs->GetRegName(nHnd[i]));
			m_file.Write(szErr, 5);
			m_file.Write(szGap, 2);
			m_list.InsertString(-1, strMsg);
		}
	}
	nResult = g_pEcs->WriteReg(nHnd[0], nSaved, 1);
}

// Original: 0x43c18d 951
// Two nested selector registers (handles 0 and 1, counted 0..cFlag[0] and 0..cFlag[1] inclusive),
// then registers 2..n-1 are read for every combination. No CGlobals here.
void CSaveDataDlg::SaveBlockType1(short nBlock)
{
	short k;							// [ebp-0x58]
	BYTE byHigh;						// [ebp-0x84]
	char szErr[8];						// [ebp-0x14]
	char szBlockName[20];					// [ebp-0x6c]
	short i;							// [ebp-0x4c]
	short nMax;						// [ebp-0x40]
	int iValue;							// [ebp-0x80]
	char szGap[4];						// [ebp-0x7c]
	int nHnd[10];					// [ebp-0x3c]  UNSURE: size (0x28 bytes up to szErr)
	short nMaxJ;						// [ebp-0x70]
	short j;							// [ebp-0x50]
	int nResult;							// [ebp-0x78]
	CString strMsg;						// [ebp-0x54]  EH state 0 (maxState 1)
	BYTE byRegister;						// [ebp-0x74]
	char szBuff[8];						// [ebp-0x48]

	strcpy(szGap, "  ");
	strcpy(szErr, "=err=");
	if (g_nDataRegCount <= 0)
		return;
	strMsg.Format("=%-14s", g_stdBlock->block[nBlock].szName);
	strcpy(szBlockName, strMsg);
	m_file.Write(szBlockName, 16);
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
				nResult = g_pEcs->ReadReg(nHnd[k], &iValue, 0);
				if (nResult == ECS_ERR_LINK) {
					AfxMessageBox("Check RS232C line", MB_OK, 0);
					return;
				}
				if (nResult == ECS_OK) {
					sprintf(szBuff, "%5d", (short)iValue);
					m_file.Write(szBuff, 5);
					m_file.Write(szGap, 2);
				} else {
					strMsg.Format("%3d:%-15s:Read =err= ", k + 1, g_pEcs->GetRegName(nHnd[k]));
					m_file.Write(szErr, 5);
					m_file.Write(szGap, 2);
					m_list.InsertString(-1, strMsg);
				}
			}
		}
	}
}

// Original: 0x43c544 391
// "SPn..." block: n (the third character) selects the reader.
void CSaveDataDlg::SaveBlock(short nBlock)
{
	CString strBlk;					// [ebp-0x14]  EH state 0 (maxState 5)
	CString strTmp;					// [ebp-0x20]  state 1
	CString strNum;					// [ebp-0x18]  state 2
	char szType[4];						// [ebp-0x10]
	short nKind;						// [ebp-0x1c]
	// frame temporaries: Left [ebp-0x24] (state 3), Right [ebp-0x28] (state 4), copies
	// [ebp-0x30]..[ebp-0x3c], switch value [ebp-0x40]

	strBlk = g_stdBlock->block[nBlock].szName;
	strTmp = strBlk.Left(3);
	strNum = strTmp.Right(1);
	strcpy(szType, strNum);
	// UNSURE: original passes a short* to "%d" (sscanf stores 4 bytes); nType is uninitialised
	// if the character is not a digit (reproduced).
	sscanf(szType, "%d", &nKind);
	switch (nKind) {
	case 1:
		SaveBlockType1(nBlock);
		break;
	case 2:
		SaveBlockType2(nBlock);
		break;
	case 3:
		SaveBlockType3(nBlock);
		break;
	case 4:
		SaveBlockType4(nBlock);
		break;
	}
}

// Original: 0x43c6db 3930
int CSaveDataDlg::SaveFromMonitor()
{
	int nBar = 0;					// [ebp-0x8c]
	CString str;						// [ebp-0x40]  EH state 0 (maxState 10)
	int rtn;							// [ebp-0x88]
	BYTE byHigh;						// [ebp-0xc0]
	CString strItem;					// [ebp-0x84]  state 1
	CString strFilePath;					// [ebp-0xbc]  state 2 (assigned, never read)
	char szValue[8];						// [ebp-0x1c]
	BYTE byReg;						// [ebp-0x7c]
	char szName[16];					// [ebp-0x3c]
	char szFileName[16];						// [ebp-0x2c]
	char szStdFile[16];						// [ebp-0x58]
	int i;							// [ebp-0x48]
	char szLabelName[20];					// [ebp-0x6c]
	int m;								// [ebp-0x78]
	int iValue;							// [ebp-0xb8]  UNSURE: uninitialised if no register is read
	char szEqual[8];						// [ebp-0x74]  "====", never written (as in the original)
	int nHandle;						// [ebp-0x44]
	ECS_GROUP group1;					// [ebp-0xb4]
	char szErr0[8];						// [ebp-0x14]
	int nMode;							// [ebp-0x80]
	char szGap[4];						// [ebp-0x94]
	int nGroupNo;								// [ebp-0x90]
	// frame temporaries: Left [ebp-0xcc]/[ebp-0xd0]/[ebp-0xd4] (states 4..6), Left(2) [ebp-0xdc]
	// (7) / [ebp-0xe4] (8), "SP"/"sp" test [ebp-0xd8]/[ebp-0xe0]/[ebp-0x144], operator+ [ebp-0xec]
	// (9), GetGroup result [ebp-0x10c], return values [ebp-0xe8]/[ebp-0x110]/[ebp-0x114],
	// copies [ebp-0x11c]..[ebp-0x14c]

	m_progress.SetPos(nBar);
	strFilePath = g_szSaveDataDir;
	strFilePath = g_strDataFilePath;
	rtn = m_file.Open(g_strDataFilePath, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite, NULL);
	if (rtn) {
		CGlobals glob;					// [ebp-0xc8]  state 3
		glob.RunStdSequenceA();
		strcpy(szGap, "  ");
		strcpy(szErr0, "=err=");
		strcpy(szEqual, "====");

		str.Format("%-15s", g_strModelName);
		if (str.GetLength() > 15)
			str = str.Left(15);
		strcpy(szName, str);
		str.Format("%-15s", g_strMdlFile);
		if (str.GetLength() > 15)
			str = str.Left(15);
		strcpy(szFileName, str);
		str.Format("%-15s", g_chsBlock);	// = g_chsBlock->szStdName
		if (str.GetLength() > 15)
			str = str.Left(15);
		strcpy(szStdFile, str);
		m_file.Write(szName, 16);
		m_file.Write(szFileName, 16);
		m_file.Write(szStdFile, 16);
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
				SaveBlock(i);
				continue;
			}
			str.Format("=%-14s", g_stdBlock->block[i].szName);
			strcpy(szLabelName, str);
			m_file.Write(szLabelName, 16);
			g_nUserModes = g_stdBlock->block[i].byRows;
			g_pEcs->ClearCache();
			if (g_nUserModes < 1) {
				// one page: registers 0..n-1
				for (m = 0; m < g_nDataRegCount; m++) {
					byHigh = g_stdBlock->block[i].byBlock;
					byReg = g_stdBlock->block[i].byIndex[m];
					nHandle = (byHigh << 8) + byReg;
					if (g_stdBlock->block[i].cFlag[m] == -1) {
						iValue = 0;
						str.Format("%3d:%-15s:SKIP", m + 1, g_pEcs->GetRegName(nHandle));
						sprintf(szValue, "%5d", (short)iValue);
						m_file.Write(szValue, 5);
						m_file.Write(szGap, 2);
						m_list.InsertString(-1, str);
						continue;
					}
					if (g_stdBlock->block[i].cFlag[m] == -99) {
						iValue = 1;
						str.Format("%3d:%-15s:%-5d ", m + 1, g_pEcs->GetRegName(nHandle), iValue);
						sprintf(szValue, "%5d", (short)iValue);
						m_file.Write(szValue, 5);
						m_file.Write(szGap, 2);
						m_list.InsertString(-1, str);
						continue;
					}
					rtn = g_pEcs->ReadReg(nHandle, &iValue, 0);
					if (rtn == ECS_ERR_LINK) {
						AfxMessageBox("Check RS232C line", MB_OK, 0);
						return 0;		// the file stays open
					}
					if (rtn == ECS_OK) {
						str.Format("%3d:%-15s:%-5d :%4xH", m + 1, g_pEcs->GetRegName(nHandle),
							iValue, (short)iValue);
						sprintf(szValue, "%5d", (short)iValue);
						m_file.Write(szValue, 5);
						m_file.Write(szGap, 2);
						m_list.InsertString(-1, str);
					} else {
						str.Format("%3d:%-15s:Read =err= ", m + 1, g_pEcs->GetRegName(nHandle));
						m_file.Write(szErr0, 5);
						m_file.Write(szGap, 2);
						m_list.InsertString(-1, str);
					}
				}
			} else {
				// rows: every group with an arg-B source gets the row number, then registers 0..n-1
				for (nMode = 0; nMode < g_nUserModes; nMode++) {
					nBar++;
					if (nBar > 80)
						nBar = 80;
					m_progress.SetPos(nBar);
					str.Format("Mode = %-5d", nMode);
					m_list.InsertString(-1, str);
					str = "=" + str;
					strcpy(szLabelName, str);
					m_file.Write(szLabelName, 16);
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
						if (g_stdBlock->block[i].cFlag[m] == -1) {
							iValue = 0;
							str.Format("%3d:%-15s:SKIP", m + 1, g_pEcs->GetRegName(nHandle));
							sprintf(szValue, "%5d", (short)iValue);
							m_file.Write(szValue, 5);
							m_file.Write(szGap, 2);
							m_list.InsertString(-1, str);
							continue;
						}
						rtn = g_pEcs->ReadReg(nHandle, &iValue, 0);
						if (rtn == ECS_ERR_LINK) {
							AfxMessageBox("Check RS232C line", MB_OK, 0);
							return 0;	// the file stays open
						}
						if (rtn == ECS_OK) {
							str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(nHandle), iValue,
								(short)iValue);
							m_list.InsertString(-1, str);
							sprintf(szValue, "%5d", (short)iValue);
							m_file.Write(szValue, 5);
							m_file.Write(szGap, 2);
						} else {
							// UNSURE: original behaviour reproduced: a failed read in a row block
							// writes nothing to the file, so the rest of the file is shifted.
							str.Format("%-15s:Read =err= ", g_pEcs->GetRegName(nHandle));
							m_list.InsertString(-1, str);
						}
					}
				}
			}
		}
		nHandle = 1;					// register 0x0001 "FRUSH"
		rtn = g_pEcs->WriteReg(nHandle, iValue, 1);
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
	// UNSURE: original returns 1 without a message when the file cannot be created.
	return 1;
}

// Original: 0x43d635 19
void CSaveDataDlg::OnGo()
{
	SaveFromMonitor();
}

// Original: 0x43d648 74
void CSaveDataDlg::OnDisplayData()
{
	if (g_bDataListShown) {
		m_list.ShowWindow(SW_HIDE);
		g_bDataListShown = FALSE;
	} else {
		m_list.ShowWindow(SW_SHOW);
		g_bDataListShown = TRUE;
	}
}

// Original: 0x43d692 141
HBRUSH CSaveDataDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

// Original: 0x43d71f 101
void CSaveDataDlg::OnOK()
{
	if (!g_bEcsLinkFailed) {
		CGlobals glob;					// [ebp-0x14]  EH state 0
		glob.MonitorExitService();
	}

	CDialog::OnOK();
}

// Original: 0x43d790 43  CSaveDataDlg::`scalar deleting destructor' (COMDAT)
