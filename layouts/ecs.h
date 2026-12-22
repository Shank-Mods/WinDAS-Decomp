// Original layouts: ECS protocol stack (CSerialPort -> CEcsPort -> CEcsBus (= "CEcsDevice") -> CEcsMonitor)
// and the three table records of the .ec2/.bus command files. Evidence = decomp/raw + objdump of windas.exe.
#pragma once
#include "layout_common.h"

// ---------------------------------------------------------------------------------------------
// CSerialPort — vtable 0x44f6c4, ctor 0x4052f7 (portNo) / 0x4052e0 (default), dtor body 0x405388
// (Close), size 0x8 [likely: only +0 and +4 are touched by 0x4052f7..0x4054da; CEcsPort's first
// own member is +0x8].
// vtable slots: 0 = 0x405500 scalar deleting dtor [likely]. The next dword (0x405b10) is taken as the
// start of a neighbouring table [guess]: no virtual call on a CSerialPort uses slot 1.
struct L_CSerialPort {
    /*0x000*/ ptr32 vtbl;    // [sure] set in 0x4052f7 / 0x4052e0
    /*0x004*/ u32   hPort;   // [sure] HANDLE from CreateFileA("COM%d") 0x4052f7; Read/WriteFile 0x405458/0x405499
};
LAYOUT_SIZE(L_CSerialPort, 0x8);

// ---------------------------------------------------------------------------------------------
// ECS command entry (FOR= section), 0x98 bytes = 38 dwords. calloc(0x40, 0x98) in 0x40d96f;
// LoadCommands 0x40e740 / SaveCommands 0x40e833 copy 0x98 bytes per entry.  [sure]
// Template tokens: 0x1000 arg A, 0x2000|n data, 0x4000 arg B, 0xFF end (ECS), 0x8000 end (ECS2),
// otherwise a literal byte (docs/protocol.md).
struct L_EcsCommand {
    /*0x000*/ char name[0x14];       // [sure] NUL-terminated name (docs/dump_*_cmds.txt)
    /*0x014*/ u32  sendTmpl[0x10];   // [sure] dw[5..0x14]: send template, Transact 0x40dab2
    /*0x054*/ u32  replyTmpl[0x10];  // [sure] dw[0x15..0x24]: reply template, EcsCheckReply1/2 0x40e080/0x40e1d0
    /*0x094*/ u32  mode;             // [sure] dw[0x25]: 0 = byte command, 1 = block (WriteRegRaw 0x40c1c0)
};
LAYOUT_SIZE(L_EcsCommand, 0x98);
LAYOUT_OFFSET(L_EcsCommand, replyTmpl, 0x54);
LAYOUT_OFFSET(L_EcsCommand, mode, 0x94);

// ---------------------------------------------------------------------------------------------
// CEcsPort — vtable 0x4506a0, ctor 0x40d96f (portNo) / 0x40da06 (default), dtor 0x40da48,
// size 0x218 [sure: CEcsBus's first own member is +0x218 (0x40bea0)].
// vtable slots: 0 = 0x40eae0 scalar deleting dtor [likely] (0x4506a4 = 0: end of table).
// Base: CSerialPort (0x000..0x007).
struct L_CEcsPort {
    /*0x000*/ L_CSerialPort base;    // [sure]
    /*0x008*/ ptr32 cmdTable;        // [sure] L_EcsCommand[0x40], calloc in 0x40d96f
    /*0x00c*/ s32   lastError;       // [sure] ReportError 0x40e721 stores the code
    /*0x010*/ ptr32 lastErrorCmd;    // [sure] ReportError 0x40e721: pointer to Transact's stack copy
    /*0x014*/ u8    sendBuf[0x100];  // [sure] Transact 0x40dab2 builds the packet here
    /*0x114*/ u8    recvBuf[0x100];  // [sure] RecvPacket 0x40e3ea
    /*0x214*/ s32   cmdCount;        // [sure] 0 in ctor; LoadCommands 0x40e740, Get/SetCommandCount 0x40e9be/0x40e9a5
};
LAYOUT_SIZE(L_CEcsPort, 0x218);
LAYOUT_OFFSET(L_CEcsPort, sendBuf, 0x14);
LAYOUT_OFFSET(L_CEcsPort, cmdCount, 0x214);
LAYOUT_OFFSET(L_CEcsPort, recvBuf, 0x114);
// Wave 3: 0x40e928 (EcsFormat_EmptyStub, proposed CEcsPort::GetBuffers(BYTE*, BYTE*), non-virtual, ret 8)
// computes this+0x14 and this+0x114, confirming sendBuf/recvBuf. The static CFile g_ecsLogFile (0x45f920,
// 0x10 bytes, $E1..$E4 at 0x40d930/0x40d93f/0x40d94e/0x40d960) is listed in layouts/globals.h.

// ---------------------------------------------------------------------------------------------
// GRP record, 0x20 bytes (calloc(100, 0x20) in 0x40bea0; LoadTables 0x40d098, SaveTables 0x40d29c).
struct L_EcsGroup {
    /*0x00*/ char name[0x10];        // [sure]
    /*0x10*/ u32  argBSource;        // [unknown] meaning unclear (notes_cmdtable.md); not read by the I/O path
    /*0x14*/ u8   flags;             // [sure] bit 0x04 = 16-bit value (WriteRegRaw 0x40c1c0); other bits [unknown]
    /*0x15*/ u8   timeoutClass;      // [sure] 6 -> port timeout 20000 ms (ReadReg 0x40b8d0)
    /*0x16*/ u8   argB;              // [sure] arg B for Transact (ReadReg/WriteReg)
    /*0x17*/ u8   unk_17;            // [unknown] alignment byte or unused
    /*0x18*/ s32  max;               // [sure] GetRegMax 0x40d816, ClampToRange 0x40d6cd
    /*0x1c*/ s32  min;               // [sure] GetRegMin 0x40d884
};
LAYOUT_SIZE(L_EcsGroup, 0x20);

// R_B record, 0x10 bytes (calloc(0x100, 0x10) in 0x40bea0).
struct L_EcsBlock {
    /*0x00*/ u8   count;             // [sure] registers in the block, BuildBlockIndex 0x40d017
    /*0x01*/ char name[0xf];         // [sure]
};
LAYOUT_SIZE(L_EcsBlock, 0x10);

// REG record, 0x24 bytes (calloc(4000, 0x24) in 0x40bea0). Byte fields are read with movsx (signed).
struct L_EcsReg {
    /*0x00*/ char name[0x10];        // [sure] GetRegName 0x40d792 returns &name
    /*0x10*/ u8   wCmd;              // [sure] write command id (WriteRegRaw 0x40c1c0)
    /*0x11*/ u8   wArgA;             // [sure]
    /*0x12*/ u8   wOff;              // [sure] value offset in the data buffer (+1 in code)
    /*0x13*/ u8   rCmd;              // [sure] read command id (ReadRegRaw 0x40c637)
    /*0x14*/ u8   rArgA;             // [sure]
    /*0x15*/ u8   rOff;              // [sure]
    /*0x16*/ u8   r2Cmd;             // [sure] second read triple, ReadRegDirect 0x40ca8e only
    /*0x17*/ u8   r2ArgA;            // [sure]
    /*0x18*/ u8   r2Off;             // [sure]
    /*0x19*/ u8   group;             // [sure] GRP index; 0 = no-op register (ReadReg/WriteReg)
    /*0x1a*/ u8   shift;             // [sure] bit shift of masked fields
    /*0x1b*/ u8   unk_1b;            // [unknown] alignment byte
    /*0x1c*/ u32  mask;              // [sure] 0 or 0xFFFF = whole value
    /*0x20*/ u32  rawValue;          // [sure] cached raw value written by ReadRegRaw 0x40c637
};
LAYOUT_SIZE(L_EcsReg, 0x24);
LAYOUT_OFFSET(L_EcsReg, mask, 0x1c);

// ---------------------------------------------------------------------------------------------
// CEcsBus (NAMES.md also "CEcsDevice": same vtable) — vtable 0x45069c, ctor 0x40bea0 (portNo) /
// 0x40bfae (default), dtor 0x40c0aa, size 0x85c [sure: operator new(0x85c) before CEcsMonitor's
// ctor in CWINDASDoc 0x444d08 and 0x445308; CString at +0x858 is the last member].
// vtable slots: 0 = 0x40d900 scalar deleting dtor [likely]. (The IRegisterIO base is rebuild-only.)
// Base: CEcsPort (0x000..0x217).
struct L_CEcsBus {
    /*0x000*/ L_CEcsPort base;       // [sure]
    /*0x218*/ s32   regCount;        // [sure] 1 in ctor; LoadTables, Get/SetRegCount 0x40cf7c/0x40cf63
    /*0x21c*/ s32   groupCount;      // [sure] 0x40cfa9/0x40cf90
    /*0x220*/ s32   blockCount;      // [sure] 0x40cfd6/0x40cfbd
    /*0x224*/ s32   auxCount;        // [sure] 1 in ctor; GetAuxCount/SetAuxCount 0x40d003/0x40cfea only
    /*0x228*/ u8    dataBuf[0x100];  // [sure] write data / read reply buffer (WriteRegRaw, ReadRegRaw)
    /*0x328*/ u8    shadowBuf[0x100];// [sure] copy of the last read reply (read cache, ReadRegRaw 0x40c637)
    /*0x428*/ s32   pendCmd;         // [sure] last write triple: command (ClearCache 0x40c14d sets -1)
    /*0x42c*/ s32   pendArgA;        // [sure]
    /*0x430*/ s32   pendArgB;        // [sure]
    /*0x434*/ s32   pendNone;        // [sure] 0 after a write succeeded, -1 after ClearCache
    /*0x438*/ u32   flags;           // [sure] flags of the last op; bit 0 clear = write staged (0x40ca79)
    /*0x43c*/ s32   lastRdCmd;       // [sure] last read triple (read cache key)
    /*0x440*/ s32   lastRdArgA;      // [sure]
    /*0x444*/ s32   lastRdArgB;      // [sure]
    /*0x448*/ ptr32 regs;            // [sure] L_EcsReg[4000]
    /*0x44c*/ ptr32 groups;          // [sure] L_EcsGroup[100]
    /*0x450*/ ptr32 blocks;          // [sure] L_EcsBlock[0x100]
    /*0x454*/ ptr32 aux;             // [sure] u8[0x100][0x24], calloc in 0x40bea0; only SetAux/GetAux/GetAuxPtr
                                     //        0x40ceea/0x40cf16/0x40cf45 touch it; purpose [unknown]
    /*0x458*/ s32   blockStart[0x100]; // [sure] BuildBlockIndex 0x40d017, GetBlockStart 0x40d07e; [0] = 0 in ctor
    /*0x858*/ u32   path;            // [sure] CString (one pointer): SetFileName 0x40d4a5, SaveFile 0x40d4f9
};
LAYOUT_SIZE(L_CEcsBus, 0x85c);
LAYOUT_OFFSET(L_CEcsBus, dataBuf, 0x228);
LAYOUT_OFFSET(L_CEcsBus, regs, 0x448);
LAYOUT_OFFSET(L_CEcsBus, blockStart, 0x458);
LAYOUT_OFFSET(L_CEcsBus, path, 0x858);

// ---------------------------------------------------------------------------------------------
// CEcsMonitor — vtable 0x450698, ctor 0x40b870 (portNo) / 0x40b895 (default), dtor 0x40b8b4,
// size 0x85c [sure: operator new(0x85c), see above]; no own members.
// vtable slots: 0 = 0x40be70 scalar deleting dtor [likely].
// Non-virtual forwarding thunks in its range: 0x40bd7a GetRegPtr, 0x40bd93 SetFileName,
// 0x40bdf1 LoadFile, 0x40be5b GetRegCount.
struct L_CEcsMonitor {
    /*0x000*/ L_CEcsBus base;        // [sure]
};
LAYOUT_SIZE(L_CEcsMonitor, 0x85c);

// Command file (.ec2/.bus) on disk, as LoadTables 0x40d098 reads and SaveTables 0x40d29c writes
// (byte-identical round trip verified for all 24 shipped files, tests/ecs/test_ecs_save.cpp):
//   "====" "FOR=" s32 n "====" L_EcsCommand[n]
//   "====" "GRP=" s32 n "====" L_EcsGroup[n]
//   "====" "R_B=" s32 n "====" L_EcsBlock[n]
//   "====" "REG=" s32 n "====" L_EcsReg[n]
struct L_EcsSectionHeader {
    /*0x0*/ char sep[4];             // [sure] "====" (0x459a4c / 0x459afc)
    /*0x4*/ char tag[4];             // [sure] "FOR=" 0x459af4, "GRP=" 0x459a54, "R_B=" 0x459a5c, "REG=" 0x459a64
    /*0x8*/ s32  count;              // [sure] the only field the loaders use
    /*0xc*/ char sep2[4];            // [sure] "===="
};
LAYOUT_SIZE(L_EcsSectionHeader, 0x10);
