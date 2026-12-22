// SgCtrl.cpp : implementation of the CSgCtrl class
//
// Matching source, TU #44 (0x43eb40-0x43f66f). Functions are in original address order.
// Local-variable comments give the original frame slot ([ebp-x], matching/frames/).
// UNSURE (all functions): VC6 /Od stack-slot order vs declaration order is unknown
// (matching/pilot.md "Local order"); declarations follow first use.

#include "stdafx.h"
#include "SgCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// Globals
//
// .data block of this TU: 0x45e4f0 (after the previous TU's "WINDAS"/"PREV_file" strings) up to
// the pattern-name strings at 0x45e704, followed by this TU's string literals from 0x45e70c.
// UNSURE: the 4 zero bytes at 0x45e4f4 (between g_vtgCard and g_sgTiming) have no reference;
// either an unreferenced int was defined here or the linker/compiler aligned g_sgTiming to 8.
// .bss block: 0x4606a0..0x4606d7 (the 4-byte holes at 0x4606a4 / 0x4606c4 align the doubles; the
// doubles also make the block 8-aligned, which explains the 6-byte gap 0x46069a-0x46069f after
// Service.cpp's last short). Integration (integration.md 3.3 / group C): 0x4606a0..0x4606b3 were
// defined nowhere (or in QdSg.cpp) before and are defined here now; the .bss definitions are in
// reverse address order (VC6 emits a TU's .bss in reverse definition order, as Service.cpp and
// SaveDataDlg.cpp show). UNSURE: owner of 0x4606a0..0x4606b3 (likely, from the alignment gap) and
// the order (it was ascending before the integration).

int g_vtgCard = 1;						// 0x45e4f0  VTG card handle

// 0x45e4f8: the default timing, VGA 640x480 @ 59.94 Hz (same values SgSetDefaultTiming writes).
SG_TIMING g_sgTiming = {
	"VGA Graphics", "640 x 480", 1,
	25.175f, 31469.0f, 31.778f, 6.356f, 0.636f, 3.813f, 1.907f, 25.422f, 59.94f,
	525, 45, 10, 2, 33, 480,
	0, 1, 0, 0, 0, 0, 0, 0
};

// 0x45e578: per generator type (SG_NAME 0..10): max dot clock MHz, max H kHz, max V Hz, ?, ?
short g_sgLimits[11][5] = {
	{ 300, 130, 200, 2048, 4096 },
	{ 240, 130, 200, 2048, 4096 },
	{ 250, 130, 200, 2048, 4096 },
	{ 250, 130, 200, 2048, 4096 },
	{ 155, 250, 200, 2048, 4096 },
	{ 300, 250, 200, 2048, 4096 },
	{ 250, 130, 200, 2048, 4096 },
	{ 250, 130, 200, 2048, 4096 },
	{ 500, 800, 800, 9000, 9000 },
	{ 500, 800, 800, 9000, 9000 },
	{ 250, 130, 200, 2048, 4096 }
};

SG_PATTERN g_sgPatternState = { 0, 3, 0 };	// 0x45e5e8  pattern, colour (3 = RGB), invert

// 0x45e5f4: no code reference (data refs only).  UNSURE: name; maybe read by nobody.
char* g_sgPatternNames[21] = {
	"Crosshatch", "MEME", "Grayscale", "White", "User Patt 1", "Checker", "4x3 Hatch",
	"5x4 Hatch", "Small Hatch", "Gray(30IRE)", "Black", "6% White", "Moire", "FREE_IRE",
	"Circle", "Red", "Green", "Blue", "RGB", "Normal", "Invert"
};

int g_jobColorState;					// 0x4606d4  UNSURE: meaning (cleared by SgReset)
int g_jobState;							// 0x4606d0  UNSURE: meaning (cleared by SgReset)
double g_dQdVersion;					// 0x4606c8  QD PCI "VERF?" reply  UNSURE: name
short g_sgLimitMsg;						// 0x4606c0  "convert / 2" messages on (Debug button)
int g_sgIsaNo;							// 0x4606bc  registry SG_ISANO
int g_sgType;							// 0x4606b8  registry SG_NAME
int g_sgPort;							// 0x4606b4  registry SG_PORT
short g_nSgIreBox;						// 0x4606b2  IRE window area, percent (prc.h "box")  UNSURE: name
short g_nSgIreLevel;					// 0x4606b0  IRE window level, percent (prc.h "ire")  UNSURE: name
double g_qdArea;						// 0x4606a8  IRE area, percent (QdSg_FreeIre)  UNSURE: name
float g_qdLevel;						// 0x4606a0  IRE level / 100 (QdSg_FreeIre)  UNSURE: name; data_map: float

/////////////////////////////////////////////////////////////////////////////
// CSgCtrl

// Original: 0x43eb40 23
CSgCtrl::CSgCtrl()
{
}

// Original: 0x43eb57 20
CSgCtrl::~CSgCtrl()
{
}

// Original: 0x43eb6b 17
short CSgCtrl::GetSgType()
{
	return g_sgType;
}

// Original: 0x43eb7c 21
void CSgCtrl::SetSgName(int nType)
{
	g_sgType = nType;
}

// Original: 0x43eb91 21
void CSgCtrl::SetSgPort(int nPort)
{
	g_sgPort = nPort;
}

// Original: 0x43eba6 21
void CSgCtrl::SetSgIsaNo(int nIsaNo)
{
	g_sgIsaNo = nIsaNo;
}

// Original: 0x43ebbb 21  (no direct callers)
void CSgCtrl::SgSetInvert(int nInvert)
{
	g_sgPatternState.nInvert = nInvert;
}

// Original: 0x43ebd0 21  (no direct callers)
void CSgCtrl::SgSetColor(int nColor)
{
	g_sgPatternState.nColor = nColor;
}

// Original: 0x43ebe5 21  (no direct callers)
void CSgCtrl::SgSetPattern(int nPattern)
{
	g_sgPatternState.nPattern = nPattern;
}

// Original: 0x43ebfa 16
SG_TIMING* CSgCtrl::SgGetTiming()
{
	return &g_sgTiming;
}

// Original: 0x43ec0a 16
SG_PATTERN* CSgCtrl::SgGetPatternState()
{
	return &g_sgPatternState;
}

// Original: 0x43ec1a 703
int CSgCtrl::SgOpen()
{
	char szReply[52];					// [ebp-0x34]  QD reply buffer
	int nVgRet;							// [ebp-0x38]  VG_* result
	char cRet5;							// [ebp-0x3c]  its low byte
	int nResult;							// [ebp-0x40]  port_open result
	// this [ebp-0x44]; switch temporaries [ebp-0x48] (g_sgType), [ebp-0x4c] (g_sgIsaNo),
	// [ebp-0x50] (g_sgPort)

	switch (g_sgType) {
	case 0:
	case 1:
	case 2:
	case 3:
		// Astro (TRANSDLL): only probes the box; every command opens and closes it again.
		if (g_sgPort != 0) {
			nVgRet = VG_SelectTransWay(0);
			cRet5 = nVgRet & 0xff;
			if (cRet5 != 0) {
				AfxMessageBox("ASTRO SG PORT SETUP ERROR");
				return 1;
			}
			// UNSURE: argument meaning (0x2580 = 9600 baud, 7 data bits?)
			nVgRet = VG_SelectSeriConfig(0x2580, 7, 0, 0, g_sgPort);
			cRet5 = nVgRet & 0xff;
			if (cRet5 != 0) {
				AfxMessageBox("ASTRO SG PORT SETUP ERROR");
				return 1;
			}
			nVgRet = VG_SelectDevice(1, 3);
			cRet5 = nVgRet & 0xff;
			if (cRet5 != 0) {
				AfxMessageBox("ASTRO SG PANEL ROM SETUP ERROR");
				return 1;
			}
			nVgRet = VG_Open();
			cRet5 = nVgRet & 0xff;
			if (cRet5 != 0) {
				AfxMessageBox("ASTRO SG PORT SETUP ERROR");
				return 1;
			}
			VG_Close();
		} else {
			AfxMessageBox(" Astro SG is not used. Please check configuration ! ");
		}
		break;
	case 4:
	case 5:
		g_vtgCard = VTG_OpenCard(g_vtgCard);
		if (g_vtgCard == -1)
			AfxMessageBox(" VG516.530 is NG. Please check condition ! ");
		break;
	case 6:
		switch (g_sgIsaNo) {
		case 0:
			// ORIGINAL BUG: nRet is not set on this path but is tested below.
			AfxMessageBox(" QD801GF-ISA is not used. Please check configuration ! ");
			break;
		case 1:
			nResult = port_open("ISA1");
			break;
		case 2:
			nResult = port_open("ISA2");
			break;
		case 3:
			nResult = port_open("ISA3");
			break;
		case 4:
			nResult = port_open("ISA4");
			break;
		default:
			nResult = 0;
			break;
		}
		if (nResult != 0)
			AfxMessageBox(" QD801GF-ISA is NG. Please check condition ! ");
		break;
	case 7:
		switch (g_sgPort) {
		case 0:
			// ORIGINAL BUG: same uninitialised nRet as case 6.
			AfxMessageBox(" QD801GF-232 is not used. Please check configuration ! ");
			break;
		case 1:
			nResult = port_open("COM1");
			break;
		case 2:
			nResult = port_open("COM2");
			break;
		case 3:
			nResult = port_open("COM3");
			break;
		case 4:
			nResult = port_open("COM4");
			break;
		default:
			nResult = 0;
			break;
		}
		if (nResult != 0)
			AfxMessageBox(" QD801GF-232 is NG. Please check condition ! ");
		break;
	case 10:
		nResult = port_open("PCI1");
		if (nResult > 0) {
			AfxMessageBox(" QD PCI Cards will be inaccessable ");
		} else {
			port_command("VERF?", szReply);
			g_dQdVersion = atof(szReply);
		}
		break;
	}
	return 1;
}

// Original: 0x43ef24 132
int CSgCtrl::SgClose()
{
	// this [ebp-0x4]; switch temporary [ebp-0x8] (g_sgType - 4)

	switch (g_sgType) {
	case 4:
	case 5:
		g_vtgCard = VTG_CloseCard(g_vtgCard);
		break;
	case 6:
	case 7:
		port_close();
		Sleep(1000);
		break;
	case 10:
		port_close();
		Sleep(1000);
		break;
	}
	return 1;
}

// Original: 0x43efa8 496
void CSgCtrl::SgApply()
{
	CString strMsg;						// [ebp-0x10]  EH state 0 (maxState 1)
	short nResult;							// [ebp-0x14]
	// this [ebp-0x18]; switch temporary [ebp-0x1c] (g_sgType)

	if (g_sgType == 9)
		return;
	if (SgCheckTimingLimits() == 0)
		return;

	switch (g_sgType) {
	case 0:
	case 1:
	case 2:
	case 3:
		nResult = AstroSg_SetTimingAndPattern(&g_sgTiming);
		break;
	case 4:
	case 5:
		VtgSg_WriteTimingFile();
		nResult = VtgSg_SetPattern();
		if (nResult == 1)
			AfxMessageBox(" VTG File is nothing ! ");
		break;
	case 6:
	case 7:
		nResult = QdSg_SetTimingAndPattern(&g_sgTiming);
		if (nResult != 1) {
			if (nResult == 0x82b)
				strMsg.Format(" Quntum SG can't set the timing ! \nHtot is not even.");
			else
				strMsg.Format(" Quntum SG can't set the timing ! \nStatus = %4d", nResult);
			AfxMessageBox(strMsg);
		}
		break;
	case 10:
		// Same block again in the original (its own copies of the two strings).
		nResult = QdSg_SetTimingAndPattern(&g_sgTiming);
		if (nResult != 1) {
			if (nResult == 0x82b)
				strMsg.Format(" Quntum SG can't set the timing ! \nHtot is not even.");
			else
				strMsg.Format(" Quntum SG can't set the timing ! \nStatus = %4d", nResult);
			AfxMessageBox(strMsg);
		}
		break;
	case 8:
		return;							// MANUAL: no settle delay
	}
	Sleep(500);
}

// Original: 0x43f198 140
void CSgCtrl::SgReset()
{
	// this [ebp-0x14]

	g_jobState = 0;
	g_jobColorState = 0;
	g_sgPatternState.nPattern = 0;
	g_sgPatternState.nColor = 3;
	g_sgPatternState.nInvert = 0;

	CSgCtrl sg;							// [ebp-0x10]  EH state 0 (maxState 1)
	sg.SgSetDefaultTiming();
	sg.SgApply();
}

// Original: 0x43f224 287
void CSgCtrl::SgSetDefaultTiming()
{
	// this [ebp-0x4]

	strcpy(g_sgTiming.szSignal, "VGA Graphics");
	strcpy(g_sgTiming.szResolution, "640 x 480");
	g_sgTiming.nModeNo = 1;
	g_sgTiming.fDotClock = 25.175f;
	g_sgTiming.fHFreq = 31469.0f;
	g_sgTiming.fHTotal = 31.778f;
	g_sgTiming.fHBlank = 6.356f;
	g_sgTiming.fHFrontPorch = 0.636f;
	g_sgTiming.fHSync = 3.813f;
	g_sgTiming.fHBackPorch = 1.907f;
	g_sgTiming.fHActive = 25.422f;
	g_sgTiming.fVFreq = 59.94f;
	g_sgTiming.nVTotal = 525;
	g_sgTiming.nVBlank = 45;
	g_sgTiming.nVFrontPorch = 10;
	g_sgTiming.nVSync = 2;
	g_sgTiming.nVBackPorch = 33;
	g_sgTiming.nVActive = 480;
	g_sgTiming.nSyncOnGreen = 0;
	g_sgTiming.nSeparateSync = 1;
	g_sgTiming.nCompositeSync = 0;
	g_sgTiming.nHSyncNeg = 0;
	g_sgTiming.nVSyncNeg = 0;
	g_sgTiming.nUnused74 = 0;
	g_sgTiming.nUnused78 = 0;
	g_sgTiming.nInterlace = 0;
}

// Original: 0x43f343 739
int CSgCtrl::SgCheckTimingLimits()
{
	short nPixels;						// [ebp-0x4]  pixels per line, later the rounded total
	short nHAct;						// [ebp-0xc]
	short nNewTotal;					// [ebp-0x8]
	float fDot;							// [ebp-0x10]
	short nHActive2;					// [ebp-0x14]  nHAct less one pixel
	short nHsync;						// [ebp-0x24]
	float fPeriod;						// [ebp-0x20]  pixel period, us
	short nHBlank;						// [ebp-0x1c]
	float fNewPixel;					// [ebp-0x18]  pixel period after the correction
	short nHFP;							// [ebp-0x2c]
	short nHBP;							// [ebp-0x28]
	// this [ebp-0x30]; int->float conversion temporaries [ebp-0x34] .. [ebp-0x54]
	// The float constants (1, 2, 1000, 1000000) are float-typed in the original (fadd/fdiv dword),
	// 0.5 and 0.0005 are double (qword): written as int / double literals here.

	if ((short)(g_sgTiming.fDotClock + 1) > g_sgLimits[g_sgType][0]) {
		if (g_sgLimitMsg != 0)
			AfxMessageBox("SG can't set this Timing .\nConvert :somedata devided by 2 !");
		g_sgTiming.fDotClock = g_sgTiming.fDotClock / 2;
	}
	if ((short)(g_sgTiming.fDotClock + 1) > g_sgLimits[g_sgType][0]) {
		if (g_sgLimitMsg != 0)
			AfxMessageBox("SG can't set this Timing .\nConvert :somedata devided by 2(4) !");
		g_sgTiming.fDotClock = g_sgTiming.fDotClock / 2;
	}
	if ((short)(g_sgTiming.fHFreq / 1000) > g_sgLimits[g_sgType][1]) {
		AfxMessageBox("SG can't set this Timing. >> [HFre]");
		return 0;
	}
	// ORIGINAL BUG: the V frequency (Hz) is divided by 1000 like the H frequency, so this never fires.
	if ((short)(g_sgTiming.fVFreq / 1000) > g_sgLimits[g_sgType][2]) {
		AfxMessageBox("SG can't set this Timing. >> [VFre]");
		return 0;
	}

	// Odd pixel total: drop one pixel and rescale the horizontal timing to the new pixel period.
	nPixels = (short)(g_sgTiming.fDotClock / (g_sgTiming.fHFreq / 1000) * 1000 + 0.5);
	if (nPixels % 2 == 1) {
		fPeriod = g_sgTiming.fHTotal / nPixels;
		nPixels = (short)(g_sgTiming.fHTotal / fPeriod + 0.5);
		nHBlank = (short)(g_sgTiming.fHBlank / fPeriod + 0.5);
		nHFP = (short)(g_sgTiming.fHFrontPorch / fPeriod + 0.5);
		nHsync = (short)(g_sgTiming.fHSync / fPeriod + 0.5);
		nHBP = (short)(g_sgTiming.fHBackPorch / fPeriod + 0.5);
		nHAct = (short)(g_sgTiming.fHActive / fPeriod + 0.5);
		nNewTotal = nPixels - 1;
		nHActive2 = nHAct - 1;
		fDot = nNewTotal * g_sgTiming.fHFreq / 1000000 + 0.0005;
		g_sgTiming.fDotClock = fDot;
		fNewPixel = 1 / g_sgTiming.fHFreq / nNewTotal * 1000000;
		g_sgTiming.fHTotal = nNewTotal * fNewPixel;
		g_sgTiming.fHBlank = nHBlank * fNewPixel;
		g_sgTiming.fHFrontPorch = nHFP * fNewPixel;
		g_sgTiming.fHSync = nHsync * fNewPixel;
		g_sgTiming.fHBackPorch = nHBP * fNewPixel;
		g_sgTiming.fHActive = nHActive2 * fNewPixel;
	}
	return 1;
}

// Original: 0x43f626 23
void CSgCtrl::SgSetDebug(short nOn)
{
	g_sgLimitMsg = nOn;
}

// Original: 0x43f640 46 CSgCtrl::`scalar deleting destructor' (COMDAT, compiler-generated)
