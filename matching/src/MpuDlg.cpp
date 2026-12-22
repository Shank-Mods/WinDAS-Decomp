// MpuDlg.cpp : implementation file (CMpuDlg)
//
// Matching source, TU #33 (0x425f70-0x42824f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use. Buffer sizes are taken from
// the gaps between frame slots.

#include "stdafx.h"
#include "resource.h"		// src/ui/resource.h (read only; /I src\ui in pilot_build_misc.ps1)
#include "Service.h"		// CGlobals, g_pEcs, g_pStd, g_stdBlock, g_mdlBlock, g_chsItems, g_bDebug
#include "SaveDataDlg.h"		// g_bDataListShown, g_nGroupCount, g_nUserModes, g_nDataRegCount, g_nDataBlockCount
#include "MpuDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMpuDlg dialog


// Original: 0x425f70 540
CMpuDlg::CMpuDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMpuDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMpuDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// new-expression temporaries, EH states 5..10
	g_pBrush580 = new CBrush(RGB(220, 240, 180));
	g_pBrush57c = new CBrush(RGB(240, 180, 220));
	g_pBrush578 = new CBrush(RGB(240, 180, 220));
	g_pBrush574 = new CBrush(RGB(240, 180, 220));
	g_pBrush570 = new CBrush(RGB(255, 255, 180));
	g_pBrush56c = new CBrush(RGB(200, 255, 255));
}

// Original: 0x42618c 417
CMpuDlg::~CMpuDlg()
{
	delete g_pBrush580;
	delete g_pBrush57c;
	delete g_pBrush578;
	delete g_pBrush574;
	delete g_pBrush570;
	delete g_pBrush56c;
}

// Original: 0x42632d 117
void CMpuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMpuDlg)
	DDX_Control(pDX, IDC_GO, m_btnGo);
	DDX_Control(pDX, IDC_DISPLAY_DATA, m_btnDisplay);
	DDX_Control(pDX, IDC_PROGRESS1_1045, m_progress);
	DDX_Control(pDX, IDC_DATA_LIST, m_list);
	//}}AFX_DATA_MAP
}

// Original: 0x4263a2 10 CMpuDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x4263ac 16 CMpuDlg::GetMessageMap (BEGIN_MESSAGE_MAP)
// (padding: keeps the macro line outside pilot_compare's 5-line tag window)
//
//
//
//
BEGIN_MESSAGE_MAP(CMpuDlg, CDialog)
	//{{AFX_MSG_MAP(CMpuDlg)
	ON_BN_CLICKED(IDC_GO, OnGo)
	ON_BN_CLICKED(IDC_DISPLAY_DATA, OnDisplayData)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMpuDlg message handlers

// Original: 0x4263bc 302
BOOL CMpuDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_bDataListShown = FALSE;
	CGlobals g;							// [ebp-0x14]  EH state 0
	g.MonitorEnterService();
	if (g_bEcsLinkFailed) {
		OnOK();
	}
	else {
		m_progress.SetRange(0, 100);
		m_list.ShowWindow(SW_HIDE);
		m_btnDisplay.ShowWindow(SW_HIDE);
		CString str;					// [ebp-0x18]  EH state 1
		g_nDataBlockCount = g_pStd->GetBlockCount();
		g_nGroupCount = g_pEcs->GetGroupCount();
		m_list.ResetContent();
		str.Format(" === Mpu Data List ===");
		m_list.InsertString(-1, str);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// Original: 0x4264ea 3063  (names.tsv: MpuWriteDefaults)
// Plain blocks take their values from MPU_DATA page nData (byRows == 0) or MPU_MODE grid nMode
// (one row per mode); "SP<n>" blocks go through MpuWriteBlock.
BOOL CMpuDlg::MpuWriteDefaults()
{
	int nPos = 0;						// [ebp-0x50]
	int j;								// [ebp-0x34]
	int nDataNo = 0;						// [ebp-0x30]
	int nModeNo = 0;						// [ebp-0x24]
	short wVal;						// [ebp-0x18]
	CString str;						// [ebp-0x14]  EH state 0
	int nStatus;							// [ebp-0x4c]
	CString strName;					// [ebp-0x48]  EH state 1
	int k;								// [ebp-0x44]
	BYTE byAdr;							// [ebp-0x40]
	CString strSpName;					// [ebp-0x3c]  EH state 2
	short nTypeIdx;						// [ebp-0x38]
	CString strNum;					// [ebp-0x2c]  EH state 3
	int i;								// [ebp-0x28]
	char szType[4];						// [ebp-0x20]
	int index;								// [ebp-0x54]
	int nValBuf;							// [ebp-0x78]
	int nModeMax;							// [ebp-0x10]
	BYTE byHigh;							// [ebp-0x7c]
	int nAdr;							// [ebp-0x1c]
	ECS_GROUP msg;						// [ebp-0x74]  (GetGroup return temp [ebp-0xc4])

	m_progress.SetPos(nPos);
	m_list.ShowWindow(SW_HIDE);
	m_progress.ShowWindow(SW_SHOW);
	g_pEcs->ClearCache();
	if (1) {
		CGlobals g;						// [ebp-0x84]  EH state 4
		g.RunStdSequenceA();
		// UNSURE: chs items[15] (portable: ERASE_UMT).
		nStatus = g_pEcs->WriteReg(g_chsItems[15], 0, 1);
		for (i = 0; i < g_nDataBlockCount; i++) {
			nPos += 4;
			m_progress.SetPos(nPos);
			g_nDataRegCount = g_stdBlock->block[i].byCount;
			str.Format("LABEL = %-15s", g_stdBlock->block[i].szName);
			m_list.InsertString(-1, str);
			strName = g_stdBlock->block[i].szName;
			if (strName.Left(2) == "SP" || strName.Left(2) == "sp") {
				MpuWriteBlock(i, nDataNo, nModeNo);
				strSpName = strName.Left(3);
				strNum = strSpName.Right(1);
				strcpy(szType, strNum);
				// UNSURE: "%d" into a short as in the binary (sscanf writes 4 bytes; original bug).
				sscanf(szType, "%d", &nTypeIdx);
				switch (nTypeIdx) {		// switch temp [ebp-0xf8]
				case 2:
					nDataNo++;
					break;
				case 3:
				case 4:
					nModeNo++;
					break;
				}
				continue;
			}
			g_nUserModes = g_stdBlock->block[i].byRows;
			g_pEcs->ReadReg(g_stdBlock->block[i].nPreReg, &nValBuf, 1);
			nModeMax = nValBuf;
			if (nModeMax == 0)
				nModeMax = 0xff;
			if (g_nUserModes < 1) {
				for (j = 0; j < g_nDataRegCount; j++) {
					byHigh = g_stdBlock->block[i].byBlock;
					byAdr = g_stdBlock->block[i].byIndex[j];
					nAdr = (byHigh << 8) + byAdr;
					if (g_stdBlock->block[i].cFlag[j] == -1) {
						nValBuf = 0;
						str.Format("%3d:%-15s:SKIP", j + 1, g_pEcs->GetRegName(nAdr));
						m_list.InsertString(-1, str);
						continue;
					}
					if (g_stdBlock->block[i].cFlag[j] == -99) {
						nValBuf = 1;
						str.Format("%3d:%-15s:%-5d", j + 1, g_pEcs->GetRegName(nAdr), nValBuf);
						m_list.InsertString(-1, str);
						continue;
					}
					nValBuf = g_mdlBlock->mpuData[nDataNo].nValue[j];
					nStatus = g_pEcs->WriteReg(nAdr, nValBuf, 0);
					if (nStatus == ECS_ERR_LINK) {
						AfxMessageBox("Check RS232C line", 0, 0);
						return FALSE;
					}
					if (nStatus == 1) {
						wVal = nValBuf;
						str.Format("%3d:%-15s:%-5d :%4xH", j + 1, g_pEcs->GetRegName(nAdr), wVal, wVal);
						m_list.InsertString(-1, str);
					}
					else {
						str.Format("%3d:%-15s:Write =err= ", j + 1, g_pEcs->GetRegName(nAdr));
						m_list.InsertString(-1, str);
					}
				}
				nDataNo++;
			}
			else {
				for (k = 0; k < g_nUserModes; k++) {
					if (nModeMax <= k)
						break;
					nPos++;
					m_progress.SetPos(nPos);
					str.Format("Mode = %-5d", k);
					m_list.InsertString(-1, str);
					str = "=" + str;
					for (index = 0; index < g_nGroupCount; index++) {
						msg = g_pEcs->GetGroup(index);
						if (msg.nArgBSource == 0)
							continue;
						msg.cArgB = k;
						g_pEcs->SetGroup(index, msg);
					}
					for (j = 0; j < g_nDataRegCount; j++) {
						byHigh = g_stdBlock->block[i].byBlock;
						byAdr = g_stdBlock->block[i].byIndex[j];
						nAdr = (byHigh << 8) + byAdr;
						if (g_stdBlock->block[i].cFlag[j] == -1) {
							nValBuf = 0;
							str.Format("%3d:%-15s:SKIP", j + 1, g_pEcs->GetRegName(nAdr));
							m_list.InsertString(-1, str);
							continue;
						}
						nValBuf = g_mdlBlock->mpuMode[nModeNo].nGrid[k][j];
						nStatus = g_pEcs->WriteReg(nAdr, nValBuf, 0);
						if (nStatus == ECS_ERR_LINK) {
							AfxMessageBox("Check RS232C line", 0, 0);
							return FALSE;
						}
						if (nStatus == 1) {
							wVal = nValBuf;
							str.Format("%-15s:%-5d :%4xH", g_pEcs->GetRegName(nAdr), wVal, wVal);
							m_list.InsertString(-1, str);
						}
						else {
							str.Format("%-15s:Write =err= ", g_pEcs->GetRegName(nAdr));
							m_list.InsertString(-1, str);
						}
					}
				}
				nModeNo++;
			}
			if (g_stdBlock->block[i].nPostReg != 0) {
				nStatus = g_pEcs->WriteReg(g_stdBlock->block[i].nPostReg, 0, 1);
				Sleep(2000);
				str.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[i].nPostReg));
				m_list.InsertString(-1, str);
			}
		}
		// UNSURE: writes register 1 with the last value, as in the binary.
		nAdr = 1;
		nStatus = g_pEcs->WriteReg(nAdr, nValBuf, 1);
		m_progress.SetPos(90);
		g.RunStdSequenceB();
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
	return TRUE;
}

// Original: 0x4270e1 19
void CMpuDlg::OnGo()
{
	MpuWriteDefaults();
}

// Original: 0x4270f4 74
void CMpuDlg::OnDisplayData()
{
	if (g_bDataListShown) {
		m_list.ShowWindow(SW_HIDE);
		g_bDataListShown = FALSE;
	}
	else {
		m_list.ShowWindow(SW_SHOW);
		g_bDataListShown = TRUE;
	}
}

// Original: 0x42713e 141
HBRUSH CMpuDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

// Original: 0x4271cb 101
void CMpuDlg::OnOK()
{
	if (!g_bEcsLinkFailed) {
		CGlobals g;						// [ebp-0x14]  EH state 0
		g.MonitorExitService();
	}
	CDialog::OnOK();
}

// Original: 0x427230 407  (names.tsv: MpuWriteBlock)
// "SP<n>" blocks: the third character of the name gives the layout type.
void CMpuDlg::MpuWriteBlock(short nBlock, int nData, int nMode)
{
	CString strName;					// [ebp-0x18]  EH state 0
	CString strL;					// [ebp-0x24]  EH state 1
	short nNo;						// [ebp-0x20]
	CString strType;					// [ebp-0x1c]  EH state 2
	CString strUnused;					// [ebp-0x10]  EH state 3, never used
	char szType[4];						// [ebp-0x14]

	strName = g_stdBlock->block[nBlock].szName;
	strL = strName.Left(3);
	strType = strL.Right(1);
	strcpy(szType, strType);
	// UNSURE: "%d" into a short as in the binary (sscanf writes 4 bytes; original bug).
	sscanf(szType, "%d", &nNo);
	switch (nNo) {					// switch temp [ebp-0x44]
	case 2:
		MpuWriteBlockType2(nBlock, nData);
		break;
	case 3:
		MpuWriteBlockType3(nBlock, nMode);
		break;
	case 4:
		MpuWriteBlockType4(nBlock, nMode);
		break;
	}
}

// Original: 0x4273c7 1148  (names.tsv: MpuWriteBlockType2)
// Register 0 selects the page (value cFlag[0]); the monitor is power-cycled before the values
// 1.. of MPU_DATA page nData are written; register 0 is restored at the end.
void CMpuDlg::MpuWriteBlockType2(short nBlock, int nData)
{
	CString str1;						// [ebp-0x9c]  EH state 0
	CGlobals g3;							// [ebp-0xa4]  EH state 1
	char szSepWork[4];						// [ebp-0xbc]  never read
	char szErr0[8];						// [ebp-0x14]  never read
	int nReg5[30];						// [ebp-0x8c]
	char szLen[8];						// [ebp-0x94]  never written
	short ii;							// [ebp-0x98]
	BYTE byNo;							// [ebp-0xc4]
	BYTE byLoNo;							// [ebp-0xb0]
	short nSelBuf;							// [ebp-0xb8]
	int iRet;							// [ebp-0xb4]
	int nOldWork;							// [ebp-0xa8]
	int nValBuf;							// [ebp-0xc0]
	int nAckIdx3;							// [ebp-0xac]

	strcpy(szSepWork, "  ");
	strcpy(szErr0, "=err=");
	for (ii = 0; ii < g_nDataRegCount; ii++) {
		byNo = g_stdBlock->block[nBlock].byBlock;
		byLoNo = g_stdBlock->block[nBlock].byIndex[ii];
		nReg5[ii] = (byNo << 8) + byLoNo;
	}
	nSelBuf = g_stdBlock->block[nBlock].cFlag[0];
	iRet = g_pEcs->ReadReg(nReg5[0], &nOldWork, 1);
	iRet = g_pEcs->WriteReg(nReg5[0], nSelBuf, 1);
	g3.MonitorPowerOn();
	Sleep(2000);
	g3.MonitorPowerOff();
	Sleep(2000);
	g_pEcs->ClearCache();
	for (ii = 1; ii < g_nDataRegCount; ii++) {
		nValBuf = g_mdlBlock->mpuData[nData].nValue[ii];
		// UNSURE: sscanf from a buffer that is never filled, as in the binary (normally no
		// conversion, so nVal keeps the model value).
		sscanf(szLen, "%d", &nValBuf);
		iRet = g_pEcs->WriteReg(nReg5[ii], nValBuf, 0);
		if (iRet == ECS_ERR_LINK) {
			AfxMessageBox("Check RS232C line", 0, 0);
			return;
		}
		if (iRet == 1) {
			str1.Format("%3d:%-15s:%-5d :%4xH", ii + 1, g_pEcs->GetRegName(nReg5[ii]), nValBuf, (short)nValBuf);
			m_list.InsertString(-1, str1);
		}
		else {
			str1.Format("%3d:%-15s:Write =err= ", ii + 1, g_pEcs->GetRegName(nReg5[ii]));
			m_list.InsertString(-1, str1);
		}
	}
	nAckIdx3 = 1;
	iRet = g_pEcs->WriteReg(nAckIdx3, nValBuf, 1);
	if (g_stdBlock->block[nBlock].nPostReg != 0) {
		iRet = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
		Sleep(2000);
		str1.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
		m_list.InsertString(-1, str1);
	}
	iRet = g_pEcs->WriteReg(nReg5[0], nOldWork, 1);
}

// Original: 0x427843 1324  (names.tsv: MpuWriteBlockType3)
// Register 0 = mode 1..byRows; registers 2.. from MPU_MODE grid nMode, row mode-1.
void CMpuDlg::MpuWriteBlockType3(short nBlock, int nMode)
{
	CString str2;						// [ebp-0xa0]  EH state 0
	CGlobals g4;							// [ebp-0xa8]  EH state 1
	char szSepWork[4];						// [ebp-0xc0]  never read
	char szErr0[8];						// [ebp-0x14]  never read
	int nReg5[30];						// [ebp-0x8c]
	char szLen[8];						// [ebp-0x94]  never written
	short ii;							// [ebp-0x98]
	short tm;							// [ebp-0x9c]
	BYTE byNo;							// [ebp-0xc8]
	BYTE byLoNo;							// [ebp-0xb4]
	short nSelBuf;							// [ebp-0xbc]  never used
	int iRet;							// [ebp-0xb8]
	int nOldX;							// [ebp-0xac]
	int nValBuf;							// [ebp-0xc4]
	int nAckIdx3;							// [ebp-0xb0]

	strcpy(szSepWork, "  ");
	strcpy(szErr0, "=err=");
	for (ii = 0; ii < g_nDataRegCount; ii++) {
		byNo = g_stdBlock->block[nBlock].byBlock;
		byLoNo = g_stdBlock->block[nBlock].byIndex[ii];
		nReg5[ii] = (byNo << 8) + byLoNo;
	}
	nSelBuf = g_stdBlock->block[nBlock].cFlag[0];
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	iRet = g_pEcs->ReadReg(nReg5[0], &nOldX, 1);
	g_pEcs->ClearCache();
	for (tm = 1; tm <= g_nUserModes; tm++) {
		iRet = g_pEcs->WriteReg(nReg5[0], tm, 1);
		for (ii = 2; ii < g_nDataRegCount; ii++) {
			nValBuf = g_mdlBlock->mpuMode[nMode].nGrid[tm - 1][ii];
			// UNSURE: sscanf from a buffer that is never filled, as in the binary.
			sscanf(szLen, "%d", &nValBuf);
			iRet = g_pEcs->WriteReg(nReg5[ii], nValBuf, 0);
			if (iRet == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", 0, 0);
				return;
			}
			if (iRet == 1) {
				str2.Format("%3d:%-15s:%-5d :%4xH", ii + 1, g_pEcs->GetRegName(nReg5[ii]), nValBuf, (short)nValBuf);
				m_list.InsertString(-1, str2);
			}
			else {
				str2.Format("%3d:%-15s:Write =err= ", ii + 1, g_pEcs->GetRegName(nReg5[ii]));
				m_list.InsertString(-1, str2);
			}
		}
		nAckIdx3 = 1;
		iRet = g_pEcs->WriteReg(nAckIdx3, nValBuf, 1);
		if (g_stdBlock->block[nBlock].nPostReg != 0) {
			iRet = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
			Sleep(2000);
			str2.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
			m_list.InsertString(-1, str2);
			Sleep(1000);
			iRet = g_pEcs->WriteReg(nReg5[1], 0, 1);
			Sleep(2000);
			str2.Format("===== %s =====", g_pEcs->GetRegName(nReg5[1]));
			m_list.InsertString(-1, str2);
		}
	}
	iRet = g_pEcs->WriteReg(nReg5[0], nOldX, 1);
}

// Original: 0x427d6f 1201  (names.tsv: MpuWriteBlockType4)
// Register 0 = mode 0..byRows-1; registers 1.. from MPU_MODE grid nMode, row mode.
void CMpuDlg::MpuWriteBlockType4(short nBlock, int nMode)
{
	CString str2;						// [ebp-0xa0]  EH state 0
	CGlobals g4;							// [ebp-0xa8]  EH state 1
	char szSepWork[4];						// [ebp-0xc0]  never read
	char szErr0[8];						// [ebp-0x14]  never read
	int nReg5[30];						// [ebp-0x8c]
	char szLen[8];						// [ebp-0x94]  never written
	short ii;							// [ebp-0x98]
	short tm;							// [ebp-0x9c]
	BYTE byNo;							// [ebp-0xc8]
	BYTE byLoNo;							// [ebp-0xb4]
	short nSelBuf;							// [ebp-0xbc]  never used
	int iRet;							// [ebp-0xb8]
	int nOldX;							// [ebp-0xac]
	int nValBuf;							// [ebp-0xc4]
	int nAckIdx3;							// [ebp-0xb0]

	strcpy(szSepWork, "  ");
	strcpy(szErr0, "=err=");
	for (ii = 0; ii < g_nDataRegCount; ii++) {
		byNo = g_stdBlock->block[nBlock].byBlock;
		byLoNo = g_stdBlock->block[nBlock].byIndex[ii];
		nReg5[ii] = (byNo << 8) + byLoNo;
	}
	nSelBuf = g_stdBlock->block[nBlock].cFlag[0];
	g_nUserModes = g_stdBlock->block[nBlock].byRows;
	iRet = g_pEcs->ReadReg(nReg5[0], &nOldX, 1);
	g_pEcs->ClearCache();
	for (tm = 0; tm < g_nUserModes; tm++) {
		iRet = g_pEcs->WriteReg(nReg5[0], tm, 1);
		for (ii = 1; ii < g_nDataRegCount; ii++) {
			nValBuf = g_mdlBlock->mpuMode[nMode].nGrid[tm][ii];
			// UNSURE: sscanf from a buffer that is never filled, as in the binary.
			sscanf(szLen, "%d", &nValBuf);
			iRet = g_pEcs->WriteReg(nReg5[ii], nValBuf, 0);
			if (iRet == ECS_ERR_LINK) {
				AfxMessageBox("Check RS232C line", 0, 0);
				return;
			}
			if (iRet == 1) {
				str2.Format("%3d:%-15s:%-5d :%4xH", ii + 1, g_pEcs->GetRegName(nReg5[ii]), nValBuf, (short)nValBuf);
				m_list.InsertString(-1, str2);
			}
			else {
				str2.Format("%3d:%-15s:Write =err= ", ii + 1, g_pEcs->GetRegName(nReg5[ii]));
				m_list.InsertString(-1, str2);
			}
		}
		nAckIdx3 = 1;
		iRet = g_pEcs->WriteReg(nAckIdx3, nValBuf, 1);
		if (g_stdBlock->block[nBlock].nPostReg != 0) {
			iRet = g_pEcs->WriteReg(g_stdBlock->block[nBlock].nPostReg, 0, 1);
			Sleep(2000);
			str2.Format("===== %s =====", g_pEcs->GetRegName(g_stdBlock->block[nBlock].nPostReg));
			m_list.InsertString(-1, str2);
		}
	}
	iRet = g_pEcs->WriteReg(nReg5[0], nOldX, 1);
}

// Original: 0x428220 41  CMpuDlg::`scalar deleting destructor' (compiler-generated COMDAT, no source)
