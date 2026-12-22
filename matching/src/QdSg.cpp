// QdSg.cpp : Quantum Data pattern generator back end (QDMGEN32 port_command strings)
//
// Matching source, TU #40 (0x438930-0x439d4f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// Every string literal is a separate .data string in the original (no /Gf pooling): the repeated
// "%s%d", "IMGB", "IMGE", "FMTU", ... each have their own address, in use order (0x45cee8..0x45dd24).

#include "stdafx.h"
#include <math.h>
#include "Service.h"			// g_mdlBlock, g_pEcs (was SgPrcShared.h)
#include "QdSg.h"

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// Only QdSg.cpp reads or writes these (data_map.csv: every reference is in this TU).
// UNSURE: names. Definition order = reverse address order (integration.md 3.3: VC6 emits a TU's
// .bss in reverse definition order; it was ascending before the integration). UNSURE: order.
// Integration: g_qdLevel (0x4606a0) and g_qdArea (0x4606a8) lie in SgCtrl.cpp's .bss (8-aligned
// block after Service.cpp) and are defined there now (SgCtrl.h); 0x460548.. belongs to SaveDataDlg.

short	g_qdHRes;						// 0x460546  active pixels
short	g_qdVRes;						// 0x460544  active lines
float	g_qdBoxSize;					// 0x460540  sqrt(area) / 10
float	g_qdBoxOffset;					// 0x46053c  (10 - sqrt(area)) / 20
short	g_qdBoxH;						// 0x46053a  box height
short	g_qdBoxY;						// 0x460538  box y
short	g_qdBoxW;						// 0x460536  box width
short	g_qdBoxX;						// 0x460534  FREE_IRE box x

/////////////////////////////////////////////////////////////////////////////

// Original: 0x438930 66  (no callers)
void QdSg_TestImageStub()
{
	char szReply[52];					// [ebp-0x34]

	port_command("IMGL FLAT", szReply);
	port_command("FMTL VGA_m3", szReply);
	port_command("IMGU", szReply);
	port_command("OUTG 1", szReply);
}

// Original: 0x438972 558
int QdSg_SetTimingAndPattern(SG_TIMING* pTiming)
{
	CSgCtrl sg1;							// [ebp-0xa0]  EH state 0 (FuncInfo 0x4569a8, maxState 1)
	SG_PATTERN* pState;			// [ebp-0x10]
	char szCmd2[80];						// [ebp-0x98]
	char szReply[52];					// [ebp-0x44]
	WORD wPix[4];						// [ebp-0xa8]
	WORD* pPixNo;							// [ebp-0x48]
	int nStatus;						// [ebp-0x9c]
	// return-value temporaries [ebp-0xac] (nStatus), [ebp-0xb0] (1)

	pState = sg1.SgGetPatternState();
	if (g_jobState == 0) {
		strcpy(szCmd2, "OUTG 0");
		port_command(szCmd2, szReply);
	}
	pPixNo = wPix;
	QdSg_TimingToPixels(pTiming, pPixNo);
	g_qdHRes = pPixNo[0];
	g_qdVRes = pTiming->nVActive;
	QdSg_SetPattern();
	if (g_jobState == 0 || (g_jobState == 1 && g_jobColorState == 0))
		QdSg_SetTiming(pTiming);
	if (pState->nPattern != 13)
		port_command("AVSC 1.0 1.0 1.0", szReply);
	QdSg_SetInvert();
	if (g_jobState == 0) {
		strcpy(szCmd2, "OUTG 1");
		port_command(szCmd2, szReply);
		Sleep(500);
	}
	strcpy(szCmd2, "FMTG?");
	port_command(szCmd2, szReply);
	nStatus = atoi(szReply);
	if (nStatus != 0)
		return nStatus;				// generator error code (0x82b = H total not even)
	if (g_jobState == 0 || (g_jobState == 1 && g_jobColorState == 0) || pState->nPattern == 13) {
		strcpy(szCmd2, "ALLU ");
		port_command(szCmd2, szReply);
		Sleep(400);
	} else {
		strcpy(szCmd2, "IMGU ");
		port_command(szCmd2, szReply);
	}
	return 1;
}

// Original: 0x438ba0 1705
void QdSg_SetTiming(SG_TIMING* pTiming)
{
	CSgCtrl sg;							// [ebp-0x9c]  EH state 0 (FuncInfo 0x4569d0, maxState 1)
	SG_PATTERN* pState;			// [ebp-0x10]
	char szCmd2[80];						// [ebp-0x98]
	char szReply[52];					// [ebp-0x44]
	WORD wPix[4];						// [ebp-0xa4]
	WORD* pPixNo;							// [ebp-0x48]
	// temporaries: [ebp-0xa8] / [ebp-0xac] (values of the two ?: expressions), [ebp-0xb0] (switch)

	pState = sg.SgGetPatternState();
	// ORIGINAL BUG (likely, kept): the polarity flags are flipped in the caller's timing block itself.
	// UNSURE: written as ?: with assignments in both arms: the asm stores the member in each arm
	// and then the (unused) value of the whole expression to a temporary.
	pTiming->nHSyncNeg ? (pTiming->nHSyncNeg = 0) : (pTiming->nHSyncNeg = 1);
	pTiming->nVSyncNeg ? (pTiming->nVSyncNeg = 0) : (pTiming->nVSyncNeg = 1);
	pPixNo = wPix;
	QdSg_TimingToPixels(pTiming, pPixNo);

	sprintf(szCmd2, "FMTN Mode%d", pTiming->nModeNo + 1);
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "FMTB");
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%6.0f", "HRAT ", pTiming->fHFreq);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "HRES ", pPixNo[0]);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "HTOT ", pPixNo[1]);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "HSPD ", pPixNo[2]);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "HSPW ", pPixNo[3]);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "HSPP ", pTiming->nHSyncNeg);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "VRES ", pTiming->nVActive);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "VTOT ", pTiming->nVTotal);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "VSPD ", pTiming->nVFrontPorch);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "VSPW ", pTiming->nVSync);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "VSPP ", pTiming->nVSyncNeg);
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "%s%d", "SCAN ", pTiming->nInterlace + 1);
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "AVST 2");
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "ASCT 2");
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "DSCT 2");
	port_command(szCmd2, szReply);

	if (pTiming->nSyncOnGreen) {
		if (pTiming->nSeparateSync)
			strcpy(szCmd2, "SSST 5");
		else
			strcpy(szCmd2, "SSST 3");
		port_command(szCmd2, szReply);
	} else if (pTiming->nSeparateSync) {
		strcpy(szCmd2, "SSST 1");
		port_command(szCmd2, szReply);
	} else if (pTiming->nCompositeSync) {
		strcpy(szCmd2, "SSST 2");
		port_command(szCmd2, szReply);
		strcpy(szCmd2, "HSPP 0");
		port_command(szCmd2, szReply);
		strcpy(szCmd2, "VSPP 1");
		port_command(szCmd2, szReply);
	} else {
		strcpy(szCmd2, "SSST 1");
		port_command(szCmd2, szReply);
		strcpy(szCmd2, "HSPP 1");
		port_command(szCmd2, szReply);
		strcpy(szCmd2, "VSPP 1");
		port_command(szCmd2, szReply);
	}

	// Case order = code order in the original (jump table 0x439249).
	switch (pState->nColor) {
	case 0:
		strcpy(szCmd2, "XVSG 1,0,0");
		break;
	case 1:
		strcpy(szCmd2, "XVSG 0,1,0");
		break;
	case 2:
		strcpy(szCmd2, "XVSG 0,0,1");
		break;
	case 5:
		strcpy(szCmd2, "XVSG 1,1,0");
		break;
	case 6:
		strcpy(szCmd2, "XVSG 0,1,1");
		break;
	case 4:
		strcpy(szCmd2, "XVSG 1,0,1");
		break;
	case 3:
		strcpy(szCmd2, "XVSG 1,1,1");
		break;
	}
	// ORIGINAL BUG (kept): for any other colour the previous command is sent again.
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "FMTE");
	port_command(szCmd2, szReply);
	strcpy(szCmd2, "FMTS");
	port_command(szCmd2, szReply);
	sprintf(szCmd2, "FMTL Mode%d", pTiming->nModeNo + 1);
	port_command(szCmd2, szReply);
}

// Original: 0x439265 451
void QdSg_SetPattern()
{
	CSgCtrl sg;							// [ebp-0x48]  EH state 0 (FuncInfo 0x4569f8, maxState 1)
	SG_PATTERN* pState;			// [ebp-0x10]
	char szReply[52];					// [ebp-0x44]
	// switch temporary [ebp-0x4c]

	pState = sg.SgGetPatternState();
	// Case order = code order in the original (jump table 0x439428).
	switch (pState->nPattern) {
	case 1:
		port_command("IMGL MEMEPlus", szReply);
		break;
	case 2:
		port_command("IMGL GRAYBAR", szReply);
		break;
	case 3:
		port_command("IMGL FLAT", szReply);
		break;
	case 5:
		port_command("IMGL Check_11", szReply);
		break;
	case 6:
		if (g_dQdVersion > 2.982)
			port_command("IMGL hatch4x3", szReply);
		else
			port_command("IMGL Linearty", szReply);
		break;
	case 0:
	case 7:
		if (g_dQdVersion > 2.982)
			port_command("IMGL hatch5x4", szReply);
		else
			port_command("IMGL Linearty", szReply);
		break;
	case 8:
		if (g_dQdVersion > 2.982)
			port_command("IMGL hatch24s", szReply);
		else
			port_command("IMGL Linearty", szReply);
		break;
	case 9:
		port_command("IMGL FLATGRAY", szReply);
		break;
	case 13:
		QdSg_FreeIre();
		port_command("IMGL FREE_IRE", szReply);
		break;
	case 10:
		port_command("IMGL RASTER", szReply);
		break;
	case 11:
		// White window: overwrites the IRE globals that pattern 13 uses.
		g_nSgIreBox = 6;
		g_nSgIreLevel = 100;
		QdSg_FreeIre();
		port_command("IMGL FREE_IRE", szReply);
		break;
	case 4:
	case 12:
		port_command("IMGL SMPTE133", szReply);
		break;
	}
}

// Original: 0x439460 121
void QdSg_SetInvert()
{
	CSgCtrl sg;							// [ebp-0x48]  EH state 0 (FuncInfo 0x456a20, maxState 1)
	SG_PATTERN* pState;			// [ebp-0x10]
	char szReply[52];					// [ebp-0x44]

	pState = sg.SgGetPatternState();
	if (pState->nInvert == 0)
		port_command("IVER 0", szReply);
	else
		port_command("IVER 1", szReply);
}

// Original: 0x4394d9 134
void QdSg_TimingToPixels(SG_TIMING* pTiming, WORD* pPix)
{
	float fPixel;						// [ebp-0x4]  pixel time, us

	fPixel = 1.0 / pTiming->fDotClock;
	pPix[1] = RoundHalfUp(pTiming->fHTotal / fPixel);
	pPix[0] = RoundHalfUp(pTiming->fHActive / fPixel);
	pPix[2] = RoundHalfUp(pTiming->fHFrontPorch / fPixel);
	pPix[3] = RoundHalfUp(pTiming->fHSync / fPixel);
}

// Original: 0x43955f 69
int RoundHalfUp(float fValue)
{
	int nRet;							// [ebp-0x4]

	if (fValue < 0.5 && fValue >= 0.0f)
		nRet = 0;
	else
		nRet = (int)(fValue + 0.5);
	return nRet;
}

// Original: 0x4395a4 490
void QdSg_FreeIre()
{
	char szSrc[52];					// [ebp-0x68]
	char szRect[52];					// [ebp-0x34]
	char szAvscCnt[52];					// [ebp-0x9c]
	// int temporaries for fild: [ebp-0xa0], [ebp-0xa4], [ebp-0xb0]..[ebp-0xbc];
	// float temporaries of the two (float) casts: [ebp-0xa8], [ebp-0xac]

	g_qdArea = g_nSgIreBox;
	g_qdLevel = g_nSgIreLevel / 100.0f;
	// UNSURE: cast placement. The original stores the double result of 10.0 - sqrt() to a float
	// temporary (fst) and then divides by the float constant 20.0f.
	g_qdBoxOffset = (float)(10.0 - sqrt(g_qdArea)) / 20.0f;
	g_qdBoxSize = (float)sqrt(g_qdArea) / 10.0f;
	g_qdBoxW = (short)(g_qdHRes * g_qdBoxSize);
	g_qdBoxH = (short)(g_qdVRes * g_qdBoxSize);
	g_qdBoxX = (short)(g_qdHRes * g_qdBoxOffset);
	g_qdBoxY = (short)(g_qdVRes * g_qdBoxOffset);

	port_command("IMGN", szSrc);
	port_command("IMGB", szSrc);
	sprintf(szRect, "RECT White %4d %4d %4d %4d GrayPat100", g_qdBoxW, g_qdBoxH, g_qdBoxX, g_qdBoxY);
	port_command(szRect, szSrc);
	sprintf(szAvscCnt, "AVSC %1.3f %1.3f %1.3f", g_qdLevel, g_qdLevel, g_qdLevel);
	port_command(szAvscCnt, szSrc);
	port_command("IMGE", szSrc);
	port_command("IMGA FREE_IRE", szSrc);
}

// Original: 0x43978e 122  (no callers)
void QdSg_TestImage2()
{
	char szReply[52];					// [ebp-0x34]

	port_command("IMGN xhatch", szReply);
	port_command("IMGB", szReply);
	port_command("FMTL vga_m3", szReply);
	port_command("FMTU", szReply);
	port_command("HATO White 20 16", szReply);
	port_command("OVAL White 480 480 80 0 GrayPat0", szReply);
	port_command("IMGE", szReply);
	port_command("IMGA xhatch", szReply);
}

// Original: 0x439808 332  (no callers)
void QdSg_Image4x3Linearity()
{
	char szReply[52];					// [ebp-0x34]

	port_command("FMTL vga_m3", szReply);
	port_command("FMTU", szReply);
	port_command("IMGN 4x3hatch", szReply);
	port_command("IMGB", szReply);
	port_command("RECT White 41 480 40 0 GrayPat0", szReply);
	port_command("RECT White 41 480 120 0 GrayPat0", szReply);
	port_command("RECT White 41 480 200 0 GrayPat0", szReply);
	port_command("RECT White 41 480 280 0 GrayPat0", szReply);
	port_command("RECT White 41 480 360 0 GrayPat0", szReply);
	port_command("RECT White 41 480 440 0 GrayPat0", szReply);
	port_command("RECT White 41 480 520 0 GrayPat0", szReply);
	port_command("RECT White 41 480 600 0 GrayPat0", szReply);
	port_command("RECT White 640 41 0 40 GrayPat0", szReply);
	port_command("RECT White 640 41 0 120 GrayPat0", szReply);
	port_command("RECT White 640 41 0 200 GrayPat0", szReply);
	port_command("RECT White 640 41 0 280 GrayPat0", szReply);
	port_command("RECT White 640 41 0 360 GrayPat0", szReply);
	port_command("RECT White 640 41 0 440 GrayPat0", szReply);
	port_command("RECT White 640 480 0 0 GrayPat0", szReply);
	port_command("OVAL White 480 480 80 0 GrayPat0", szReply);
	port_command("OVAL White 320 320 160 80 GrayPat0", szReply);
	port_command("IMGE", szReply);
	port_command("IMGA 4x3hatch", szReply);
}

// Original: 0x439954 388  (no callers)
void QdSg_Image5x4Linearity()
{
	char szReply[52];					// [ebp-0x34]

	port_command("FMTL vga_m3", szReply);
	port_command("FMTU", szReply);
	port_command("IMGN 5x4hatch", szReply);
	port_command("IMGB", szReply);
	port_command("RECT White 33 480 32 0 GrayPat0", szReply);
	port_command("RECT White 33 480 96 0 GrayPat0", szReply);
	port_command("RECT White 33 480 160 0 GrayPat0", szReply);
	port_command("RECT White 33 480 224 0 GrayPat0", szReply);
	port_command("RECT White 33 480 288 0 GrayPat0", szReply);
	port_command("RECT White 33 480 352 0 GrayPat0", szReply);
	port_command("RECT White 33 480 416 0 GrayPat0", szReply);
	port_command("RECT White 33 480 480 0 GrayPat0", szReply);
	port_command("RECT White 33 480 544 0 GrayPat0", szReply);
	port_command("RECT White 33 480 608 0 GrayPat0", szReply);
	port_command("RECT White 640 31 0 30 GrayPat0", szReply);
	port_command("RECT White 640 31 0 90 GrayPat0", szReply);
	port_command("RECT White 640 31 0 150 GrayPat0", szReply);
	port_command("RECT White 640 31 0 210 GrayPat0", szReply);
	port_command("RECT White 640 31 0 270 GrayPat0", szReply);
	port_command("RECT White 640 31 0 330 GrayPat0", szReply);
	port_command("RECT White 640 31 0 390 GrayPat0", szReply);
	port_command("RECT White 640 31 0 450 GrayPat0", szReply);
	port_command("RECT White 640 480 0 0 GrayPat0", szReply);
	port_command("OVAL White 480 480 80 0 GrayPat0", szReply);
	port_command("OVAL White 320 320 160 80 GrayPat0", szReply);
	port_command("IMGE", szReply);
	port_command("IMGA 5x4hatch", szReply);
}

// Original: 0x439ad8 119  (no callers)
void QdSg_Image6PctWhite()
{
	char szReply[52];					// [ebp-0x34]

	port_command("FMTL vga_m3", szReply);
	port_command("FMTU", szReply);
	Sleep(400);
	port_command("IMGN 6_white", szReply);
	port_command("IMGB", szReply);
	port_command("RECT White 156 118 242 181 GrayPat100", szReply);
	port_command("IMGE", szReply);
	port_command("IMGA 6_white", szReply);
}

// Original: 0x439b4f 500  (no callers)
void QdSg_Image24x24()
{
	char szReply[52];					// [ebp-0x34]

	port_command("FMTL vga_m3", szReply);
	port_command("FMTU", szReply);
	port_command("IMGN 2424hatch", szReply);
	port_command("IMGB", szReply);
	port_command("RECT White 640 480 0 0 GrayPat0", szReply);
	port_command("RECT White 21 480 21 0 GrayPat0", szReply);
	port_command("RECT White 21 480 60 0 GrayPat0", szReply);
	port_command("RECT White 21 480 100 0 GrayPat0", szReply);
	port_command("RECT White 21 480 140 0 GrayPat0", szReply);
	port_command("RECT White 21 480 180 0 GrayPat0", szReply);
	port_command("RECT White 21 480 220 0 GrayPat0", szReply);
	port_command("RECT White 21 480 260 0 GrayPat0", szReply);
	port_command("RECT White 21 480 300 0 GrayPat0", szReply);
	port_command("RECT White 21 480 340 0 GrayPat0", szReply);
	port_command("RECT White 21 480 380 0 GrayPat0", szReply);
	port_command("RECT White 21 480 420 0 GrayPat0", szReply);
	port_command("RECT White 21 480 460 0 GrayPat0", szReply);
	port_command("RECT White 21 480 500 0 GrayPat0", szReply);
	port_command("RECT White 21 480 540 0 GrayPat0", szReply);
	port_command("RECT White 21 480 580 0 GrayPat0", szReply);
	port_command("RECT White 21 480 620 0 GrayPat0", szReply);
	port_command("RECT White 640 21 0 20 GrayPat0", szReply);
	port_command("RECT White 640 21 0 60 GrayPat0", szReply);
	port_command("RECT White 640 21 0 100 GrayPat0", szReply);
	port_command("RECT White 640 21 0 140 GrayPat0", szReply);
	port_command("RECT White 640 21 0 180 GrayPat0", szReply);
	port_command("RECT White 640 21 0 220 GrayPat0", szReply);
	port_command("RECT White 640 21 0 260 GrayPat0", szReply);
	port_command("RECT White 640 21 0 300 GrayPat0", szReply);
	port_command("RECT White 640 21 0 340 GrayPat0", szReply);
	port_command("RECT White 640 21 0 380 GrayPat0", szReply);
	port_command("RECT White 640 21 0 420 GrayPat0", szReply);
	port_command("RECT White 640 21 0 460 GrayPat0", szReply);
	port_command("IMGE", szReply);
	port_command("IMGA 2424hatch", szReply);
}
