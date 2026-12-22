# ECS command table: loader, file format, callers

Session-3 notes (subagent). All from `windas.exe.bak` decomp (`decomp/raw`) plus checks against the data
files with `tools/ecs_cmds.py`. Confidence: **sure** = read in the code and confirmed by the data;
**likely** = strong evidence, not every path traced; **guess**; **UNSURE** = open, reasoning given.

## 1. Short answer

- The command table is filled **straight from disk**: `CEcsPort::LoadCommands(CFile*)` at **0x40e740** does
  `file->Read(table + i*0x98, 0x98)` for each entry. No per-field parsing, so the on-disk entry *is* the
  in-memory entry. **sure**
- The file is the chassis **`.bus`** (ECS type 1) or **`.ec2`** (ECS type 2) file in `data/`. The name comes
  from the chassis `.std` file (string at std data +0x3fec, e.g. `CR1.ec2`). **sure**
- Entry layout: **dwords 0-4 = name (char[20])**, dwords 5-0x14 = send template (16 tokens), dwords
  0x15-0x24 = reply template (16 tokens), **dword 0x25 = transfer mode** (0/1/2, see below). **sure** for
  name and templates, **likely** for the mode meaning.
- The command id is just the entry's index in the file. Entry 0 is always `NON`; `Transact(0, ...)` returns 1
  without sending anything. **sure**
- After the commands the same file holds three more tables (GRP, R_B, REG) that turn **register handles**
  into commands. No code passes command-id constants to `Transact`: every call goes through a REG record
  that names the write/read command and its address byte. **sure**
- **CR1 uses `CR1.ec2` -> ECS type 2** (all templates end in 0x8000, length byte in byte[1], sum checksum).
  This answers the open question in protocol.md, as far as the data file goes. **likely** (the runtime
  flag 0x45f930 is set separately from the model record; a type-1 setting with this file would make
  Transact run past the template, so they must agree).

## 2. Load chain

| Step | Address | What it does |
|---|---|---|
| 1 | 0x44559e `CWINDASDoc::LoadModelFiles(CString mdl)` | Builds `<exe dir>\data\`, loads `.mdl` (0x41f4ff) -> chassis name -> `.chs` (0x404e68) -> std name (chs data +0, e.g. `CR1.std`) -> `.std` (0x43fc13) -> bus name (std data +0x3fec) -> `.bus/.ec2` via 0x40d612 on the object at doc+0x54. Errors: `No mdl/chs/std/bus Files`. |
| 2 | 0x40d612 `CEcsDevice::LoadFile(CString path)` | `CFile::Open(path, modeRead\|shareDenyNone (0x40))`, calls 0x40d098, closes. Returns the Open result. |
| 3 | 0x40d098 `CEcsDevice::LoadTables(CFile*)` | Calls 0x40e740 (FOR section), then reads GRP, R_B, REG sections, then 0x40d017. |
| 4 | 0x40e740 `CEcsPort::LoadCommands(CFile*)` | Reads 16-byte header (count to this+0x214), then `count` x 0x98-byte entries into `*(this+8)`. Stops (count = entries read) on a short read. The ECS-type branch does the same thing in both arms. |
| 5 | 0x40d017 `CEcsDevice::BuildBlockIndex()` | `this+0x458[b] = sum of R_B[0..b-1].count`: start REG index of each register block. |

Savers exist but nothing calls them: 0x40d4f9 `SaveFile` (opens `modeCreate|shareDenyWrite|modeWrite`,
0x1021) -> 0x40d29c `SaveTables` -> 0x40e833 `SaveCommands`. They write the header tags shown below, which
is how the tag strings are known (`"===="` 0x459afc / 0x459a4c, `"FOR="` 0x459af4, `"GRP="` 0x459a54,
`"R_B="` 0x459a5c, `"REG="` 0x459a64).

**No checks on load:** the header tags are read into a dummy buffer and ignored; the FOR count is not
limited to 64 (the table is `calloc(0x40, 0x98)`, so a file with >64 commands would overflow the heap;
the largest real file has 57). The GRP/R_B/REG buffers are calloc'd 100 x 0x20, 0x100 x 0x10, 4000 x 0x24
(ctor 0x40bfae), also unchecked. The rebuild should add the checks.

## 3. File format (`*.bus`, `*.ec2`)

Little-endian. Four sections back to back, nothing after the last one (checked: every byte of all 24 files
is accounted for).

Section header, 16 bytes (same for every section):

| Off | Size | Field |
|---|---|---|
| 0 | 4 | `"===="` (ignored by the loader) |
| 4 | 4 | tag: `"FOR="`, `"GRP="`, `"R_B="`, `"REG="` (ignored) |
| 8 | 4 | uint32 record count |
| 12 | 4 | `"===="` (ignored) |

### FOR: command entry, 0x98 bytes (`CEcsPort+8`, count at +0x214)

| Off | Dword | Size | Field | Used by |
|---|---|---|---|---|
| 0x00 | 0-4 | char[20] | name, NUL padded (e.g. `REG_8_1_wrt(8)`) | UI/logs only; Transact ignores it |
| 0x14 | 5-0x14 | 16 x uint32 | send template | Transact 0x40dab2 |
| 0x54 | 0x15-0x24 | 16 x uint32 | reply template | EcsCheckReply1/2 |
| 0x94 | 0x25 | uint32 | transfer mode (below) | WriteReg 0x40c1c0, ReadReg 0x40c637, ReadRegDirect 0x40ca8e |

Template tokens (one dword each). Unchanged from protocol.md, plus what the data shows:

| Token | Type 1 (`.bus`) | Type 2 (`.ec2`) |
|---|---|---|
| `< 0x100` | literal byte | literal byte (added to the checksum) |
| `0x1000` | arg A (byte) - in practice the register address | same |
| `0x4000` | arg B (byte) - block/table index (UMT, TDT, COL ...) | same |
| `0x2000\|n` | **n wire bytes** of data: each data byte is sent as 2 nibbles, so n=2 is one byte, n=4 one 16-bit word; an odd n sends the last data byte whole | n raw data bytes |
| end | `0xFF` (no 0xFF literal possible) | `0x8000`, then a sum byte is appended |
| reply-only | `0x1000/0x4000` in a reply template are skipped without consuming a byte | same |

In type 2 the second literal is the packet length including the checksum (checked against every template;
see quirks). Reply templates of type 2 are limited to 16 tokens in EcsCheckReply2.

**Mode dword (0x25)** - **likely**, from how the register functions branch on it:
- `0` = single-byte command. A 16-bit register is done as two transactions with arg A and arg A+1
  WriteRegRaw and ReadRegRaw treat address A as the high byte and A+1 as the low byte; ReadRegDirect does
  the opposite (A = low), an inconsistency (UNSURE whether intended). ReadRegRaw on this path pops a Shift-JIS message box at 0x459a14,
  "this case has not been considered".
- `1` = block command: one transaction moves a buffer (UMT/TDT/colour tables, IDs). WriteReg first reads the
  block (ReadReg) so it can patch the one field and write the whole block back.
- `2` = word command: a 16-bit value moves in one transaction (2 data bytes at the register's offset).
Every file uses only 0, 1, 2, and the names agree (all `(16)`/`STATUS`/`ID` commands are 2, all `B`/block
commands are 1).

### GRP: register group, 0x20 bytes (`this+0x44c`, count at +0x21c)

| Off | Size | Field | Confidence |
|---|---|---|---|
| 0x00 | char[16] | name (`R_W (16)`, `Reg 8(0-127)` ...) | sure |
| 0x10 | uint32 | argB source: nonzero means arg B is filled in at run time (0x40b074 writes the current preset index into +0x16 of every group with +0x10 != 0; 0x40bc39 compares it with a REG index). CR1: 3 on the two `R_W` groups. | UNSURE |
| 0x14 | byte | flags: bit2 (0x04) = **16-bit value** (tested in 0x40c1c0/0x40c637/0x40ca8e). Data shows 0x80 on write-only `SW`, 0x40 on `Status read`, 0xC0 on read/write, so 0x80 = writable / 0x40 = readable (guess). 0x02 appears with 0x04 on all 16-bit groups (meaning unknown). | bit2 sure; rest guess |
| 0x15 | byte | timeout class: 6 -> port timeout raised to 20000 ms for the call (0x40b8d0/0x40ba83), else 3000 ms. CR1 `SW (8) 40s` uses 6. | sure (6), others UNSURE |
| 0x16 | byte | arg B passed to Transact | sure |
| 0x17 | byte | 0 in all files | - |
| 0x18 | int32 | max value (UI range) - matches names (`Reg 8(0-31)` -> 31, `Reg 16(0-65000)` -> 65000) | likely |
| 0x1c | int32 | min value (e.g. -128 on `REG (prepare)` groups) | likely |

### R_B: register block, 0x10 bytes (`this+0x450`, count at +0x220)

| Off | Size | Field |
|---|---|---|
| 0x00 | byte | number of REG records in this block (**sure**: 0x40d017 sums it; the sum equals the REG count in 23 of 24 files) |
| 0x01 | char[15] | block name (`SYSTEM`, `Save_Erase`, `Reg_8_1` ...); bytes after the NUL are uninitialised memory |

### REG: register, 0x24 bytes (`this+0x448`, count at +0x218)

| Off | Size | Field | Confidence |
|---|---|---|---|
| 0x00 | char[16] | name (`CONTRAST`, `ETI (upper 16)` ...) | sure |
| 0x10 | byte | write: command id | sure |
| 0x11 | byte | write: arg A (address) | sure |
| 0x12 | byte | write: offset of the value in the data buffer (block commands) | sure |
| 0x13 | byte | read: command id | sure |
| 0x14 | byte | read: arg A | sure |
| 0x15 | byte | read: offset of the value in the reply data | sure |
| 0x16 | byte | read 2 (used only by ReadRegDirect 0x40ca8e): command id | likely |
| 0x17 | byte | read 2: arg A | likely |
| 0x18 | byte | read 2: offset (low byte; ReadRegDirect takes the other byte from +0x15) | UNSURE |
| 0x19 | byte | group index (GRP). Group 0 = no-op: Read/WriteReg return 1 without sending | sure |
| 0x1a | byte | bit shift of the field inside the value | sure |
| 0x1b | byte | 0 | - |
| 0x1c | uint32 | field mask (0 means 0xFFFF). Read = `(raw >> shift) & mask`; write = read-modify-write of `mask << shift` | sure |
| 0x20 | uint32 | cached raw value, 0 on disk, set by ReadReg through 0x40cd89 | sure |

**Register handle** = `(block << 8) | index_in_block`; REG index = `blockStart[block] + index`
(0x40d07e reads `this+0x458`). The handles that the code uses are not constants in the exe: they come
from tables in the loaded `.chs` data (globals set in 0x43d9a0: `DAT_0046066c` = chs+0x12c,
`DAT_00460668` = chs+0x81c, and chs+0xe8). Resolved against CR1 they make sense (chs+0x12c: +0 CONTRAST,
+2 BRIGHTNESS, +6 N_FACT_PRE, +0xc NEXT_U_MODE, +0x14 Service Save, +0x1a Restore, +0x1e Erase_UMT,
+0x34/+0x36 ETI upper/lower ...), which also confirms the handle formula and that the chs buffer starts at
file offset 0 (**likely**; the chs loader 0x404f1f was not traced).

### Data quirks found by the checker (none affect parsing)
- Type-1 files: tokens after the first `0xFF` end are dead (e.g. `POWER ON` = `01 00 02 FF 02 FF`; entry 0
  carries a leftover copy of `Enter Fact`). CR1: five reply templates carry a dead `0x53` after `0x8000`.
- `nt1.bus`: entry 0 is all zeros (harmless, id 0 is never sent); R_B counts sum to 130 but there are 131
  REG records (the last has no handle).
- `D1.bus`, `D1Q.bus`: the `Audio*` registers point at commands 36/37 but the file has only 36 commands.
  Those slots are calloc zeros; a type-1 Transact on them would read past the template. Never used,
  presumably.
- `AiVt.ec2` cmd 20 `ETI Clear` has length byte 8 for a 7-byte packet; cmd 21 `ETI inq` in AiVt/EL1/LCDTV
  has reply length 4 for a 5-byte reply. (Both look like data bugs; cmd 21 is marked "no use" in AiVt.)

## 4. Files

`.std` -> bus file (from std +0x3fec): type 1 `.bus`: 19N3P, D1, D1Q, D98, D99 (also D99O.std), F99, G1,
G1W, LCD, N3 (also N3C.std), N3P, ST21, V3, NT1. Type 2 `.ec2`: 19VC, AiVt, CR1, CRV, EL1, LCDTV, M1,
M1_Box, SLM1, VC. `CRV.ec2` has the same size and layout as `CR1.ec2` but differs in content.
Run `python -I tools/ecs_cmds.py [--regs] original/windas/data/<file>` for any of them.

## 5. CR1 command set (`CR1.ec2`, ECS type 2, 40 commands)

Full dump including GRP/R_B/REG: `docs/dump_cr1_cmds.txt`. `A` = arg A (address), `B` = arg B (block
index), `D[n]` = n data bytes, `SUM` = 8-bit sum. Byte 0: `F1` = write, `F0` = read; byte 1 = length;
reply `50` = ACK (a `60` reply means rejected, error code in byte 2). The meaning of bytes 2-3 is inferred
from the names: byte 2 looks like the data size, byte 3 a page/opcode. (guess)

| id | name | mode | send | reply |
|---|---|---|---|---|
| 0 | NON | 0 | - | - |
| 1 | Mode Cg(FACT) | 0 | F1 08 01 F0 01 A 02 SUM | 50 03 SUM |
| 2 | Switch CONT(8) | 0 | F1 07 01 F2 A 01 SUM | 50 03 SUM |
| 3 | Status rd(16) | 2 | F0 07 02 E1 A 01 SUM | 50 05 D[2] SUM |
| 4 | Mem Cont(8) | 0 | F1 07 01 F1 A 01 SUM | 50 03 SUM |
| 5 | MON_ID_read | 2 | F0 07 02 B1 A 01 SUM | 50 05 D[2] SUM |
| 6 | Fact_ID_wrt | 1 | F1 0A 13 64 A D[4] SUM | 50 03 SUM |
| 7 | Fact_ID_rd | 1 | F0 07 13 64 A 01 SUM | 50 07 D[4] SUM |
| 8 | Fact Free wrt | 1 | F1 0A 13 64 B D[4] SUM | 50 03 SUM |
| 9 | Fact Free rd | 1 | F0 07 13 64 B 01 SUM | 50 07 D[4] SUM |
| 10 | COL_B_WRT | 1 | F1 13 12 63 B D[13] SUM | 50 03 SUM |
| 11 | COL_B_Rd | 1 | F0 07 12 63 B 01 SUM | 50 10 D[13] SUM |
| 12 | UMT_B_Wrt_Fre | 1 | F1 0A 15 61 B D[4] SUM | 50 03 SUM |
| 13 | UMT_B_wrt_UMT | 1 | F1 12 11 62 B D[12] SUM | 50 03 SUM |
| 14 | UMT_B_Rd_Fre | 1 | F0 07 15 61 B 01 SUM | 50 07 D[4] SUM |
| 15 | UMT_B_Rd_UMT | 1 | F0 07 11 62 B 01 SUM | 50 0F D[12] SUM |
| 16 | TDT_B_Wrt_Fre | 1 | F1 0A 15 65 B D[4] SUM | 50 03 SUM |
| 17 | TDT_B_wrt_TDT | 1 | F1 15 14 66 B D[15] SUM | 50 03 SUM |
| 18 | TDT_B_Rd_Fre | 1 | F0 07 15 65 B 01 SUM | 50 07 D[4] SUM |
| 19 | TDT_B_Rd_TDT | 1 | F0 07 14 66 B 01 SUM | 50 12 D[15] SUM |
| 20 | ETI Clear | 0 | F1 07 01 F2 04 01 SUM | 50 03 SUM |
| 21 | ETI inq | 2 | F0 07 02 E1 00 02 SUM | 50 07 D[4] SUM |
| 22 | Table1 wrt | 0 | F1 07 01 51 A D[1] SUM | 50 03 SUM |
| 23 | Table1 rd | 0 | F0 07 01 51 A 01 SUM | 50 04 D[1] SUM |
| 24 | Table2 wrt | 0 | F1 07 01 52 A D[1] SUM | 50 03 SUM |
| 25 | Table2 rd | 0 | F0 07 01 52 A 01 SUM | 50 04 D[1] SUM |
| 26 | EDID wrt | 0 | F1 07 01 53 A D[1] SUM | 50 03 SUM |
| 27 | EDID rd | 0 | F0 07 01 53 A 01 SUM | 50 04 D[1] SUM |
| 28 | REG_8_1_wrt(8) | 0 | F1 07 01 01 A D[1] SUM | 50 03 SUM |
| 29 | REG_8_1_rd(8) | 0 | F0 07 01 01 A 01 SUM | 50 04 D[1] SUM |
| 30 | REG_8_2_wrt(8) | 0 | F1 07 01 02 A D[1] SUM | 50 03 SUM |
| 31 | REG_8_2_rd(8) | 0 | F0 07 01 02 A 01 SUM | 50 04 D[1] SUM |
| 32 | REG_8_3_wrt(8) | 0 | F1 07 01 03 A D[1] SUM | 50 03 SUM |
| 33 | REG_8_3_rd(8) | 0 | F0 07 01 03 A 01 SUM | 50 04 D[1] SUM |
| 34 | REG_8_4_wrt(8) | 0 | F1 07 01 04 A D[1] SUM | 50 03 SUM |
| 35 | REG_8_4_rd(8) | 0 | F0 07 01 04 A 01 SUM | 50 04 D[1] SUM |
| 36 | REG_8_5_wrt(8) | 0 | F1 07 01 05 A D[1] SUM | 50 03 SUM |
| 37 | REG_8_5_rd(8) | 0 | F0 07 01 05 A 01 SUM | 50 04 D[1] SUM |
| 38 | REG_16_1_wrt(16) | 2 | F1 08 02 0A A D[2] SUM | 50 03 SUM |
| 39 | REG_16_1_rd(16) | 2 | F0 07 02 0A A 01 SUM | 50 05 D[2] SUM |

Example (worked from the templates, not captured): writing 0x80 to an 8-bit register at address 0x10 in
block Reg_8_1 is cmd 28 = `F1 07 01 01 10 80 8A` (0x8A = low byte of the sum of the first 6 bytes); the ACK
is `50 03 53`. The dead `0x53` left after five CR1 reply templates is exactly that ACK checksum, so it looks
like someone once typed the checksum into the template.

CR1 register blocks (handle high byte): 0 NON, 1 SYSTEM (baud-rate switch via cmd 1), 2 Mentenance,
3 Save_Erase, 4 Sw Cont, 5 STATUS, 6 CONT_ID, 7 FACT_FREE, 8 COLOR, 9 UMT, 0x0A TDT, 0x0B SCAP1,
0x0C SCAP2, 0x0D Reg_8_1 (175), 0x0E Reg_8_2, 0x0F Reg_8_3 (180), 0x10 Reg_8_4, 0x11 Reg_8_5,
0x12 Reg_16_1. 682 registers in all, listed in the dump.

Other chassis, for comparison: type-1 files use `01 <page> A D[..]` to write and `09 <page> A` to read, ACK
`50` (`Enter Fact` = `81 01 10 7E 00 10 7E 7E 01`, reply `90 50`). For example G1/19N3P: `REG write(16)` =
`01 10 A D[4nib]`, `REG read (16)` = `09 10 A` -> `50 D[4nib]`.

## 6. Who calls Transact (0x40dab2)

Only three functions call it directly, and none passes a constant command id. They take a REG index
plus arg B and get the command ids out of the REG record. All three first **flush a pending write**: if
`this+0x438 & 1` is clear and the last write (cmd/argA/argB at this+0x428/0x42c/0x430) differs, it is
sent first. So writes with flags bit0 = 0 are deferred and merged per block, and flags bit0 = 1 sends at once.

| Caller | Proposed name | What it does |
|---|---|---|
| 0x40c1c0 | `CEcsDevice::WriteRegRaw(regIdx, argB, value, flags)` | Write command from REG +0x10..0x12. For mode-1 commands it reads the block first, then does a masked read-modify-write; a 16-bit group with mode 0 is written as two transactions (A, A+1, high byte first). Sends when flags&1. Updates pending-write state. |
| 0x40c637 | `CEcsDevice::ReadRegRaw(regIdx, argB, &value, flags)` | Read command from REG +0x13..0x15, cached: if the same cmd/argA/argB was just read (this+0x43c/0x440/0x444) and flags&1 is clear, uses the shadow buffer at this+0x328. Stores the raw value in REG +0x20; returns `(raw >> shift) & mask`. |
| 0x40ca8e | `CEcsDevice::ReadRegDirect(regIdx, argB, &value, flags)` | Uncached read using the second triplet REG +0x16..0x18. Its only caller is 0x40bc39, which nothing calls directly (maybe virtual or dead). |

The public, handle-based wrappers (2 retries each; switch the port to a 20 s timeout for group timeout-class 6;
show the monitor's NAK code for type 2):

| Wrapper | Proposed name | Callers |
|---|---|---|
| 0x40b8d0 | `CEcsDevice::ReadReg(handle, &value, flags)` | 29 functions (UI dialogs, procedure runner) |
| 0x40ba83 | `CEcsDevice::WriteReg(handle, value, flags)` | ~90 functions, incl. ~30 one-line thunks 0x40978b..0x409d51 that write 1 to handles from the chs+0x81c table (all NON on CR1, so no-ops there) |
| 0x40bc39 | `CEcsDevice::ReadRegDirectH(handle, &value, flags)` | none found |

Sample high-level users (handle offsets into the chs+0x12c table, names resolved for CR1):

| Function | Purpose (likely) |
|---|---|
| 0x40b074 | **Preset-timing download** with progress bar: WriteReg Erase_UMT=0; per preset, sets group arg B to the preset index and writes 5 values (handles at chs+0xe8); then N_FACT_PRE = count, Restore (type 2 only), NEXT_U_MODE = count, Service Save (`S_save ... 15s`). |
| 0x40f344 | Reads NEXT_U_MODE into 0x460550, then reads the chs+0xe8 registers per preset (preset-timing upload). |
| 0x44459e | Reads ETI upper 16 / lower 16 (elapsed-time indicator, i.e. hours counter). |

## 7. Proposed NAMES

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x40e740 | `CEcsPort::LoadCommands(CFile*)` | sure | Reads header, count -> +0x214, count x 0x98 into `*(this+8)` |
| 0x40e833 | `CEcsPort::SaveCommands(CFile*)` | sure | Mirror of the above, writes `====FOR=` tags |
| 0x40e94a | `CEcsPort::SetCommand(id, entry by value)` | sure | Copies 0x26 dwords into slot id; no callers found |
| 0x40e9a5 | `CEcsPort::SetCommandCount(n)` | sure | Writes +0x214 |
| 0x40e9be | `CEcsPort::GetCommandCount()` | sure | Reads +0x214 |
| 0x40da06 | `CEcsPort::CEcsPort()` (default ctor) | likely | Same as 0x40d96f without opening the port |
| 0x40bfae | `CEcsDevice::CEcsDevice()` | likely | Calls 0x40da06, vtable 0x45069c, callocs GRP/R_B/REG/(4000x0x24) tables. Class name is a guess |
| 0x40b895 | ctor of a class derived from CEcsDevice (vtable 0x450698) | likely | Calls 0x40bfae only |
| 0x40d098 | `CEcsDevice::LoadTables(CFile*)` | sure | FOR + GRP/R_B/REG reads |
| 0x40d29c | `CEcsDevice::SaveTables(CFile*)` | sure | Writes `GRP=`, `R_B=`, `REG=` |
| 0x40d612 | `CEcsDevice::LoadFile(CString path)` | sure | CFile::Open 0x40 + LoadTables |
| 0x40d4f9 | `CEcsDevice::SaveFile(CString)` | likely | CFile::Open 0x1021 + SaveTables; path from this+0x858; no callers |
| 0x40bdf1 | `CEcsDevice::LoadFile` thunk | likely | Forwards to 0x40d612; no callers |
| 0x40d017 | `CEcsDevice::BuildBlockIndex()` | sure | Prefix sums of R_B counts into +0x458 |
| 0x40d07e | `CEcsDevice::GetBlockStart(block)` | sure | Returns +0x458[block] |
| 0x40cdb5 | `CEcsDevice::GetReg(out, idx)` | sure | Copies 0x24 bytes from +0x448 |
| 0x40cd89 | `CEcsDevice::SetReg(idx, rec by value)` | sure | Writes 0x24 bytes |
| 0x40ce2e | `CEcsDevice::GetGroup(out, idx)` | sure | Copies 0x20 bytes from +0x44c |
| 0x40ce02 | `CEcsDevice::SetGroup(idx, rec by value)` | sure | Writes 0x20 bytes |
| 0x40cecc | `CEcsDevice::GetBlock(idx)` | sure | Returns +0x450 + idx*0x10 |
| 0x40cfa9 | `CEcsDevice::GetGroupCount()` | sure | +0x21c |
| 0x40cfd6 | `CEcsDevice::GetBlockCount()` | sure | +0x220 |
| 0x40d792 | `CEcsDevice::<something>ByHandle(handle)` | guess | handle -> REG index -> 0x40cde4 (not read); called after every WriteReg in 0x40b074 |
| 0x40c1c0 | `CEcsDevice::WriteRegRaw` | likely | see section 6 |
| 0x40c637 | `CEcsDevice::ReadRegRaw` | likely | see section 6 |
| 0x40ca8e | `CEcsDevice::ReadRegDirect` | likely | see section 6 |
| 0x40ba83 | `CEcsDevice::WriteReg(handle, value, flags)` | likely | handle decode, retries, 20 s timeout for class 6 |
| 0x40b8d0 | `CEcsDevice::ReadReg(handle, &value, flags)` | likely | same pattern, read side |
| 0x40bc39 | `CEcsDevice::ReadRegDirectH(handle, &value, flags)` | likely | wraps 0x40ca8e |
| 0x44559e | `CWINDASDoc::LoadModelFiles(CString mdl)` | likely | mdl -> chs -> std -> bus/ec2 chain with "No ... Files" boxes |
| 0x43fc13 | `CStdFile::LoadFile(CString)` | likely | Opens .std; 0x43fcce does the reading (not traced) |
| 0x404e68 | `CChsFile::LoadFile(CString)` | likely | Opens .chs; 0x404f1f reads |
| 0x43d9a0 | `SetChassisDataGlobals(chs)` | likely | Sets 0x460674 = chs data and the handle-table pointers 0x46066c/0x460668/0x460664/0x460670 |
| 0x40b074 | `DownloadPresetTimings` | guess | see section 6 |
| 0x45f930 | `g_EcsType` | sure | (already known) |
| 0x460690 | `g_pEcsDevice` | likely | `this` for every ReadReg/WriteReg call |

## 8. Open questions

- GRP +0x10 and flag bits other than 0x04 (0x80/0x40/0x02): meanings are guesses.
- REG +0x18 vs +0x15 in ReadRegDirect (which byte is high) - only matters if 0x40bc39 is ever reached.
- The chs loader (0x404f1f) and the chs+0xe8 / chs+0x12c / chs+0x81c handle tables deserve their own
  pass; that is where the code's "well-known registers" (contrast, brightness, save, ETI) are defined.
- Which model record field sets `g_EcsType` for CR1 models; the data file says type 2.
