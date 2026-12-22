// QdSg.h : Quantum Data pattern generator back end (QDMGEN32.DLL), free functions
//
// Matching source, TU #40 (tu_map.md: 0x438930-0x439d4f, file name a guess: "QdSg.cpp").
// All functions are __cdecl free functions (prototypes.csv: no ecx, caller cleanup).
// UNSURE: every function name (NAMES.md / tu_map.csv names; the original's are unknown).

#if !defined(AFX_QDSG_H__WINDAS__INCLUDED_)
#define AFX_QDSG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// QDMGEN32.DLL (imported by ordinal: port_open @102, port_close @103, port_command @110).
// __stdcall: the call sites push and do not clean up (port_command `ret 8`); see
// stubs/qdmgen32_stub.c. No __declspec(dllimport): the original calls the import thunk
// (`call 0x449512` -> `jmp [IAT]`), which is what a plain declaration gives.
// UNSURE: parameter constness and the return type (no caller here reads it).

extern "C" int __stdcall port_open(char* pszPort);
extern "C" int __stdcall port_close(void);
extern "C" int __stdcall port_command(char* pszCmd, char* pszReply);

/////////////////////////////////////////////////////////////////////////////
// SG types, CSgCtrl and the SG globals: SgCtrl.h (SgCtrl.cpp, TU #44).
// Layouts: layouts/sg.h L_SgTiming (0x80), L_SgPatternState (0xc), L_CSgCtrl (4, vtable only).

#include "SgCtrl.h"		// SG_TIMING, SG_PATTERN, CSgCtrl, g_jobState, g_jobColorState, g_nSgIreLevel/Box,
						// g_dQdVersion, g_qdLevel, g_qdArea (all defined in SgCtrl.cpp)

/////////////////////////////////////////////////////////////////////////////
// Globals defined in QdSg.cpp (.bss 0x460534-0x460547; only QdSg.cpp uses them)

extern short	g_qdHRes;				// 0x460546
extern short	g_qdVRes;				// 0x460544
extern float	g_qdBoxSize;			// 0x460540
extern float	g_qdBoxOffset;			// 0x46053c
extern short	g_qdBoxH;				// 0x46053a
extern short	g_qdBoxY;				// 0x460538
extern short	g_qdBoxW;				// 0x460536
extern short	g_qdBoxX;				// 0x460534

/////////////////////////////////////////////////////////////////////////////
// QdSg.cpp

void QdSg_TestImageStub();
int  QdSg_SetTimingAndPattern(SG_TIMING* pTiming);
void QdSg_SetTiming(SG_TIMING* pTiming);
void QdSg_SetPattern();
void QdSg_SetInvert();
void QdSg_TimingToPixels(SG_TIMING* pTiming, WORD* pPix);
int  RoundHalfUp(float fValue);
void QdSg_FreeIre();
void QdSg_TestImage2();
void QdSg_Image4x3Linearity();
void QdSg_Image5x4Linearity();
void QdSg_Image6PctWhite();
void QdSg_Image24x24();

#endif // !defined(AFX_QDSG_H__WINDAS__INCLUDED_)
