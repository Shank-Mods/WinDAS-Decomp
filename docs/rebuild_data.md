# Rebuild: data layer (model DB, .mdl, .chs, .std, load chain)

Source: `src/core/data/`, tests: `tests/data/`, Python dumper: `tools/chs_std.py`.
Build and run: `PATH=$HOME/tools/mingw64/bin:$PATH mingw32-make test-data` (21 tests, 0 failed checks).
Everything below was read from `decomp/raw` (windas.exe.bak), with a few disassembly checks (capstone) where Ghidra
lost a detail. Confidence words as in NAMES.md.

## 1. What is implemented

| File | Contents |
|---|---|
| `data_io.h/.cpp` | `CFileReader` (CFile::Read semantics on an in-memory file: short reads at EOF, no error), `CFileWriter`, the `AfxMessageBox` replacement sink (`SetDataMessageBox`), path helpers |
| `model_db.h/.cpp` | nibble swap, `ModelRecord` (0x80), lookup records, `ModelDisplayRow` (0xAA), `FindServiceKeyFile` behind an injectable `ServiceKeyEnv`, mdlsel.ins/.sel count/read/write, the four lookup readers, the display-table builder |
| `service_key_env.cpp` | the real Win32 calls for `ServiceKeyEnv` (`DefaultServiceKeyEnv`); off Windows it reports no drives |
| `mdl_data.h/.cpp` | `CMdlData` with the full 0x8C00 block as `MdlBlock` (every section), Clear / Load / Save |
| `chs_data.h/.cpp` | `CChsData` with the 0x974 block as `ChsBlock`, Clear / Load / Save / WaitSg |
| `std_data.h/.cpp` | `CStdData` with the 0x404c block as `StdBlock`, Clear / Load / Save, count and bus-name accessors |
| `load_chain.h/.cpp` | `LoadModelData` = data part of `CWINDASDoc::LoadModel` (stops before `CEcsBus::LoadFile`); `SelectModel` adds the ECS-type lookup of the model-select double-click |

The blocks are plain structs whose layout is pinned with `static_assert(sizeof)` and `offsetof` checks against the
original offsets (natural alignment gives exactly the original layout; no `#pragma pack` needed). Loaders read
straight into the struct bytes in the same order and sizes as the original, so the rest of the program can use
named fields where the original used `base + offset`.

Not implemented (no callers in the data path, or UI-only): `CModel::SelectTiming` 0x420190 (fills
`MdlBlock::curTiming`; belongs with whoever ports the timing UI), the lookup-file writers 0x40479a / 0x40599a /
0x40a48a / 0x4227ba (called only from the lookup editor 0x423acc; they open a bare relative `mdlsel.xxx` with
modeWrite and leave the records encoded), the grid sort functions, and `CEcsBus::LoadFile` (ECS area).

## 2. Function -> original address

| Rebuild | Original | Notes |
|---|---|---|
| `NibbleSwapDecode` / `NibbleSwapEncode` | 0x4051cc / 0x4050eb | identical bodies |
| `FindServiceKeyFile(out5, env)` | 0x42a16b | |
| `ModelDb_GetCount` / `ModelDb_Read` / `ModelDb_Write` | 0x42475b / 0x424a68 / 0x424da8 | Write has no callers |
| `ModelDb_DecodeRecord` | loop in 0x422a55 (and 0x4258eb) | decode lengths 0x13, 9, 9, 0x27 |
| `CyaDb_GetCount` / `CyaDb_Read` | 0x40435b / 0x40453d | mdlsel.cya |
| `CusDb_GetCount` / `CusDb_Read` | 0x40a04b / 0x40a22d | mdlsel.cus |
| `CmmDb_GetCount` / `CmmDb_Read` | 0x40555b / 0x40573d | mdlsel.cmm |
| `MaiDb_GetCount` / `MaiDb_Read` | 0x42237b / 0x42255d | mdlsel.mai |
| `ModelDb_BuildDisplayTable` | 0x4258eb | |
| `ModelDb_LoadAll`, `ModelDb_FindByMdlFile` | (rebuild helpers) | what 0x422a55 does to dlg+0x60 |
| `CMdlData::CMdlData` / `GetData` | 0x41ea70 / 0x41eabf | |
| `CMdlData::Clear` | 0x41ead0 | NAMES: `CModel::Clear` (same class) |
| `CMdlData::Load(path)` | 0x41f4ff | |
| `CMdlData::Load(CFileReader&)` | 0x41f5ae | NAMES: `CModel::Load(CFile*)` |
| `CMdlData::Save(CFileWriter&)` | 0x41fbb8 | |
| `CMdlData::SaveFile(path)` | 0x41fb06 | no callers; proposed name |
| `CChsData::CChsData` / `GetData` | 0x404950 / 0x40499f | |
| `CChsData::Clear` | 0x4049b0 | proposed name |
| `CChsData::Load(path)` / `LoadFile(CFileReader&)` | 0x404e68 / 0x404f1f | |
| `CChsData::Save(path)` / `SaveFile(CFileWriter&)` | 0x404f4b / 0x404ffd | no callers; proposed names |
| `CChsData::WaitSg` | 0x405026 | proposed name; called from 0x4122cb and SgSetSignalPatternRgb 0x435381 |
| `CStdData::CStdData` / `GetData` | 0x43f9f0 / 0x43fa72 | |
| `CStdData::Clear` | 0x43fd3e | no callers (Load does not call it); proposed name |
| `CStdData::SetCount` / `GetCount` | 0x43fa3f / 0x43fa5b | proposed names |
| `CStdData::GetBusFile` / `SetBusFile` | 0x43fa83 / 0x43fa99 | proposed names |
| `CStdData::Load(path)` / `LoadFile(CFileReader&)` | 0x43fc13 / 0x43fcce | |
| `CStdData::Save(path)` / `SaveFile(CFileWriter&)` | 0x43fabf / 0x43fb7d | no callers; proposed names |
| `LoadModelData` | 0x44559e `CWINDASDoc::LoadModel` (data part) | |
| `SelectModel` | 0x4244b8 (named `ECS_TYPE` in decomp/raw; `CModelSelDlg::OnDblClickGrid` in notes_models) + 0x44559e | |

Proposed NAMES rows (not applied; NAMES.md belongs to the lead):
0x4049b0 `CChsData::Clear` (sure), 0x404f1f `CChsData::LoadFile(CFile*)` (sure), 0x404f4b `CChsData::Save(path)` (sure),
0x404ffd `CChsData::SaveFile(CFile*)` (sure), 0x405026 `CChsData::WaitSg` (likely: sleeps chs+0x678 x 100 ms, called after
SG pattern changes), 0x43fd3e `CStdData::Clear` (sure, dead), 0x43fa3f/0x43fa5b `CStdData::SetCount/GetCount` (sure),
0x43fa83/0x43fa99 `CStdData::GetBusFile/SetBusFile` (sure), 0x43fabf/0x43fb7d `CStdData::Save/SaveFile` (sure),
0x43fcce `CStdData::LoadFile(CFile*)` (sure), 0x41fb06 `CMdlData::SaveFile(path)` (sure), 0x40435b/0x40453d etc. as in
notes_models.md section 6. Also 0x41ead0 / 0x41f5ae should read `CMdlData::` rather than `CModel::`, and 0x4244b8 is
named `ECS_TYPE` by the name script (looks like a string label won over `CModelSelDlg::OnDblClickGrid`).

## 3. The model database

As documented in notes_models.md section 1 (all confirmed). Additions from this pass:

- **Service key search** (0x42a16b): `GetLogicalDriveStringsA(0xff)`, keep every letter of the list; for each drive
  with `GetDriveTypeA == DRIVE_FIXED`, `FindFile("X:\windows\system")`; if that folder exists, open
  `X:\windows\system\srvkey.key` with the throwing `CFile` constructor, read 5 bytes, decode 4. If the open throws,
  the catch (0x42a41c, checked in the disassembly) returns **-1 at once without trying further drives**.
  So on any PC where `C:\windows\system` exists and has no key (every modern Windows), the result is -1 and the
  program uses `mdlsel.ins`. Only the first fixed drive that has the folder counts.
- **DB file errors**: count/read/write pass a NULL `CFileException*` to `CFile::Open`, so the `m_cause == 2` test reads
  a never-filled exception object and the message is always "DB(INSTALL) File Err!" / "DB(MASTER) File Err!".
- **Lookup files**: count = `GetLength() / recsize` (unsigned divide, seen in disassembly), -1 if missing. The reader
  decodes a record even after a short read, then stops. Messages: "CHASSIS / CUSTOMER / COMTYPE / MiconVer File
  Not Found!" when missing; read errors say "... File Read Err!" (cya says "SHASSIS").
- **ModelDb_Write** skips records whose every field is empty/zero, encodes the 4 strings by strlen, writes 0x80
  bytes, and decodes them back. Writing the 225 decoded records reproduces `mdlsel.ins` byte for byte (tested).

## 4. .mdl format

Fully as in notes_models.md section 2; all of it is in `MdlBlock`. Corrections/additions:

- `CMdlData::Load(path)` 0x41f4ff returns the `CFile::Open` result and **ignores** `Load(CFile*)`'s result, so a file
  with a bad magic shows "*.mdl data is wrong." and LoadModel still continues to the .chs (ORIGINAL BUG, kept).
- `Clear` defaults: timing records = name "", all numbers 0, size "111*222"; MPU_MODE blocks = 0 with tail
  **"PREP"** (the 4-byte tail; strcpy's NUL spills one byte into the stack timing name, which is already 0); prc/tup
  names ""; SPECIAL tables 0. Clear does not touch chsFile, w16, curTiming (0xfb8..0x102b) or umtNo.
- `MdlBlock::curTiming` (0xfb8, 0x74 bytes) is runtime-only state of `SelectTiming`; not in the file.
- `Save` writes every file back byte-identical (all 184 tested), including the `====UMT_NO====\0=` tag.

## 5. .chs format (recovered this pass)

**Loader**: `CChsData::Load` 0x404e68 opens the file (mode 0x40), calls **Clear 0x4049b0**, then 0x404f1f does a single
`Read(block, 0x974)`. Every shipped .chs is **0x85c bytes**, so the read is short and **chs+0x85c..0x973 always keeps
Clear's defaults** (nothing reads it). Save 0x404ffd writes all 0x974 bytes (no callers). No header, no checks.

Pointers set by `SetChassisGlobals` 0x43d9a0: `DAT_00460674` = block, `DAT_00460670` = +0x14, `DAT_0046066c` = +0x12c,
`DAT_00460664` = +0x2b8, `DAT_00460668` = +0x81c.

| Off | Size | Field | Clear() value | Users / evidence | Conf. |
|---|---|---|---|---|---|
| 0x000 | char[16] | std file name (`CR1.std`) | not set | LoadModel 0x44559e (doc+0x74) | sure |
| 0x010 | int16 | unknown; 1 in every file | 1 | none found | UNSURE |
| 0x012 | 2 | padding (0xCD) | not set | | sure |
| 0x014 | 0x118 | **timing table** (below) | count 2, handles 0x201+i, w3e 2i+2 | DAT_00460670 | sure (layout) |
| 0x12c | int16[70] | **item table**: well-known register handles (below) | 0 | DAT_0046066c, ~25 functions | sure (layout) |
| 0x1b8 | byte[5][10] | enable flags; +0x1c3 = Fact preset menu (0x41d907), +0x1c4 = Maintenance menu (0x41d93e) | all 1 | | sure for the two bytes, rest UNSURE |
| 0x1ea | 2 | padding (0xCD) | not set | | sure |
| 0x1ec | int32 + int16[100] | unknown; zero in CR1/G1 | 0 | no reader found | UNSURE |
| 0x2b8 | 5 x 0x82 | **failure list**: int16 status register (0 ends the list) + char[8][16] names of bits 0..7 | reg 0, names "" | 0x418c0d (read, show set bits), 0x418e56 (write 0 = clear), 0x41d895 (menu enabled iff first reg != 0) | sure |
| 0x542 | 2 | padding (0xCD) | not set | | sure |
| 0x544 | int32 | slider pair count | 0 | CStepDlg::SetupSliders 0x434682 | sure |
| 0x548 | int16[50] | slider register | 0 | 0x434682: if a step's register equals [i], ... | sure |
| 0x5ac | int16[50] | paired register for [i] | 0 | ... it uses 0x5ac[i] as the second register | likely |
| 0x610 | 0x2c | **enter-service list**: int32 (unused), int16 regs[10] (0-terminated), int16 values[10] | 0 | MonitorEnterService 0x43dab2 (chs+0x614/0x628) | sure |
| 0x63c | 0x2c | **exit-service list**, same layout | 0 | MonitorExitService 0x43ded7 (chs+0x640/0x654) | sure |
| 0x668 | char[16] | chassis name (`CR1`) | "" | | sure (data) |
| 0x678 | int16 | SG settle wait, x 100 ms (used only if 0..255) | 0 | 0x405026 | sure |
| 0x67a | 0x1a2 | zero in Clear; never read (some files have 0xCD here) | 0 | | sure (unused) |
| 0x81c | int16[30] | registers the one-line thunks 0x40978b..0x409d51 write 1 to | not set | DAT_00460668 | sure (layout) |
| 0x858 | byte[4] | Maintenance dialog button enables (+0x858..+0x85a read by 0x4209d3) | not set | | likely |
| 0x85c | 0x118 | second copy of the timing-table defaults; beyond the file, never read | as 0x014 | | sure |

**Timing table** (chs+0x14, 0x118 bytes):

| Off (chs) | Rel | Field | Users | Conf. |
|---|---|---|---|---|
| 0x014 | +0x00 | int16 count of slider handles | CFactPresetDlg/CFactPresetSimpleDlg OnHScroll (0x41280f, 0x4171c0 and helpers) | sure |
| 0x016 | +0x02 | int16[30] slider register handles (CR1: 0x110d, 0x110f, ... in Reg_8_5) | same, `WriteReg(handles[sel], pos)` | sure |
| 0x052 | +0x3e | int16[30] (CR1 0x5f, 0x6c, 0xa3 ...; default 2i+2) | no reader found | UNSURE |
| 0x08e | +0x7a | byte[30], zero | none | UNSURE |
| 0x0ac | +0x98 | int16[30] UMT-block handles (CR1 0x0906..0x090c) | none found | UNSURE |
| **0x0e8** | +0xd4 | **int16[5] per-preset registers** (CR1 0x0900..0x0904, G1 0x0500..0x0504) | DownloadPresetTimings 0x40b074, CExpertDlg::OnTimingEdit 0x40f344 | sure |
| 0x0f2 | +0xde | int16 (CR1 1, G1 2) | none found | UNSURE |
| 0x0f4 | +0xe0 | int16[10] handles (CR1 0x090d, 0x090f, 0x090f) | none found | UNSURE |
| 0x108 | +0xf4 | int16[10] | none found | UNSURE |
| 0x11c | +0x108 | int32[4] | none found | UNSURE |

**Item table** (chs+0x12c). Offsets the code uses (`DAT_0046066c + off`), with the CR1/G1 register they hold:

| Off | Use (code) | CR1 handle | Conf. |
|---|---|---|---|
| 0x00 / 0x02 | contrast / brightness | 0x1128 / 0x1129 | likely (notes_cmdtable) |
| 0x06 | N_FACT_PRE (preset count, 0x40b074) | 0x0da1 | likely |
| 0x0c | NEXT_U_MODE (0x40b074, 0x40f344); also chs+0x138 = this slot, read by 0x40b616 and SetInternalColor | 0x1008 | likely |
| 0x14 | Service Save | 0x0300 | likely |
| 0x16, 0x18, 0x22, 0x28..0x2e, 0x32 | used by FactPreset/LoadData/Prc code (not named) | various | UNSURE |
| 0x1a | Restore (type 2 only, 0x40b074) | 0x0303 | likely |
| 0x1e | Erase_UMT (0x40b074, MpuWriteDefaults) | 0x0304 | likely |
| 0x34 / 0x36 | ETI upper / lower (0x44459e) | 0x0508 / 0x0509 | likely |
| 0x50 / 0x52 | read by the maintenance dialog init 0x4209d3 (0x52..0x52+3 as 4 consecutive registers) | 0x0600 / 0x0601 | UNSURE |
| 0x64 | power (MonitorPowerOn/Off 0x43e21d/0x43e299; PowerOff writes handle+1 on one path, UNSURE why) | 0x0200 | likely |
| 0x66 | KEY_ON_OFF (0x43e318/0x43e3a2) | 0x0202 | guess |
| 0x68 | UMT_ON_OFF (0x43e42c/0x43e4b6) | 0x0203 | guess |
| 0x6a | degauss (CMaintenanceDlg::OnDegauss 0x421034) | 0x0400 | likely |
| 0x6c | aging: used by CMaintenanceDlg::OnAging 0x421220 (5 times) and read by 0x4209d3 | 0x0204 | likely |

Named offsets are in `enum ChsItem` (chs_data.h). Full per-file dumps: `python -I tools/chs_std.py original/windas/data/X.chs`.

## 6. .std format (recovered this pass)

**Loader**: `CStdData::Load` 0x43fc13 opens (mode 0x40); 0x43fcce reads a 16-byte header into a dummy buffer
(`====STD=========`, **not checked**) then one `Read(block, 0x404c)`. **It does not call Clear**: a short file
keeps the previous model's bytes. Every shipped .std is 0x405c = 16 + 0x404c bytes. Save 0x43fb7d writes
`====STD=========` + 0x404c bytes (identical to the shipped files, tested). `DAT_00460660` = block.

| Off | Size | Field | Users | Conf. |
|---|---|---|---|---|
| 0x0000 | 10 x {int32 reg, int32 value} | sequence A: written in order until reg 0; a register named "Timer" means sleep value x 100 ms (CR1: 0x201=0, Timer(0x100)=20) | RunStdSequenceA 0x43e540 ("Bus is NG" on comm failure) | sure |
| 0x0050 | 10 x 8 | sequence B, same (CR1: 0x200=0, Timer=20) | RunStdSequenceB 0x43e69b | sure |
| 0x00a0 | int32 | number of MPU block descriptors used (CR1 12, G1 7) | 0x43fa3f/0x43fa5b, MpuWriteDefaults, 0x40b616 | sure |
| 0x00a4 | 30 x 0x21c | MPU block descriptors (below) | MpuWriteDefaults 0x4264ea, CLoadDataDlg 0x41a1db.., CSaveDataDlg 0x43c6db, CViewerDlg 0x44281e.., 0x40b616 | sure (layout) |
| 0x3fec | char[0x60] | **bus / ec2 file name** (`CR1.ec2`, `G1.bus`); rest 0xCD | LoadModel (doc+0x70), 0x43fa83 | sure |

**MPU block descriptor** (0x21c bytes): how one block of model register values (mdl MPU_DATA page or MPU_MODE rows)
maps to monitor registers.

| Rel | Size | Field | Conf. |
|---|---|---|---|
| +0x00 | char[20] | name (`Fact Free`, `COLOR`, `UMT`, `Reg_8_1` ...; matches the R_B block names in the .ec2) | sure |
| +0x14 | byte | rows: 0 = a single MPU_DATA page; >0 = number of rows (UMT/TDT 30, COLOR 3/4, Fact Free 2/4). `<1` selects the MPU_DATA path in 0x4264ea | likely |
| +0x15 | byte | number of registers n | sure |
| +0x16 | int16 | register read before the block is written (value, or 0xff if 0, is kept by 0x4264ea) | UNSURE what for |
| +0x18 | int16 | register written with 0 after the block if nonzero (CR1 UMT: 0x0303 = Restore; Reg_16_1: 0x0300 = Service Save) | likely |
| +0x1a | byte | register block (handle high byte) | sure |
| +0x1b | byte[256] | handle low byte of register k | sure |
| +0x11b | int8[257] | per register: -1 or -99 = not written from the model (logged only); else written | sure (mechanism) |

`CStdData::Clear` 0x43fd3e (dead code) zeroes both sequences, writes block 0 named "TEST1" (zeros otherwise) and sets the
count to 1.

## 7. Load chain

`LoadModelData(root, "3549.mdl", ...)`, as 0x44559e: `<root>\data\` + name -> `CMdlData::Load` ("No mdl Files", clears
doc+0x68 and doc+0x6c) -> chs name = C string at mdl+0 -> `CChsData::Load` ("No chs Files ", clears doc+0x6c) -> std name
= C string at chs+0 -> `CStdData::Load` ("No std Files ", clears doc+0x74) -> bus name = std+0x3fec -> returned as
`files.busFile` and `busPath`; the ECS layer does `CEcsBus::LoadFile(busPath)` ("No bus Files", clears doc+0x70) and
then `UpdateAllViews`.

**ECS type**: LoadModel does not touch it. It comes from the model DB record +0x2c when the model is picked in the
Model Sel grid (0x4244b8: `EcsSetType(type)` + registry `ECS_TYPE`), or from the registry at startup / File > Open.
`SelectModel(db, "3549", ...)` does the grid path: first record with that MODEL FILE, `comType == 1 ? ECS : ECS2`.
Results (tested): 3549 -> CR1.chs / CR1.std / **CR1.ec2**, ECS2; 9328 -> CR1.chs / CR1.std / **CR1.ec2**, ECS2;
9186 -> G1.chs / G1.std / **G1.bus**, ECS.

## 8. UNSURE / DEVIATION / ORIGINAL BUG list

UNSURE
- `model_db.cpp ModelDbPath`: "File Not Found!" can never be chosen for mdlsel.ins/.sel (NULL exception pointer); reproduced.
- `model_db.cpp ModelDb_Write`: we create the file after building the bytes; the original opens it first. Same result.
- `load_chain.cpp`: chs name taken from the 16-byte field (CString would run past a name with no NUL; no file has one).
- `load_chain.cpp SelectModel`: comType 3 (IIC, unused) is treated as ECS2.
- Field meanings marked UNSURE in the tables above (chs 0x010, 0x1ec block, most of the timing table, several item
  offsets, std +0x16).

DEVIATION (guards / unreproducible uninitialised memory; no effect on shipped data)
- `NibbleSwapDecode`: n clamped to 255 (original overflows its 256-byte stack buffer).
- `CMdlData::Load`: counts above capacity (30/20/20/10/10) are read into nothing instead of overflowing the block;
  file position kept. `Save` clamps the same counts.
- `CMdlData::Load`: header stack buffers zeroed (matters only for files < 8 bytes).
- `CMdlData`/`CChsData`/`CStdData` constructors zero the block (original: uninitialised malloc).
- `Clear` functions (mdl 0x41ead0, chs 0x4049b0, std 0x43fd3e): bytes the original leaves as uninitialised stack
  (after strcpy'd names, timing +0x1c, last std flag byte) are zero.
- `CStdData::SetBusFile`, display-table string copies: bounded copies instead of strcpy.

ORIGINAL BUG (kept)
- `CMdlData::Load(path)` ignores the bad-magic result, so LoadModel continues with a half-cleared model.
- `CMdlData::Save`: the UMT_NO tag is 14 chars + NUL + a stale '=' (present in every shipped file, so it must stay).
- `CMdlData::Clear`: strcpy("PREP") into a 4-byte field (one-byte spill into a field that is already 0).
- `FindServiceKeyFile`: stops at the first fixed drive that has `\windows\system`, even if that drive has no key.

## 9. Test coverage (`tests/data/test_data.cpp`, 21 tests)

- Nibble swap; service key search with a fake `ServiceKeyEnv` (found, early stop, drive types, call order); key ->
  mdlsel.sel (missing -> -1 + "DB(MASTER) File Err!"); missing DB/lookup files.
- Model DB: count 225; all 225 decoded records equal `tests/data/expected_mdlsel.txt` (from tools/mdl.py); CPD-G520 =
  3549/CR1/ECS2, P1130 = 9328/CR1/ECS2 (cats 9331, DELL), P1110 = 9186/G1/ECS; display table; lookup tables;
  `ModelDb_Write` reproduces mdlsel.ins byte for byte.
- .mdl: all 184 files load with **0 leftover bytes**, 20 fields each equal `expected_mdl.txt` (from tools/mdl.py:
  counts, chs, default PRE, UMT_NO, first PRE name / fH bits / Htotal / Vactive, first .prc, MPU_DATA and MPU_MODE sums,
  MPU_MODE head), and `Save` rewrites all 184 byte-identical; Clear defaults; bad magic.
- .chs: all 27 load (short read 0x85c), fields equal `expected_chs_std.txt` (from tools/chs_std.py), 0x85c..0x974 keep
  defaults, SaveFile prefix == file; Clear defaults; WaitSg with an injected sleep.
- .std: all 26 load with no leftover bytes, bus name / count / block 0 equal the Python dump, Save == file; CR1 fields.
- Load chain: 3549, 9328, 9186 (files, bus path exists, ECS type); missing mdl, model not in DB, missing chs.

Regenerate the expected files with `python -I tests/data/gen_expected.py` (needs original/windas).

## 10. Open questions

- 18 of the 27 .chs files (G1 among them; CR1 is not) have **0xCDCD in all 30 thunk registers at chs+0x81c**. The
  one-line thunks 0x40978b.. would then call `WriteReg(0xcdcd, 1)`: block 0xCD does not exist in any .bus/.ec2. Worth
  checking in the ECS layer how WriteReg handles an out-of-range block (and who calls those thunks).
- The unnamed parts of the chs timing table and item table, and std block +0x16 (see the UNSURE rows).
- Whether `menuFlags` bytes other than +0x1c3/+0x1c4 are read anywhere (none found by offset search).

## Wave 3 leftovers (2026-12-17)

- **0x42a2d3 `FindServiceKeyFile2` is not a function.** It is the `++k` continuation of the second loop of
  FindServiceKeyFile 0x42a16b (the function runs 0x42a16b..0x42a4a8 and ends with `ret 4`); Ghidra cut it
  there because of the catch funclet 0x42a41c. The tag now sits on that loop in `model_db.cpp`; existing
  `service_key_*` tests walk it. FindServiceKeyFile is a `__thiscall` member (ecx stored at ebp-0x288),
  most likely `CServiceKey::FindServiceKeyFile` (vtable 0x451a98, ctor 0x42a140 just before it). NAMES.md
  should drop the separate entry or mark it as part of 0x42a16b.
- **g_unusedModelNames** CString[8] at 0x45fef4 ($E1..$E4 0x422960/0x42296f/0x4229ec/0x4229fe): new
  `model_names.h/.cpp`. Hard-coded model list ("CPD-G200(U/C)  D99     Ver1.0  SONY " ..., two groups ended
  by "END"); no reader anywhere, dead data. Test in `tests/data/test_data_wave3.cpp`.
