// Service.h : interface of the CGlobals class and the program globals of Service.cpp
//
// Matching source for TU #43 (tu_map.md: 0x43d7c0-0x43eb3f, file name a guess).
// Layout: layouts/app.h L_CGlobals (size 8). vtable 0x451ff8: slot 0 = scalar deleting dtor
// (0x43eb10, COMDAT). CGlobals is a stack helper; its members read/write the program globals and
// run the enter/exit-service and .std register sequences. Every method is __thiscall
// (prototypes.csv), so all are members, including the ones names.tsv lists as free functions.
// UNSURE: type, member and function names are ours.
// Integration (integration.md section 5): this is the one header for CGlobals and for every program
// global defined in Service.cpp, including the .bss block 0x46056c-0x4605d4 (group B) that was
// declared extern in several dialog headers before. The former stand-ins (UiShared.h's CGlobals,
// ProcStepDlg.h's CGlobals subset, SgPrcShared.h's externs) are gone.

#if !defined(AFX_SERVICE_H__WINDAS__INCLUDED_)
#define AFX_SERVICE_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Ecs.h"			// CEcsMonitor
#include "StdData.h"		// CStdData, STD_DATA
#include "ChsData.h"		// CChsData, CHS_DATA
#include "MdlData.h"		// CMdlData, MDL_DATA

/////////////////////////////////////////////////////////////////////////////
// Aladdin HASP API (library linked after the user objects, 0x44674b; __cdecl, 9 arguments)
// UNSURE: names; the call is the standard hasp(service, seed, lptnum, pass1, pass2, &p1..&p4).

extern "C" void hasp(int nService, int nSeed, int nLptNum, int nPass1, int nPass2,
					 int* pPar1, int* pPar2, int* pPar3, int* pPar4);

/////////////////////////////////////////////////////////////////////////////
// CGlobals

class CGlobals
{
// Construction
public:
	CGlobals();

// Operations
public:
	void SetEcs(CEcsMonitor* pEcs);
	void SetChsIndex(int nIndex);
	void SetStd(CStdData* pStd);
	void SetChs(CChsData* pChs);			// names.tsv: SetChassisGlobals
	void SetMdl(CMdlData* pMdl);
	CEcsMonitor* GetEcs();
	int GetChsIndex();
	CStdData* GetStd();
	CChsData* GetChs();
	CMdlData* GetMdl();
	void SetState(int nState);
	int GetState();
	void MonitorEnterService();
	void MonitorExitService();
	int MonitorPowerOn();
	int MonitorPowerOff();
	void MonitorKeyOnOffA();
	void MonitorKeyOnOffB();
	void MonitorUmtOnOffA();
	void MonitorUmtOnOffB();
	void RunStdSequenceA();
	void RunStdSequenceB();
	void ReloadCurrentModel();
	void SaveLastModelToRegistry();
	void LoadPrevModelFromRegistry();
	int SgLoadTimingFromModel();

// Implementation
public:
	virtual ~CGlobals();		// vtable slot 0 (0x43eb10 = ??_G, emitted as a COMDAT)

protected:
	/*0x004*/ int m_nState;
};

/////////////////////////////////////////////////////////////////////////////
// Globals defined in Service.cpp (layouts/globals.h, data_map.csv), highest address first, which
// is their definition order in Service.cpp (VC6 emits a TU's .bss in reverse definition order).

extern short		g_bEcsLinkFailed;		// 0x460698
extern short		g_bDebug;				// 0x460696  About-box "Deb" switch
extern short		g_bExpert;				// 0x460694
extern CEcsMonitor*	g_pEcs;					// 0x460690
extern int			g_chsIndex;				// 0x46068c
extern CStdData*	g_pStd;					// 0x460688
extern CChsData*	g_pChs;					// 0x460684
extern CMdlData*	g_pMdl;					// 0x460680
extern MDL_DATA*	g_mdlBlock;				// 0x46067c
extern MDL_TIMING*	g_mdlTimings;			// 0x460678
extern CHS_DATA*	g_chsBlock;				// 0x460674
extern CHS_TIMING*	g_chsTiming;			// 0x460670  &chs->timing; nHandle[i] = slider register i
extern short*		g_chsItems;				// 0x46066c  = &chs->items, indexed as short[] (register codes)
extern short*		g_chsThunkRegs;			// 0x460668  &chs->nThunkReg[0] (CContSgPatternDlg)
extern CHS_FAILURE*	g_chsFailure;			// 0x460664  = chs->failure
extern STD_DATA*	g_stdBlock;				// 0x460660
extern CString		g_strModelName;			// 0x46065c
extern CString		g_strMdlFile;			// 0x460658
extern CString		g_strPrcPath;			// 0x460654
extern CString		g_strPrcDir;			// 0x460650
// 0x4605d8: the "*" marks CFactPresetDlg shows beside the timings already selected. Its static
// ctor/dtor ($E 0x43d8bc..) are in Service.cpp. UNSURE: name (data_map.csv: g_regNameStrings,
// layouts/globals.h: g_factPresetMarks; one name now, the one of its only user).
extern CString		g_factPresetMarks[30];	// 0x4605d8

// Group B of integration.md section 4 (.bss 0x46056c-0x4605d4). Owner: Service.cpp (likely: it is
// the "program globals" TU and the block continues Service's .bss downwards without a gap).
// UNSURE: SaveDataDlg.cpp (TU #42, defined before g_szSaveDataDir) is the alternative owner; no
// alignment gap separates the two TUs here. Types from the accesses (movsx word = short, dword =
// int / pointer).
extern int			g_bModified;			// 0x4605d4  a register was written since the last Save/Restore
extern int			g_nCurTiming;			// 0x4605d0  selected timing (CFactPresetDlg, CControlSgDlg)
extern int			g_nPresetSel;			// 0x4605cc  UNSURE: meaning (CFactPresetDlg)
extern short		g_curItem;				// 0x4605c8  selected field 0..7, -1 = none
extern short		g_nNewValue;			// 0x4605c6
// 0x4605c4 / 0x4605b4 / 0x4605a4: CStepDlg called these g_nKeyDelta / g_nSliderMax / g_nSliderMin.
extern short		g_nStep;				// 0x4605c4  StepValue request: +-1, +-20, 32000 (max), -32000 (min)
extern short		g_nRegMax[8];			// 0x4605b4  GetRegMax of the 8 slider registers
extern short		g_nRegMin[8];			// 0x4605a4  GetRegMin of the 8 slider registers
extern short		g_nSliderPos[8];		// 0x460594
extern short		g_focusState;			// 0x460592  0 field, 1 field (letter key), 8 Save, 9 Restore, 10 OK
extern short		g_bShiftDown;			// 0x460590  VK_SHIFT held (PreTranslateMessage)
extern short		g_bProcOpen;			// 0x46058e  (data_map: gUnrelatedStateFlag) 1 while CStepDlg exists
extern short		g_nProcMode;			// 0x46058c  1 = Procedure, 2 = Touch up, 3 = DCnv (CMainFrame)
// HASP check words. They were defined in WINDASDoc.cpp / MainFrm.cpp / WINDASView.cpp, but they lie
// in this block, far from those TUs' own .bss (integration.md 3.3). UNSURE: names.
extern short		g_nHaspViewCheck;		// 0x46058a  (CWINDASView)
extern short		g_nHaspFrameCheck;		// 0x460588  (CMainFrame)
extern short		g_nHaspDocCheck;		// 0x460586  (CWINDASDoc)
extern short		g_nHaspKeyCheck;		// 0x460584  (layouts/globals.h gKeyCheckResult)
// Dialog brushes: `new CBrush` in the dialog ctors, `delete` in their dtors, returned from
// OnCtlColor through CGdiObject::GetSafeHandle. UNSURE: names (data_map calls 0x460580 / 0x460574
// g_brush1 / g_brush2, HBRUSH, a guess).
extern CBrush*		g_pBrush580;			// 0x460580  RGB(0xdc,0xc8,0xdc) CTLCOLOR_DLG
extern CBrush*		g_pBrush57c;			// 0x46057c  RGB(0xf0,0xb4,0xdc) button brush
extern CBrush*		g_pBrush578;			// 0x460578  RGB(0xf0,0xb4,0xdc)
extern CBrush*		g_pBrush574;			// 0x460574  RGB(0xf0,0xb4,0xdc)
extern CBrush*		g_pBrush570;			// 0x460570  RGB(0xff,0xff,0xb4) CTLCOLOR_LISTBOX
extern CBrush*		g_pBrush56c;			// 0x46056c  RGB(0xc8,0xff,0xff) CTLCOLOR_STATIC

#endif // !defined(AFX_SERVICE_H__WINDAS__INCLUDED_)
