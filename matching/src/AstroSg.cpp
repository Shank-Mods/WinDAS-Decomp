// AstroSg.cpp : Astro / Sony VG pattern generators (SG types 0..3) through TRANSDLL.DLL
//
// Matching source, TU #1 (0x401000-0x40432f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use and the [ebp-x] comments
// say where each local must end up.
//
// This TU defines no globals: its .data contribution is only its string literals
// (0x459070-0x459433, right after the CRT initializer tables), one copy per use as VC6 /Od
// without /GF emits them. It has no .bss.
//
// Shared shape of every pattern function (each is noted once here):
//  - sign-on keys: colour keys (0x5e red, 0x5f green, 0x60 blue), pattern keys, 0x62 if inverted;
//    the colour switch lists its cases in the order 3, 0, 1, 2, 5, 4, 6 (jump-table targets).
//  - VG_Open -> VG_SetPtn<kind>(0, &params) -> VG_ExeBufRAM -> VG_SetPtnSignOn -> VG_Close.
//  - ORIGINAL BUG: the VG_SetPtn<kind> result is never checked; after an error the function
//    returns without VG_Close.
//  - every DLL result is reduced with `nRet & 0xff` into a char before the test.

#include "stdafx.h"
#include "AstroSg.h"
#include <math.h>

/////////////////////////////////////////////////////////////////////////////
// Astro SG

// Original: 0x401000 286  (called by SgApply with the SG timing block)
int AstroSg_SetTimingAndPattern(SG_TIMING* pTiming)
{
	CSgCtrl sgCtrl;						// [ebp-0x14]  EH state 0 (maxState 1)
	SG_PATTERN* pState;			// [ebp-0x10]
	int nRet;							// [ebp-0x18]
	// return-value temporaries [ebp-0x1c] (1), [ebp-0x20] (0); switch temporary [ebp-0x24]

	pState = sgCtrl.SgGetPatternState();
	if (g_jobState == 0) {
		nRet = AstroSg_SetTiming(pTiming);
		if (nRet != 0) {
			AfxMessageBox("ASTRO SG TIMING SETUP ERROR");
			return 1;
		}
	}
	switch (pState->nPattern) {
	case 0:
		AstroSg_PtnCrosshatch();
		break;
	case 1:
		AstroSg_PtnMeme();
		break;
	case 2:
		AstroSg_PtnGrayscale();
		break;
	case 3:
		AstroSg_PtnWhite();
		break;
	case 4:
		AstroSg_PtnUser1();
		break;
	case 5:
		AstroSg_PtnChecker();
		break;
	case 6:
		AstroSg_Ptn4x3Hatch();
		break;
	case 7:
		AstroSg_Ptn5x4Hatch();
		break;
	case 8:
		AstroSg_PtnSmallHatch();
		break;
	case 9:
		AstroSg_PtnGray30Ire();
		break;
	case 10:
		AstroSg_PtnBlack();
		break;
	case 11:
		AstroSg_Ptn6PctWhite();
		break;
	case 12:
		AstroSg_PtnColorBar();
		break;
	case 13:
		AstroSg_PtnWindow13();
		break;
	}
	return 0;
}

// Original: 0x401156 2171
// Uploads the timing as a 118-dword VG2 program and selects it. 0 = ok, 1 = error (shown).
// UNSURE: meaning of the program fields; times in 1/100 us, line counts in 1/10 line.
int AstroSg_SetTiming(SG_TIMING* pTiming)
{
	VG2_PROGRAM prog;					// [ebp-0x1d8]
	VG_PTN_SELECT sel;					// [ebp-0x238]  sel.d16 is never written (as in the original)
	int nRet;							// [ebp-0x1dc]
	char ercd;							// [ebp-0x1e0]
	// switch temporary [ebp-0x23c] (byte)

	prog.d0 = 0;
	prog.d1 = (int)(pTiming->fDotClock * 100.0f);
	prog.d2 = (int)(pTiming->fHTotal * 100.0f);
	prog.d3 = (int)(pTiming->fHActive * 100.0f);
	prog.d4 = (int)(pTiming->fHSync * 100.0f);
	prog.d5 = (int)(pTiming->fHBackPorch * 100.0f);
	prog.d6 = 0;
	prog.d7 = 0;
	if (pTiming->nInterlace == 0)
		prog.d8 = 0;
	else
		prog.d8 = 2;
	prog.d9 = 0;
	prog.d10 = 0;
	prog.d11 = pTiming->nVTotal * 10;
	prog.d12 = pTiming->nVSync * 10;
	prog.d13 = 0;
	prog.d14 = 0;
	prog.d15 = pTiming->nVBackPorch * 10;
	prog.d16 = pTiming->nVActive * 10;
	prog.d17 = 0;
	prog.d18 = 0;
	prog.d19 = 0;
	// sync block d20..d27; ORIGINAL BUG: left uninitialised when no sync flag is set
	if (pTiming->nSyncOnGreen == 1) {
		prog.d20 = 2;
		prog.d21 = 2;
		prog.d22 = 2;
		prog.d23 = 0;
		prog.d24 = 0;
		prog.d25 = 1;
		prog.d26 = 0;
		prog.d27 = 2;
	}
	if (pTiming->nSeparateSync == 1) {
		if (pTiming->nHSyncNeg == 0)
			prog.d20 = 1;
		else
			prog.d20 = 0;
		if (pTiming->nVSyncNeg == 0)
			prog.d21 = 1;
		else
			prog.d21 = 0;
		prog.d22 = 2;
		prog.d23 = 0;
		prog.d24 = 0;
		prog.d25 = 1;
		prog.d26 = 0;
		prog.d27 = 0;
	}
	if (pTiming->nCompositeSync == 1) {
		prog.d20 = 2;
		prog.d21 = 2;
		if (pTiming->nHSyncNeg == 0)
			prog.d22 = 1;
		else
			prog.d22 = 0;
		prog.d23 = 0;
		prog.d24 = 0;
		prog.d25 = 1;
		prog.d26 = 0;
		prog.d27 = 0;
	}
	prog.d28 = 0;
	prog.d29 = 0;
	prog.d30 = 0x46;
	prog.d31 = 0;
	prog.d32 = 0x1e;
	prog.d33 = 0xff;
	prog.d34 = 0xff;
	prog.d35 = 0xff;
	prog.d36 = 0;
	prog.d37 = 0;
	prog.d38 = 0;
	prog.d39 = 1;
	prog.d40 = 2;
	prog.d41 = 0x80;
	prog.d42 = 0x10;
	prog.d43 = 0x10;
	prog.d44 = 0x40;
	prog.d45 = 0x40;
	prog.d46 = 0x19;
	prog.d47 = 0x19;
	prog.d48 = 0;
	prog.d49 = 0;
	prog.d50 = 5;
	prog.d51 = 1;
	prog.d52 = 0;
	prog.d53 = 0x1f4;
	prog.d54 = 0x1f4;
	prog.d55 = 0xff;
	prog.d56 = 0xff;
	prog.d57 = 0xff;
	prog.d58 = 7;
	prog.d59 = 0;
	prog.d60 = 0;
	prog.d61 = 0;
	prog.d62 = 0;
	prog.d63 = 0x25;
	prog.d64 = 0;
	prog.d65 = 0x3f;
	prog.d66 = 0x3f;
	prog.d67 = 0;
	prog.d68 = 0;
	prog.d69 = 1;
	prog.d70 = 2;
	prog.d71 = 3;
	prog.d72 = 4;
	prog.d73 = 5;
	prog.d74 = 6;
	prog.d75 = 7;
	prog.d76 = 0;
	prog.d77 = 1;
	prog.d78 = 2;
	prog.d79 = 3;
	prog.d80 = 4;
	prog.d81 = 5;
	prog.d82 = 6;
	prog.d83 = 7;
	prog.d84 = 0;
	prog.d85 = 0;
	prog.d86 = 0x11;
	prog.d87 = 0x22;
	prog.d88 = 0x33;
	prog.d89 = 0x44;
	prog.d90 = 0x55;
	prog.d91 = 0x66;
	prog.d92 = 0x77;
	prog.d93 = 0x88;
	prog.d94 = 0x99;
	prog.d95 = 0xaa;
	prog.d96 = 0xbb;
	prog.d97 = 0xcc;
	prog.d98 = 0xdd;
	prog.d99 = 0xee;
	prog.d100 = 0xff;
	prog.d101 = 0;
	prog.d102 = 0;
	prog.d103 = 0;
	prog.d104 = 0;
	prog.d105 = 0;
	prog.d106 = 0;
	prog.d107 = 0;
	prog.d108 = 0;
	prog.d109 = 0;
	prog.d110 = 0;
	prog.d111 = 0;
	prog.d112 = 0;
	prog.d113 = 0;
	prog.d114 = 0;
	prog.d115 = 0;
	prog.d116 = 0;
	prog.d117 = 0;
	sel.d0 = 0;
	sel.d1 = 0;
	sel.d2 = 0;
	sel.d3 = 0;
	sel.d4 = 0;
	sel.d5 = 0;
	sel.d6 = 0;
	sel.d7 = 0;
	sel.d8 = 0;
	sel.d9 = 0;
	sel.d10 = 0;
	sel.d11 = 0;
	sel.d12 = 0;
	sel.d13 = 1;
	sel.d14 = 1;
	sel.d15 = 1;
	sel.d17 = 0;

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG COMMUNICATION ERROR");
		return 1;
	}
	nRet = VG2_SetProgram(0, &prog);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		// first try failed: select the device and try once more
		nRet = VG_SelectDevice(1, 0);
		ercd = nRet & 0xff;
		if (ercd != 0) {
			AfxMessageBox("ASTRO SG COMMUNICATION ERROR");
			return 1;					// ORIGINAL BUG: no VG_Close
		}
		nRet = VG2_SetProgram(0, &prog);
		ercd = nRet & 0xff;
		if (ercd != 0) {
			AfxMessageBox("ASTRO SG COMMUNICATION ERROR");
			VG_Close();
			return 1;
		}
	}
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG COMMUNICATION ERROR");
		return 1;						// ORIGINAL BUG: no VG_Close
	}
	nRet = VG2_SetExeProgram(&prog);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG COMMUNICATION ERROR");
		return 1;						// ORIGINAL BUG: no VG_Close
	}
	nRet = VG_SetPtnSelect(0, &sel);
	ercd = nRet & 0xff;
	// UNSURE: the dispatch is `case 0` first in code, then case 0xd0 falling into default; each
	// error branch re-tests ercd != 0, as in the original.
	switch (ercd) {
	case 0:
		break;
	case (char)0xd0:					// UNSURE: -0x30 = TRANSDLL "device error"
		if (ercd != 0) {
			AfxMessageBox("ASTRO SG  ERROR");
			VG_Close();
			return 1;
		}
	default:
		if (ercd != 0) {
			AfxMessageBox("ASTRO SG  ERROR");
			VG_Close();
			return 1;
		}
		break;
	}
	VG_Close();
	return 0;
}

// Original: 0x4019d1 621  (pattern 0: crosshatch 0x40 x 0x40)
void AstroSg_PtnCrosshatch()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_CROSSHATCH hatch0;			// [ebp-0x34]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x38]

	pState = sg.SgGetPatternState();
	hatch0.d0 = 0x40;
	hatch0.d1 = 0x40;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x51;
	nKeyNum++;
	byKeys[nKeyNum] = 0x55;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnCrossHatch(0, &hatch0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x401c5a 621  (pattern 3: character 0x7f; tu_map name kept)
void AstroSg_PtnWhite()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_CHARACTER chr1;			// [ebp-0x40]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x44]

	pState = sg.SgGetPatternState();
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x50;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}
	chr1.d0 = 1;
	chr1.d1 = 2;
	chr1.d2 = 0x7f;
	chr1.d3 = 0x0e;
	chr1.d4 = 0x10;

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_SetPtnCharacter(0, &chr1);		// result not even stored (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x401ee3 708  (pattern 2)
void AstroSg_PtnGrayscale()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x6c]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_GRAYSCALE grayscale;			// [ebp-0x64]
	int nRet;							// [ebp-0x68]
	char ercd;							// [ebp-0x70]
	// switch temporary [ebp-0x74]

	pState = sg.SgGetPatternState();
	grayscale.d0 = 0;
	grayscale.d1 = 0;
	grayscale.d2 = 0x11;
	grayscale.d3 = 0x22;
	grayscale.d4 = 0x33;
	grayscale.d5 = 0x44;
	grayscale.d6 = 0x55;
	grayscale.d7 = 0x66;
	grayscale.d8 = 0x77;
	grayscale.d9 = 0x88;
	grayscale.d10 = 0x99;
	grayscale.d11 = 0xaa;
	grayscale.d12 = 0xbb;
	grayscale.d13 = 0xcc;
	grayscale.d14 = 0xdd;
	grayscale.d15 = 0xee;
	grayscale.d16 = 0xff;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x58;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnGrayScale(0, &grayscale);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x4021c3 496  (pattern 10: colour/inverse keys only, no ExeBufRAM)
void AstroSg_PtnBlack()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x30]

	pState = sg.SgGetPatternState();
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x4023cf 659  (pattern 9)
void AstroSg_PtnGray30Ire()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x50]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_WINDOW win0;			// [ebp-0x48]
	int nRet;							// [ebp-0x4c]
	char ercd;							// [ebp-0x54]
	// switch temporary [ebp-0x58]

	pState = sg.SgGetPatternState();
	win0.d0 = 0;
	win0.d1 = 1000;
	win0.d2 = 1000;
	win0.d3 = 0x55;
	win0.d4 = 0x55;
	win0.d5 = 0x55;
	win0.d6 = 7;
	win0.d7 = 0;
	win0.d8 = 0;
	win0.d9 = 0;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x5a;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnWindow(0, &win0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x40267e 734  (pattern 13: IRE window, g_nSgIreBox % of the screen at g_nSgIreLevel %)
void AstroSg_PtnWindow13()
{
	int nKeyNum = 0;						// [ebp-0x24]
	int nIreLvl = 0xff;					// [ebp-0x28]
	int nSize = 100;					// [ebp-0x14]
	CSgCtrl sg;						// [ebp-0x58]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	VG_PTN_WINDOW win1;					// [ebp-0x50]
	BYTE byKeys[12];					// [ebp-0x20]
	int nRet;							// [ebp-0x54]
	char ercd;							// [ebp-0x5c]
	// temporaries: [ebp-0x60] (int copy of g_nSgIreBox for fild), switch [ebp-0x64]

	pState = sg.SgGetPatternState();
	nIreLvl = g_nSgIreLevel * 0xff / 100;
	nSize = (int)(sqrt((double)g_nSgIreBox) * 100.0);	// side in 0.1 % so that w*h = area %
	win1.d0 = 0;
	win1.d1 = nSize;
	win1.d2 = nSize;
	win1.d3 = nIreLvl;
	win1.d4 = nIreLvl;
	win1.d5 = nIreLvl;
	win1.d6 = 7;
	win1.d7 = 0;
	win1.d8 = 0;
	win1.d9 = 0;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x5a;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnWindow(0, &win1);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();
}

// Original: 0x402978 659  (pattern 11)
void AstroSg_Ptn6PctWhite()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x50]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_WINDOW win0;			// [ebp-0x48]
	int nRet;							// [ebp-0x4c]
	char ercd;							// [ebp-0x54]
	// switch temporary [ebp-0x58]

	pState = sg.SgGetPatternState();
	win0.d0 = 0;
	win0.d1 = 0xfa;
	win0.d2 = 0xfa;
	win0.d3 = 0xff;
	win0.d4 = 0xff;
	win0.d5 = 0xff;
	win0.d6 = 7;
	win0.d7 = 0;
	win0.d8 = 0;
	win0.d9 = 0;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x5a;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("SG COMMUNICATION ERROR");
		return;
	}
	nRet = VG_SetPtnWindow(0, &win0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x402c27 621  (pattern 5: character 0x80)
void AstroSg_PtnChecker()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_CHARACTER chr1;			// [ebp-0x40]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x44]

	pState = sg.SgGetPatternState();
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x50;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}
	chr1.d0 = 1;
	chr1.d1 = 2;
	chr1.d2 = 0x80;
	chr1.d3 = 0x10;
	chr1.d4 = 0x10;

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_SetPtnCharacter(0, &chr1);		// result not even stored (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x402eb0 621  (pattern 6)
void AstroSg_Ptn4x3Hatch()
{
	int nKeyNum = 0;						// [ebp-0x20]
	VG_PTN_CROSSHATCH hatch0 = { 0x30, 0x24 };	// [ebp-0x34]  initialised before sg is built
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x38]

	pState = sg.SgGetPatternState();
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x51;
	nKeyNum++;
	byKeys[nKeyNum] = 0x55;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnCrossHatch(0, &hatch0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x403139 621  (pattern 7)
void AstroSg_Ptn5x4Hatch()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_CROSSHATCH hatch0;			// [ebp-0x34]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x38]

	pState = sg.SgGetPatternState();
	hatch0.d0 = 0x3c;
	hatch0.d1 = 0x30;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x51;
	nKeyNum++;
	byKeys[nKeyNum] = 0x55;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnCrossHatch(0, &hatch0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x4033c2 621  (pattern 8)
void AstroSg_PtnSmallHatch()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_CROSSHATCH hatch0;			// [ebp-0x34]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x38]

	pState = sg.SgGetPatternState();
	hatch0.d0 = 0x10;
	hatch0.d1 = 0x10;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x51;
	nKeyNum++;
	byKeys[nKeyNum] = 0x55;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnCrossHatch(0, &hatch0);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x40364b 603  (pattern 4: dots 0x19 x 0x19)
void AstroSg_PtnUser1()
{
	int nKeyNum = 0;						// [ebp-0x28]
	CSgCtrl sg;						// [ebp-0x30]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x24]  sign-on keys
	VG_PTN_DOT dotPtn;			// [ebp-0x18]
	int nRet;							// [ebp-0x2c]
	char ercd;							// [ebp-0x34]
	// switch temporary [ebp-0x38]

	pState = sg.SgGetPatternState();
	dotPtn.d0 = 0x19;
	dotPtn.d1 = 0x19;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x52;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnDot(0, &dotPtn);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x4038c2 673  (pattern 12)
void AstroSg_PtnColorBar()
{
	int nKeyNum = 0;						// [ebp-0x20]
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byKeys[12];					// [ebp-0x1c]  sign-on keys
	VG_PTN_COLORBAR bar;			// [ebp-0x7c]
	int nRet;							// [ebp-0x24]
	char ercd;							// [ebp-0x2c]
	// switch temporary [ebp-0x80]

	pState = sg.SgGetPatternState();
	bar.d0 = 0;
	bar.d1 = 0x7d;
	bar.d2 = 0x7d;
	bar.d3 = 0;
	bar.d4 = 7;
	bar.d5 = 3;
	bar.d6 = 6;
	bar.d7 = 2;
	bar.d8 = 5;
	bar.d9 = 1;
	bar.d10 = 4;
	bar.d11 = 0;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x57;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnColorBar(0, &bar);		// result not checked (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();							// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x403b7f 322  (no callers, no pointer to it in the image: dead code)
// Sends one pattern-select record as select 0 and select 1, then ExeBufRAM.
void AstroSg_SelectProgram()
{
	VG_PTN_SELECT sel;					// [ebp-0x60]  sel.d16 is never written (as in the original)
	int nRet;							// [ebp-0x4]
	char ercd;							// [ebp-0x8]

	sel.d0 = 0;
	sel.d1 = 1;
	sel.d2 = 0;
	sel.d3 = 0;
	sel.d4 = 0;
	sel.d5 = 0;
	sel.d6 = 0;
	sel.d7 = 0;
	sel.d8 = 0;
	sel.d9 = 0;
	sel.d10 = 0;
	sel.d11 = 0;
	sel.d12 = 0;
	sel.d13 = 1;
	sel.d14 = 1;
	sel.d15 = 1;
	sel.d17 = 0;

	nRet = VG_Open();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSelect(0, &sel);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSelect(1, &sel);
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_ExeBufRAM();
	ercd = nRet & 0xff;
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();						// ORIGINAL BUG: the error returns above skip VG_Close
}

// Original: 0x403cc1 1612  (pattern 1: loads an 18-row glyph as user character 0xe0 and shows it)
// UNSURE: bitmap format (16 bytes per row, one nibble column per byte); only the bytes below are
// written, the rest of the 0x400-byte buffer is uninitialised stack (as in the original). Rows 0-2
// set 8 bytes, rows 3-17 set 7.
void AstroSg_PtnMeme()
{
	CSgCtrl sg;						// [ebp-0x28]  EH state 0
	SG_PATTERN* pState;			// [ebp-0x10]
	BYTE byMax[64][16];				// [ebp-0x440]
	int nRet;							// [ebp-0x24]
	int ercd;							// [ebp-0x2c]  UNSURE: int here (movsx into a dword), char elsewhere
	int nKeyNum;							// [ebp-0x20]
	BYTE byKeys[12];					// [ebp-0x1c]
	VG_PTN_CHARACTER chr1;				// [ebp-0x40]
	// switch temporary [ebp-0x444]

	pState = sg.SgGetPatternState();
	byMax[0][0] = 0;
	byMax[0][1] = 0;
	byMax[0][2] = 0;
	byMax[0][3] = 0;
	byMax[0][4] = 0;
	byMax[0][5] = 0;
	byMax[0][6] = 0;
	byMax[0][7] = 0;
	byMax[1][0] = 3;
	byMax[1][1] = 0x0f;
	byMax[1][2] = 1;
	byMax[1][3] = 0x0f;
	byMax[1][4] = 0;
	byMax[1][5] = 0;
	byMax[1][6] = 0;
	byMax[1][7] = 0;
	byMax[2][0] = 4;
	byMax[2][1] = 0;
	byMax[2][2] = 2;
	byMax[2][3] = 4;
	byMax[2][4] = 8;
	byMax[2][5] = 0;
	byMax[2][6] = 0;
	byMax[2][7] = 0;
	byMax[3][0] = 4;
	byMax[3][1] = 0;
	byMax[3][2] = 2;
	byMax[3][3] = 4;
	byMax[3][4] = 8;
	byMax[3][5] = 0;
	byMax[3][6] = 0;
	byMax[4][0] = 7;
	byMax[4][1] = 0x0f;
	byMax[4][2] = 2;
	byMax[4][3] = 4;
	byMax[4][4] = 8;
	byMax[4][5] = 0;
	byMax[4][6] = 0;
	byMax[5][0] = 4;
	byMax[5][1] = 0;
	byMax[5][2] = 2;
	byMax[5][3] = 4;
	byMax[5][4] = 8;
	byMax[5][5] = 0;
	byMax[5][6] = 0;
	byMax[6][0] = 4;
	byMax[6][1] = 0;
	byMax[6][2] = 2;
	byMax[6][3] = 4;
	byMax[6][4] = 8;
	byMax[6][5] = 0;
	byMax[6][6] = 0;
	byMax[7][0] = 3;
	byMax[7][1] = 0x0f;
	byMax[7][2] = 2;
	byMax[7][3] = 4;
	byMax[7][4] = 8;
	byMax[7][5] = 0;
	byMax[7][6] = 0;
	byMax[8][0] = 0;
	byMax[8][1] = 0;
	byMax[8][2] = 0;
	byMax[8][3] = 0;
	byMax[8][4] = 0;
	byMax[8][5] = 0;
	byMax[8][6] = 0;
	byMax[9][0] = 0;
	byMax[9][1] = 0;
	byMax[9][2] = 0;
	byMax[9][3] = 0;
	byMax[9][4] = 0;
	byMax[9][5] = 0;
	byMax[9][6] = 0;
	byMax[10][0] = 4;
	byMax[10][1] = 9;
	byMax[10][2] = 3;
	byMax[10][3] = 0x0f;
	byMax[10][4] = 0;
	byMax[10][5] = 0;
	byMax[10][6] = 0;
	byMax[11][0] = 4;
	byMax[11][1] = 9;
	byMax[11][2] = 0;
	byMax[11][3] = 0;
	byMax[11][4] = 8;
	byMax[11][5] = 0;
	byMax[11][6] = 0;
	byMax[12][0] = 4;
	byMax[12][1] = 9;
	byMax[12][2] = 0;
	byMax[12][3] = 0;
	byMax[12][4] = 8;
	byMax[12][5] = 0;
	byMax[12][6] = 0;
	byMax[13][0] = 4;
	byMax[13][1] = 9;
	byMax[13][2] = 3;
	byMax[13][3] = 0x0f;
	byMax[13][4] = 8;
	byMax[13][5] = 0;
	byMax[13][6] = 0;
	byMax[14][0] = 4;
	byMax[14][1] = 9;
	byMax[14][2] = 0;
	byMax[14][3] = 0;
	byMax[14][4] = 8;
	byMax[14][5] = 0;
	byMax[14][6] = 0;
	byMax[15][0] = 4;
	byMax[15][1] = 9;
	byMax[15][2] = 0;
	byMax[15][3] = 0;
	byMax[15][4] = 8;
	byMax[15][5] = 0;
	byMax[15][6] = 0;
	byMax[16][0] = 3;
	byMax[16][1] = 0x0e;
	byMax[16][2] = 3;
	byMax[16][3] = 0x0f;
	byMax[16][4] = 0;
	byMax[16][5] = 0;
	byMax[16][6] = 0;
	byMax[17][0] = 0;
	byMax[17][1] = 0;
	byMax[17][2] = 0;
	byMax[17][3] = 0;
	byMax[17][4] = 0;
	byMax[17][5] = 0;
	byMax[17][6] = 0;

	nRet = VG_Open();
	ercd = (char)(nRet & 0xff);
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetUserCharacter(0xe0, (BYTE*)byMax);
	ercd = (char)(nRet & 0xff);
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nKeyNum = 0;
	switch (pState->nColor) {
	case 3:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 0:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		break;
	case 1:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 2:
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 5:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		break;
	case 4:
		byKeys[nKeyNum] = 0x5e;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	case 6:
		byKeys[nKeyNum] = 0x5f;
		nKeyNum++;
		byKeys[nKeyNum] = 0x60;
		nKeyNum++;
		break;
	}
	byKeys[nKeyNum] = 0x50;
	nKeyNum++;
	if (pState->nInvert == 1) {
		byKeys[nKeyNum] = 0x62;
		nKeyNum++;
	}
	chr1.d0 = 1;
	chr1.d1 = 2;
	chr1.d2 = 0xe0;
	chr1.d3 = 0x12;
	chr1.d4 = 0x12;
	VG_SetPtnCharacter(0, &chr1);		// result not even stored (as in the original)
	nRet = VG_ExeBufRAM();
	ercd = (char)(nRet & 0xff);
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	nRet = VG_SetPtnSignOn(byKeys, nKeyNum);
	ercd = (char)(nRet & 0xff);
	if (ercd != 0) {
		AfxMessageBox("ASTRO SG  ERROR");
		return;
	}
	VG_Close();
}
