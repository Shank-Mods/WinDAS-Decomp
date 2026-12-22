# Model selection, the model DB, .mdl files, and ECS type per model

Everything here was traced in `windas.exe.bak` (decomp/raw). Tool: `tools/mdl.py` (run with `python -I`).
Dump of the 25 CR1 models: `docs/dump_cr1_mdl.txt`.

## TL;DR

- The 0x80-byte model records come from **`mdlsel.ins`** (225 records). If a file `X:\windows\system\srvkey.key`
  exists on any fixed drive, the program uses **`mdlsel.sel`** ("DB MASTER") instead. That file isn't shipped.
- Text fields in the records are obfuscated by **swapping the nibbles of each byte** (`FUN_004051cc`).
- Record `+0x2c` is the **"COM TYPE"**, an id into `mdlsel.cmm`: **1 = ECS, 2 = ECS2, 3 = IIC**.
- **Every CR1 model (all 27 DB rows, all 25 CR1 .mdl files) is type 2 = ECS2.** **sure** (read straight from the
  data, and the code path from field to `EcsSetType` is traced). No model in the DB uses 3 (IIC).
- **CPD-G520 = 3549.mdl** (also CPD-G520P). CPD-G520(J) = 3549J. CPD-G420 = 3540. **sure** (names are in the DB).
- The DB has **no row named HP P1130, P1110 or P275**. The DB row named "P1130" (9328.mdl) is listed under
  customer **DELL**. The only CR1 row with customer **HP** is **"P4819" = 9358.mdl**. See the product table.
- All 184 `data/*.mdl` files parse with **0 leftover bytes and 0 warnings**.

## 1. mdlsel.* files (model selector DB)

The program finds them next to the exe (`GetModuleFileName` dir + `\mdlsel.<ext>`).

### mdlsel.ins / mdlsel.sel: 0x80-byte model records, no header
Record count = file length >> 7 (`FUN_0042475b`); records are read with `CFile::Read(...,0x80)` (`FUN_00424a68`).
After reading, the 4 string fields are decoded in place by `FUN_004051cc(ptr, n)`: swap the nibbles of n bytes,
put a NUL at n, then `strcpy` (so the string ends at the first NUL). Bytes after the NUL are stale junk in the
file. Don't read them.

| Off | Type | Decode len | Grid column | Meaning | Conf. |
|---|---|---|---|---|---|
| 0x00 | char[0x14], nibble-swapped | 0x13 | MODEL NAME | product name, e.g. `CPD-G520` | sure |
| 0x14 | int16 | | CH | id into mdlsel.cya (chassis family name) | sure |
| 0x16 | char[10], nibble-swapped | 9 | MODEL FILE | .mdl base name; `.mdl` is appended and the file is loaded from `data\` | sure |
| 0x20 | char[10], nibble-swapped | 9 | CATS PROC | a "base" model number (e.g. OEM 9328 -> 9331). Only shown in the grid; I found no other use | sure (column) / meaning guess |
| 0x2a | int16 | | CUSTOMER | id into mdlsel.cus | sure |
| 0x2c | int16 | | COM TYPE | id into mdlsel.cmm; **this value goes straight to `EcsSetType`** and to registry `WINDAS\ECS_TYPE` | sure |
| 0x2e | int16 | | VER | id into mdlsel.mai (`1.00`, `1.01`) | sure |
| 0x30 | char[0x50], nibble-swapped | 0x27 | DESCRIPTION | free text (empty in every shipped record) | sure |

The column titles come from the strings at 0x45af48.. (`MODEL NAME`, `CH`, `MODEL FILE`, `CATS PROC`, `CUSTOMER`,
`COM TYPE`, ` VER `, `DESCRIPTION`). Grid column 0 is the row number.

The writer `FUN_00424da8(records, count, useMaster)` re-encodes and writes the records (open mode 0x1001). Nothing
calls it in this build (dead master-DB editor code).

### Lookup tables: int16 id + nibble-swapped string
| File | Record | String decode len | Filled from | Content (decoded) |
|---|---|---|---|---|
| mdlsel.cya | 0x0C | 9 | `FUN_0040453d` | chassis families: 1=G1 2=D99 3=F99 **4=CR1** 5=G1W 6=VC 7=NT1 8=SLM1 10=CRV 11=M1 12=ST21 13=19VC 14=N3 15=N3P 16=LCDTV 17=V3 18=17N3 19=D98 20=EL1 21=AiVt 22=D1H |
| mdlsel.cus | 0x16 | 0x13 | `FUN_0040a22d` | customers: 1=SONY 2=SGI 3=SUN 4=DELL 5=IBM 6=COMPAQ 7=OEM STD 8=NEC 9=FUJITSU 10=FSC 11=HP 12=MICRON 13=ELSA 14=FORMAC 15=MIRO 16=DEC 17=GATEWAY |
| mdlsel.cmm | 0x0C | 9 | `FUN_0040573d` | COM type: **1=ECS 2=ECS2 3=IIC** |
| mdlsel.mai | 0x0C | 9 | `FUN_0042255d` | version: 1=1.00 2=1.01 |

(Each has a `*_GetCount` = length / record size, and a writer: 0x40479a, 0x40599a, 0x40a48a, 0x4227ba.)
Example: mdlsel.cmm starts `01 00 54 34 35 00`: id 1, `54 34 35` -> `45 43 53` = "ECS".

### Display table (DAT_0045feec), 0xAA bytes per model
Built by `FUN_004258eb`. It reads mdlsel.ins again, decodes it and resolves the ids:
+0x00 name, +0x14 chassis name (cya), +0x1e mdl file, +0x28 CATS proc, +0x32 customer (cus), +0x46 COM type (cmm),
+0x50 version (mai), +0x5a description (strncpy 0x27). The dialog keeps this table and its own 0x80-byte array
(`dlg+0x60`) in the same order. The three sort functions swap rows in both arrays and in `dlg+0x98`.

## 2. .mdl file format

Reader `FUN_0041f5ae` (all reads go through `CFile` vtable +0x3c), writer `FUN_0041fbb8` (+0x40), cleared by
`FUN_0041ead0`. In memory the model is a 0x8C00-byte block (`malloc(0x8c00)` in `FUN_0041ea70`) at
`CModel+4`. The global pointer to it is `DAT_0046067c`. All values are little-endian.
**Only the 2nd header dword (`MDL=`) is checked.** Section tags are read but ignored. There is **no bounds check on
the counts** (a bad count overflows the 0x8C00 block).

| File off | Size | Mem off | Content |
|---|---|---|---|
| 0x00 | 4x4 | | `====` `MDL=` `====` `====` (only `MDL=` checked, else "*.mdl data is wrong.") |
| 0x10 | 16 | 0x0000 | chassis file name, e.g. `CR1.chs` (rest is 0xCD junk) |
| 0x20 | 2 | 0x0010 | int16 nPre (PRE_PARA count, capacity 30) |
| 0x22 | 2 | 0x0012 | int16 nAdj (ADJ_PARA count, capacity 20) |
| 0x24 | 2 | 0x0014 | int16 defaultPre: 1-based PRE index used when timing id 201 (0xC9) is asked for (`FUN_00420190`) |
| 0x26 | 2 | 0x0016 | int16, never set (0xCDCD in 176 files, 0 in 8). Unused |
| 0x28 | 4 | 0x102c | int32 nMpuData (capacity 20) |
| 0x2c | 4 | 0x1030 | int32 nMpuMode (capacity 10) |
| 0x30 | 4 | 0x7ed4 | int32 nPrc (re-read inside PRC_DATA, which wins) |
| 0x34 | 4 | 0x80b8 | int32 nTup (re-read inside TUP_DATA) |
| 0x38 | 8 | | `========` filler |
| | 16 | | tag `====PRE_PARA====` |
| | nPre x 0x50 | 0x0018 | timing records (see below). Timing ids 1..99 |
| | 16 | | tag `====ADJ_PARA====` |
| | nAdj x 0x50 | 0x0978 | timing records. Timing ids 101..199 |
| | 16 | | tag `====MPU_DATA====` |
| | nMpuData x 0x200 | 0x1034 | int16[256] per block: default register values, indexed by register address. `FUN_004264ea` writes `MPU_DATA[page][addr]` to the monitor via `FUN_0040ba83(port, (hi<<8)\|addr, value)`. The page and address bytes come from a 0x21C-byte table at `DAT_00460660` (probably from .chs/.bus). **likely** |
| | 16 | | tag `====MPU_MODE====` |
| | nMpuMode x 0x710 | 0x3834 | int32 head + int16[30][30] grid (row stride 0x3C) + 4 junk bytes. Row 0 of block 0 holds the model number as one char per int16 ("3549"). Cells are written to the monitor the same way as MPU_DATA (`FUN_004264ea`, `FUN_00427843`, `FUN_0043ff90`). **likely** (exact row/col meaning UNSURE) |
| | 16 | | tag `====PRC_DATA====` |
| | 4 | 0x7ed4 | int32 nPrc |
| | 0x1E0 | 0x7ed8 | char[30][16] procedure names (`.prc` base names, listed in the Procedure menu by `FUN_0042b8f2`) |
| | 16 | | tag `====TUP_DATA====` |
| | 4 | 0x80b8 | int32 nTup |
| | 0x50 | 0x80bc | char[5][16] touch-up procedure names (Touch up menu, `DAT_0046058c==2` path in `FUN_0042b8f2`) |
| | 0x74 | 0x810c | 0x74 bytes, all zero in every file. Unknown |
| | 16 | | tag `====SPECIAL ====` |
| | 15 x 0xC | 0x8180 | int16[15][6] |
| | 5 x 0x14 | 0x8234 | int16[5][10], up to 5 non-zero values used by `FUN_0043f69b` |
| | 5 x 0x14 | 0x8298 | int16[5][10], used by `FUN_0043f820` |
| | 5x15 x 0x14 | 0x82fc | int16[5][15][10] |
| | 16 | | tag `===AVPRE_PARA===` |
| | 2 | 0x88d8 | int16 nAvPre (capacity 10). Only 1 file uses it |
| | nAvPre x 0x50 | 0x88dc | timing records |
| | 16 | | tag `====UMT_NO====\0=` (the writer copies 16 bytes of a 15-char string, so the tag includes the NUL) |
| | 2 | 0x8bfc | int16 UMT_NO: 1-based MPU_MODE block used by "UMT Init" (`FUN_0043ff90`); valid 1..30 (`FUN_0041d9d8`) |

The SPECIAL tables are non-zero in only 4 files. Their meaning is UNSURE.

### Timing record (0x50 bytes; PRE_PARA, ADJ_PARA, AVPRE_PARA)
Field meaning comes from `FUN_00420190` (copies a record into the "current timing" at model+0xfb8..0x1017 and turns
pixel counts into microseconds using `period = (1000/fH)/Htotal`), plus the values themselves (VGA 640x480@60 =
800/160/16/96/48/640, 525/45/10/2/33/480).

| Off | Type | Meaning | Conf. |
|---|---|---|---|
| 0x00 | char[16] | name (`VGA_60Hz`, `ADJ HIGH`, ...), 0xCC padding | sure |
| 0x10 | float | dot clock, MHz (stored unchanged at model+0xfdc) | likely |
| 0x14 | float | fH, kHz (x1000 -> model+0xfe0) | sure |
| 0x18 | float | fV, Hz | likely |
| 0x1c | 4 | 0xCC padding | sure |
| 0x20..0x2a | int16 x6 | H total, H blank, H front porch, H sync, H back porch, H active (pixels) | sure (total/active); likely (rest) |
| 0x2c..0x36 | int16 x6 | V total, V blank, V fp, V sync, V bp, V active (lines) | likely |
| 0x38 | u8 | sync type: 0 / 2 / 3 select one of three flags at model+0x100e / 0x1010 / 0x100c (0 in 2521 records, 2 or 3 in 117) | sure (mechanism); meaning guess (0 = separate H/V, 2/3 = composite / sync on green) |
| 0x39 | u8 | -> model+0x1012. Probably H sync polarity, 1 = negative (VGA 640x480 has 1) | guess |
| 0x3a | u8 | -> model+0x1014. Probably V sync polarity, 1 = negative | guess |
| 0x3b | u8 | -> model+0x1016. Probably interlace (only set together with sync type 2/3) | guess |
| 0x3c | char[8] | string like `388*291` (21" models) or `352*264` (19"); default `111*222`. Probably the target picture size in mm | guess |
| 0x44 | int16 | small number (3, 17, 20, 30, ...) in PRE records, 0 in ADJ records. Probably a pattern-generator timing program number | guess |
| 0x46 | 10 | always zero | sure (data) |

## 3. ECS type per chassis (from mdlsel.ins)

| Chassis (cya) | rows | COM type |
|---|---|---|
| **CR1** | 27 | **2 (ECS2)** |
| VC, CRV, M1, 19VC, SLM1, LCDTV, EL1, AiVt | 16, 7, 3, 3, 1, 2, 1, 1 | 2 (ECS2) |
| G1, D99, F99, G1W, NT1, ST21, N3, 17N3, N3P, V3, D98, D1H | 29, 21, 24, 5, 1, 1, 45, 5, 6, 4, 9, 14 | 1 (ECS) |

No chassis mixes the two types. The .mdl/.chs files don't hold the type (as far as traced). It exists only
in mdlsel.ins, so **a model loaded through File/registry restore keeps whatever ECS_TYPE is in the registry.**

## 4. CR1 model number -> product

Source: mdlsel.ins (decoded), plus the PRC lists and size strings in each .mdl. 19" models use the `cr1_19*`
procedures and the `352*264` size, 21" models use `cr1_*` and `388*291`.

| .mdl | DB name(s) | Customer | CATS proc | Size | Final proc | Identification | Conf. |
|---|---|---|---|---|---|---|---|
| 3549 | CPD-G520, CPD-G520P | SONY | 3549 | 21" | cr1_fin_gbrd | **Sony CPD-G520** | sure |
| 3549J | CPD-G520(J) | SONY | 3549 | 21" | cr1_fin_gbrd | G520 Japan | sure |
| 9384 | CPD-G520K | SGI | 3549 | 21" | cr1_fin_gbrd | G520 for SGI | sure |
| 3541 / 3541J | GDM-F520 / (J) | SONY | 3541 | 21" | cr1_fin_fbrd | Sony GDM-F520 (Artisan-class) | sure |
| 3654 | GDM-C520 | SONY | 3654 | 21" | cr1_fin_c | Sony GDM-C520 | sure |
| 3602 | CPD-E530 | SONY | 3602 | 21" | cr1_fin_ebrd | Sony CPD-E530 | sure |
| 3617 | CPD-E540 | SONY | 3549 | 21" | cr1_fin_21e | Sony CPD-E540 | sure |
| 3540 | CPD-G420 | SONY | 3540 | 19" | cr1_19fin_gb | Sony CPD-G420 | sure |
| 3540J | CPD-G420(J) | SONY | 3540J | 19" | cr1_19fin_jg | | sure |
| 3540S | CPD-G420(SH) | SONY | 3540S | 19" | cr1_19fin_bs | | sure |
| 3540EQ | CPD-G420(EQ) | SONY | 3540S | 19" | cr1_19fin_bs | | sure |
| 3568 | CPD-G420S | SONY | 3540 | 19" | cr1_19fin_gb | | sure |
| 3550 / 3550J | GDM-F420 / (J) | SONY | 3540 | 19" | cr1_19fin_fb | Sony GDM-F420 | sure |
| 9328 | **P1130** | **DELL** | 9331 | 21" | cr1_fin_dell | Dell P1130 per the DB | sure (DB) |
| 9358 | **P4819** | **HP** | 9331 | 21" | cr1_fin_dell | the only HP CR1 row. UNSURE: from memory (not from these files), I believe "P4819A" was HP's product number for the HP P1130. If so, this is the owner's HP P1130 | guess |
| 9331 / 9331S | 6652-U3N / -U3S | IBM | 9331 | 21" | cr1_fin_ibm | IBM P260-class (6652 is an IBM machine type) | likely |
| 9332 / 9332S | 6652-T3N / -T3S | IBM | 9331 | 21" | cr1_fin_ibm | IBM variant | likely |
| 9342 | 21T3 | FSC | 9331 | 21" | cr1_fin_dell | Fujitsu-Siemens | sure (DB) |
| 9343 | GDM-5510 | SUN | 9343 | 21" | cr1_fin_sun | Sun-branded | sure (DB) |
| 9359 | FMV-DP998, CLEDP21 | FUJITSU | 9359 | 21" | cr1_fin_fuji | Fujitsu | sure (DB) |
| 9378 | GDM-5502 | MIRO | 9331 | 21" | cr1_fin_dell | miro-branded | sure (DB) |

**HP P1110 and P275 have no row.** They might be on another chassis, or not in this WinDAS release.
UNSURE. The OEM 21" files (9328, 9358, ...) differ from 3549 only in PRE timings, a few MPU_DATA registers
(page 2 regs 0x9e/0xa0/0xa1/0xa6, page 5 reg 8, page 6 reg 0x39) and MPU_MODE cells. The adjustment procedures are
the same except `cr1_ld_oem` and `cr1_fin_<oem>`. So for adjustment work any 21" CR1 entry talks the same protocol (ECS2).
The "final setting"/OEM defaults are what differ.

`windas.rls`, `dashlp.txt` and the .msg files have no model names (rls only says "CR1 Beta" for v11.10, 2000-10-20).

## 5. Startup and model-selection flow

1. **Document constructor `FUN_00444d08`** (CWINDASDoc): reads `HKCU\...\WINDAS`. If `INIT` isn't `INIT_OK`
   (first run), writes defaults (`ECS_TYPE=1`, `ECS_PORT=1`, `SG_NAME/SG_PORT/SG_ISANO=0`). Otherwise reads them.
   Creates the ECS port object (`FUN_0040b870`, 0x85c bytes, doc+0x54), std (doc+0x60), chs (doc+0x5c) and model
   (`FUN_0041ea70`, doc+0x58). **Calls `EcsSetType(ECS_TYPE==1 ? 1 : 2)`**, so a stored 3 would become 2 here.
   Then `FUN_0043e88a` restores `PREV_KV` (model name -> DAT_0046065c) and `PREV_file` (mdl name -> DAT_00460658,
   doc+0x68), and calls **`FUN_0044559e` (LoadModel)** on it.
2. **LoadModel `FUN_0044559e(doc, name)`**: `exe_dir\data\` + name -> `FUN_0041f4ff` (open, `CModel::Load`).
   On failure: "No mdl Files". Then the chassis name from the model header -> `.chs` (`FUN_00404e68`, "No chs
   Files"). Then a name from the chs object (`FUN_0040499f`) -> `.std` (`FUN_0043fc13`, "No std Files"). Then
   the string at std+0x3fec -> `.bus` (`FUN_0040d612`, "No bus Files"). Finally `UpdateAllViews`. **likely** (the
   order is sure. Where each next name comes from is only partly traced).
3. **Menu Set up > Model Sel (F2), command 32771** -> `FUN_0041cec8` (message map at 0x45122c). Another class has
   the same body at `FUN_00446455`. Both construct dialog **IDD 0x82 "Model Sel"** (`FUN_00422a55`): it loads
   mdlsel.ins into `dlg+0x60` and decodes it, loads the lookup tables (`FUN_0042381c`), builds the 0xAA display
   table (`FUN_004258eb`) and fills the MSFlexGrid (`FUN_0042312f`).
4. In the grid (ActiveX event sink at 0x4517e8): **Click** (DISPID -600) -> `FUN_004243bd`, which sorts by
   name, chassis or customer when column header 1, 2 or 5 is clicked. **DblClick** (DISPID -601) ->
   **`FUN_004244b8`**: `type = rec[row-1].+0x2c`, `EcsSetType(type)`, `WriteProfileInt(WINDAS, ECS_TYPE, type)`,
   sets the static text and `DAT_0046065c` to the name, `DAT_00460658` to `<mdl>.mdl`, then `FUN_0043e828` saves
   `PREV_KV`/`PREV_file` and sets doc+0x68, and `FUN_0043e7f9` -> `FUN_0044559e` loads the model.

Practical note for the owner: after selecting any CR1 model once, the registry holds `ECS_TYPE=2`, and later
starts use ECS2 without opening the dialog.

## 6. Proposed NAMES entries

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x4051cc | `NibbleSwapDecode(char*, n)` | sure | `b<<4 \| b>>4` over n bytes, NUL at n, strcpy back |
| 0x4050eb | `NibbleSwapEncode(char*, n)` | sure | same body. Used before writing mdlsel records |
| 0x42a16b | `FindServiceKeyFile(out5)` | sure | scans fixed drives for `\windows\system\srvkey.key`, reads 5 bytes. 1 = found (selects mdlsel.sel) |
| 0x42475b | `ModelDb_GetCount()` | sure | opens mdlsel.sel/.ins, returns length>>7 |
| 0x424a68 | `ModelDb_Read(recs, count)` | sure | reads 0x80-byte records |
| 0x424da8 | `ModelDb_Write(recs, count, master)` | sure | encodes and writes. No callers |
| 0x4258eb | `ModelDb_BuildDisplayTable(char** out)` | sure | 0xAA-byte rows with resolved names |
| 0x4258cb | `ModelDb_FreeDisplayTable(p)` | sure | `if(p) free(p)` on DAT_0045feec |
| 0x40435b / 0x40453d / 0x40479a | `CyaDb_GetCount / Read / Write` | sure | mdlsel.cya, 0xC records |
| 0x40a04b / 0x40a22d / 0x40a48a | `CusDb_GetCount / Read / Write` | sure | mdlsel.cus, 0x16 records |
| 0x40555b / 0x40573d / 0x40599a | `CmmDb_GetCount / Read / Write` | sure | mdlsel.cmm, 0xC records |
| 0x42237b / 0x42255d / 0x4227ba | `MaiDb_GetCount / Read / Write` | sure | mdlsel.mai, 0xC records |
| 0x422a55 | `CModelSelDlg::CModelSelDlg(CWnd*)` | sure | `CDialog(0x82)`; IDD 0x82 caption "Model Sel" |
| 0x422dd3 | `CModelSelDlg::~CModelSelDlg` | sure | frees dlg+0x60.. and the display table, destroys controls |
| 0x42381c | `CModelSelDlg::LoadLookups(which)` | likely | loads cya/cus/cmm/mai into dlg+0x6c/0x74/0x7c/0x84 |
| 0x42312f | `CModelSelDlg::FillGrid(bool resort, count)` | likely | sets up 9 columns, rows = max(20, count) |
| 0x423c55 | `CModelSelDlg::SortByName` | likely | strcmp on row+0x00, swaps both arrays |
| 0x423ecb | `CModelSelDlg::SortByChassis` | likely | strcmp on row+0x14 |
| 0x424144 | `CModelSelDlg::SortByCustomer` | likely | strcmp on row+0x32 |
| 0x4243bd | `CModelSelDlg::OnClickGrid` | likely | event sink DISPID_CLICK, sorts on header click |
| 0x4244b8 | `CModelSelDlg::OnDblClickGrid` (select model) | likely | event sink DISPID_DBLCLICK. Sets ECS type, registry, loads model |
| 0x41cec8 | `OnModelSel` (command 32771, F2) | likely | message-map entry id 32771; runs the dialog modally |
| 0x446455 | `OnModelSel` (second class) | guess | identical body. Not found in a message map by direct pointer |
| 0x41ea70 | `CModel::CModel` | likely | vtable 0x45163c, `malloc(0x8c00)` at +4 |
| 0x41eabf | `CModel::GetData` (returns +4, whose first 16 bytes are the chs name) | sure | |
| 0x41ead0 | `CModel::Clear` | sure | sets all counts to 0, default records |
| 0x41f4ff | `CModel::LoadFile(CString path)` | sure | CFile::Open then 0x41f5ae |
| 0x41f5ae | `CModel::Load(CFile*)` | sure | .mdl reader, "*.mdl data is wrong." |
| 0x41fbb8 | `CModel::Save(CFile*)` | sure | .mdl writer with section tags |
| 0x420190 | `CModel::SelectTiming(id)` | likely | id 1..99 PRE, 101..199 ADJ, 201 = default PRE. Fills current timing at +0xfb8 |
| 0x444d08 | `CWINDASDoc::CWINDASDoc` | likely | registry init, creates port/model/chs/std objects, `EcsSetType` |
| 0x44559e | `CWINDASDoc::LoadModel(CString mdlName)` | likely | loads mdl -> chs -> std -> bus |
| 0x43e828 | `SaveCurrentModelToRegistry` | sure | writes PREV_KV / PREV_file |
| 0x43e88a | `LoadPrevModelFromRegistry` | sure | reads PREV_KV / PREV_file |
| 0x43e7f9 | `ReloadCurrentModel` | likely | calls LoadModel(doc+0x68) |
| 0x40eac1 | `EcsGetType()` | sure | returns 0x45f930 |
| 0x4264ea | `MpuWriteDefaults` (writes MPU_DATA/MPU_MODE values to monitor) | guess | loops `FUN_0040ba83(port,(page<<8)\|addr,val)` |
| DAT_0046067c | `g_pModelData` (0x8C00 block) | sure | |
| DAT_0045feec | `g_pModelDisplayTable` (0xAA rows) | sure | |
| DAT_0046065c / DAT_00460658 | `g_strModelName` / `g_strModelFile` | sure | PREV_KV / PREV_file |

## Open questions
- Is HP "P4819" really the HP P1130? (Memory says HP product number P4819A = P1130. Nothing in the files confirms it.)
  The owner can check the label on the back of the monitor for the model number.
- HP P1110 and P275: which chassis are they? They aren't in this DB.
- The exact meaning of the MPU_MODE grid rows and columns, the SPECIAL tables, and timing bytes 0x38..0x45.
- How the .std/.bus file names come out of the .chs file (another task covers .chs/.bus/.std).
