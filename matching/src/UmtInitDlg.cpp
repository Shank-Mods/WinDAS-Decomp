// UmtInitDlg.cpp : implementation file (CUmtInitDlg, "UMT Init")
//
// Matching source, TU #47 (0x43fec0-0x44047f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "resource.h"
#include "Service.h"
#include "UmtInitDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUmtInitDlg dialog


// Original: 0x43fec0 113
CUmtInitDlg::CUmtInitDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUmtInitDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUmtInitDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


// Original: 0x43ff31 69
void CUmtInitDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUmtInitDlg)
	DDX_Control(pDX, IDC_BUTTON_129, m_btnGo);
	DDX_Control(pDX, IDC_PROGRESS1, m_progress);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUmtInitDlg, CDialog)
	//{{AFX_MSG_MAP(CUmtInitDlg)
	ON_BN_CLICKED(IDC_BUTTON_129, OnGo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()
// The message map above (msgmap 0x452018, entries 0x452020) emits, at its position:
// Original: 0x43ff76 10  CUmtInitDlg::_GetBaseMessageMap (BEGIN_MESSAGE_MAP)
// Original: 0x43ff80 16  CUmtInitDlg::GetMessageMap (BEGIN_MESSAGE_MAP)

/////////////////////////////////////////////////////////////////////////////
// CUmtInitDlg message handlers

// Original: 0x43ff90 1208
// Writes the model's UMT MPU_MODE block (mdl nUmtNo, 1-based, counted over the .std blocks
// with byRows >= 1) register by register, with every group's arg B set to the row number.
void CUmtInitDlg::OnGo()
{
	int iProg;							// [ebp-0x5c]  progress position
	int cntBlocks;						// [ebp-0x44]
	int i;								// [ebp-0x34]  std block
	int j;								// [ebp-0x40]
	int k;								// [ebp-0x50]
	int lG;								// [ebp-0x60]
	int sw;						// [ebp-0x3c]  UNSURE: set to 0, never read
	int check;						// [ebp-0x28]  UNSURE: set to 0, never read
	int cntGroups;						// [ebp-0x24]
	int nPre;							// [ebp-0x30]
	int nCol;							// [ebp-0x10]
	int status;							// [ebp-0x58]
	short nUmt;							// [ebp-0x2c]
	BYTE block;						// [ebp-0x88]
	BYTE devIndex;						// [ebp-0x4c]
	int adr;							// [ebp-0x20]
	int dataVal;							// [ebp-0x84]
	ECS_GROUP grpData;						// [ebp-0x80]  (GetGroup temporary at [ebp-0xa8])

	iProg = 0;
	sw = 0;
	check = 0;
	// UNSURE: four CStrings that are constructed and destroyed but never used (EH states 0..3,
	// FuncInfo 0x457000 maxState 5).
	CString str1;						// [ebp-0x14]
	CString strGroup;						// [ebp-0x54]
	CString strName;						// [ebp-0x48]
	CString strNum;						// [ebp-0x38]
	CGlobals globals;					// [ebp-0x1c]  EH state 4

	cntBlocks = g_pStd->GetBlockCount();
	cntGroups = g_pEcs->GetGroupCount();
	m_progress.SetPos(iProg);
	g_pEcs->ClearCache();
	globals.RunStdSequenceA();
	status = g_pEcs->WriteReg(g_chsItems[15], 0, 1);

	nUmt = 0;
	for (i = 0; i < cntBlocks; i++) {
		iProg += 4;
		m_progress.SetPos(iProg);
		if (g_stdBlock->block[i].byRows >= 1) {
			nUmt++;
			// UNSURE: nUmtNo is loaded zero-extended (xor eax,eax; mov ax,[m]), so the original
			// field is unsigned short (MdlData.h declares short; the cast keeps that load here).
			if ((unsigned short)g_mdlBlock->nUmtNo == nUmt) {
				nPre = g_mdlBlock->nPre;
				nCol = g_stdBlock->block[i].byCount;
				for (k = 0; k < nPre; k++) {
					for (j = 0; j < nCol; j++) {
						for (lG = 0; lG < cntGroups; lG++) {
							grpData = g_pEcs->GetGroup(lG);
							if (grpData.nArgBSource == 0)
								continue;
							grpData.cArgB = k;
							g_pEcs->SetGroup(lG, grpData);
						}
						block = g_stdBlock->block[i].byBlock;
						devIndex = g_stdBlock->block[i].byIndex[j];
						adr = (block << 8) + devIndex;
						dataVal = g_mdlBlock->mpuMode[(unsigned short)g_mdlBlock->nUmtNo - 1].nGrid[k][j];
						status = g_pEcs->WriteReg(adr, dataVal, 0);
						if (status == ECS_ERR_COMM) {
							AfxMessageBox("Check RS232C line");
							return;
						}
					}
				}
				break;
			}
		}
	}

	if (g_nEcsType == 2)
		status = g_pEcs->WriteReg(g_chsItems[13], 0, 1);
	// UNSURE (original behaviour, reproduced): uses i after the loop (the UMT block, or
	// nBlocks when none was found: one past the used blocks).
	if (g_stdBlock->block[i].nPostReg != 0) {
		status = g_pEcs->WriteReg(g_stdBlock->block[i].nPostReg, 0, 1);
		Sleep(2000);
	}
	// UNSURE (original behaviour, reproduced): writes register handle 1 with the last value.
	adr = 1;
	status = g_pEcs->WriteReg(adr, dataVal, 1);
	status = g_pEcs->WriteReg(g_chsItems[3], g_mdlBlock->nPre, 1);
	status = g_pEcs->WriteReg(g_chsItems[6], g_mdlBlock->nPre, 1);
	m_progress.SetPos(100);
	globals.RunStdSequenceB();
	m_progress.ShowWindow(SW_HIDE);
	m_btnGo.ShowWindow(SW_HIDE);
}

// Original: 0x440450 43  CUmtInitDlg::`scalar deleting destructor' (COMDAT; calls the implicit dtor 0x41da60)
