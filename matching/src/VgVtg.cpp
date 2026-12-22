// VgVtg.cpp : VTG card pattern generator back end (VTG32.DLL: timing .vtt, picture .vtp, colour .vtc)
//
// Matching source, TU #48 (0x440480-0x44205f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.
// No globals are defined here: the TU's .data holds only its string literals (0x45ebf0-0x45f213).
// EH funclets 0x44de70 / 0x44de86 / 0x44de9c (.text$x) destroy the CSgCtrl locals (state 0).

#include "stdafx.h"
#include <math.h>
#include "VgVtg.h"

/////////////////////////////////////////////////////////////////////////////
// VTG back end

// Original: 0x440480 2890  (returns 1 if a VTGFile_* call fails, else 0)
short VtgSg_SetPattern()
{
	CSgCtrl g;							// [ebp-0x198]  EH state 0 (FuncInfo 0x457048, maxState 1)
	char szModule1[256];					// [ebp-0x298]
	char* p2;							// [ebp-0x29c]
	short nLen;							// [ebp-0x2a4]
	char szTim[128];					// [ebp-0x110]
	char szMin[128];					// [ebp-0x90]
	char szCol0[128];					// [ebp-0x190]
	SG_PATTERN* pState;					// [ebp-0x10]
	short nMax;						// [ebp-0x194]
	short iRet;							// [ebp-0x2a0]
	// return-value temporaries [ebp-0x2a8] .. [ebp-0x2c0] (one per return); switch temporaries
	// [ebp-0x2c4] (pattern), [ebp-0x2c8] (colour); ?: results [ebp-0x2cc] .. [ebp-0x2e4] (one per case)

	GetModuleFileName(NULL, szModule1, 0xff);
	p2 = strrchr(szModule1, '\\');
	nLen = p2 - szModule1;

	strncpy(szTim, szModule1, nLen);
	szTim[nLen] = 0;
	strcat(szTim, "\\SG\\DAS_VTG.vtt");
	strncpy(szMin, szModule1, nLen);
	szMin[nLen] = 0;
	strcat(szMin, "\\SG\\Grid.vtp");
	strncpy(szCol0, szModule1, nLen);
	szCol0[nLen] = 0;
	strcat(szCol0, "\\SG\\color.vtc");

	pState = g.SgGetPatternState();
	nMax = pState->nInvert;

	iRet = VTGFile_tim(g_vtgCard, szTim);
	if (iRet == 1)
		return 1;

	switch (pState->nPattern) {
	case 0:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P1.vtp");
		break;
	case 1:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P2.vtp");
		break;
	case 2:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P3.vtp");
		break;
	case 3:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P4.vtp");
		break;
	case 4:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P5.vtp");
		break;
	case 5:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P6.vtp");
		break;
	case 6:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P7.vtp");
		break;
	case 7:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P8.vtp");
		break;
	case 8:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P9.vtp");
		break;
	case 9:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P10.vtp");
		break;
	case 10:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P11.vtp");
		break;
	case 11:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P12.vtp");
		break;
	case 12:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P13.vtp");
		break;
	case 13:
		// IRE window: picture and colour files are written on the fly
		VtgSg_WriteBoxFile();
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_BOX.vtp");
		iRet = VTGFile_pic(g_vtgCard, szMin);
		if (iRet == 1)
			return 1;
		VtgSg_WriteIreFile();
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		strcat(szCol0, "\\SG\\DAS_IRE.vtc");
		iRet = VTGFile_col(g_vtgCard, szCol0);
		if (iRet == 1)
			return 1;
		return 0;
	case 15:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P13.vtp");
		break;
	case 16:
		strncpy(szMin, szModule1, nLen);
		szMin[nLen] = 0;
		strcat(szMin, "\\SG\\DAS_P13_75.vtp");
		break;
	}
	// 14 and anything else: Grid.vtp

	iRet = VTGFile_pic(g_vtgCard, szMin);
	if (iRet == 1)
		return 1;

	// Colour: case order 0,1,2,5,6,4,3 is the original's code order. Anything else: color.vtc.
	switch (pState->nColor) {
	case 0:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IR.vtc") : strcat(szCol0, "\\SG\\DAS_R.vtc");
		break;
	case 1:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IG.vtc") : strcat(szCol0, "\\SG\\DAS_G.vtc");
		break;
	case 2:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IB.vtc") : strcat(szCol0, "\\SG\\DAS_B.vtc");
		break;
	case 5:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IRG.vtc") : strcat(szCol0, "\\SG\\DAS_RG.vtc");
		break;
	case 6:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IGB.vtc") : strcat(szCol0, "\\SG\\DAS_GB.vtc");
		break;
	case 4:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IRB.vtc") : strcat(szCol0, "\\SG\\DAS_RB.vtc");
		break;
	case 3:
		strncpy(szCol0, szModule1, nLen);
		szCol0[nLen] = 0;
		nMax ? strcat(szCol0, "\\SG\\DAS_IRGB.vtc") : strcat(szCol0, "\\SG\\DAS_RGB.vtc");
		break;
	}

	iRet = VTGFile_col(g_vtgCard, szCol0);
	if (iRet == 1)
		return 1;
	return 0;
}

// Original: 0x44102a 911  (<exe dir>\SG\DAS_BOX.vtp: a centred box of g_nSgIreBox % of the area)
void VtgSg_WriteBoxFile()
{
	float fA0;							// [ebp-0x188]  offset % of each side
	float fBNo;							// [ebp-0x190]  size % of each side
	char szModule[256];					// [ebp-0x180]
	char* p0;							// [ebp-0x184]
	short nLen;							// [ebp-0x18c]
	char szPath[128];					// [ebp-0x80]
	FILE* fp;							// [ebp-0x194]
	// temporaries: [ebp-0x198] / [ebp-0x1a0] (int for fild), [ebp-0x19c] / [ebp-0x1a4] (float casts)

	// UNSURE: the (float) casts: VC6 stores the double result to a float temporary (fst) and
	// multiplies by a float constant, which is what `(float)(...) * 5.0f` gives.
	fA0 = (float)(10.0 - sqrt(g_nSgIreBox)) * 5.0f;
	fBNo = (float)sqrt(g_nSgIreBox) * 10.0f;

	GetModuleFileName(NULL, szModule, 0xff);
	p0 = strrchr(szModule, '\\');
	nLen = p0 - szModule;
	strncpy(szPath, szModule, nLen);
	szPath[nLen] = 0;
	strcat(szPath, "\\SG\\DAS_BOX.vtp");

	fp = fopen(szPath, "w");			// not checked (as in the original)
	fprintf(fp, "%s\n", "VTG-Ver 5.2.0");
	fprintf(fp, "%s\n", "BOX");
	fprintf(fp, "%s\n\n", "ABSOLUTE ");
	fprintf(fp, "%s %-3d\n", "SET A", (short)fA0);
	fprintf(fp, "%s %-3d\n", "SET B", (short)fBNo);
	fprintf(fp, "%s\n", "SET M 1 ; ACTIVE COLOR");
	fprintf(fp, "%s\n", "SET E 0 ; BACKGROUND COLOR");
	fprintf(fp, "%s\n", "COLOR E");
	fprintf(fp, "%s\n", "BOX 0 0 MAXX MAXY");
	fprintf(fp, "%s\n", "COLOR M ");
	fprintf(fp, "%s\n", "SET W MAXX");
	fprintf(fp, "%s\n", "SET H MAXY");
	fprintf(fp, "%s\n", "SET J W*A");
	fprintf(fp, "%s\n", "SET J J/100");
	fprintf(fp, "%s\n", "SET K H*A");
	fprintf(fp, "%s\n", "SET K K/100");
	fprintf(fp, "%s\n", "SET X W*B");
	fprintf(fp, "%s\n", "SET X X/100");
	fprintf(fp, "%s\n", "SET Y H*B");
	fprintf(fp, "%s\n", "SET Y Y/100");
	fprintf(fp, "%s\n", "SET W J+X");
	fprintf(fp, "%s\n", "SET H K+Y");
	fprintf(fp, "%s\n", "BOX J K  W H");
	fclose(fp);
}

// Original: 0x4413b9 885  (<exe dir>\SG\DAS_IRE.vtc: colour 1 = IRE level on the selected guns, 2..255 gray)
void VtgSg_WriteIreFile()
{
	CSgCtrl sg;							// [ebp-0xd0]  EH state 0 (FuncInfo 0x457070, maxState 1)
	SG_PATTERN* pState;					// [ebp-0x90]
	char szDst[256];					// [ebp-0x1d0]
	char* p5;							// [ebp-0x1d4]
	short nLen3;							// [ebp-0x1d8]
	char szPathBuf[128];					// [ebp-0x8c]
	FILE* fp;							// [ebp-0x1dc]
	char szLine[52];					// [ebp-0xc8]  UNSURE: size (0x34 up to the next local)
	short nLevel;						// [ebp-0x94]
	short i;							// [ebp-0xcc]
	// switch temporary [ebp-0x1e0]

	pState = sg.SgGetPatternState();

	GetModuleFileName(NULL, szDst, 0xff);
	p5 = strrchr(szDst, '\\');
	nLen3 = p5 - szDst;
	strncpy(szPathBuf, szDst, nLen3);
	szPathBuf[nLen3] = 0;
	strcat(szPathBuf, "\\SG\\DAS_IRE.vtc");

	fp = fopen(szPathBuf, "w");			// not checked (as in the original)
	strcpy(szLine, "VTG-Ver 5.2.0 HW=VTG-3A/135_08_3.1.5");
	fprintf(fp, "%s\n\n", szLine);
	strcpy(szLine, "0 0 0 ");
	fprintf(fp, "%s\n", szLine);

	nLevel = (g_nSgIreLevel * 0xff) / 100;
	// Case order 0,1,2,5,6,4,default is the original's code order. 3 (RGB) takes the default.
	switch (pState->nColor) {
	case 0:
		sprintf(szLine, "%3d %3d %3d", nLevel, 0, 0);
		break;
	case 1:
		sprintf(szLine, "%3d %3d %3d", 0, nLevel, 0);
		break;
	case 2:
		sprintf(szLine, "%3d %3d %3d", 0, 0, nLevel);
		break;
	case 5:
		sprintf(szLine, "%3d %3d %3d", nLevel, nLevel, 0);
		break;
	case 6:
		sprintf(szLine, "%3d %3d %3d", 0, nLevel, nLevel);
		break;
	case 4:
		sprintf(szLine, "%3d %3d %3d", nLevel, 0, nLevel);
		break;
	default:
		sprintf(szLine, "%3d %3d %3d", nLevel, nLevel, nLevel);
		break;
	}
	fprintf(fp, "%s\n", szLine);

	for (i = 2; i < 0x100; i++) {
		sprintf(szLine, "%3d %3d %3d", i, i, i);
		fprintf(fp, "%s\n", szLine);
	}
	fprintf(fp, " 700\n 300\n");
	fclose(fp);
}

// Original: 0x44174a 2322  (<exe dir>\SG\DAS_VTG.vtt from the current SG timing, one value per line)
void VtgSg_WriteTimingFile()
{
	CSgCtrl sg;							// [ebp-0xc8]  EH state 0 (FuncInfo 0x457098, maxState 1)
	SG_TIMING* pStr;						// [ebp-0x90]
	char szDst[256];					// [ebp-0x1c8]
	char* p5;							// [ebp-0x1cc]
	short nLen3;							// [ebp-0x1d0]
	char szPath[128];					// [ebp-0x8c]
	FILE* fp;							// [ebp-0x1d4]
	char szLine[52];					// [ebp-0xc4]  UNSURE: size (0x34 up to the next local)
	// ?: results [ebp-0x1d8], [ebp-0x1dc], [ebp-0x1e0], [ebp-0x1e4]

	pStr = sg.SgGetTiming();

	GetModuleFileName(NULL, szDst, 0xff);
	p5 = strrchr(szDst, '\\');
	nLen3 = p5 - szDst;
	strncpy(szPath, szDst, nLen3);
	szPath[nLen3] = 0;
	strcat(szPath, "\\SG\\DAS_VTG.vtt");

	fp = fopen(szPath, "w");			// not checked (as in the original)
	strcpy(szLine, "VTG-Ver 5.0.4 HTIM VLIN HW=VTG-3A/300_10_2.0.7");
	fprintf(fp, "%s\n", szLine);
	strcpy(szLine, "DAS VTG File ");
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fHFreq / 1000.0f);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fHTotal);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fHActive);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5.0f", pStr->fDotClock / pStr->fHFreq * 1000000.0f * pStr->fHActive / pStr->fHTotal);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fHSync);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fHBackPorch);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5d", pStr->nVTotal);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5d", pStr->nVActive);
	if (pStr->nInterlace != 0)
		sprintf(szLine, "%5d", pStr->nVActive * 2);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5d", pStr->nVSync);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5d", pStr->nVBackPorch);
	fprintf(fp, "%s\n", szLine);

	if (pStr->nSeparateSync != 0) {
		pStr->nHSyncNeg ? strcpy(szLine, "-") : strcpy(szLine, "+");
		fprintf(fp, "%s\n", szLine);
		pStr->nVSyncNeg ? strcpy(szLine, "-") : strcpy(szLine, "+");
		fprintf(fp, "%s\n", szLine);
		strcpy(szLine, "T");
		fprintf(fp, "%s\n", szLine);
		strcpy(szLine, "-");
		fprintf(fp, "%s\n", szLine);
	}
	if (pStr->nSyncOnGreen != 0) {
		strcpy(szLine, "+Off");
		fprintf(fp, "%s\n", szLine);
		fprintf(fp, "%s\n", szLine);	// same line twice, as in the original
		strcpy(szLine, "G");
		fprintf(fp, "%s\n", szLine);
		strcpy(szLine, "-");
		fprintf(fp, "%s\n", szLine);
	}
	if (pStr->nCompositeSync != 0) {
		strcpy(szLine, "C");
		fprintf(fp, "%s\n", szLine);
		strcpy(szLine, "+Off");
		fprintf(fp, "%s\n", szLine);
		strcpy(szLine, "T");
		fprintf(fp, "%s\n", szLine);
		pStr->nHSyncNeg ? strcpy(szLine, "-") : strcpy(szLine, "+");
		fprintf(fp, "%s\n", szLine);
	}

	sprintf(szLine, "%3.3f", pStr->fHFrontPorch);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%5d", pStr->nVFrontPorch);
	fprintf(fp, "%s\n", szLine);
	sprintf(szLine, "%3.3f", pStr->fDotClock);
	fprintf(fp, "%s\n", szLine);
	pStr->nInterlace ? strcpy(szLine, "yes") : strcpy(szLine, "no");
	fprintf(fp, "%s\n", szLine);
	strcpy(szLine, "0");
	fprintf(fp, "%s\n", szLine);
	fprintf(fp, "%s\n", szLine);
	fprintf(fp, "%s\n", szLine);
	fprintf(fp, "%s\n", szLine);
	strcpy(szLine, "H+V");
	fprintf(fp, "%s\n", szLine);
	strcpy(szLine, "Act");
	fprintf(fp, "%s\n", szLine);
	fclose(fp);
}
