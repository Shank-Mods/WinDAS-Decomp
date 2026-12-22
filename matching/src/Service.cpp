// Service.cpp : implementation of the CGlobals class (program globals + service sequences)
//
// Matching source, TU #43 (0x43d7c0-0x43eb3f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "hasp_pass.h"		// HASP_PASS1/2: written by build_vc6.py from the owner's windas.exe, never committed
#include "Service.h"
#include "SgCtrl.h"
#include "WINDASDoc.h"		// CWINDASDoc::LoadModel, m_strMdlFile, g_pDoc

// ECS transaction results (CEcsMonitor::WriteReg). UNSURE: names.
#define ECS_ERR_LINK	0x20000001		// no answer on the bus
#define ECS_ERR_SYNTAX	0x20000002		// command rejected

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// The $E order (0x43d7c0..0x43d912) fixes the definition order of the five CString globals:
// g_strModelName, g_strMdlFile, g_strPrcPath, g_strPrcDir, g_factPresetMarks. Their .bss addresses
// run the other way (0x46065c down to 0x4605d8), so VC6 placed this TU's .bss in reverse
// definition order (ProcStepDlg.h reports the same for TU #39). The plain globals at
// 0x460660..0x460698 sit directly above them, so they are defined first, in reverse address order.
// UNSURE: that Service.cpp (and not another TU) defines the plain globals, in particular
// g_bExpert / g_bDebug, which no function of this TU uses; and their exact order.

short			g_bEcsLinkFailed;		// 0x460698
short			g_bDebug;				// 0x460696
short			g_bExpert;				// 0x460694
CEcsMonitor*	g_pEcs;					// 0x460690
int				g_chsIndex;				// 0x46068c
CStdData*		g_pStd;					// 0x460688
CChsData*		g_pChs;					// 0x460684
CMdlData*		g_pMdl;					// 0x460680
MDL_DATA*		g_mdlBlock;				// 0x46067c
MDL_TIMING*		g_mdlTimings;			// 0x460678
CHS_DATA*		g_chsBlock;				// 0x460674
CHS_TIMING*		g_chsTiming;			// 0x460670
short*			g_chsItems;				// 0x46066c
short*			g_chsThunkRegs;			// 0x460668
CHS_FAILURE*	g_chsFailure;			// 0x460664
STD_DATA*		g_stdBlock;				// 0x460660

// Original: 0x43d7c0 15  $E1 (g_strModelName) (compiler-generated, no source)
// Original: 0x43d7cf 15  $E2 (CString ctor) (compiler-generated)
// Original: 0x43d7de 18  $E3 (atexit($E4)) (compiler-generated)
// Original: 0x43d7f0 15  $E4 (~CString) (compiler-generated)
CString			g_strModelName;			// 0x46065c  model name (registry PREV_KV)
// Original: 0x43d7ff 15  $E1 (g_strMdlFile) (compiler-generated, no source)
// Original: 0x43d80e 15  $E2 (compiler-generated)
// Original: 0x43d81d 18  $E3 (compiler-generated)
// Original: 0x43d82f 15  $E4 (compiler-generated)
CString			g_strMdlFile;			// 0x460658  model file (registry PREV_file)
// Original: 0x43d83e 15  $E1 (g_strPrcPath) (compiler-generated, no source)
// Original: 0x43d84d 15  $E2 (compiler-generated)
// Original: 0x43d85c 18  $E3 (compiler-generated)
// Original: 0x43d86e 15  $E4 (compiler-generated)
CString			g_strPrcPath;			// 0x460654
// Original: 0x43d87d 15  $E1 (g_strPrcDir) (compiler-generated, no source)
// Original: 0x43d88c 15  $E2 (compiler-generated)
// Original: 0x43d89b 18  $E3 (compiler-generated)
// Original: 0x43d8ad 15  $E4 (compiler-generated)
CString			g_strPrcDir;			// 0x460650
// Original: 0x43d8bc 15  $E1 (g_factPresetMarks) (compiler-generated, no source)
// Original: 0x43d8cb 29  $E2 (`eh vector constructor iterator'(.., 4, 30, CString, ~CString)) (compiler-generated)
// Original: 0x43d8e8 18  $E3 (compiler-generated)
// Original: 0x43d8fa 24  $E4 (`eh vector destructor iterator') (compiler-generated)
CString			g_factPresetMarks[30];	// 0x4605d8  UNSURE: name (data_map: g_regNameStrings; used by CFactPresetDlg)

// Group B of integration.md section 4 (.bss 0x46056c-0x4605d4, no static ctors): directly below the
// CStrings, so defined after them, highest address first. Declarations and notes: Service.h.
// UNSURE: owner TU (alternative: SaveDataDlg.cpp, before g_szSaveDataDir) and the order.
int				g_bModified;			// 0x4605d4
int				g_nCurTiming;			// 0x4605d0
int				g_nPresetSel;			// 0x4605cc
short			g_curItem;				// 0x4605c8  (+2 bytes padding: the next item is an int)
short			g_nNewValue;			// 0x4605c6
short			g_nStep;				// 0x4605c4
short			g_nRegMax[8];			// 0x4605b4
short			g_nRegMin[8];			// 0x4605a4
short			g_nSliderPos[8];		// 0x460594
short			g_focusState;			// 0x460592
short			g_bShiftDown;			// 0x460590
short			g_bProcOpen;			// 0x46058e
short			g_nProcMode;			// 0x46058c
short			g_nHaspViewCheck;		// 0x46058a  (moved from WINDASView.cpp)
short			g_nHaspFrameCheck;		// 0x460588  (moved from MainFrm.cpp)
short			g_nHaspDocCheck;		// 0x460586  (moved from WINDASDoc.cpp)
short			g_nHaspKeyCheck;		// 0x460584
CBrush*			g_pBrush580;			// 0x460580
CBrush*			g_pBrush57c;			// 0x46057c
CBrush*			g_pBrush578;			// 0x460578
CBrush*			g_pBrush574;			// 0x460574
CBrush*			g_pBrush570;			// 0x460570
CBrush*			g_pBrush56c;			// 0x46056c

/////////////////////////////////////////////////////////////////////////////
// CGlobals

// Original: 0x43d912 23
CGlobals::CGlobals()
{
}

// Original: 0x43d929 20
CGlobals::~CGlobals()
{
}

// Original: 0x43d93d 31
void CGlobals::SetEcs(CEcsMonitor* pEcs)
{
	g_pEcs = pEcs;
	SetState(0);
}

// Original: 0x43d95c 31
void CGlobals::SetChsIndex(int nIndex)
{
	g_chsIndex = nIndex;
	SetState(0);
}

// Original: 0x43d97b 37
void CGlobals::SetStd(CStdData* pStd)
{
	g_pStd = pStd;
	g_stdBlock = g_pStd->GetData();
}

// Original: 0x43d9a0 103
void CGlobals::SetChs(CChsData* pChs)
{
	g_pChs = pChs;
	g_chsBlock = g_pChs->GetData();
	g_chsTiming = &g_chsBlock->timing;
	g_chsItems = g_chsBlock->items.nReg;
	g_chsFailure = g_chsBlock->failure;
	g_chsThunkRegs = g_chsBlock->nThunkReg;
}

// Original: 0x43da07 52
void CGlobals::SetMdl(CMdlData* pMdl)
{
	g_pMdl = pMdl;
	g_mdlBlock = g_pMdl->GetData();
	g_mdlTimings = g_mdlBlock->pre;
}

// Original: 0x43da3b 16
CEcsMonitor* CGlobals::GetEcs()
{
	return g_pEcs;
}

// Original: 0x43da4b 16
int CGlobals::GetChsIndex()
{
	return g_chsIndex;
}

// Original: 0x43da5b 16
CStdData* CGlobals::GetStd()
{
	return g_pStd;
}

// Original: 0x43da6b 16
CChsData* CGlobals::GetChs()
{
	return g_pChs;
}

// Original: 0x43da7b 16
CMdlData* CGlobals::GetMdl()
{
	return g_pMdl;
}

// Original: 0x43da8b 22
void CGlobals::SetState(int nState)
{
	m_nState = nState;
}

// Original: 0x43daa1 17
int CGlobals::GetState()
{
	return m_nState;
}

// Original: 0x43dab2 1061
// HASP dongle check, then the chassis' enter-service register list (chs+0x610): each register
// is written with its value; "Timer" sleeps value x 100 ms; a value below -900 encodes a block
// of `count` following entries that is replayed when the first write is rejected, and the index
// to continue from. Ends with MonitorKeyOnOffB.
void CGlobals::MonitorEnterService()
{
	int nRtn;							// [ebp-0x44]
	int nLpt;						// [ebp-0x40]
	int par4;							// [ebp-0x34]
	int par3;							// [ebp-0x30]
	int par2;							// [ebp-0x28]
	int par1;							// [ebp-0x20]
	// UNSURE: par1..par4 / nRtn: the hasp() result words; the arithmetic on them after the
	// call is the original's (dead stores kept; obfuscation around the 0x8d96 check).

	nLpt = 0;
	hasp(2, 0xff, nLpt, HASP_PASS1, HASP_PASS2, &par1, &par2, &par3, &par4);
	nRtn = par4 - par3;
	par1 = par1 + 1;
	par2 = (par1 & 0xff) << 4;
	if (par2 == 0xeb)
		par3 = par4 * 100;
	if (nRtn != 0x8d96) {
		par3 = par4 * 0xff;
		g_bEcsLinkFailed = 1;
		AfxMessageBox("Check Configuration.");
		return;
	}

	CString strNameBuf;					// [ebp-0x14]  EH state 0
	int ii;								// [ebp-0x18]
	int loop;							// [ebp-0x2c]
	int nCnt;								// [ebp-0x24]
	int nFirst;							// [ebp-0x1c]
	int nCount;							// [ebp-0x38]
	int nName;							// [ebp-0x10]
	int nResult;						// [ebp-0x3c]

	ii = 0;
	g_bEcsLinkFailed = 0;
	do {
		if (g_chsBlock->enterService.nReg[ii] == 0)
			break;
		strNameBuf = g_pEcs->GetRegName(g_chsBlock->enterService.nReg[ii]);
		if (strNameBuf == "Timer") {
			loop = g_chsBlock->enterService.nValue[ii];
			for (nCnt = 0; nCnt < loop; nCnt++)
				Sleep(100);
		}
		if (g_chsBlock->enterService.nValue[ii] < -900) {
			nFirst = ii;
			nCount = (g_chsBlock->enterService.nValue[ii] + 900) / -10;
			// "/ -1" compiles to cdq; and edx,0; add; sar 0; neg.
			nName = (g_chsBlock->enterService.nValue[ii] + nCount * 10 + 900) / -1;
			nResult = g_pEcs->WriteReg(g_chsBlock->enterService.nReg[nFirst],
									   g_chsBlock->enterService.nValue[nFirst], 1);
			if (nResult == ECS_ERR_SYNTAX) {
				ii = nFirst;
				do {
					ii++;
					strNameBuf = g_pEcs->GetRegName(g_chsBlock->enterService.nReg[ii]);
					if (strNameBuf == "Timer") {
						loop = g_chsBlock->enterService.nValue[ii];
						for (nCnt = 0; nCnt < loop; nCnt++)
							Sleep(100);
					} else {
						nResult = g_pEcs->WriteReg(g_chsBlock->enterService.nReg[ii],
												   g_chsBlock->enterService.nValue[ii], 1);
					}
					nCount--;
				} while (nCount > 0);
				nResult = g_pEcs->WriteReg(g_chsBlock->enterService.nReg[nFirst],
										   g_chsBlock->enterService.nValue[nFirst], 1);
				if (nResult == ECS_ERR_SYNTAX)
					AfxMessageBox(" ECS syntax Error   NG! NG! NG! ");
			}
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox(" Can't connect the Monitor ! \n Check Bus line and condition! ");
				g_bEcsLinkFailed = 1;
				return;
			}
			g_bEcsLinkFailed = 0;
			ii = nName;
		} else {
			nResult = g_pEcs->WriteReg(g_chsBlock->enterService.nReg[ii],
									   g_chsBlock->enterService.nValue[ii], 1);
			if (nResult == ECS_ERR_SYNTAX)
				AfxMessageBox(" ECS syntax Error ");
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox(" Can't connect the Monitor ! \n Check Bus line and condition! ");
				g_bEcsLinkFailed = 1;
				return;
			}
			ii++;
		}
	} while (1);
	MonitorKeyOnOffB();
}

// Original: 0x43ded7 838
// MonitorKeyOnOffA, MonitorUmtOnOffA, then the exit-service register list (chs+0x63c), with the
// same Timer / block encoding as MonitorEnterService (no g_bEcsLinkFailed updates here).
void CGlobals::MonitorExitService()
{
	CString strName0;					// [ebp-0x14]  EH state 0
	int i;								// [ebp-0x18]
	int nWait0;							// [ebp-0x24]
	int k;								// [ebp-0x20]
	int nIn;							// [ebp-0x1c]
	int nMode;							// [ebp-0x28]
	int nNext0;							// [ebp-0x10]
	int nResult;						// [ebp-0x2c]

	i = 0;
	MonitorKeyOnOffA();
	MonitorUmtOnOffA();
	do {
		if (g_chsBlock->exitService.nReg[i] == 0)
			break;
		strName0 = g_pEcs->GetRegName(g_chsBlock->exitService.nReg[i]);
		if (strName0 == "Timer") {
			nWait0 = g_chsBlock->exitService.nValue[i];
			for (k = 0; k < nWait0; k++)
				Sleep(100);
		}
		if (g_chsBlock->exitService.nValue[i] < -900) {
			nIn = i;
			nMode = (g_chsBlock->exitService.nValue[i] + 900) / -10;
			nNext0 = (g_chsBlock->exitService.nValue[i] + nMode * 10 + 900) / -1;
			nResult = g_pEcs->WriteReg(g_chsBlock->exitService.nReg[nIn],
									   g_chsBlock->exitService.nValue[nIn], 1);
			if (nResult == ECS_ERR_SYNTAX) {
				i = nIn;
				do {
					i++;
					strName0 = g_pEcs->GetRegName(g_chsBlock->exitService.nReg[i]);
					if (strName0 == "Timer") {
						nWait0 = g_chsBlock->exitService.nValue[i];
						for (k = 0; k < nWait0; k++)
							Sleep(100);
					} else {
						nResult = g_pEcs->WriteReg(g_chsBlock->exitService.nReg[i],
												   g_chsBlock->exitService.nValue[i], 1);
					}
					nMode--;
				} while (nMode > 0);
				nResult = g_pEcs->WriteReg(g_chsBlock->exitService.nReg[nIn],
										   g_chsBlock->exitService.nValue[nIn], 1);
				if (nResult == ECS_ERR_SYNTAX)
					AfxMessageBox(" ECS syntax Error   NG! NG! NG! ");
			}
			// UNSURE (original behaviour): unlike MonitorEnterService, no ECS_ERR_LINK check here.
			i = nNext0;
		} else {
			nResult = g_pEcs->WriteReg(g_chsBlock->exitService.nReg[i],
									   g_chsBlock->exitService.nValue[i], 1);
			if (nResult == ECS_ERR_SYNTAX)
				AfxMessageBox(" ECS syntax Error ");
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox(" Bus is NG ! \n Check connection . ");
				return;
			}
			i++;
		}
	} while (1);
}

// Original: 0x43e21d 124
// Power register (items[50]): a name starting with '#' means active-low.
int CGlobals::MonitorPowerOn()
{
	int nResult;						// [ebp-0x4]

	if (*g_pEcs->GetRegName(g_chsItems[50]) == '#')
		nResult = g_pEcs->WriteReg(g_chsItems[50], 0, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[50], 1, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(POWER ON) ");
	return nResult;
}

// Original: 0x43e299 127
// UNSURE (original behaviour): for an active-low ('#') power register this writes 0 to the
// *next* register (items[50] + 1), otherwise 0 to the power register itself.
int CGlobals::MonitorPowerOff()
{
	int nResult;						// [ebp-0x4]

	if (*g_pEcs->GetRegName(g_chsItems[50]) == '#')
		nResult = g_pEcs->WriteReg(g_chsItems[50] + 1, 0, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[50], 0, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(POWER OFF) ");
	return nResult;
}

// Original: 0x43e318 138
// Key register (items[51]) off; a name starting with '!' means inverted.
void CGlobals::MonitorKeyOnOffA()
{
	int nResult;						// [ebp-0x4]

	if (g_chsItems[51] == 0)
		return;
	if (*g_pEcs->GetRegName(g_chsItems[51]) == '!')
		nResult = g_pEcs->WriteReg(g_chsItems[51], 0, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[51], 1, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(KEY ON/OFF) ");
}

// Original: 0x43e3a2 138
void CGlobals::MonitorKeyOnOffB()
{
	int nResult;						// [ebp-0x4]

	if (g_chsItems[51] == 0)
		return;
	if (*g_pEcs->GetRegName(g_chsItems[51]) == '!')
		nResult = g_pEcs->WriteReg(g_chsItems[51], 1, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[51], 0, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(KEY ON/OFF) ");
}

// Original: 0x43e42c 138
// UMT register (items[52]).
void CGlobals::MonitorUmtOnOffA()
{
	int nResult;						// [ebp-0x4]

	if (g_chsItems[52] == 0)
		return;
	if (*g_pEcs->GetRegName(g_chsItems[52]) == '!')
		nResult = g_pEcs->WriteReg(g_chsItems[52], 0, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[52], 1, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(UMT ON/OFF) ");
}

// Original: 0x43e4b6 138
void CGlobals::MonitorUmtOnOffB()
{
	int nResult;						// [ebp-0x4]

	if (g_chsItems[52] == 0)
		return;
	if (*g_pEcs->GetRegName(g_chsItems[52]) == '!')
		nResult = g_pEcs->WriteReg(g_chsItems[52], 1, 1);
	else
		nResult = g_pEcs->WriteReg(g_chsItems[52], 0, 1);
	if (nResult == 0)
		AfxMessageBox(" ECS Error(UMT ON/OFF) ");
}

// Original: 0x43e540 347
// .std sequence A (std+0x00): write each (register, value) pair up to a 0 register.
void CGlobals::RunStdSequenceA()
{
	CString strName0;					// [ebp-0x10]  EH state 0
	int i;								// [ebp-0x14]
	int nWait0;							// [ebp-0x1c]
	int k;								// [ebp-0x18]
	int nResult;						// [ebp-0x20]

	i = 0;
	do {
		if (g_stdBlock->seqA[i].nReg == 0)
			break;
		strName0 = g_pEcs->GetRegName(g_stdBlock->seqA[i].nReg);
		if (strName0 == "Timer") {
			nWait0 = g_stdBlock->seqA[i].nValue;
			for (k = 0; k < nWait0; k++)
				Sleep(100);
			i++;
		} else {
			nResult = g_pEcs->WriteReg(g_stdBlock->seqA[i].nReg, g_stdBlock->seqA[i].nValue, 1);
			if (nResult == ECS_ERR_SYNTAX)
				AfxMessageBox(" ECS syntax Error ");
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox(" Bus is NG ! \n Check connection . ");
				return;
			}
			i++;
		}
	} while (1);
}

// Original: 0x43e69b 350
// .std sequence B (std+0x50).
void CGlobals::RunStdSequenceB()
{
	CString strName0;					// [ebp-0x10]  EH state 0
	int i;								// [ebp-0x14]
	int nWait0;							// [ebp-0x1c]
	int k;								// [ebp-0x18]
	int nResult;						// [ebp-0x20]

	i = 0;
	do {
		if (g_stdBlock->seqB[i].nReg == 0)
			break;
		strName0 = g_pEcs->GetRegName(g_stdBlock->seqB[i].nReg);
		if (strName0 == "Timer") {
			nWait0 = g_stdBlock->seqB[i].nValue;
			for (k = 0; k < nWait0; k++)
				Sleep(100);
			i++;
		} else {
			nResult = g_pEcs->WriteReg(g_stdBlock->seqB[i].nReg, g_stdBlock->seqB[i].nValue, 1);
			if (nResult == ECS_ERR_SYNTAX)
				AfxMessageBox(" ECS syntax Error ");
			if (nResult == ECS_ERR_LINK) {
				AfxMessageBox(" Bus is NG ! \n Check connection . ");
				return;
			}
			i++;
		}
	} while (1);
}

// Original: 0x43e7f9 47
void CGlobals::ReloadCurrentModel()
{
	// frame temporaries: by-value CString argument copy pointer [ebp-0x4], copy-ctor result [ebp-0xc]
	g_pDoc->LoadModel(g_pDoc->m_strMdlFile);
}

// Original: 0x43e828 98
void CGlobals::SaveLastModelToRegistry()
{
	CWinApp* pApp;						// [ebp-0x4]

	g_pDoc->m_strMdlFile = g_strMdlFile;
	pApp = AfxGetApp();
	pApp->WriteProfileString("WINDAS", "PREV_KV", g_strModelName);
	pApp->WriteProfileString("WINDAS", "PREV_file", g_strMdlFile);
}

// Original: 0x43e88a 209
void CGlobals::LoadPrevModelFromRegistry()
{
	CWinApp* pApp;						// [ebp-0x10]
	// frame temporaries: GetProfileString results [ebp-0x14] (EH state 0) / [ebp-0x18] (state 1)
	// and their pointer copies [ebp-0x20..0x2c]

	pApp = AfxGetApp();
	g_strModelName = pApp->GetProfileString("WINDAS", "PREV_KV", NULL);
	g_strMdlFile = pApp->GetProfileString("WINDAS", "PREV_file", NULL);
	g_pDoc->m_strMdlFile = g_strMdlFile;
}

// Original: 0x43e95b 423
// Copies the model's current timing (mdl+0xfb8) into the SG timing record.
int CGlobals::SgLoadTimingFromModel()
{
	MDL_CURTIMING* pCur2;				// [ebp-0x14]
	SG_TIMING* pTiming;					// [ebp-0x10]
	// frame temporaries: return value [ebp-0x1c]

	pCur2 = &g_mdlBlock->cur;
	CSgCtrl sg;							// [ebp-0x18]  EH state 0
	pTiming = sg.SgGetTiming();
	pTiming->nModeNo = pCur2->nTimingNo;
	strcpy(pTiming->szSignal, pCur2->szName);
	strcpy(pTiming->szResolution, pCur2->szResolution);
	pTiming->fDotClock = pCur2->fValue[0];
	pTiming->fHFreq = pCur2->fValue[1];
	pTiming->fHTotal = pCur2->fValue[2];
	pTiming->fHBlank = pCur2->fValue[3];
	pTiming->fHFrontPorch = pCur2->fValue[4];
	pTiming->fHSync = pCur2->fValue[5];
	pTiming->fHBackPorch = pCur2->fValue[6];
	pTiming->fHActive = pCur2->fValue[7];
	pTiming->fVFreq = pCur2->fValue[8];
	pTiming->nVTotal = pCur2->nV[0];
	pTiming->nVBlank = pCur2->nV[1];
	pTiming->nVFrontPorch = pCur2->nV[2];
	pTiming->nVSync = pCur2->nV[3];
	pTiming->nVBackPorch = pCur2->nV[4];
	pTiming->nVActive = pCur2->nV[5];
	pTiming->nSyncOnGreen = pCur2->nV[6];
	pTiming->nSeparateSync = pCur2->nV[7];
	pTiming->nCompositeSync = pCur2->nV[8];
	pTiming->nHSyncNeg = pCur2->nV[9];
	pTiming->nVSyncNeg = pCur2->nV[10];
	pTiming->nInterlace = pCur2->nV[11];
	return 1;
}

// Original: 0x43eb10 46  CGlobals::`scalar deleting destructor' (compiler-generated COMDAT, no source)
