// VgVtg.h : VTG card pattern generator back end (SG types 4 VG-516, 5 VG-530 through VTG32.DLL)
//
// Matching source, TU #48 (tu_map.md: 0x440480-0x44205f, file name a guess: "VgVtg.cpp").
// Free functions (prototypes.csv: __cdecl, no arguments). Each one builds a CSgCtrl on the stack
// (EH state 0) only to reach the SG globals through it.
// UNSURE: function names (names.tsv VtgSg_*), and every type name below.

#if !defined(AFX_VGVTG_H__WINDAS__INCLUDED_)
#define AFX_VGVTG_H__WINDAS__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// VTG32.DLL imports (Borland driver; __stdcall: no caller cleanup; the result is stored as a
// 16-bit value, so `short`). Signatures from the call sites and stubs/vtg32_stub.c.

extern "C" {
__declspec(dllimport) short __stdcall VTGFile_col(int nCard, char* pszFile);
__declspec(dllimport) short __stdcall VTGFile_tim(int nCard, char* pszFile);
__declspec(dllimport) short __stdcall VTGFile_pic(int nCard, char* pszFile);
}

/////////////////////////////////////////////////////////////////////////////
// CSgCtrl, the SG types and the SG globals (g_vtgCard, g_nSgIreLevel, g_nSgIreBox, ...): SgCtrl.h
// (TU #44, their owner).

#include "SgCtrl.h"		// SG_TIMING, SG_PATTERN, CSgCtrl, g_sgTiming, g_sgPatternState, g_vtgCard, g_nSgIreLevel/Box

/////////////////////////////////////////////////////////////////////////////
// This TU

short VtgSg_SetPattern();
void VtgSg_WriteBoxFile();
void VtgSg_WriteIreFile();
void VtgSg_WriteTimingFile();

#endif // !defined(AFX_VGVTG_H__WINDAS__INCLUDED_)
