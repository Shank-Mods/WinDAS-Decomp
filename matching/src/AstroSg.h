// AstroSg.h : Astro / Sony VG pattern generators (SG types 0..3) through TRANSDLL.DLL
//
// Matching source, TU #1 (tu_map.md: 0x401000-0x40432f, file name a guess: "AstroSg.cpp").
// Free __cdecl functions (prototypes.csv: all `ret 0`, caller cleanup), each building a CSgCtrl on
// the stack only to reach the SG pattern state.
//
// This header also carries the TRANSDLL.DLL import prototypes. CSgCtrl, the SG types and the SG
// globals (g_jobState, g_nSgIreLevel, g_nSgIreBox, ...) come from SgCtrl.h, their owner's header.
// UNSURE: all type and member names; the VG_* argument blocks are dword records whose field
// meanings are unknown (the DLL is not decompiled; layouts/sg.h). They are declared as structs of
// named dwords rather than DWORD arrays: VC6 emits the same code for both, and MSVC 14 /Od would
// emit the `imul r,r,K` constant-index form (pilot CV #8) for array elements.

#if !defined(AFX_ASTROSG_H__WINDAS__INCLUDED_)
#define AFX_ASTROSG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// SG state (SgCtrl.cpp)

#include "SgCtrl.h"		// SG_TIMING, SG_PATTERN, CSgCtrl, g_sgTiming, g_sgPatternState, g_jobState, g_nSgIreLevel/Box

/////////////////////////////////////////////////////////////////////////////
// TRANSDLL.DLL argument blocks

typedef struct tagVG_PTN_SELECT {		// 0x58 bytes (only the first 0x48 are written; size from the frames); VG_SetPtnSelect (ord 125)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
	DWORD	d5;						/*0x14*/
	DWORD	d6;						/*0x18*/
	DWORD	d7;						/*0x1c*/
	DWORD	d8;						/*0x20*/
	DWORD	d9;						/*0x24*/
	DWORD	d10;						/*0x28*/
	DWORD	d11;						/*0x2c*/
	DWORD	d12;						/*0x30*/
	DWORD	d13;						/*0x34*/
	DWORD	d14;						/*0x38*/
	DWORD	d15;						/*0x3c*/
	DWORD	d16;						/*0x40*/
	DWORD	d17;						/*0x44*/
	DWORD	d18;						/*0x48*/
	DWORD	d19;						/*0x4c*/
	DWORD	d20;						/*0x50*/
	DWORD	d21;						/*0x54*/
} VG_PTN_SELECT;

typedef struct tagVG_PTN_COLORBAR {		// 0x50 bytes (only the first 0x30 are written; size from the frame); VG_SetPtnColorBar (ord 117)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
	DWORD	d5;						/*0x14*/
	DWORD	d6;						/*0x18*/
	DWORD	d7;						/*0x1c*/
	DWORD	d8;						/*0x20*/
	DWORD	d9;						/*0x24*/
	DWORD	d10;						/*0x28*/
	DWORD	d11;						/*0x2c*/
	DWORD	d12;						/*0x30*/
	DWORD	d13;						/*0x34*/
	DWORD	d14;						/*0x38*/
	DWORD	d15;						/*0x3c*/
	DWORD	d16;						/*0x40*/
	DWORD	d17;						/*0x44*/
	DWORD	d18;						/*0x48*/
	DWORD	d19;						/*0x4c*/
} VG_PTN_COLORBAR;

typedef struct tagVG_PTN_DOT {		// 0x08 bytes; VG_SetPtnDot (ord 119)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
} VG_PTN_DOT;

typedef struct tagVG_PTN_WINDOW {		// 0x28 bytes; VG_SetPtnWindow (ord 128)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
	DWORD	d5;						/*0x14*/
	DWORD	d6;						/*0x18*/
	DWORD	d7;						/*0x1c*/
	DWORD	d8;						/*0x20*/
	DWORD	d9;						/*0x24*/
} VG_PTN_WINDOW;

typedef struct tagVG_PTN_GRAYSCALE {		// 0x44 bytes; VG_SetPtnGrayScale (ord 121)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
	DWORD	d5;						/*0x14*/
	DWORD	d6;						/*0x18*/
	DWORD	d7;						/*0x1c*/
	DWORD	d8;						/*0x20*/
	DWORD	d9;						/*0x24*/
	DWORD	d10;						/*0x28*/
	DWORD	d11;						/*0x2c*/
	DWORD	d12;						/*0x30*/
	DWORD	d13;						/*0x34*/
	DWORD	d14;						/*0x38*/
	DWORD	d15;						/*0x3c*/
	DWORD	d16;						/*0x40*/
} VG_PTN_GRAYSCALE;

typedef struct tagVG_PTN_CHARACTER {		// 0x14 bytes; VG_SetPtnCharacter (ord 115)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
} VG_PTN_CHARACTER;

typedef struct tagVG_PTN_CROSSHATCH {		// 0x08 bytes; VG_SetPtnCrossHatch (ord 118)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
} VG_PTN_CROSSHATCH;

typedef struct tagVG2_PROGRAM {		// 0x1d8 bytes; VG2_SetProgram (ord 5) / VG2_SetExeProgram (ord 4)
	DWORD	d0;						/*0x00*/
	DWORD	d1;						/*0x04*/
	DWORD	d2;						/*0x08*/
	DWORD	d3;						/*0x0c*/
	DWORD	d4;						/*0x10*/
	DWORD	d5;						/*0x14*/
	DWORD	d6;						/*0x18*/
	DWORD	d7;						/*0x1c*/
	DWORD	d8;						/*0x20*/
	DWORD	d9;						/*0x24*/
	DWORD	d10;						/*0x28*/
	DWORD	d11;						/*0x2c*/
	DWORD	d12;						/*0x30*/
	DWORD	d13;						/*0x34*/
	DWORD	d14;						/*0x38*/
	DWORD	d15;						/*0x3c*/
	DWORD	d16;						/*0x40*/
	DWORD	d17;						/*0x44*/
	DWORD	d18;						/*0x48*/
	DWORD	d19;						/*0x4c*/
	DWORD	d20;						/*0x50*/
	DWORD	d21;						/*0x54*/
	DWORD	d22;						/*0x58*/
	DWORD	d23;						/*0x5c*/
	DWORD	d24;						/*0x60*/
	DWORD	d25;						/*0x64*/
	DWORD	d26;						/*0x68*/
	DWORD	d27;						/*0x6c*/
	DWORD	d28;						/*0x70*/
	DWORD	d29;						/*0x74*/
	DWORD	d30;						/*0x78*/
	DWORD	d31;						/*0x7c*/
	DWORD	d32;						/*0x80*/
	DWORD	d33;						/*0x84*/
	DWORD	d34;						/*0x88*/
	DWORD	d35;						/*0x8c*/
	DWORD	d36;						/*0x90*/
	DWORD	d37;						/*0x94*/
	DWORD	d38;						/*0x98*/
	DWORD	d39;						/*0x9c*/
	DWORD	d40;						/*0xa0*/
	DWORD	d41;						/*0xa4*/
	DWORD	d42;						/*0xa8*/
	DWORD	d43;						/*0xac*/
	DWORD	d44;						/*0xb0*/
	DWORD	d45;						/*0xb4*/
	DWORD	d46;						/*0xb8*/
	DWORD	d47;						/*0xbc*/
	DWORD	d48;						/*0xc0*/
	DWORD	d49;						/*0xc4*/
	DWORD	d50;						/*0xc8*/
	DWORD	d51;						/*0xcc*/
	DWORD	d52;						/*0xd0*/
	DWORD	d53;						/*0xd4*/
	DWORD	d54;						/*0xd8*/
	DWORD	d55;						/*0xdc*/
	DWORD	d56;						/*0xe0*/
	DWORD	d57;						/*0xe4*/
	DWORD	d58;						/*0xe8*/
	DWORD	d59;						/*0xec*/
	DWORD	d60;						/*0xf0*/
	DWORD	d61;						/*0xf4*/
	DWORD	d62;						/*0xf8*/
	DWORD	d63;						/*0xfc*/
	DWORD	d64;						/*0x100*/
	DWORD	d65;						/*0x104*/
	DWORD	d66;						/*0x108*/
	DWORD	d67;						/*0x10c*/
	DWORD	d68;						/*0x110*/
	DWORD	d69;						/*0x114*/
	DWORD	d70;						/*0x118*/
	DWORD	d71;						/*0x11c*/
	DWORD	d72;						/*0x120*/
	DWORD	d73;						/*0x124*/
	DWORD	d74;						/*0x128*/
	DWORD	d75;						/*0x12c*/
	DWORD	d76;						/*0x130*/
	DWORD	d77;						/*0x134*/
	DWORD	d78;						/*0x138*/
	DWORD	d79;						/*0x13c*/
	DWORD	d80;						/*0x140*/
	DWORD	d81;						/*0x144*/
	DWORD	d82;						/*0x148*/
	DWORD	d83;						/*0x14c*/
	DWORD	d84;						/*0x150*/
	DWORD	d85;						/*0x154*/
	DWORD	d86;						/*0x158*/
	DWORD	d87;						/*0x15c*/
	DWORD	d88;						/*0x160*/
	DWORD	d89;						/*0x164*/
	DWORD	d90;						/*0x168*/
	DWORD	d91;						/*0x16c*/
	DWORD	d92;						/*0x170*/
	DWORD	d93;						/*0x174*/
	DWORD	d94;						/*0x178*/
	DWORD	d95;						/*0x17c*/
	DWORD	d96;						/*0x180*/
	DWORD	d97;						/*0x184*/
	DWORD	d98;						/*0x188*/
	DWORD	d99;						/*0x18c*/
	DWORD	d100;						/*0x190*/
	DWORD	d101;						/*0x194*/
	DWORD	d102;						/*0x198*/
	DWORD	d103;						/*0x19c*/
	DWORD	d104;						/*0x1a0*/
	DWORD	d105;						/*0x1a4*/
	DWORD	d106;						/*0x1a8*/
	DWORD	d107;						/*0x1ac*/
	DWORD	d108;						/*0x1b0*/
	DWORD	d109;						/*0x1b4*/
	DWORD	d110;						/*0x1b8*/
	DWORD	d111;						/*0x1bc*/
	DWORD	d112;						/*0x1c0*/
	DWORD	d113;						/*0x1c4*/
	DWORD	d114;						/*0x1c8*/
	DWORD	d115;						/*0x1cc*/
	DWORD	d116;						/*0x1d0*/
	DWORD	d117;						/*0x1d4*/
} VG2_PROGRAM;
/////////////////////////////////////////////////////////////////////////////
// TRANSDLL.DLL imports (by ordinal; called through `call rel32` import thunks, so no
// __declspec(dllimport)). __stdcall: no caller cleanup at any call site. The int result is
// reduced to its low byte by every caller (`nRet & 0xff`, tested as a char).
// UNSURE: parameter types (only the pushed values are known) and the int return type.

extern "C" {
int __stdcall VG_Open(void);										// ord 101
int __stdcall VG_Close(void);										// ord 58
int __stdcall VG_SelectDevice(int nDevice, int nPort);				// ord 103
int __stdcall VG_ExeBufRAM(void);									// ord 74
int __stdcall VG_SetPtnSelect(int nNo, VG_PTN_SELECT* pSel);		// ord 125
int __stdcall VG_SetPtnColorBar(int nNo, VG_PTN_COLORBAR* pBar);	// ord 117
int __stdcall VG_SetPtnDot(int nNo, VG_PTN_DOT* pDot);				// ord 119
int __stdcall VG_SetPtnWindow(int nNo, VG_PTN_WINDOW* pWin);		// ord 128
int __stdcall VG_SetPtnGrayScale(int nNo, VG_PTN_GRAYSCALE* pGray);	// ord 121
int __stdcall VG_SetPtnCharacter(int nNo, VG_PTN_CHARACTER* pChr);	// ord 115
int __stdcall VG_SetPtnCrossHatch(int nNo, VG_PTN_CROSSHATCH* pHatch);	// ord 118
int __stdcall VG_SetPtnSignOn(BYTE* pKeys, int nKeys);				// ord 127
int __stdcall VG_SetUserCharacter(int nCode, BYTE* pBitmap);		// ord 129
int __stdcall VG2_SetProgram(int nNo, VG2_PROGRAM* pProg);			// ord 5
int __stdcall VG2_SetExeProgram(VG2_PROGRAM* pProg);				// ord 4
}

/////////////////////////////////////////////////////////////////////////////
// This TU

int AstroSg_SetTimingAndPattern(SG_TIMING* pTiming);
int AstroSg_SetTiming(SG_TIMING* pTiming);
void AstroSg_PtnCrosshatch();
void AstroSg_PtnWhite();
void AstroSg_PtnGrayscale();
void AstroSg_PtnBlack();
void AstroSg_PtnGray30Ire();
void AstroSg_PtnWindow13();
void AstroSg_Ptn6PctWhite();
void AstroSg_PtnChecker();
void AstroSg_Ptn4x3Hatch();
void AstroSg_Ptn5x4Hatch();
void AstroSg_PtnSmallHatch();
void AstroSg_PtnUser1();
void AstroSg_PtnColorBar();
void AstroSg_SelectProgram();
void AstroSg_PtnMeme();

#endif // !defined(AFX_ASTROSG_H__WINDAS__INCLUDED_)
