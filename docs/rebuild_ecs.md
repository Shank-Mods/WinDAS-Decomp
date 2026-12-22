# Rebuild notes: ECS protocol stack (`src/core/ecs`)

Clean C++17 rebuild of the monitor protocol layer: CSerialPort -> CEcsPort -> CEcsBus -> CEcsMonitor.
The ground truth is `decomp/raw` and the disassembly of `windas.exe.bak`. Every function carries a
`// Original: 0x... Name` line. Build and test: `mingw32-make test-ecs` (25 tests, 0 failed checks,
no warnings).

## Files

| File | Contents |
|---|---|
| `src/core/ecs/serial_port.h/.cpp` | `CSerialPort` over `ITransport`; `Win32SerialTransport` (`#ifdef _WIN32`, never used by tests) |
| `src/core/ecs/ecs_port.h/.cpp` | `EcsCommand`, `CEcsPort` (command table, Transact, packet send/receive, log), `EcsCheckReply1/2`, global ECS type and logging functions |
| `src/core/ecs/ecs_bus.h/.cpp` | `EcsReg`/`EcsGroup`/`EcsBlock`, `CEcsBus` (GRP/R_B/REG tables, ReadReg/WriteReg and the raw/direct variants, implements `IRegisterIO`), `CEcsMonitor` |
| `tests/ecs/fake_transport.h` | Records written bytes (split per packet at each Purge), replays scripted replies, records Configure calls |
| `tests/ecs/test_ecs.cpp` | The tests |
| `tests/ecs/gen_expected.py` | Independent Python expansion of templates (uses `tools/ecs_cmds.py` to parse) -> `expected_packets.inc` |
| `tests/ecs/expected_packets.inc` | Generated: 20 cases (11 CR1, 9 G1) with send bytes, reply bytes, reply data |

## Design points

- **Transport.** `CSerialPort(ITransport*)` replaces the original's COM handle. The transport isn't owned.
  `Win32SerialTransport(portNo)` makes the same Win32 calls as the original: `CreateFileA("COM%d",
  GENERIC_READ|GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL)`; `GetCommState`/`SetCommState`
  (baud, byte size, parity, stop bits only); `SetCommTimeouts` with ReadInterval = ReadTotalConstant = t,
  both multipliers `2*(10000/baud)+2`, WriteTotalConstant = t/100; `PurgeComm(TXABORT|RXABORT)`;
  one-byte `ReadFile`/`WriteFile` (fails unless exactly 1 byte moved).
- **Global state** as in the original: `g_ecsType` (0x45f930, initial 0, which behaves like ECS2
  everywhere because every test is `== 1`), `gEcsLoggingOn` (0x45f918) and the log file. These are
  reached only through `EcsSetType/EcsGetType/EcsIsLogging/EcsSetLogging/EcsOpenLog/EcsCloseLog`.
- **Rebuild-only hooks:** `EcsSetMessageBoxHandler` replaces `AfxMessageBox` (texts are the original
  bytes; one is Shift-JIS). `EcsSetLogCapture` sends the byte log to a string (for tests) in place of
  `ecs.log`/`ecs2.log`. `LastErrorCode/LastErrorCommand`, `SendBuffer/RecvBuffer`, `DataBuffer/ShadowBuffer`
  are read-only views.
- **Tables** keep the original capacities (64 commands, 4000 REG, 100 GRP, 256 R_B, blockStart[256])
  as fixed member arrays. Indices past the loaded count but inside the capacity see zero records, as with
  the original calloc'd memory. REG/GRP/R_B records are kept as raw bytes. Every byte field is used as a
  *signed* char, as the original does (`movsx`).
- **Class naming.** NAMES.md still lists some members under `CEcsDevice::` (LoadTables, SetReg,
  GetBlock, ReadRegDirectH ...). The ctor at 0x40bfae has the same vtable as CEcsBus (0x45069c), so it's
  CEcsBus's default ctor. All of these live in `CEcsBus` here.
- **Byte log format** (sure): each byte is 2 lowercase hex digits plus `,`. A sent packet ends with
  `=> `, a received packet with CRLF. Example: `f1,07,01,01,10,80,8a,=> 50,03,53,\r\n`. A read that times
  out logs the stale buffer byte at that position and no CRLF.

## Function -> original address

| Rebuild | Original | Notes |
|---|---|---|
| `CSerialPort::CSerialPort(ITransport*)` / `Win32SerialTransport::Win32SerialTransport(int)` | 0x4052f7 | "COM%d" (0x459508) |
| `CSerialPort::CSerialPort()` | 0x4052e0 | default |
| `CSerialPort::~CSerialPort` / `Win32SerialTransport::~` | 0x405388 `Close` | destructor body (vtable reset + CloseHandle) |
| `Configure` | 0x4053a9 | |
| `ReadByte` | 0x405458 | |
| `WriteByte` | 0x405499 | |
| `Purge` | 0x4054da | |
| `CEcsPort::CEcsPort(ITransport*)` | 0x40d96f | Configure(9600,8,0,0,3000), EcsSetLogging(0) |
| `CEcsPort::CEcsPort()` | 0x40da06 | |
| `CEcsPort::~CEcsPort` | 0x40da48 | closes the log if on |
| `CEcsPort::Transact` | 0x40dab2 | both template expanders |
| `EcsCheckReply1` | 0x40e080 | |
| `EcsCheckReply2` | 0x40e1d0 | |
| `CEcsPort::SendPacket` | 0x40e3c5 | |
| `CEcsPort::RecvPacket` | 0x40e3ea | |
| `CEcsPort::SendPacketRaw` | 0x40e52d | |
| `CEcsPort::ShortPacketGet` | 0x40e673 | unused debug path |
| `CEcsPort::ReportError` | 0x40e721 | stores code (+0xc) and command (+0x10) |
| `CEcsPort::LoadCommands` | 0x40e740 | |
| `CEcsPort::SetCommand` | 0x40e94a | |
| `CEcsPort::GetCommand` | 0x40e976 | |
| `CEcsPort::SetCommandCount` / `GetCommandCount` | 0x40e9a5 / 0x40e9be | |
| `EcsIsLogging` / `EcsSetLogging` / `EcsOpenLog` / `EcsCloseLog` | 0x40e9d2 / 0x40e9e2 / 0x40e9f7 / 0x40ea8d | |
| `EcsSetType` / `EcsGetType` | 0x40eaac / 0x40eac1 | |
| `CEcsBus::CEcsBus(ITransport*)` | 0x40bea0 | calls ClearCache |
| `CEcsBus::CEcsBus()` | 0x40bfae (NAMES: `CEcsDevice::CEcsDevice`) | no ClearCache in original |
| `CEcsBus::~CEcsBus` | 0x40c0aa | |
| `CEcsBus::ClearCache` | 0x40c14d | |
| `CEcsBus::ReadReg` | 0x40b8d0 | IRegisterIO |
| `CEcsBus::WriteReg` | 0x40ba83 | IRegisterIO |
| `CEcsBus::ReadRegDirectH` | 0x40bc39 | no callers found |
| `CEcsBus::WriteRegRaw` | 0x40c1c0 | |
| `CEcsBus::ReadRegRaw` | 0x40c637 | |
| `CEcsBus::ReadRegDirect` | 0x40ca8e | |
| `CEcsBus::SetReg` / `GetReg` / `GetRegPtr` | 0x40cd89 / 0x40cdb5 / 0x40cde4 | `GetRegPtr`: name is ours |
| `CEcsBus::SetGroup` / `GetGroup` | 0x40ce02 / 0x40ce2e | |
| `CEcsBus::GetBlock` | 0x40cecc | |
| `CEcsBus::SetRegCount` / `GetRegCount` | 0x40cf63 / 0x40cf7c | names are ours |
| `CEcsBus::SetGroupCount` / `GetGroupCount` | 0x40cf90 / 0x40cfa9 | setter name is ours |
| `CEcsBus::SetBlockCount` / `GetBlockCount` | 0x40cfbd / 0x40cfd6 | setter name is ours |
| `CEcsBus::BuildBlockIndex` | 0x40d017 | |
| `CEcsBus::GetBlockStart` | 0x40d07e | |
| `CEcsBus::LoadTables` | 0x40d098 | |
| `CEcsBus::LoadFile` | 0x40d612 | |
| `CEcsBus::ClampToRange` | 0x40d6cd | name is ours |
| `CEcsBus::GetRegName` | 0x40d792 | returns the record pointer (the name is its first field) |
| `CEcsBus::GetRegNameByBlock` | 0x40d7db | name is ours |
| `CEcsBus::GetRegMax` / `GetRegMin` | 0x40d816 / 0x40d884 | names are ours |
| `CEcsMonitor::CEcsMonitor(ITransport*)` / `()` / `~` | 0x40b870 / 0x40b895 / 0x40b8b4 | |
| `CEcsBus::FlushPendingWrite` | inlined at the top of 0x40c1c0 / 0x40c637 / 0x40ca8e | helper of ours |

Not rebuilt, on purpose: `SaveCommands` 0x40e833, `SaveTables` 0x40d29c, `SaveFile` 0x40d4f9 and its
thunk 0x40bd93/0x40d4a5 (no callers); the `CEcsDevice::LoadFile` thunk 0x40bdf1 (no callers); the
accessors for the unused fourth table at +0x454 (0x40ceea, 0x40cf16, 0x40cf45, 0x40cfea, 0x40d003) and
the R_B record set/get copies 0x40ce5d/0x40ce92. The `Monitor*` helpers (0x43dab2.., e.g.
MonitorPowerOn) aren't pure protocol: they read register handles from the loaded `.chs` tables
(`DAT_0046066c` ...), so they belong with the chassis data.

## How the register layer works (summary of the decompiled behaviour)

- `ReadReg/WriteReg(handle, value, flags)`: handle -> REG index. Group 0 is a no-op (returns 1; a read
  gives 0). Group timeout class 6 switches the port to 20000 ms. Up to 2 attempts of the raw call. For
  `g_ecsType == 2`, a failure shows "ECS2 ERROR Code :%02X" with `(short)(code-0x20001000)`, so a NAK
  shows its code and other errors show e.g. `FFFFF002`. WriteReg skips the box for 0x20000001. Both
  always end with Configure(9600, 8, 0, 0, 3000), so every non-no-op call reconfigures the port.
- **Deferred writes:** a write with flags bit 0 clear is only staged in the data buffer (+0x228). It is
  sent when the next Read/Write*Raw uses a different write triple (cmd, argA, argB). That is how several
  fields of a block are merged into one block write.
- **Read cache:** a read with flags bit 0 clear that repeats the last read triple is answered from the
  shadow buffer (+0x328). Otherwise the reply lands in +0x228 (the write buffer too) and is copied to
  +0x328.
- **Block (mode 1) writes** read the block first, then write it back with only this register changed.
  **Masked registers** (mask not 0/0xFFFF) are read-modify-write of `mask << shift` on the cached raw
  value. **16-bit groups** (flag 0x04): high byte first. With a mode-0 (byte) command they become two
  transactions, at A (high) and A+1 (low).

## UNSURE

1. `ReadRegRaw` writes its `flags` into the pending-write flags (+0x438), confirmed in the disassembly
   at 0x40ca79. After a flags-0 read, the last *write* counts as unsent again. The next operation on
   another write triple re-sends it with the data buffer, which by then holds the read's reply data.
   That means writing a wrong value to a real register. Reproduced as decompiled, with a test
   (`pending_write_reflush_after_flags0_read`). The original avoids it in practice: every bulk loop that
   uses flags 0 (SaveFromMonitor, LoadToMonitor, MpuWriteDefaults ...) calls `ClearCache` first. Any new
   caller must do the same.
2. `ReadRegDirect` decides whether to transact by comparing with the pending *write* triple, not the
   last read. It also reads 16-bit values with a byte command as A = low, A+1 = high, the opposite of
   Write/ReadRegRaw. Kept. It's only reachable through `ReadRegDirectH`, which has no callers.
3. `ReadRegRaw`/`ReadRegDirect` pass an uninitialised 256-byte stack buffer as send data. Read templates
   have no data tokens, so it is never sent. We pass zeros (this is also a DEVIATION).
4. `EcsOpenLog` while already open: MFC would assert. We close and reopen (truncate).
5. Configure with baud 0 divides by zero, in the original too. All callers pass 9600.
6. GRP +0x10 ("arg B source") and flag bits other than 0x04: meanings unknown. Only 0x04 is used here.

## DEVIATION (bounds guards; same behaviour for valid input)

- Command ids outside 0..63 (from signed REG bytes >= 0x80): Transact returns 0x20000001 without
  sending, and GetCommand returns a zero entry. The original reads outside the table.
- Transact: a template with no end token within the 38-dword entry, a packet over 0x100 bytes, or a data
  index past 0x100 returns 0x20000001 without sending. The original overflows into the receive buffer.
- EcsCheckReply1/2: running off the template or past the 0x100-byte reply/out buffers returns
  0x20000002. EcsCheckReply1 has no token limit in the original.
- WriteRegRaw's reply buffer is 0x100 bytes. In the original it is 32, followed directly by a local.
- LoadCommands/LoadTables: records past 64/100/256/4000 are read (so later sections stay aligned) but
  dropped. The original overflows the heap. BuildBlockIndex stops at 256.
- Table accessors (GetReg/SetReg/GetGroup/GetBlock/GetBlockStart) check their index. Out of range gives
  a zero record, which makes a group-0 no-op.
- Register buffer offsets (signed char + 1) are bounds-checked. Bad reads give 0, bad writes are dropped.
- Uninitialised fields are zero-initialised: the default ctors' handle, +0xc/+0x10, the buffers and
  blockStart[1..]. The default CEcsBus ctor also gets the ClearCache values (the original doesn't call
  ClearCache there).
- ReportError keeps a copy of the command. The original stores a pointer to Transact's stack copy,
  which dangles. Nothing reads it.
- ReadRegDirect's result starts at 1. In the original it is uninitialised on one path (pending write
  triple == read-2 triple).
- Log write after a failed EcsOpenLog is dropped. The original would throw a CFileException.
- CSerialPort with no transport: every I/O call returns 0.

## ORIGINAL BUG (reproduced)

- **WriteRegRaw sends even after a failed read-back** (error path). With flags bit 0 set, the final
  Transact isn't gated on the earlier result. So if the block read (mode 1), the masked read, or the
  high-byte write of a 16-bit byte-command write fails, the write still goes out with whatever is in the
  data buffer. For a block that is stale data. If that final send succeeds, WriteRegRaw returns 1, so
  the failure is hidden and WriteReg doesn't retry. **Open question for the owner:** keep this (wire-identical) or gate it (safer)?
- ReadRegDirectH's group update is a dead store. It writes arg B into a local copy of the group and
  never calls SetGroup. Kept as a no-op.
- EcsCheckReply1, odd data count in a reply template: the tail byte is copied but not consumed, so the
  next literal is compared with the data byte. No shipped reply template has an odd count.
- Type-1 send: an argA/argB of 0xFF, or a whole odd data byte of 0xFF, ends the packet early in
  SendPacketRaw (0xFF is the terminator). Not reached by shipped data.
- Faithful oddities (not bugs as such): Transact type 2 formats "ECS2 ERROR Code" into a string it
  never shows. ReadRegRaw shows a Shift-JIS "case not considered" box for 16-bit values read with a
  byte command. SendPacketRaw with length byte 0 sends all 0x100 bytes.

## Test coverage (`tests/ecs/test_ecs.cpp`, 25 tests)

- Loading: CR1.ec2 (40 commands, 17 GRP, 19 R_B, 682 REG) and G1.bus (43/42/14/469). Every command name
  and mode is compared with `docs/dump_cr1_cmds.txt` / `dump_g1_cmds.txt`. Spot checks: block starts,
  register names by handle, REG fields, group max/min/flags/timeout class, ClampToRange. Missing file
  returns 0. The ctor configures 9600 8N1 3000 ms.
- Packets: 20 Transact cases (CR1: cmds 1, 3, 13, 15, 17, 21, 28, 36, 37, 38, 39; G1: 1, 2, 3, 4, 5, 13,
  17, 26, 42). The exact send bytes and the decoded reply data are compared with
  `tests/ecs/gen_expected.py`, which is independent of the C++. Also covered: cmd 0 sends nothing, and
  ECS2 sending stops at the length byte.
- Replies: good replies; bad checksum (0x20000002 plus ReportError); 0x60 NAK -> 0x20001000+code
  (Transact and EcsCheckReply2 directly); literal mismatch ("Format FIX data is missing!" box); no reply
  or partial reply -> Transact 0x20000001 and RecvPacket 0x20000003; write failure; type-1 mismatches.
- Log text for ECS2 and ECS, including the timeout case.
- Registers: CR1 CONTRAST write/read and the cached re-read; group-0 no-op; 16-bit word mode (Reg_16_1,
  cmd 38/39); block read-modify-write of UMT_H Fre (mask 0x7FF); deferred write merged into the block,
  then flushed by the next op; masked bit field (Key on/off, shift 1); 16-bit value through a byte command
  (group patched for the test: two packets plus the box); timeout class 6 (BCM: 20000 then 3000 ms);
  retries plus error boxes (NAK, checksum, no reply, Read vs Write difference); G1 CONTRAST nibble
  write/read; ReadRegDirectH; the re-flush quirk and how ClearCache prevents it.

Regenerate the expected packets with `python -I tests/ecs/gen_expected.py` (from the repo root).

## Suggested change to common/ (not made)

None needed. `IRegisterIO`'s `int&`/`int` signatures carry the original's `uint*`/`int` values unchanged.

## Session 5 wave 2

Supersedes the "Not rebuilt, on purpose" paragraph above: every remaining ECS function is now rebuilt.
`mingw32-make test-ecs`: 29 tests, 0 failed checks, no warnings.

| Rebuild | Original | Notes |
|---|---|---|
| `EcsFileWriter` | (stand-in for CFile::Write) | appends to a `Bytes` buffer |
| `CEcsPort::SaveCommands` | 0x40e833 | "====", "FOR=" (0x459afc / 0x459af4), count, "====", count x 0x98 bytes; both ECS-type branches identical |
| `CEcsBus::SaveTables` | 0x40d29c (`CEcsDevice::`) | FOR, then GRP=/R_B=/REG= sections (0x459a4c "====", 0x459a54/5c/64 tags) |
| `CEcsBus::SaveFile(name)` | 0x40d4f9 (`CEcsDevice::`) | path = m_path + "\\" (0x459a6c) + name (objdump 0x40d536..0x40d567: Ghidra lost the args); `CFile::Open(0x1021)`; returns the Open result |
| `CEcsBus::SetFileName` / `CEcsMonitor::SetFileName` | 0x40d4a5 / 0x40bd93 | sets +0x858 (the directory SaveFile uses) |
| `CEcsMonitor::LoadFile` | 0x40bdf1 (`CEcsDevice::LoadFile`) | thunk to CEcsBus::LoadFile 0x40d612 |
| `CEcsMonitor::GetRegPtr` / `GetRegCount` | 0x40bd7a / 0x40be5b | thunks to 0x40cde4 / 0x40cf7c |
| `CEcsBus::SetBlock` / `GetBlockRec` | 0x40ce5d / 0x40ce92 | R_B record set/copy-out |
| `CEcsBus::SetAux` / `GetAux` / `GetAuxPtr` | 0x40ceea / 0x40cf16 / 0x40cf45 | the unused fourth table (+0x454, 0x100 x 0x24); purpose unknown |
| `CEcsBus::SetRegCount` / `SetGroupCount` / `SetBlockCount` / `SetAuxCount` / `GetAuxCount` | 0x40cf63 / 0x40cf90 / 0x40cfbd / 0x40cfea / 0x40d003 | each now has its own tag line (the old combined line only counted the first address) |
| `~CEcsBus` / `~CEcsMonitor` (scalar deleting) | 0x40d900 / 0x40be70 | compiler-generated vtable slot 0 |

Class placement: the four 0x40bdxx/0x40be5b functions sit in CEcsMonitor's address range (with its ctors)
and are one-line forwards, so they are CEcsMonitor members that call the CEcsBus method (CEcsBus cannot
have a second `LoadFile(path)` with the same signature). Everything with a body is in CEcsBus.

None of the save functions has a caller in windas.exe (DasEdit-era leftovers). Test
`save_tables_round_trip_all_24_command_files`: all 24 shipped command files (11 .ec2, 13 .bus) are
loaded and saved, and the bytes are identical to the originals. `save_file_writes_dir_backslash_name`
checks SaveFile through a real file and the failure path (directory missing -> 0).

New DEVIATIONs (bounds only): SaveCommands/SaveTables write zero records for counts above the table
capacities (the original reads past them); SetBlock/SetAux ignore and GetBlockRec/GetAux/GetAuxPtr return
zeros for indices out of range. UNSURE: a failed CFile::Write throws in the original; SaveFile still returns 1.

Layouts: `layouts/ecs.h` (CSerialPort 0x8, L_EcsCommand 0x98, CEcsPort 0x218, GRP/R_B/REG records,
CEcsBus 0x85c from `operator new(0x85c)` in CWINDASDoc 0x444d08/0x445308, CEcsMonitor, section header).
Each ECS vtable has one slot (the scalar deleting destructor): CSerialPort 0x44f6c4 -> 0x405500,
CEcsPort 0x4506a0 -> 0x40eae0, CEcsBus 0x45069c -> 0x40d900, CEcsMonitor 0x450698 -> 0x40be70.
Not rebuilt (no logic): `EcsFormat_EmptyStub` 0x40e928 (empty, no callers) and the CRT static
init/atexit thunks of g_ecsLogFile (0x40d930..0x40d960).

## Wave 3 leftovers (2026-12-17)

Rebuilt (9 tags, `tests/ecs/test_ecs_wave3.cpp`, 3 tests):
- **0x40e928 `EcsFormat_EmptyStub`** is not empty: it is a `__thiscall` CEcsPort member with two by-value
  pointer parameters (`ret 8`) that stores `this+0x14` and `this+0x114` into those parameters. Proposed
  name **`CEcsPort::GetBuffers(BYTE* send, BYTE* recv)`** (likely). ORIGINAL BUG: the caller never gets the
  addresses, so it has no effect; no callers. Rebuilt as a no-op member.
- **g_ecsLogFile** static CFile (0x45f920): $E1 0x40d930, $E2 0x40d93f, $E3 0x40d94e, $E4 0x40d960. The
  log FILE* now sits in a small `EcsLogFile` struct in ecs_port.cpp whose ctor/dtor carry the $E2/$E4 tags.
  MFC's ~CFile closes only if m_bCloseOnDelete is set, which neither CFile() nor CFile::Open sets, so the
  destructor does not close a log that is still open at exit (same as the original; every write is flushed).
- **g_ecsPortNames** CString[10] at 0x45f810 ($E1..$E4 0x405e07/0x405e16/0x405eb1/0x405ec3): new
  `ecs_names.h/.cpp` (`EcsPortNameTable`: "NON", "COM1".."COM5", "END", 3 x ""). Defined in ConfigDlg.cpp in
  the original; CConfigDlg (dlgdata) still has its own copy.

## Wave 3 safety (2026-12-17): strict-writes switch for review finding S1

`docs/review_safety.md` S1: WriteRegRaw 0x40c1c0 sends the final write even when the read-back before it
failed (NAK, bad checksum, timeout), so it writes stale data (possibly from another block), corrupt data, or
a whole byte for a masked bit field, and reports success if that write is ACKed.

**Switch.** `CEcsBus::SetStrictWrites(bool)` / `GetStrictWrites()` (rebuild-only, `ecs_bus.h`), default
from `constexpr bool kEcsStrictWritesDefault = false;` (top of `src/core/ecs/ecs_bus.h`). The member
`m_strictWrites` is not part of the original 0x85c layout (layouts/ecs.h is unchanged on purpose).

- **OFF (default):** the original path, unchanged and still tagged `ORIGINAL BUG` in WriteRegRaw. Wire
  identical to windas.exe; every existing golden and the review tests are unchanged.
- **ON:** in WriteRegRaw, if `result != 1` before the final send (block read-back failed, masked
  read-modify-write read failed, or the high-byte transaction of a 16-bit value through a byte command
  failed), nothing more is sent for this write and that error code is returned (`DEVIATION (SAFETY
  SWITCH)` comment). It also sets `m_flags = 0xFFFFFFFF` (as the original does on failure) and drops the
  read cache (last-read triple = -1), because the shadow buffer then holds the failed reply plus the unsent
  value; a later cached read goes to the monitor instead. WriteReg's 2-try loop and its error box are
  unchanged, so a failed write now costs two reads, no writes, and returns e.g. 0x20001005 / 0x20000002 /
  0x20000001. Success paths are byte-identical to OFF.

**How to turn it on** (owner decision pending):
1. One bus, at run time: call `SetStrictWrites(true)` on the `CEcsMonitor` right after it is created
   (in the app that is where `g_app.pEcs` / the document creates its `CEcsMonitor`; that code is outside
   ecs and was not changed).
2. Every bus: change `kEcsStrictWritesDefault` to `true` in `src/core/ecs/ecs_bus.h` and rebuild. Then the
   golden traces that contain failed read-backs no longer match the original by design, and the
   characterisation tests in `tests/review` fail (flip them as their header says).

**S3/S4 (task 2).** No special-block load/save code is in ecs: the selector save/restore (S3) and the
`=err=` handling (S4) are in `src/core/dlgdata/data_dlgs.cpp`, which was not touched (another agent is
working there). When they are gated later, the dlgdata code can read the same switch through
`bus.GetStrictWrites()` so there is one switch for all of them. The strict switch does not change S3 by
itself: there the failed call is a separate ReadReg, and the later restore WriteReg is a normal write.

**Tests.** `tests/ecs/test_ecs_strict.cpp` (8 tests): default is off; OFF trace of a mixed scenario
(success, NAK, bad checksum, masked NAK, timeout) identical between the default bus and an explicit
`SetStrictWrites(false)`, and still containing the stale COLOR-to-UMT write; ON success path identical to
OFF; ON after NAK / bad checksum / timeout on a block read-back and after a NAK on a masked read: only the
read packets are sent and the read's code is returned; ON drops the read cache. `mingw32-make test-ecs`:
40 tests, 0 failed checks, no warnings.

**Review area.** `tests/review/test_review_stale_write.cpp` is now built by the Makefile as area `review`
(`AREAS += review`, `AREA_DEPS_review := ecs`; `mingw32-make test-review`). Its include became
`"../ecs/fake_transport.h"` because the Makefile adds only `-Itests/common`. It builds without warnings and
its 4 tests pass with the default (OFF).
