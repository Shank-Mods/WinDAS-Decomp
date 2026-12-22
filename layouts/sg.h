// Original layouts: SG (pattern generator) area. Written by the wave 3 leftovers pass; it covers only what
// that pass touched (CSgCtrl and the AstroSg_SelectProgram record). The SG globals (g_sgTiming 0x45e4f8,
// g_sgPatternState 0x45e5e8, name tables 0x45f810..0x45f8c4) are in layouts/globals.h.
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------
// CSgCtrl — vtable 0x451ffc, ctor 0x43eb40, dtor 0x43eb57, scalar deleting dtor 0x43f640, size 4  [likely]
// An empty stack object: the ctor and dtor only store the vtable; every method works on globals.
// vtable slots: 0 = 0x43f640 scalar deleting dtor [sure: the only virtual]. The next dwords
// (0x49742400 = 1.0e6f, 0x40000000 = 2.0f, 0x3f800000 = 1.0f) are float constants, not slots [likely].
struct L_CSgCtrl {
    /*0x000*/ ptr32 vtbl;   // [sure] 0x43eb40 / 0x43eb57
};
LAYOUT_SIZE(L_CSgCtrl, 0x4);

// ---------------------------------------------------------------------------------------------
// Pattern-select record passed to VG_SetPtnSelect (TRANSDLL ord 125), 18 dwords = 0x48 bytes on the stack.
// AstroSg_SelectProgram 0x403b7f: ebp-0x60..ebp-0x19 (sub esp, 0x60); AstroSetTiming 0x401156 uses the same
// shape. Field meanings unknown (the DLL is not decompiled).
struct L_VgPtnSelect {
    /*0x00*/ u32 d0;           // [sure] 0 in both users
    /*0x04*/ u32 d1;           // [sure] 1 in 0x403b7f, 0 in 0x401156
    /*0x08*/ u32 d2_12[11];    // [sure] 0
    /*0x34*/ u32 d13_15[3];    // [sure] 1, 1, 1
    /*0x40*/ u32 d16;          // [sure] never written by windas.exe (uninitialised stack, ebp-0x20)
    /*0x44*/ u32 d17;          // [sure] 0
};
LAYOUT_SIZE(L_VgPtnSelect, 0x48);
LAYOUT_OFFSET(L_VgPtnSelect, d16, 0x40);

// The QdSg_* image builders (0x438930, 0x43978e..0x439b4f) use a 52-byte stack reply buffer
// (ebp-0x34, `undefined1 local_38[52]`) for every port_command; see sg/sg_driver.h.

// =============================================================================================
// Added by the dlgdata wave 3 pass: the SG data blocks (globals.h gives their addresses; sizes and fields
// here). Field meanings follow src/core/sg/sg_ctrl.h ("likely" where only the default values and the three
// back ends' formatting show them).

// g_sgTiming 0x45e4f8 — 0x80 bytes  [sure size: SgLoadTimingFromModel 0x43e95b copies 0x20 + 9 floats + 12
// widened shorts ending at +0x7c; SgSetDefaultTiming 0x43f224 writes every dword up to +0x7c; the next global,
// g_sgLimits, starts at 0x45e578 = +0x80]
struct L_SgTiming {
    /*0x00*/ char signalName[16];  // [sure] .data initial "VGA Graphics"; AstroSetPattern / QdSetPattern argument
    /*0x10*/ char resolution[16];  // [likely] "640 x 480" (SgSetDefaultTiming)
    /*0x20*/ s32  modeNo;          // [sure] CFailureDlg/CMaintenanceDlg set 0xC9 through SgGetTiming()+0x20
                                   //        (0x418ab8 / 0x4209d3); QD "FMTN Mode%d" uses modeNo+1
    /*0x24*/ f32  dotClockMHz;     // [likely] 25.175 default
    /*0x28*/ f32  hFreqHz;         // [likely] 31469
    /*0x2c*/ f32  hTotalUs;        // [likely]
    /*0x30*/ f32  hBlankUs;        // [likely]
    /*0x34*/ f32  hFrontPorchUs;   // [likely]
    /*0x38*/ f32  hSyncUs;         // [likely]
    /*0x3c*/ f32  hBackPorchUs;    // [likely]
    /*0x40*/ f32  hActiveUs;       // [likely]
    /*0x44*/ f32  vFreqHz;         // [likely] 59.94
    /*0x48*/ s32  vTotal;          // [likely] 525
    /*0x4c*/ s32  vBlank;          // [likely]
    /*0x50*/ s32  vFrontPorch;     // [likely]
    /*0x54*/ s32  vSync;           // [likely]
    /*0x58*/ s32  vBackPorch;      // [likely]
    /*0x5c*/ s32  vActive;         // [sure] QdSetPattern copies it to qdVRes 0x460544
    /*0x60*/ s32  syncOnGreen;     // [likely] VTG file "G"
    /*0x64*/ s32  separateSync;    // [likely] VTG file "T"
    /*0x68*/ s32  compositeSync;   // [likely] VTG file "C"
    /*0x6c*/ s32  hSyncNegative;   // [likely]
    /*0x70*/ s32  vSyncNegative;   // [likely]
    /*0x74*/ s32  unused74;        // [sure] only SgSetDefaultTiming writes it (0)
    /*0x78*/ s32  unused78;        // [sure] only SgSetDefaultTiming writes it (0)
    /*0x7c*/ s32  interlace;       // [likely]
};
LAYOUT_SIZE(L_SgTiming, 0x80);
LAYOUT_OFFSET(L_SgTiming, modeNo, 0x20);
LAYOUT_OFFSET(L_SgTiming, vActive, 0x5c);

// The model's current timing record (CMdlData block + 0x74 = "curTiming"; CWINDASDoc model data + 0xfb8),
// read by SgLoadTimingFromModel 0x43e95b — 0x60 bytes  [sure: the copy reads +0x00..+0x5f]
struct L_SgModelTiming {
    /*0x00*/ char signalName[16];  // [sure]
    /*0x10*/ char resolution[16];  // [sure]
    /*0x20*/ s16  modeNo;          // [sure] widened to L_SgTiming::modeNo
    /*0x22*/ s16  pad22;           // [sure] not copied
    /*0x24*/ f32  f[9];            // [sure] dotClock .. vFreq, same order as L_SgTiming
    /*0x48*/ s16  v[12];           // [sure] vTotal .. vSyncNegative (11), then interlace; each widened to s32
};
LAYOUT_SIZE(L_SgModelTiming, 0x60);

// g_sgLimits 0x45e578 — s16[11][5] = 0x6e bytes + 2 bytes  [sure]
// Row = SG_NAME (0..10). SgCheckTiming reads [0] max dot clock MHz, [1] max H kHz, [2] max V Hz; [3]/[4]
// (2048/4096, 9000/9000) have no reader. There is no row for 11 ("END"): kSgLimits[11] in sg_ctrl.cpp,
// {0,0,0,3,0}, is the 2 padding bytes at 0x45e5e6 followed by g_sgPatternState (pattern 0, colour 3) read as
// shorts [sure: bytes 0x45e5e6..0x45e5ef]. Harmless: SgCheckTiming is never reached with type 11.
struct L_SgLimitsRow {
    /*0x0*/ s16 maxDotClockMHz;    // [sure] SgCheckTiming
    /*0x2*/ s16 maxHFreqKHz;       // [sure]
    /*0x4*/ s16 maxVFreqHz;        // [sure]
    /*0x6*/ s16 unk6;              // [unknown] 2048 / 9000, no reader
    /*0x8*/ s16 unk8;              // [unknown] 4096 / 9000, no reader
};
LAYOUT_SIZE(L_SgLimitsRow, 0xa);
struct L_SgLimits {
    /*0x00*/ L_SgLimitsRow row[11]; // [sure] 0x45e578..0x45e5e5
    /*0x6e*/ u8 pad_6e[2];          // [sure] zero
};
LAYOUT_SIZE(L_SgLimits, 0x70);

// g_sgPatternState 0x45e5e8 — 0xc bytes  [sure: CSgCtrl::GetSgPatternState 0x43ec0a returns its address;
// .data initial {0, 3, 0}]
struct L_SgPatternState {
    /*0x0*/ s32 pattern;           // [sure] 0..13 (VTG also 15, 16)
    /*0x4*/ s32 color;             // [sure] 3 = RGB initially
    /*0x8*/ s32 inverse;           // [sure]
};
LAYOUT_SIZE(L_SgPatternState, 0xc);

// g_vtgCard 0x45e4f0 (s32, .data 1) sits just before g_sgTiming; 0x45e4f4 is not referenced.  [sure]

// Astro (TRANSDLL) pattern argument blocks: windas.exe builds them on the stack and passes their address
// (stdcall, `ret 8`). Sizes are what windas.exe reserves and fills; field meanings are unknown (the DLL is
// not decompiled), so they are dword arrays.
struct L_VgPtnColorBar  { /*0x00*/ u32 d[12];  };  // [sure] VG_SetPtnColorBar (ord 117), 0x403abc
LAYOUT_SIZE(L_VgPtnColorBar, 0x30);
struct L_VgPtnDot       { /*0x00*/ u32 d[2];   };  // [sure] VG_SetPtnDot (ord 119), 0x4037ff
LAYOUT_SIZE(L_VgPtnDot, 0x8);
struct L_VgPtnWindow    { /*0x00*/ u32 d[10];  };  // [sure] VG_SetPtnWindow (ord 128), 3 call sites
LAYOUT_SIZE(L_VgPtnWindow, 0x28);
struct L_VgPtnGrayScale { /*0x00*/ u32 d[17];  };  // [sure] VG_SetPtnGrayScale (ord 121), 0x402100
LAYOUT_SIZE(L_VgPtnGrayScale, 0x44);
struct L_VgPtnCharacter { /*0x00*/ u32 d[5];   };  // [sure] VG_SetPtnCharacter (ord 115), 3 call sites
LAYOUT_SIZE(L_VgPtnCharacter, 0x14);
struct L_VgPtnCrossHatch{ /*0x00*/ u32 d[2];   };  // [sure] VG_SetPtnCrossHatch (ord 118), 4 call sites
LAYOUT_SIZE(L_VgPtnCrossHatch, 0x8);
struct L_Vg2Program     { /*0x000*/ u32 d[118]; }; // [sure] VG2_SetProgram (ord 5), AstroSetTiming 0x401156
LAYOUT_SIZE(L_Vg2Program, 0x1d8);
struct L_VgUserChar     { /*0x000*/ u8 bitmap[0x400]; }; // [sure] VG_SetUserCharacter(0xE0, buf) (ord 129), 0x4040ca
LAYOUT_SIZE(L_VgUserChar, 0x400);
