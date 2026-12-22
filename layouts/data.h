// Original layouts: data files and their holder classes (model DB, .mdl, .chs, .std).
// Evidence: decomp/raw (ctors 0x41ea70 / 0x404950 / 0x43f9f0, CWINDASDoc ctor 0x444d08, loaders), the
// static_asserts and field notes in src/core/data/*.h, docs/rebuild_data.md, docs/notes_models.md.
// Confidence follows the data area's notes: fields named there as UNSURE are [guess]/[unknown] here.
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------
// Model database (mdlsel.ins / mdlsel.sel), 0x80-byte records. Strings are nibble-swapped on disk
// (CNibbleCodec); the layout is the decoded record.  [sure: ModelDb loader, docs/notes_models.md]
struct L_ModelRecord {
    /*0x00*/ char name[0x14];        // [sure] product name, e.g. "CPD-G520" (decode length 0x13)
    /*0x14*/ s16  cya;               // [sure] chassis family id -> mdlsel.cya
    /*0x16*/ char mdlFile[10];       // [sure] .mdl base name, e.g. "3549"
    /*0x20*/ char catsProc[10];      // [sure] "CATS PROC" column
    /*0x2a*/ s16  cus;               // [sure] customer id -> mdlsel.cus
    /*0x2c*/ s16  comType;           // [sure] -> mdlsel.cmm; 1 = ECS, 2 = ECS2 (EcsSetType)
    /*0x2e*/ s16  mai;               // [sure] version id -> mdlsel.mai
    /*0x30*/ char desc[0x50];        // [sure] description (decode length 0x27)
};
LAYOUT_SIZE(L_ModelRecord, 0x80);

struct L_LookupRecord {              // mdlsel.cya / .cmm / .mai, 0x0c bytes  [sure]
    /*0x0*/ s16  id;
    /*0x2*/ char text[10];
};
LAYOUT_SIZE(L_LookupRecord, 0x0c);

struct L_CustomerRecord {            // mdlsel.cus, 0x16 bytes  [sure]
    /*0x00*/ s16  id;
    /*0x02*/ char text[20];
};
LAYOUT_SIZE(L_CustomerRecord, 0x16);

struct L_ModelDisplayRow {           // display table DAT_0045feec, 0xaa bytes (ModelDb_BuildDisplayTable)  [sure]
    /*0x00*/ char name[0x14];
    /*0x14*/ char chassis[10];       // mdlsel.cya text
    /*0x1e*/ char mdlFile[10];
    /*0x28*/ char catsProc[10];
    /*0x32*/ char customer[0x14];    // mdlsel.cus text
    /*0x46*/ char comType[10];       // mdlsel.cmm text
    /*0x50*/ char version[10];       // mdlsel.mai text
    /*0x5a*/ char desc[0x50];        // strncpy 0x27
};
LAYOUT_SIZE(L_ModelDisplayRow, 0xaa);

// ---------------------------------------------------------------------------------------------
// .mdl block, 0x8c00 bytes (malloc(0x8c00) in CMdlData ctor 0x41ea70; global DAT_0046067c).
struct L_MdlTiming {                 // PRE_PARA / ADJ_PARA / AVPRE_PARA record, 0x50 bytes
    /*0x00*/ char name[16];          // [sure] e.g. "VGA_60Hz"
    /*0x10*/ f32  dotClockMHz;       // [sure]
    /*0x14*/ f32  fhKHz;             // [sure]
    /*0x18*/ f32  fvHz;              // [sure]
    /*0x1c*/ u8   pad1c[4];          // [sure] never set (0xCC in files)
    /*0x20*/ s16  h[6];              // [sure] total, blank, front porch, sync, back porch, active
    /*0x2c*/ s16  v[6];              // [sure]
    /*0x38*/ u8   syncType;          // [likely] 0 / 2 / 3
    /*0x39*/ u8   flag39;            // [guess] H sync polarity
    /*0x3a*/ u8   flag3a;            // [guess] V sync polarity
    /*0x3b*/ u8   flag3b;            // [guess] interlace
    /*0x3c*/ char sizeStr[8];        // [sure] e.g. "388*291"
    /*0x44*/ s16  w44;               // [guess] SG timing program number
    /*0x46*/ u8   tail46[10];        // [sure] always zero
};
LAYOUT_SIZE(L_MdlTiming, 0x50);

struct L_MdlMpuMode {                // MPU_MODE block, 0x710 bytes
    /*0x000*/ s32  head;             // [likely]
    /*0x004*/ s16  grid[30][30];     // [sure] row stride 0x3c; meaning of rows/columns [unknown]
    /*0x70c*/ char tail[4];          // [sure] "PREP" after Clear 0x41ead0
};
LAYOUT_SIZE(L_MdlMpuMode, 0x710);

struct L_MdlBlock {
    /*0x0000*/ char        chsFile[16];      // [sure] e.g. "CR1.chs"
    /*0x0010*/ s16         nPre;             // [sure] PRE_PARA count (30 max)
    /*0x0012*/ s16         nAdj;             // [sure] ADJ_PARA count (20 max)
    /*0x0014*/ s16         defaultPre;       // [sure] 1-based PRE index for timing id 201 (SgSetSignalPatternRgb)
    /*0x0016*/ s16         w16;              // [sure] read/written, never used (0xCDCD in most files)
    /*0x0018*/ L_MdlTiming pre[30];          // [sure]
    /*0x0978*/ L_MdlTiming adj[20];          // [sure]
    /*0x0fb8*/ u8          curTiming[0x74];  // [sure] runtime: CModel::SelectTiming 0x420190
    /*0x102c*/ s32         nMpuData;         // [sure]
    /*0x1030*/ s32         nMpuMode;         // [sure]
    /*0x1034*/ s16         mpuData[20][256]; // [sure] register defaults by register index
    /*0x3834*/ L_MdlMpuMode mpuMode[10];     // [sure]
    /*0x7ed4*/ s32         nPrc;             // [sure] Procedure menu count
    /*0x7ed8*/ char        prc[30][16];      // [sure] .prc base names
    /*0x80b8*/ s32         nTup;             // [sure]
    /*0x80bc*/ char        tup[5][16];       // [sure] touch-up .prc names
    /*0x810c*/ u8          tupExtra[0x74];   // [unknown] read/written with TUP_DATA, zero in every file
    /*0x8180*/ s16         spA[15][6];       // [unknown] SPECIAL tables
    /*0x8234*/ s16         spB[5][10];       // [unknown]
    /*0x8298*/ s16         spC[5][10];       // [unknown]
    /*0x82fc*/ s16         spD[5][15][10];   // [unknown]
    /*0x88d8*/ s16         nAvPre;           // [sure]
    /*0x88da*/ u8          pad88da[2];       // [sure] alignment
    /*0x88dc*/ L_MdlTiming avPre[10];        // [sure]
    /*0x8bfc*/ u16         umtNo;            // [sure] 1-based MPU_MODE block for UMT Init; unsigned: every load is xor+mov 16 (zero-extend), 0x41d9d8, 0x437fa5, 0x4400e2, 0x440220
    /*0x8bfe*/ u8          pad8bfe[2];       // [sure]
};
LAYOUT_SIZE(L_MdlBlock, 0x8c00);
LAYOUT_OFFSET(L_MdlBlock, curTiming, 0xfb8);
LAYOUT_OFFSET(L_MdlBlock, mpuMode, 0x3834);
LAYOUT_OFFSET(L_MdlBlock, nPrc, 0x7ed4);
LAYOUT_OFFSET(L_MdlBlock, umtNo, 0x8bfc);

// CMdlData — vtable 0x45163c (1 slot: 0x4204e0 scalar deleting dtor -> 0x41ea9b), ctor 0x41ea70,
// size 8 [sure: operator new(8) in CWINDASDoc 0x444d08].
struct L_CMdlData {
    /*0x0*/ ptr32 vtbl;              // [sure]
    /*0x4*/ ptr32 data;              // [sure] L_MdlBlock*, malloc(0x8c00)
};
LAYOUT_SIZE(L_CMdlData, 8);

// ---------------------------------------------------------------------------------------------
// .chs block, 0x974 bytes (malloc(0x974) in CChsData ctor 0x404950; DAT_00460674). The file holds the
// first 0x85c bytes; the loader asks for 0x974.
struct L_ChsTimingTable {            // chs+0x14 (DAT_00460670), 0x118 bytes
    /*0x000*/ s16 count;             // [sure] slider handles used by CFactPresetDlg::OnHScroll
    /*0x002*/ s16 handles[30];       // [sure]
    /*0x03e*/ s16 w3e[30];           // [unknown] per-slider value
    /*0x07a*/ u8  b7a[30];           // [unknown] zero everywhere
    /*0x098*/ s16 w98[30];           // [unknown] more UMT-block handles
    /*0x0d4*/ s16 presetRegs[5];     // [sure] chs+0xe8: written per preset (0x40b074, 0x40f344)
    /*0x0de*/ s16 wde;               // [unknown]
    /*0x0e0*/ s16 we0[10];           // [unknown] handles
    /*0x0f4*/ s16 wf4[10];           // [unknown]
    /*0x108*/ s32 d108[4];           // [unknown]
};
LAYOUT_SIZE(L_ChsTimingTable, 0x118);

struct L_ChsFailure {                // chs+0x2b8 (DAT_00460664), 0x82 bytes
    /*0x00*/ s16  reg;               // [sure] status register; 0 ends the list (CFailureDlg 0x418c0d)
    /*0x02*/ char bitNames[8][16];   // [sure]
};
LAYOUT_SIZE(L_ChsFailure, 0x82);

struct L_ChsRegList {                // enter/exit service lists, 0x2c bytes (0x43dab2 / 0x43ded7)
    /*0x00*/ s32 d0;                 // [unknown] zero everywhere
    /*0x04*/ s16 regs[10];           // [sure] 0-terminated; name "Timer" = sleep value x 100 ms
    /*0x18*/ s16 values[10];         // [sure]
};
LAYOUT_SIZE(L_ChsRegList, 0x2c);

struct L_ChsBlock {
    /*0x000*/ char             stdFile[16];      // [sure] e.g. "CR1.std"
    /*0x010*/ s16              w10;              // [unknown] 1 everywhere
    /*0x012*/ u8               pad12[2];         // [sure]
    /*0x014*/ L_ChsTimingTable timing;           // [sure]
    /*0x12c*/ s16              items[70];        // [sure] well-known registers (DAT_0046066c): +0x0c NEXT_U_MODE,
                                                 //        +0x14 service save, +0x16 user save, +0x18 audio save,
                                                 //        +0x22 colour save, +0x28 ABL, +0x2a/2c H/V freq,
                                                 //        +0x2e sync status, +0x32 mode (procedure engine)
    /*0x1b8*/ s8               menuFlags[5][10]; // [sure] 1 = enabled; char (signed): movsx loads 0x41d907 (+0x1c3), 0x41d93e (+0x1c4)
    /*0x1ea*/ u8               pad1ea[2];        // [sure]
    /*0x1ec*/ s32              d1ec;             // [unknown]
    /*0x1f0*/ s16              w1f0[100];        // [unknown]
    /*0x2b8*/ L_ChsFailure     failure[5];       // [sure]
    /*0x542*/ u8               pad542[2];        // [sure]
    /*0x544*/ s32              sliderCount;      // [sure] pairs used by CStepDlg::SetupSliders 0x434682
    /*0x548*/ s16              sliderA[50];      // [sure]
    /*0x5ac*/ s16              sliderB[50];      // [sure]
    /*0x610*/ L_ChsRegList     enterService;     // [sure]
    /*0x63c*/ L_ChsRegList     exitService;      // [sure]
    /*0x668*/ char             name[16];         // [sure] e.g. "CR1"
    /*0x678*/ s16              sgWait;           // [sure] SG settle x 100 ms (0x405026)
    /*0x67a*/ u8               z67a[0x1a2];      // [unknown] zero in Clear; not read
    /*0x81c*/ s16              thunkRegs[30];    // [sure] DAT_00460668
    /*0x858*/ s8               maintFlags[4];    // [sure] CMaintenanceDlg 0x4209d3; char (signed): movsx loads 0x420ade/0x420b17/0x420b50
    /*0x85c*/ L_ChsTimingTable timingDefault;    // [sure] beyond the file; Clear() defaults, never read
};
LAYOUT_SIZE(L_ChsBlock, 0x974);
LAYOUT_OFFSET(L_ChsBlock, items, 0x12c);
LAYOUT_OFFSET(L_ChsBlock, failure, 0x2b8);
LAYOUT_OFFSET(L_ChsBlock, sliderCount, 0x544);
LAYOUT_OFFSET(L_ChsBlock, sgWait, 0x678);
LAYOUT_OFFSET(L_ChsBlock, thunkRegs, 0x81c);

// CChsData — vtable 0x44f6bc (1 slot: 0x405090 scalar deleting dtor -> 0x40497b; the next dword 0x4052b0
// belongs to CNibbleCodec's table), ctor 0x404950, size 8 [sure: operator new(8) in 0x444d08].
struct L_CChsData {
    /*0x0*/ ptr32 vtbl;              // [sure]
    /*0x4*/ ptr32 data;              // [sure] L_ChsBlock*, malloc(0x974)
};
LAYOUT_SIZE(L_CChsData, 8);

// ---------------------------------------------------------------------------------------------
// .std block, 0x404c bytes (malloc(0x404c) in CStdData ctor 0x43f9f0; DAT_00460660). File = 16-byte
// "====STD=========" header (ignored) + raw block.
struct L_StdSeqEntry {               // RunStdSequenceA/B 0x43e540 / 0x43e69b
    /*0x0*/ s32 reg;                 // [sure] 0 ends the list; "Timer" = sleep value x 100 ms
    /*0x4*/ s32 value;               // [sure]
};
LAYOUT_SIZE(L_StdSeqEntry, 8);

struct L_StdMpuBlock {               // 0x21c bytes (MpuWriteDefaults 0x4264ea, JobPolaritySweep 0x437ea5)
    /*0x000*/ char name[20];         // [sure] e.g. "UMT"
    /*0x014*/ u8   rows;             // [likely] 0 = one MPU_DATA page; >0 MPU_MODE rows; != 0 = "enabled" for the polarity jobs (std+0xb8)
    /*0x015*/ u8   n;                // [sure] number of registers (std+0xb9)
    /*0x016*/ s16  preReg;           // [likely] read before the block is written
    /*0x018*/ s16  postReg;          // [sure] written with 0 after the block if nonzero (std+0xbc)
    /*0x01a*/ u8   block;            // [sure] register block (std+0xbe)
    /*0x01b*/ u8   idx[256];         // [sure] handle low byte per register (std+0xbf)
    /*0x11b*/ s8   flag[257];        // [sure] -1 / -99 = not written from the model
};
LAYOUT_SIZE(L_StdMpuBlock, 0x21c);

struct L_StdBlock {
    /*0x0000*/ L_StdSeqEntry seqA[10];   // [sure]
    /*0x0050*/ L_StdSeqEntry seqB[10];   // [sure]
    /*0x00a0*/ s32           count;      // [sure] used MPU blocks (0x43fa3f / 0x43fa5b)
    /*0x00a4*/ L_StdMpuBlock blocks[30]; // [sure]
    /*0x3fec*/ char          busFile[0x60]; // [sure] .bus / .ec2 name (0x43fa83)
};
LAYOUT_SIZE(L_StdBlock, 0x404c);
LAYOUT_OFFSET(L_StdBlock, blocks, 0xa4);
LAYOUT_OFFSET(L_StdBlock, busFile, 0x3fec);

// CStdData — vtable 0x452010 (1 slot: 0x43fe90 scalar deleting dtor -> 0x43fa1b), ctor 0x43f9f0,
// size 8 [sure: operator new(8) in 0x444d08].
struct L_CStdData {
    /*0x0*/ ptr32 vtbl;              // [sure]
    /*0x4*/ ptr32 data;              // [sure] L_StdBlock*, malloc(0x404c)
};
LAYOUT_SIZE(L_CStdData, 8);
