# SG (pattern generator) layer, DLL stubs and fake monitor

Status (session 5): SG control layer rebuilt in `src/core/sg` (17 unit tests pass), 32-bit DLL stubs built
and checked against windas.exe and the original DLLs, `tools/fake_monitor.py` with 12 passing unit tests
(CR1/ECS2 and G1/ECS). Nothing here touches a serial port or hardware.

## 1. What the SG layer does

windas.exe can drive an external test-pattern generator ("SG") so the monitor shows the right timing and
pattern during each adjustment step. The generator is chosen in the configuration dialog and stored in the
registry (`HKCU\Software\...\WINDAS`): `SG_NAME` (type), `SG_PORT` (COM 1..4), `SG_ISANO` (ISA card 1..4).
Readers/writers: CWINDASDoc ctor 0x444d08 (read, or write 0 on first run), config dialog OnInitDialog
0x406327, config OK 0x406b22 (write, then SgClose, set, SgOpen, SgInit).

| SG_NAME | g_sgNames (0x45f888) | back end | driver |
|---|---|---|---|
| 0..3 | VG-819, VG-819S, VG-823, VG-823DAS | Astro/Sony VG box, RS-232 | TRANSDLL.DLL |
| 4, 5 | VG-516, VG-530 | VTG ISA card + files in `<exe>\SG\` | VTG32.DLL |
| 6 | QD-801 ISA | Quantum Data, ISA1..4 | QDMGEN32.dll |
| 7 | QD-801 232 | Quantum Data, COM1..4 | QDMGEN32.dll |
| 8 | MANUAL | operator sets it by hand (CManualSgDlg) | none |
| 9 | eVilla | nothing | none |
| 10 | VG-802 PCI | Quantum Data PCI ("PCI1") | QDMGEN32.dll |

Flow: startup = SetSgName/Port/IsaNo, **SgOpen**, **SgInit** (VGA 640x480 + crosshatch). A procedure step
(SgSetSignalPatternRgb 0x435381, ExecStep 0x4302e2) or an SG dialog button changes timing/pattern/colour
state, calls **SgLoadTimingFromModel** and **SgOutput**. SgOutput runs **SgCheckTiming** (generator limits,
even pixel total) and the back end. Exit: **SgClose** (0x4451ad).

State flags: `timingUnchanged` (0x4606d0) skips the timing upload; `colorUnchanged` (0x4606d4) lets QD skip
the format. `ireLevel` / `ireArea` (0x4606b0/b2) define the IRE window (pattern 13); ExecStep sets them.

## 2. Rebuilt code (`src/core/sg`)

| File | Contents |
|---|---|
| `sg_driver.h/.cpp` | `ISgDriver`: one virtual per DLL import (25). `RecordingSgDriver`: logs every call as text, returns the stub success values. |
| `sg_ctrl.h/.cpp` | `SgTiming` (0x80-byte block 0x45e4f8), `SgModelTiming`, `SgPatternState` (0x45e5e8), `SgState` (all SG globals), `ISgHost` (MessageBox/Sleep/ModuleDir) + `RecordingSgHost`, `CSgCtrl` accessors, SgOpen/Close/Output/Init/SetDefaultTiming/CheckTiming/LoadTimingFromModel. |
| `sg_astro.cpp` | Astro back end: AstroSetPattern, AstroSetTiming (118-dword VG2 program), 14 pattern functions. |
| `sg_qd.cpp` | Quantum Data back end: format commands, image select, IRE box. |
| `sg_vtg.cpp` | VTG back end: file selection and the three generated files (.vtt, BOX .vtp, IRE .vtc). |
| `sg_pattern_generator.h/.cpp` | `SgPatternGenerator : IPatternGenerator` (CSgCtrl + driver, SG half of 0x435381) and `LoggingPatternGenerator` (default: only records requests). |

Design: in the original CSgCtrl (0x43eb40) is an empty stack object whose methods use globals. DEVIATION:
the globals are `SgState`; `CSgCtrl` binds state + driver + host. Bodies follow the original one to one,
each with `// Original: 0x...`. The real-DLL adapter (LoadLibrary + GetProcAddress by ordinal, Windows
only) is not written yet; any `ISgDriver` can be plugged in.

### Function table (proposed names for NAMES.md; I did not edit NAMES.md)

| Address | Proposed name | Confidence |
|---|---|---|
| 0x43ebbb | `CSgCtrl::SetSgInverse` (0x45e5f0) | likely |
| 0x43ebd0 | `CSgCtrl::SetSgColor` (0x45e5ec) | likely |
| 0x43ebe5 | `CSgCtrl::SetSgPattern` (0x45e5e8) | likely |
| 0x43ebfa | `CSgCtrl::GetSgTiming` (returns 0x45e4f8) | sure |
| 0x43ec0a | `CSgCtrl::GetSgPatternState` (returns 0x45e5e8) | sure |
| 0x43ec1a | `SgOpen` | sure |
| 0x43ef24 | `SgClose` | sure |
| 0x43efa8 | `SgOutput` | sure |
| 0x43f198 | `SgInit` | sure |
| 0x43f224 | `SgSetDefaultTiming` | sure |
| 0x43f343 | `SgCheckTiming` | sure |
| 0x43f626 | `SgSetLimitMsg` (0x4606c0; caller OnDeb 0x444487) | likely |
| 0x43e95b | `SgLoadTimingFromModel` | sure |
| 0x435348 | `SgResetLastValues` (0x460360..66 = 0xFFFF) | sure |
| 0x401000 | `AstroSetPattern` | sure |
| 0x401156 | `AstroSetTiming` | sure |
| 0x4019d1 / 0x402eb0 / 0x403139 / 0x4033c2 | `AstroPtnCrossHatch40 / 30x24 / 3Cx30 / 10` | sure |
| 0x401c5a / 0x402c27 | `AstroPtnCharacter7F / Character80` | sure |
| 0x401ee3 | `AstroPtnGrayScale` | sure |
| 0x4021c3 | `AstroPtnRaster` | likely |
| 0x4023cf / 0x402978 / 0x40267e | `AstroPtnGrayWindow / WhiteWindow / IreWindow` | likely |
| 0x40364b | `AstroPtnDot` | sure |
| 0x4038c2 | `AstroPtnColorBar` | sure |
| 0x403cc1 | `AstroPtnUserChar` | sure |
| 0x438972 | `QdSetPattern` | sure |
| 0x438ba0 | `QdSetTiming` | sure |
| 0x439265 | `QdSelectImage` | sure |
| 0x439460 | `QdSetInverse` | sure |
| 0x4394d9 | `QdCalcHPixels` | sure |
| 0x43955f | `QdRoundPixels` | sure |
| 0x4395a4 | `QdIreBox` | sure |
| 0x440480 | `VtgSetPattern` | sure |
| 0x44174a | `VtgWriteTimingFile` | sure |
| 0x44102a | `VtgWriteBoxFile` | sure |
| 0x4413b9 | `VtgWriteIreColorFile` | sure |
| 0x45e4f8 / 0x45e5e8 / 0x45e578 | `g_sgTiming` / `g_sgPattern` / `g_sgLimits[12][5]` (data) | sure |

Not rebuilt: dead code with no callers and no pointer anywhere in the image (checked by byte search):
0x403b7f (Astro SetPtnSelect 0/1), 0x438930, 0x43978e, 0x439808, 0x439954, 0x439ad8, 0x439b4f (QD).
Left to other areas: the UI callers (CControlSgDlg / CContSgPatternDlg handlers 0x40754d..0x40808d,
0x4122cb, 0x418ab8, 0x4209d3, CManualSgDlg), and the range checks / 0xC9 default signal / CModel::SelectTiming
part of 0x435381 and ExecStep 0x4302e2 (prc area). `SgPatternGenerator::SetSignalPatternRgb` takes over the
SG part; the model layer supplies timings through `SetTimingProvider`.

### Wire facts worth knowing
- Astro sign-on keys: 0x5E R, 0x5F G, 0x60 B, 0x62 inverse; pattern keys 0x50 character, 0x51+0x55
  crosshatch, 0x52 dot, 0x57 colour bar, 0x58 gray scale, 0x5A window. Sequence per pattern:
  VG_Open, VG_SetPtn*(0,&p), VG_ExeBufRAM, VG_SetPtnSignOn(keys,n), VG_Close.
- Timing upload (AstroSetTiming): VG_Open, VG2_SetProgram(0,prog) [on failure VG_SelectDevice(1,0) and
  retry], VG_ExeBufRAM, VG2_SetExeProgram(prog), VG_SetPtnSelect(0,sel), VG_Close.
- QD gets text: `FMTN Mode<n+1>`, `HRAT`, `HRES/HTOT/HSPD/HSPW/HSPP`, `VRES/VTOT/VSPD/VSPW/VSPP`, `SCAN`,
  `SSST`, `XVSG r,g,b`, `FMTE/FMTS/FMTL`, `IMGL <image>`, `IVER`, `OUTG`, `FMTG?`, `ALLU`.
  For VGA the pixel counts come out as HRES 639 and HSPW 95 because of truncation (see below).

## 3. DLL stubs (`stubs/`)

All 25 imports are `__stdcall`: windas.exe never cleans the stack after the calls, and every original
export ends in `ret 4*argc` (TransDll exports go through incremental-link `jmp` thunks; followed).
"Args (call site)" = pushes before the call in windas.exe.bak (first argument first).

| DLL | Ord | Name | Args | Returns (as windas uses it) | Evidence (call sites) |
|---|---|---|---|---|---|
| TransDll | 101 | VG_Open | () | low byte 0 = OK | 17 sites, e.g. 0x4017a9; `ret` |
| TransDll | 58 | VG_Close | () | ignored | 20 sites; `ret` |
| TransDll | 74 | VG_ExeBufRAM | () | low byte 0 = OK | 15 sites; `ret` |
| TransDll | 103 | VG_SelectDevice | (int device, int rom) | low byte | (1,0) 0x401822, (1,3) 0x43ecd2; `ret 8` |
| TransDll | 210 | VG_SelectSeriConfig | (int baud, int bits, int parity, int stop, int port) | low byte | (0x2580,7,0,0,SG_PORT) 0x43ec9b; `ret 0x14` |
| TransDll | 209 | VG_SelectTransWay | (int way) | low byte | (0) 0x43ec56; DLL accepts 0..2; `ret 4` |
| TransDll | 125 | VG_SetPtnSelect | (int no, void* p) | low byte; -0x30 special | (0/1, 0x48-byte struct) 0x40193e, 0x403c30; `ret 8` |
| TransDll | 117 | VG_SetPtnColorBar | (int no, void* p) | ignored | (0, 12 dwords) 0x403abc; `ret 8` |
| TransDll | 119 | VG_SetPtnDot | (int no, void* p) | ignored | (0, 2 dwords) 0x4037ff; `ret 8` |
| TransDll | 128 | VG_SetPtnWindow | (int no, void* p) | ignored | (0, 10 dwords) 3 sites; `ret 8` |
| TransDll | 121 | VG_SetPtnGrayScale | (int no, void* p) | ignored | (0, 17 dwords) 0x402100; `ret 8` |
| TransDll | 115 | VG_SetPtnCharacter | (int no, void* p) | not stored | (0, 5 dwords) 3 sites; `ret 8` |
| TransDll | 118 | VG_SetPtnCrossHatch | (int no, void* p) | ignored | (0, 2 dwords) 4 sites; `ret 8` |
| TransDll | 127 | VG_SetPtnSignOn | (BYTE* keys, int n) | low byte | 14 sites; `ret 8` |
| TransDll | 129 | VG_SetUserCharacter | (int code, void* bitmap) | low byte | (0xE0, 0x400-byte buffer) 0x4040ca; `ret 8` |
| TransDll | 5 | VG2_SetProgram | (int no, void* prog) | low byte | (0, 118 dwords) 0x4017f2, 0x40186b; `ret 8` |
| TransDll | 4 | VG2_SetExeProgram | (void* prog) | low byte | 0x4018f6; `ret 4` |
| qdmgen32 | 102 | port_open | (const char* name) | 0 = OK (PCI: < 1) | "ISA1..4" / "COM1..4" / "PCI1", 0x43edb3..; `ret 4` |
| qdmgen32 | 103 | port_close | () | ignored | 0x43ef61, 0x43ef73 (Ghidra's 2 args are noise); `ret` |
| qdmgen32 | 110 | port_command | (const char* cmd, char* reply) | ignored; reply parsed by atoi/atof | 163 sites; DLL copies <= 10000 bytes + NUL; `ret 8` |
| VTG32 | 109 | VTG_OpenCard | (int card) | (signed char) -1 = fail | 0x43ec1a; `ret 4` |
| VTG32 | 110 | VTG_CloseCard | (int card) | stored as new card handle | 0x43ef24; `ret 4` |
| VTG32 | 20 | VTGFile_tim | (int card, const char* path) | short, 1 = fail | 0x440480; `ret 8` |
| VTG32 | 24 | VTGFile_pic | (int card, const char* path) | short, 1 = fail | 0x440480; `ret 8` |
| VTG32 | 14 | VTGFile_col | (int card, const char* path) | short, 1 = fail | 0x440480; `ret 8` |

windas.exe imports TRANSDLL and QDMGEN32 by ordinal and VTG32 by name; the `.def` files keep the original
ordinals and names. Stub results: VG_* 0, port_* 0 (reply set to ""), VTG_OpenCard/CloseCard return the card
number, VTGFile_* 0. Each call appends a line such as
`TransDll VG_SetPtnDot(0, [19 00 00 00 19 00 00 00]) -> 0` to `%WINDAS_STUB_LOG%` (default
`windas_stubs.log` in the current directory). Struct arguments are dumped with the size windas.exe fills.

Build (32-bit, what windas.exe needs): the installed MinGW is x86_64-only, but `gcc -m32` still compiles
32-bit code; the stubs use only KERNEL32 and no CRT, and `dlltool` makes a 32-bit KERNEL32 import library
from `kernel32_min.def`.

    cd stubs && PATH=$HOME/tools/mingw64/bin:$PATH mingw32-make check

`check` builds `build32/{TransDll.dll,qdmgen32.dll,VTG32.DLL,test_stubs.exe}` and runs `check_stubs.py`:
(1) every windas.exe/windas.exe.bak import resolves with the same ordinal/name and nothing extra is exported,
(2) each stub pops the same argument bytes as the original export, (3) `test_stubs.exe` (32-bit, WOW64) calls
all 25 functions through ordinals/names and the log matches exactly. Result: ALL OK.
MSVC x86 commands are in `stubs/Makefile`. `make host` builds 64-bit copies (compile/smoke test only).
To use with the original program, copy the three DLLs from `build32/` over the originals in a copy of the
windas folder (not done; the originals in `original/` are never modified).

## 4. Fake monitor (`tools/fake_monitor.py`)

    from fake_monitor import FakeMonitor, build_packet, check_reply
    fm = FakeMonitor("original/windas/data/CR1.ec2", memory_path="mem.json", log_path="ecs2.log")
    reply = fm.handle_packet(build_packet(fm.cmds, fm.etype, 28, a=0x10, data=b"\x80"))  # 50 03 53
    fm.feed(raw_bytes)        # stream interface, returns replies for completed packets
    fm.nak_next(5); fm.nak[29] = 7; fm.drop_next(); fm.unknown_nak = 1   # fault injection (NAK = ECS2)
    fm.close()                # saves memory JSON, closes the log

CLI: `python -I tools/fake_monitor.py <cmdfile> --list`, or `--serial COM11 [--memory m.json] [--log ecs2.log]
[--nak ID=CODE]` (needs pyserial, which is **not installed**; use only one end of a com0com/socat pair).
Memory JSON: `{"default": 0, "cells": {"<space>:<block>:<addr>": value}}`; the memory model is described in
the module docstring. Log format = WinDAS's: `f1,07,01,01,10,80,8a,=> 50,03,53,` + CR LF.

Tests: `python -I tools/test_fake_monitor.py` (12 tests: table load, CR1 worked example
`F1 07 01 01 10 80 8A -> 50 03 53`, 8/16-bit and block round trips, NAK/drop/bad checksum, stream + log,
JSON replay; G1 Enter Fact `81 01 10 7E 00 10 7E 7E 01 FF -> 90 50 FF`, nibble 16/8-bit and block round
trips, stream + log).

## 5. UNSURE

- Field meanings of the Astro structs (VG2 program dwords, window/character fields) and of
  VG_SelectSeriConfig's `7` (data bits?) and VG_SelectDevice's arguments. Values are copied exactly.
- True struct sizes inside TransDll (stubs log windas.exe's stack sizes).
- VTG stub return values (OpenCard/CloseCard return the card number; real DLL returns other values on paths
  not analysed). VTG_CloseCard's result becoming the card handle is odd but is what windas.exe does.
- SgTiming field names (likely, from defaults and how the back ends format them).
- SG limit table columns 3 and 4 (2048/4096, 9000/9000): no reader found.
- Pattern names (`SgPattern`): back ends disagree for some numbers (4 = Astro dot, QD SMPTE133).
- Float results of SgCheckTiming's rescale may differ from x87 extended precision in the last bit.
- Fake monitor: the real monitor's command-to-memory mapping, its NAK length (we send `60 04 code sum`),
  and what it does with CR1 cmd 1 "Mode Cg(FACT)" (notes say it switches baud; the fake stays at 9600).
  ECS1 commands without A/B (e.g. G1 FACT_ID1_read `09 7D 70 00`) get their own space and do not pair with
  the B-addressed block write.
- WinDAS logs a stale byte without CR LF when a read times out; the fake monitor logs nothing for a dropped
  reply, so logs of timeout sessions will not match byte for byte.

## 6. ORIGINAL BUG / DEVIATION summary

ORIGINAL BUG (kept): VG_SetPtn* results never checked; no VG_Close after ExeBufRAM/SignOn/SetExeProgram
failures; SgCheckTiming's VFre test divides Hz by 1000 so it never fires; QD pixel "rounding" truncates
(VGA gives HRES 639, HSPW 95); QdSetTiming flips the sync polarity flags inside the shared timing block;
QdSetTiming re-sends the previous command for colour values outside 0..6; unbounded strcpy of 16-byte
timing names; port_command can overflow windas.exe's 52-byte reply buffer.
ORIGINAL BUG (not kept, DEVIATION): uninitialised status in SgOpen for SG_ISANO/SG_PORT = 0 (treated as 0);
uninitialised sync block / select dword / user-character bytes (zeroed); unchecked fopen in the VTG writers
(returns instead of crashing).
DEVIATION: globals -> SgState; AfxMessageBox/Sleep/GetModuleFileName -> ISgHost; struct args carry a size;
the colour/sign-on block shared by the Astro functions is factored into AstroBuildSignOn/AstroRunPattern;
SgLoadTimingFromModel takes the record as a parameter; SgPatternGenerator's "last value" trackers start
at -1 (as after 0x435348) instead of the .bss 0.

## 7. Suggested change to common/ (not made)

`IPatternGenerator` has only SetSignal/SetPattern/SetColor. The original changes all three in one step and
sends once (0x435381); three separate calls send up to three times. Suggest adding
`virtual void SetSignalPatternRgb(int signal, int pattern, int rgb)` (0xFF = unchanged) plus
`Open(int sgName, int sgPort, int sgIsaNo)` / `Close()`. `SgPatternGenerator` already has all three.

## Wave 3 leftovers (2026-12-17)

Rebuilt the dead code listed above as "not rebuilt", plus the ConfigDlg name tables (19 tags, tests in
`tests/sg/test_sg_wave3.cpp`, 7 tests):

| Address | Name | Where |
|---|---|---|
| 0x403b7f | `AstroSg_SelectProgram` | `CSgCtrl::AstroSg_SelectProgram` (sg_astro.cpp): VG_Open, VG_SetPtnSelect(0, rec), VG_SetPtnSelect(1, rec), VG_ExeBufRAM, VG_Close; "ASTRO SG  ERROR" and return (no Close) on each failure. Record = 18 dwords: 0, 1, eleven 0s, 1, 1, 1, ?, 0; dword 16 is uninitialised in the original (DEVIATION: 0). |
| 0x438930 | `QdSg_TestImageStub` | IMGL FLAT, FMTL VGA_m3, IMGU, OUTG 1 |
| 0x43978e | `QdSg_TestImage2` | image "xhatch"; UNSURE: opens the image editor before loading the format (the others load the format first) |
| 0x439808 | `QdSg_Image4x3Linearity` | image "4x3hatch" (23 commands) |
| 0x439954 | `QdSg_Image5x4Linearity` | image "5x4hatch" (27 commands) |
| 0x439ad8 | `QdSg_Image6PctWhite` | image "6_white"; Sleep(400) after FMTU |
| 0x439b4f | `QdSg_Image24x24` | image "2424hatch" (35 commands) |
| 0x405b40/4f/0x405c35/47 | `g_sgNames` $E1..$E4 | `sg_names.h/.cpp` `SgNameTable` |
| 0x405c5f/6e/0x405d09/1b | `g_sgPortNames` $E1..$E4 | `SgPortNameTable` |
| 0x405d33/42/0x405ddd/ef | `g_sgIsaNames` $E1..$E4 | `SgIsaNameTable` |

The QdSg_* builders are members of CSgCtrl here (they need the driver); in the original they are free
functions that call `port_command` directly. Command strings were read byte for byte from .data.

Notes:
- `g_sgNames` entry 11 is "END" (the old comment in sg_ctrl.h said entries 11..14 were empty; fixed). The
  QD names are "QD-801_ISA" / "QD-801_232" / "VG-802_PCI" with underscores (NAMES.md writes spaces).
- The empty trailing entries of all four ConfigDlg tables are CStrings built from zeroed .bss words right
  after each array (0x45f8c4.. for g_sgNames). UNSURE what they are in the source.
- CConfigDlg (dlgdata) still has its own copy of these tables (`CConfigDlg::kSgNames` ...). It could use
  `g_sgNames` / `g_sgPortNames` / `g_sgIsaNames` (and `g_ecsPortNames` in ecs) instead; I did not edit dlgdata.
- New `layouts/sg.h`: `L_CSgCtrl` (vtable 0x451ffc, size 4, slot 0 = 0x43f640) and `L_VgPtnSelect` (0x48).
