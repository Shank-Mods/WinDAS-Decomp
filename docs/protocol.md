# WinDAS monitor protocol (draft, session 2; session 5 additions)

Source file name seen in a debug string: `EcsFormat.cpp`. Everything here is from windas.exe.bak.
Confidence notes are inline; anything not yet traced is marked UNSURE.
Session 5 additions are tagged with their source, e.g. **[S5: rebuild_ecs]** = docs/rebuild_ecs.md (the rebuild
agents checked these against decomp/raw and the disassembly, and the rebuilt code reproduces them under test).
Function names follow NAMES.md as of the session 5 consolidation (docs/consolidation_session5.md).

## Port
- 9600 baud, 8 data bits, no parity, 1 stop bit (`Configure(0x2580, 8, 0, 0, 3000)` at 0x40d96f). **sure**
- Timeouts: ReadInterval = ReadTotalConstant = 3000 ms; per-byte multipliers `2*(10000/baud)+2` = 4 ms;
  WriteTotalConstant = 30 ms. **sure**
- `PurgeComm(PURGE_TXABORT|PURGE_RXABORT)` before every packet sent. **sure**
- All I/O is one byte per `WriteFile`/`ReadFile` call. **sure** A call fails unless exactly 1 byte moved.
  **[S5: rebuild_ecs]**
- Open: `CreateFileA("COM%d", GENERIC_READ|GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL)`. `SetCommState`
  changes only baud, byte size, parity and stop bits of the current DCB. WriteTotalConstant = timeout/100
  (30 ms for 3000). **sure [S5: rebuild_ecs]**
- **Every non-no-op ReadReg/WriteReg ends with `Configure(9600, 8, 0, 0, 3000)`**, so the port is
  reconfigured after each register call. Registers in a group with timeout class 6 (CR1: BCM) switch the
  port to 20000 ms for that call. **sure [S5: rebuild_ecs]**
- UNSURE: CR1 command 1 "Mode Cg(FACT)" may switch the monitor's baud; WinDAS never changes its own.
  **[S5: rebuild_integ]**

## Two packet formats ("ECS type")
A global flag (0x45f930, setter 0x40eaac) picks the format:
- **Type 1, "ECS"** (log file `ecs.log`)
- **Type 2, "ECS2"** (log file `ecs2.log`)

The type comes from the model database `mdlsel.ins` (field +0x2c of each 0x80-byte record, "COM TYPE":
1=ECS, 2=ECS2, 3=IIC; no shipped model uses 3). Model selection (0x4244b8) sets it and saves it to the registry as
`WINDAS\ECS_TYPE`. The CWINDASDoc constructor (0x444d08) restores it at startup: any stored value other than 1
becomes 2. (Session 2 wrongly called 0x444d08 a second setter.)
**CR1 (G520 family) uses type 2, ECS2.** sure. See docs/notes_models.md.
`g_ecsType` starts at 0 and every test in the code is `== 1`, so an unset type behaves as ECS2 everywhere.
**sure [S5: rebuild_ecs]**

## Command templates
Each command is a 0x98-byte entry (38 dwords) in a 64-entry table at `this+8` (allocated in 0x40d96f).
- dwords 5.. : **send template**
- dwords 0x15.. : **reply template**
dwords 0–4 = command name (char[20]); dword 0x25 = transfer mode (likely 0 byte, 1 block, 2 word16).
The table is loaded by `CEcsPort::LoadCommands` (0x40e740) from `data/*.bus` (type 1) or `data/*.ec2` (type 2).
Command id = index in the file; id 0 is `NON`. CR1 = `CR1.ec2`, 40 commands. Full format and dump:
docs/notes_cmdtable.md, docs/dump_cr1_cmds.txt (parser: tools/ecs_cmds.py).
The byte[1] length question below is settled: the length byte is a literal in each type-2 template.

Template tokens (one dword each):
| Token | Meaning |
|---|---|
| `< 0x100` | literal byte |
| `0x1000` | caller argument A (one byte) |
| `0x4000` | caller argument B (one byte) |
| `0x2000 \| n` | n data units from the caller's buffer (see below) |
| `0xFF` | end of template (type 1) |
| `0x8000` | end of template (type 2) |

### Type 1 (ECS)
- **Send:** expand the template. Data is sent as **nibbles**: each data byte becomes two bytes, `hi>>4` then
  `lo&0xF`. If n is odd, the last unit is sent as a whole byte. A `0xFF` terminator is appended. **sure**
- **Receive:** read bytes until `0xFF`. **sure**
- **Check:** the reply must match the reply template's literal bytes. Nibble pairs are rebuilt as
  `b[i]*16 + (b[i+1]&0xF)`. A mismatch is error 0x20000002. No checksum. **sure**
- ORIGINAL BUG: an argument A/B of `0xFF`, or a whole (odd, last) data byte of `0xFF`, ends the packet early
  in `SendPacketRaw`, because 0xFF is the terminator. No shipped data reaches it. **[S5: rebuild_ecs]**
- ORIGINAL BUG: with an odd data count in a *reply* template, `EcsCheckReply1` copies the tail byte but does
  not consume it, so the next literal is compared with that data byte. No shipped reply template has an
  odd count. **[S5: rebuild_ecs]**

### Type 2 (ECS2)
- **Send:** expand the template. Data bytes are sent raw, followed by **one checksum byte = low 8 bits of the
  sum of every byte before it**. **sure**
- **Receive:** byte[1] of the reply is its total length, and reading stops after byte index `len-1`. **sure**
- **Check:** if reply byte 0 is `0x60` (`` ` ``), the monitor rejected the command and byte 2 is its
  error code (returned as `0x20001000 + code`). Otherwise the literals must match, data bytes are copied out,
  and the final byte must equal the 8-bit sum of the bytes before it. Mismatch is 0x20000002. **sure**
  The length byte is a literal in every shipped type-2 template (settled, see above); `SendPacketRaw`
  with a length byte of 0 would send all 0x100 bytes. **[S5: rebuild_ecs]**
- On a NAK, `ReadReg`/`WriteReg` show "ECS2 ERROR Code :%02X" with `(short)(code - 0x20001000)`, so other
  errors show as e.g. `FFFFF002`. WinDAS reads only bytes 0..2 of a NAK plus the length byte; the 4-byte
  form `60 04 code sum` that the fake monitors send is an assumption. **[S5: rebuild_ecs, rebuild_integ]**

## Error codes
| Code | Meaning |
|---|---|
| 1 | OK |
| 0x20000001 | send failed or no reply |
| 0x20000002 | reply didn't match the template, or bad checksum |
| 0x20000003 | read failed or timed out (raw receive) |
| 0x20001000+n | monitor rejected the command with code n (type 2 only) |

## Logging
When the flag at 0x45f918 is set (0x40e9f7 opens the log), every byte is written as hex followed by `,`.
A packet ends with `=> ` (send) or CRLF (receive). This log is a free test oracle: if the owner can turn it on
in the original, it records the exact bytes of a session.
Exact format **[S5: rebuild_ecs]**: two *lowercase* hex digits per byte, e.g.
`f1,07,01,01,10,80,8a,=> 50,03,53,\r\n`. A read that times out logs the stale buffer byte at that position
and no CRLF, so the WinDAS log equals the monitor-side log only in sessions without timeouts
**[S5: rebuild_integ]**. Golden traces of real sessions can be dropped into `tests/integ/golden/` as
`# mode: replay` files (procedure in rebuild_integ.md section 4).
**Switch:** Help > Version dialog. Right-click the hidden `SW1` and `SW2` statics; that reveals the `Deb` and
`Log` buttons. `Log` opens/closes the log. Exact screen positions are not known yet. See docs/notes_license_logging.md.

## Register layer **[S5: rebuild_ecs]**
`CEcsMonitor::ReadReg` 0x40b8d0 / `WriteReg` 0x40ba83 (handle = block<<8 | index -> REG record) over
`CEcsBus::ReadRegRaw` 0x40c637 / `WriteRegRaw` 0x40c1c0. (Earlier sessions called these
`CEcsBus::ReadItem/WriteItem`; NAMES.md now puts ReadReg/WriteReg in CEcsMonitor because their code sits in
CEcsMonitor's object file, see docs/consolidation_session5.md.) All **sure** unless marked:
- Group 0 is a no-op: returns 1, a read gives 0, nothing is sent.
- Up to **2 attempts** of the raw call. WriteReg shows no box for 0x20000001 (send failed / no reply).
- **Deferred writes:** a write with flags bit 0 clear is only staged in the data buffer (+0x228). It is sent
  when the next Read/Write*Raw uses a different (cmd, argA, argB) triple. This merges several fields of one
  block into one block write.
- **Read cache:** a read with flags bit 0 clear that repeats the last read triple is answered from the shadow
  buffer (+0x328) without a packet.
- **Block (mode 1) registers:** read the block, change this register, write the whole block back.
  **Masked registers** (mask not 0/0xFFFF): read-modify-write of `mask << shift` on the cached raw value.
- **16-bit groups** (flag 0x04): high byte first; with a byte (mode 0) command they become two transactions,
  at A (high) and A+1 (low). ReadRegRaw shows a Shift-JIS "case not considered" box for a 16-bit value read
  with a byte command.
- `ReadRegDirect` 0x40ca8e (reachable only through `CEcsMonitor::ReadRegDirectH` 0x40bc39, which has no
  callers) reads 16-bit values the other way round (A = low, A+1 = high) and compares with the pending
  *write* triple.
- UNSURE/hazard: `ReadRegRaw` copies its flags into the pending-write flags (+0x438, checked at 0x40ca79).
  After a flags-0 read the last write counts as unsent again, and the next operation on another write triple
  re-sends it with the data buffer, which by then holds the read's reply: **a wrong value written to a real
  register**. The original avoids it because every bulk loop that uses flags 0 (SaveFromMonitor,
  LoadToMonitor, MpuWriteDefaults ...) calls `CEcsBus::ClearCache` first. Any new caller must do the same.
- ORIGINAL BUG, **open owner question**: with flags bit 0 set, `WriteRegRaw`'s final Transact is not gated on
  the earlier read-back. If the block read (mode 1), the masked read, or the high-byte write of a 16-bit
  byte-command write fails, the write still goes out with whatever is in the data buffer (stale data for a
  block), and if that send succeeds WriteRegRaw returns 1, so WriteReg does not retry. Keep (wire-identical)
  or gate it (safer)?

## Procedure engine facts that change what goes on the wire **[S5: rebuild_prc]**
- **Procedure-open flag** `g_bProcOpen` 0x46058e (old name "gUnrelatedStateFlag", a misnomer): the
  CStepDlg ctor 0x42d584 sets it to 1 and the dtor 0x42dd67 to 0. While it is set,
  `CFactPresetDlg::OnInitDialog` 0x411b39 skips `MonitorEnterService`, and `CFactPresetDlg::OnOK` 0x413e63
  and `CFailureDlg::OnOK` 0x418ebe skip `MonitorExitService`: the procedure owns service mode. **sure**
- JOB_SERVICE_SAVE (step code 0x03) writes the Service Save register (CR1 0300) = 0, logged as
  `W 03:00 = 0`; User/Color/Audio Save are codes 0x04..0x06. **sure**
- ORIGINAL BUG: the CANCEL button calls OnOK and then falls through to RunSteps, so the current step runs
  once more after the dialog was asked to close (on the first screen of cr1_fin_* that re-runs a MESSAGE
  step: 4 status reads, no writes **[S5: rebuild_integ]**).
- ORIGINAL BUG: `PreTranslateMessage` K/C/J keys loop over all 5 button slots without a break, so a
  procedure that has the same button id twice presses all of them.
- ORIGINAL BUG: `SetInternalColor` from state (1,0,1) toggles the 2nd and 3rd registers, so the monitor
  ends at (1,1,0) while WinDAS records (1,0,0).
- `JobPolaritySweep` 0x437ea5 ends with `WriteReg(1, value)` (block 0, index 1) with the last read value.
  UNSURE what for.
- `CStepDlg::ResetSgCache` 0x435348 sets the last-sent SG values (0x460360..0x460366) to 0xFFFF when a
  procedure opens, so the first SG set is always sent. Waits: wait codes through `PrcWait` 0x435867; SG
  settle = chs+0x678 x 100 ms (`CChsData::WaitSgSettle` 0x405026).
- The four "close" paths (END / jump past END, CANCEL, Esc) are virtual calls to OnOK (slot 51). OnCancel
  0x435147 is empty: the close box and IDCANCEL do nothing while a procedure runs.

## What the shipped procedures write (simulated runs) **[S5: rebuild_integ]**
86 procedures (51 CR1 on model 3549 CPD-G520, 35 G1 on model 9186 P1110) were run end to end against the
simulated monitor (all register reads answer 0, so data-dependent branches take the all-zero path).
- No procedure reads or writes a register that is missing from its command file, and none touches handle
  0xCDCD.
- **Write before any confirmation** (automatic JOB_REG_WRITE steps before the first screen): cr1_etup and
  cr1_emax (TABLE_SW, Reg_8_1 59/93), cr1_ld* (CONTRAST 255, BRIGHTNESS 128, LCC_SW, Auto_Dega), cr1_max/
  mid/min families (UMT on/off = 0, some also LCC_SW), cr1_prime/cr1_19prime (TABLE_SW = 1), g1_ld*
  (CONTRAST, LCC_SW, FUNCTION_SW). Of the procedures the owner is likely to run (`*fin*`, `*tup*`, `*wb*`),
  **only cr1_etup writes before any confirmation**.
- Final setting (`*_fin_*`): one OK, then an automatic JOB_REG_WRITE of OEM/destination configuration plus
  Service Save. Running the wrong `_fin_<oem>` file sets that OEM's switches and clears failure logs and the
  aging timer.
- White balance: every write follows an OK, but each OK runs several automatic steps; cr1_wb writes **All
  Reset (0305) = 0** and BCM (0401) = 0, g1_wb Beam Current (0701) = 0. UNSURE what writing 0 to these
  command-type registers does on a real monitor.
- Not covered: register I/O inside CFactPresetDlg / CFailureDlg (JOB_FACTORY / JOB_FAIL_INFO), and paths
  that need non-zero read-backs.
- Per-procedure list: the "Safety check" table in docs/rebuild_integ.md and `build/prc_runs_summary.txt`.

## Not done yet
- Real captures from the owner's monitor (replay goldens), to confirm reply contents, NAK layout and timing.
- Timing between packets: callers of 0x40dab2 call `Sleep` a lot; the procedure waits are known, the
  dialog-level ones are not collected in one place.
- Meanings of GRP +0x10 ("arg B source") and group flag bits other than 0x04; the unused fourth table
  (+0x454). **[S5: rebuild_ecs]**
