// Original layouts: procedure engine. The .prc records (on disk 0x80 bytes, in memory at a 0x82 stride)
// and CStepDlg (NAMES.md also CPrcRunDlg), the procedure runner dialog.
// Evidence: decomp/raw (CStepDlg ctor 0x42d584, dtor 0x42dd67, OnInitDialog 0x42e3e7, LoadPrc 0x42f074,
// ExecStep 0x4302e2 and its cases), objdump of windas.exe, docs/notes_prc.md, src/core/prc/PrcFile.h.
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------
// .prc header record (record 0), 0x80 bytes. LoadPrc 0x42f074 reads it with CFile::Read(.., 0x80).
struct L_PrcHeader {
    /*0x00*/ char chassis[0xc];      // [likely] chassis name; not read by windas.exe (DasEdit field)
    /*0x0c*/ char title[0x1e];       // [sure] "%-30s" in the window title (LoadPrc 0x42f074)
    /*0x2a*/ s16  stepCount;         // [sure] includes the END record (RunSteps 0x42f85f, g_stepCount 0x46035a)
    /*0x2c*/ u8   unk_2c[0x54];      // [unknown] not read by windas.exe
};
LAYOUT_SIZE(L_PrcHeader, 0x80);
LAYOUT_OFFSET(L_PrcHeader, stepCount, 0x2a);

// ---------------------------------------------------------------------------------------------
// Step record parameter layouts (union at record +0x1a, 0x66 bytes). Offsets in the comments are
// record offsets; each was read from the ExecStep 0x4302e2 handler named. Lists keep their on-disk
// terminators; each handler applies its own rule.
struct L_PrcScreen {                 // codes 0x01, 0x02, 0x1B..0x1F
    /*0x1a*/ u16 msgIds[8];          // [sure] hi byte 'A'..'Z' = message table, lo = index; end 0xFFFF (ShowMessages 0x433b56)
    /*0x2a*/ u8  btnIds[5];          // [sure] F1..F5 button ids, end 0 (ShowButtons 0x433f40)
    /*0x2f*/ u8  jumps[5];           // [sure] jump target per button, 0 = next (OnStepButton 0x434e11)
    /*0x34*/ u16 adjRegs[8];         // [sure] 0x01/0x1B/0x1D: registers to adjust, end < 1 (SetupSliders 0x434682)
};
struct L_PrcAdjustMonitor {          // 0x1B ExecAdjustMonitor 0x430919
    L_PrcScreen screen;              // 0x1a..0x43
    /*0x44*/ u16 monRegs[8];         // [sure] read-back registers (4 shown)
    /*0x54*/ s16 monDelays[8];       // [sure] ms before each read-back (ShowReadback 0x4342e8)
};
struct L_PrcProductInfo {            // 0x1C ExecProductInfo 0x4307a6
    /*0x1a*/ u16 msgIds[8];
    /*0x2a*/ u8  btnIds[5];
    /*0x2f*/ u8  jumps[5];
    /*0x34*/ u16 regs[6];            // [sure] year, week, serial bytes 0..3 (WriteProductInfo 0x434f0b)
};
struct L_PrcAdjustResult {           // 0x1D ExecAdjustResult 0x43056f
    L_PrcScreen screen;              // 0x1a..0x43
    /*0x44*/ u16 unk_44;             // [unknown] not read
    /*0x46*/ u16 monRegs[2];         // [sure]
    /*0x4a*/ u16 triggerReg;         // [sure]
    /*0x4c*/ s16 triggerValue;       // [sure]
};
struct L_PrcRegVar {                 // 0x07 JobRead 0x430e26 / 0x08 JobWrite 0x431158
    /*0x1a*/ u16 regs[25];           // [sure] end 0xFFFF
    /*0x4c*/ u8  vIndex[25];         // [sure] V1..V100
};
struct L_PrcRegWrite {               // 0x09 JobRegWrite 0x431575
    /*0x1a*/ u16 regs[25];           // [sure] end 0xFFFF
    /*0x4c*/ s16 values[25];         // [sure]
};
struct L_PrcMath {                   // 0x0C JobMathStep 0x4317ea
    /*0x1a*/ char expr[0x66];        // [sure] "Vn=expr", NUL-terminated; strcpy'd into char[60] (JobMath 0x435ddf)
};
struct L_PrcAbl {                    // 0x0E JobAbl 0x43182d
    /*0x1a*/ u8 vIndex;              // [sure]
};
struct L_PrcRsvSet {                 // 0x0F JobRsvSet 0x431a18
    /*0x1a*/ u16 regs[25];           // [sure] copied to g_rsvRegs 0x46013c
};
struct L_PrcRgbJump {                // 0x12 JobRgbMinJmp 0x4323e2 / 0x13 JobRgbMaxJmp 0x432959
    /*0x1a*/ u16 regs[3];            // [sure]
    /*0x20*/ u8  jumps[3];           // [sure] 1..stepCount-1
};
struct L_PrcIre {                    // 0x14 JobIreSet 0x432ed2
    /*0x1a*/ s16 ire;                // [sure] 0..100
    /*0x1c*/ s16 boxPct;             // [sure] 0..100
};
struct L_PrcMaxMin {                 // 0x15 JobMaxMin 0x431e6b
    /*0x1a*/ s16 mode;               // [sure] 1 = max, 2 = min
    /*0x1c*/ u8  vList[25];          // [sure] end 0
    /*0x35*/ u8  resultV;            // [sure]
};
struct L_PrcSgSet {                  // 0x16 JobSgSet 0x4330d8
    /*0x1a*/ u16 setReg;             // [sure] written with 1 unless 0xFFFF
    /*0x1c*/ u16 toggleReg[3];       // [sure] SG type 9 colour toggles -> CStepDlg+0x13e
};
struct L_PrcDcnvCond {               // 0x17 JobDcnvCond 0x43324b
    /*0x1a*/ u8  cols;               // [sure]
    /*0x1b*/ u8  rows;               // [sure]
    /*0x1c*/ u8  rowJumps[15];       // [sure] -> g_rowJumps 0x4604fc
    /*0x2b*/ u8  unk_2b[0xb];        // [unknown]
    /*0x36*/ u16 resetReg;           // [sure] CDcnvPointDlg::OnSave 0x40ab9a
};
struct L_PrcDcnvRst {                // 0x18 JobDcnvRst 0x43339f
    /*0x1a*/ u16 baseRegs[11];       // [sure] end 0
    /*0x30*/ s16 values[11];         // [sure]
    /*0x46*/ u8  counts[11];         // [sure]
};
struct L_PrcDcnvAdjust {             // 0x19 ExecDcnvAdjust 0x4335a8
    /*0x1a*/ u8  x;                  // [sure]
    /*0x1b*/ u8  y;                  // [sure]
    /*0x1c*/ u16 adjRegs[8];         // [sure] 4 used
    /*0x2c*/ u8  btnIds[5];          // [sure] 4 used
    /*0x31*/ u8  jumps[5];           // [sure]
    /*0x36*/ u16 msgIds[5];          // [sure]
};
struct L_PrcDcnvTable {              // 0x1A (RunSteps 0x42f85f)
    /*0x1a*/ s16 column;             // [sure] 1..4
    /*0x1c*/ u16 regs[48];           // [sure] -> g_dcnvTable 0x460368
};
union L_PrcParams {
    u8 raw[0x66];
    L_PrcScreen screen;  L_PrcAdjustMonitor adjMon;  L_PrcProductInfo product;  L_PrcAdjustResult result;
    L_PrcRegVar regVar;  L_PrcRegWrite regWrite;  L_PrcMath math;  L_PrcAbl abl;  L_PrcRsvSet rsv;
    L_PrcRgbJump rgb;  L_PrcIre ire;  L_PrcMaxMin maxMin;  L_PrcSgSet sgSet;  L_PrcDcnvCond dcnvCond;
    L_PrcDcnvRst dcnvRst;  L_PrcDcnvAdjust dcnvAdj;  L_PrcDcnvTable dcnvTable;
};
LAYOUT_SIZE(L_PrcParams, 0x66);
LAYOUT_OFFSET(L_PrcAdjustMonitor, monDelays, 0x54 - 0x1a);
LAYOUT_OFFSET(L_PrcAdjustResult, triggerValue, 0x4c - 0x1a);
LAYOUT_OFFSET(L_PrcDcnvCond, resetReg, 0x36 - 0x1a);
LAYOUT_OFFSET(L_PrcMaxMin, resultV, 0x35 - 0x1a);

// Step record (records 1..stepCount), 0x80 bytes on disk.
struct L_PrcStep {
    /*0x00*/ char name[0x14];        // [sure] " %-20s" in the step log (ExecStep 0x4302e2)
    /*0x14*/ u8   signal;            // [sure] SG timing; 255 = unchanged, 201 = model default (SgSetSignalPatternRgb 0x435381)
    /*0x15*/ u8   pattern;           // [sure] 0..16, 255 = unchanged, 14 = IRE window
    /*0x16*/ u8   rgb;               // [sure] colour 0..6 / 10..16, 255 = unchanged (SetInternalColor 0x42f27d)
    /*0x17*/ u8   wait;              // [sure] wait code 1..40 (PrcWait 0x435867)
    /*0x18*/ u8   unk_18;            // [unknown] not read
    /*0x19*/ u8   code;              // [sure] step code, jump table 0x433ada (ExecStep 0x4302e2)
    /*0x1a*/ L_PrcParams p;          // [sure] see above
};
LAYOUT_SIZE(L_PrcStep, 0x80);
LAYOUT_OFFSET(L_PrcStep, code, 0x19);
LAYOUT_OFFSET(L_PrcStep, p, 0x1a);

// In-memory slot: records are read at a 0x82 stride (LoadPrc 0x42f074: base + i*0x82); the two
// trailing bytes are never read or written [sure]. OnInitDialog 0x42e3e7 presets slots 1..255 with
// name[0] = 0 and code 0x63.
struct L_PrcSlot {
    /*0x00*/ u8 rec[0x80];           // L_PrcHeader (slot 0) or L_PrcStep
    /*0x80*/ u8 pad[2];              // [sure] unused
};
LAYOUT_SIZE(L_PrcSlot, 0x82);

// ---------------------------------------------------------------------------------------------
// CStepDlg / CPrcRunDlg — CDialog IDD 0x87 (135, "Step by Step"); vtable 0x451db8; ctor 0x42d584;
// dtor 0x42dd67; size 0x84b0 [likely: RunSelectedProcedure 0x42b8f2 has it on the stack at
// ebp-0x8558 with the next local at ebp-0xa8 -> 0x84b0; last member read is the s16 at +0x84ac].
// Base: CDialog, opaque, 0x60 bytes [likely: MFC 6.0 (mfc42.dll) CWnd = 0x40 (operator new(0x40) for
// each CButton/CEdit/CStatic in the ctor, embedded controls spaced 0x40 apart) + 8 CDialog dwords;
// the first own member is +0x60 (ctor loop 0x42d584)].
//
// vtable 0x451db8, 54 slots (slot 54 is data). Overrides (all others are mfc42 import thunks 0x449xxx):
//   1 (0x04) 0x4387a0 scalar deleting dtor (-> 0x42dd67)
//   2 (0x08) 0x406d30, 3 (0x0c) 0x406d80, 4 (0x10) 0x406d90  [unknown] small shared helpers of the app's dialogs
//  12 (0x30) 0x42e3d7 GetMessageMap (message map 0x451cc0, base map via 0x42e3cd _GetBaseMessageMap)
//  35 (0x8c) 0x42e341 DoDataExchange
//  36 (0x90) 0x406e40, 37 (0x94) 0x406e60  [unknown] shared with other app dialogs
//  38 (0x98) 0x437a15 PreTranslateMessage
//  49 (0xc4) 0x42e3e7 OnInitDialog
//  51 (0xcc) 0x435134 OnOK (CDialog::OnOK)
//  52 (0xd0) 0x435147 OnCancel (empty: ESC does nothing)
struct L_CStepDlg {
    /*0x0000*/ u8    base_CDialog[0x60];  // [likely] see above
    /*0x0060*/ ptr32 buttons[5];          // [sure] CButton* (new 0x40) F1..F5; ctor/dtor 0x42d584/0x42dd67
    /*0x0074*/ ptr32 jumpLabels[5];       // [sure] CEdit* debug jump labels (ShowButtons 0x433f40)
    /*0x0088*/ ptr32 sliders[8];          // [sure] slider controls; CScrollBar* [likely]: ctor FUN_00415670, CTLCOLOR_SCROLLBAR (5) in OnCtlColor 0x435152
    /*0x00a8*/ ptr32 sliderEdits[8];      // [sure] CEdit* value edits (OnSliderEditEnter 0x437243)
    /*0x00c8*/ ptr32 sliderNames[8];      // [sure] CStatic* register names (also YEAR/WEEK/SERIAL labels)
    /*0x00e8*/ ptr32 readbackValues[8];   // [sure] CStatic* (ShowReadback 0x4342e8). The ctor's 8-loop allocates 8,
                                          //        the dtor's 4-loop deletes only [0..3] (ORIGINAL BUG: leak of 4)
    /*0x0108*/ ptr32 readbackNames[8];    // [sure] CStatic*; same 8 allocated / 4 deleted
    /*0x0128*/ ptr32 dcnvDlg;             // [sure] CDcnvPointDlg* (new 0x16c), modeless, Create(0x99); dtor calls slot 24 DestroyWindow
    /*0x012c*/ ptr32 productEdits[3];     // [sure] CEdit* year/week/serial (WriteProductInfo 0x434f0b)
    /*0x0138*/ s16   toggleFlag[3];       // [sure] SG type-9 colour toggle state (SetInternalColor 0x42f27d); never initialised
    /*0x013e*/ s16   toggleReg[3];        // [sure] toggle registers (JobSgSet 0x4330d8); never initialised
    /*0x0144*/ u8    unk_0144[0x1a];      // [unknown] no access found
    /*0x015e*/ L_PrcSlot recs[0x100];     // [sure] OnInitDialog 0x42e3e7 sets recPtr = this+0x15e; LoadPrc 0x42f074
    /*0x835e*/ u8    unk_835e[2];         // [unknown] alignment
    /*0x8360*/ ptr32 recPtr;              // [sure] = &recs[0] (OnInitDialog 0x42e3e7)
    /*0x8364*/ u32   strTitle;            // [likely] CString (ctor/dtor); use not traced
    /*0x8368*/ u8    unk_8368[4];         // [unknown] alignment before the CWnd member
    /*0x836c*/ u8    editSignal[0x40];    // [sure] CEdit, DDX 0x42f: signal status text (ShowSignalStatus 0x42fde8)
    /*0x83ac*/ u8    staticStepName[0x40];// [sure] CStatic, DDX 0x430
    /*0x83ec*/ u8    listLog[0x40];       // [sure] CListBox, DDX 0x42d: step log
    /*0x842c*/ u8    staticStepNo[0x40];  // [sure] CStatic, DDX 0x42e
    /*0x846c*/ u8    btnDebug[0x40];      // [sure] CButton, DDX IDOK(1): shown only in debug mode
    /*0x84ac*/ s16   productMode;         // [sure] 1 while the 0x1C product-info screen is up (ExecStep 0x4302e2, OnStepButton 0x434e11)
    /*0x84ae*/ u8    unk_84ae[2];         // [likely] padding to the 0x84b0 frame size
};
LAYOUT_SIZE(L_CStepDlg, 0x84b0);
LAYOUT_OFFSET(L_CStepDlg, buttons, 0x60);
LAYOUT_OFFSET(L_CStepDlg, dcnvDlg, 0x128);
LAYOUT_OFFSET(L_CStepDlg, toggleFlag, 0x138);
LAYOUT_OFFSET(L_CStepDlg, recs, 0x15e);
LAYOUT_OFFSET(L_CStepDlg, recPtr, 0x8360);
LAYOUT_OFFSET(L_CStepDlg, editSignal, 0x836c);
LAYOUT_OFFSET(L_CStepDlg, productMode, 0x84ac);

// Runner state that is NOT in the object: interpreter globals (ctor 0x42d584 sets g_pStepDlg
// 0x4604f8 = this and gUnrelatedStateFlag = 1; dtor clears the flag). Addresses for layouts/globals.h
// (owned by the app area): V[101] s16 0x4601d8, Vset 0x460170, rsvRegs[25] 0x46013c, rsvVals[25]
// 0x460108, rsvValid u8 0x460106, rgbVals[3] 0x460100, btnIds[5] 0x460350, jumps[5] 0x460344,
// msgIds[8] 0x460334, adjRegs[8] 0x460324, monRegs[8] 0x460314, monDelays[8] 0x460304, monVals[4]
// 0x4602fc, productRegs[6] 0x4602f0, linked[8] 0x4602e0, buttonsShown 0x4602dc, slidersShown 0x4602da,
// readbacksShown 0x4602d8, sliderPos/Min/Max[8] 0x460594/0x4605a4/0x4605b4, sel 0x4605c8, keyDelta
// 0x4605c4, newValue 0x4605c6, focus 0x460592, shift 0x460590, stepCount 0x46035a, cur 0x46035c,
// autoAdvance 0x46035e, dcnvCond u8 0x4600fc, dcnvTable[48][4] 0x460368, dcnvX/Y 0x460510/0x46050e,
// rowJumps[15] 0x4604fc, gridCols/Rows 0x45bab4/0x45bab6, dcnvResetReg 0x46050c, SG cache
// 0x460366/64/62/60, ire/box 0x4606b0/0x4606b2, sgSignalSame/ColorSame 0x4606d0/0x4606d4.
// Fonts (CFont, 8 bytes each, created in the ctor): 0x4602b0 Century 18, 0x4602d0/0x4602c8/0x4602c0
// Century 15, 0x4602b8 Courier 15, 0x4602a8 Century 15. Brushes (CBrush*, new 8): 0x460070 0xbe8cc8,
// 0x46006c 0xfafa32, 0x460068 0xdcb4f0, 0x460064 0xdcb4f0, 0x460060 0xc8fafa, 0x46005c 0xc8fac8,
// 0x460058 0xfac832.
// Wave 3: g_prcButtonLabels CString[24] at 0x46009c (button label per .prc button id; $E1 0x42d3de,
// $E2 InitPrcButtonLabels 0x42d3ed, $E3 0x42d55a, $E4 0x42d56c) is listed in layouts/globals.h.
// SignExtend8 copy 3 at 0x43510b is a __thiscall member of CStepDlg (ecx saved at ebp-4, one stack
// argument, `ret 4`); it does not use `this`. Proposed CStepDlg::SignExtend8.
