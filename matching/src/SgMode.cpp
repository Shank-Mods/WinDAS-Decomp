// SgMode.cpp : implementation of the CSgModeGuard class
//
// Matching source, TU #45 (0x43f670-0x43f9ef). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
//
// g_savedTimingName (0x45f8f8, char[16]) is NOT defined here: it sits in the .data/.bss block of a
// TU between #7 and #15 (before EcsFormat's g_bEcsLogging 0x45f918). Integration: defined in
// ControlSgDlg.cpp (TU #8, UNSURE), declared in ControlSgDlg.h.

#include "stdafx.h"
#include "Service.h"			// g_mdlBlock (MDL_DATA*), g_pEcs (was SgPrcShared.h)
#include "ControlSgDlg.h"		// g_savedTimingName
#include "SgMode.h"

/////////////////////////////////////////////////////////////////////////////
// CSgModeGuard

// Original: 0x43f670 23
CSgModeGuard::CSgModeGuard()
{
}

// Original: 0x43f687 20
CSgModeGuard::~CSgModeGuard()
{
}

// Original: 0x43f69b 389
void CSgModeGuard::EnterSgMode(short nMode)
{
	int nRet;							// [ebp-0x4]
	short i;							// [ebp-0x8]
	short nSelBuf;							// [ebp-0xc]  uninitialised when nMode is not 0/1 (as in the original)
	// this [ebp-0x10]; switch temporaries [ebp-0x14] (nMode), [ebp-0x18] (nSel)

	switch (nMode) {
	case 0:
		nSelBuf = g_mdlBlock->nSpA[0][1];
		break;
	case 1:
		nSelBuf = g_mdlBlock->nSpA[0][2];
		break;
	}

	if (nSelBuf == 0) {
		if (g_mdlBlock->nSpB[nMode][0] != 0) {
			for (i = 0; i < 5; i++) {
				if (g_mdlBlock->nSpB[nMode][i] == 0)
					break;
				nRet = g_pEcs->WriteReg(g_mdlBlock->nSpB[nMode][i], g_mdlBlock->nSpB[nMode][i + 5], 1);
				if (nRet == ECS_ERR_FORMAT)
					AfxMessageBox(" ECS syntax Error   NG! NG! NG! ");
				if (nRet == ECS_ERR_COMM)
					AfxMessageBox(" Can't connect the Monitor ! \n Check Bus line and condition! ");
			}
		}
	} else {
		switch (nSelBuf) {
		case 7:
			// PRE timing 7 is blocked while the SG mode is on; its name is saved and replaced.
			strcpy(g_savedTimingName, g_mdlBlock->pre[nSelBuf - 1].szName);
			strcpy(g_mdlBlock->pre[nSelBuf - 1].szName, "Can not use");
			break;
		}
	}
}

// Original: 0x43f820 355
void CSgModeGuard::ExitSgMode(short nMode)
{
	int nRet;							// [ebp-0x4]
	short i;							// [ebp-0x8]
	short nSelBuf;							// [ebp-0xc]
	// this [ebp-0x10]; switch temporaries [ebp-0x14] (nMode), [ebp-0x18] (nSel)

	switch (nMode) {
	case 0:
		nSelBuf = g_mdlBlock->nSpA[0][1];
		break;
	case 1:
		nSelBuf = g_mdlBlock->nSpA[0][2];
		break;
	}

	if (nSelBuf == 0) {
		if (g_mdlBlock->nSpC[nMode][0] != 0) {
			for (i = 0; i < 5; i++) {
				if (g_mdlBlock->nSpC[nMode][i] == 0)
					break;
				nRet = g_pEcs->WriteReg(g_mdlBlock->nSpC[nMode][i], g_mdlBlock->nSpC[nMode][i + 5], 1);
				if (nRet == ECS_ERR_FORMAT)
					AfxMessageBox(" ECS syntax Error   NG! NG! NG! ");
				if (nRet == ECS_ERR_COMM)
					AfxMessageBox(" Can't connect the Monitor ! \n Check Bus line and condition! ");
			}
		}
	} else {
		switch (nSelBuf) {
		case 7:
			strcpy(g_mdlBlock->pre[nSelBuf - 1].szName, g_savedTimingName);
			break;
		}
	}
}

// Original: 0x43f983 46  (no callers; NAMES.md "_StaticCtor_15Objects", but it is a thiscall member)
void CSgModeGuard::EmptyLoop15(int nUnused)
{
	short i;							// [ebp-0x4]
	// this [ebp-0x8]

	// UNSURE: an empty loop in the original; whatever its body was, /Od kept only the counter.
	for (i = 0; i < 15; i++) {
	}
}

// Original: 0x43f9c0 46 CSgModeGuard::`scalar deleting destructor' (COMDAT, compiler-generated)
