# Safety review: rebuilt code paths that send bytes to a monitor

Date: 2026-12-17. This is an independent, adversarial review of `src/core` against the original's pseudo-C in
`decomp/raw`, with capstone disassembly of `original/windas/windas.exe.bak` where the pseudo-C was unclear.
I wrote no code under src/ and changed no existing tests. Two delegated sub-reviews covered
`src/core/prc/ProcedureRunner.cpp` and the preset/service/maintenance/MPU dialogs. I spot-checked their key
claims (for example the prc_hook +0x12 vs +0x16 claim, confirmed from 0x437ea5's stack layout).

**Note on the tree state:** files in `src/core/ecs`, `src/core/dlgdata` and `src/core/prc` were being changed
by another session while I reviewed (timestamps 03:08–03:23). After the 03:23 edits I re-checked the
wire functions in ecs_port.cpp: the changes only add code (static CFile ctor and a `GetBuffers` stub), and
Transact, SendPacketRaw, RecvPacket and the reply checks are unchanged. Line numbers below are from the tree
as of about 03:25.

Severity scale:
- **wire-difference**: the rebuild sends different bytes, registers or order than the original.
- **unsafe-original-behaviour**: the rebuild is faithful, but the behaviour is dangerous on a real monitor.
- **test-gap**: a risky path that no test covers.
- **nit**: everything else.

## Summary

There is no wire difference on any path that shipped CR1/G1 data can reach. The serious risks are
original behaviours that the rebuild reproduces on purpose. The worst one (S1) is now shown by tests.

| # | Severity | Where (original / rebuild) | One line |
|---|---|---|---|
| S1 | unsafe-original | 0x40c1c0 / ecs_bus.cpp:549 | A failed read-back still writes the block/byte with stale or corrupt data, and WriteReg returns **1** |
| S2 | unsafe-original | 0x43c6db / data_dlgs.cpp:311 | A failed read in a row block of Save writes nothing, so Load later writes values into the wrong registers |
| S3 | unsafe-original | 0x41acfc/0x41a735/0x41a1db, 0x43bd2f/0x43b8b5/0x43b43b / data_dlgs.cpp:907,955,1000,438,476,513 | The selector register is "restored" from a failed read |
| S4 | unsafe-original | 0x41b224 etc. / data_dlgs.cpp:813 | Special-block Load writes the previous value (rebuild: 0) for an `=err=` entry |
| S5 | unsafe-original | 0x434e11 / ProcedureRunner.cpp:1349-1365 | CANCEL runs the current step again (polarity sweep undone, jobs repeated) |
| S6 | unsafe-original | 0x437ea5 / ProcedureRunner.cpp:1268-1298 | The polarity sweep leaves group ArgB at the last mode and always writes handle 1 |
| S7 | unsafe-original | 0x43339f / ProcedureRunner.cpp:1135 | DCNV_RST `base + k` can carry into the next block |
| S8 | unsafe-original | 0x4273c7.. / mpu_viewer_dlgs.cpp:307,343,383; 0x4182a1 / fact_preset_simple_dlg.cpp:359 | Comm-error returns leave the selector changed / the monitor off; Simple preset never exits service or SG mode |
| T1 | test-gap | 0x437ea5 / integ/prc_hook.cpp:110 | Simulator sets group byte +0x12 instead of ArgB +0x16, so the polarity goldens are wrong |
| T2 | test-gap | build | `make test` does not build: dlgdata (maint_dlgs.cpp:196 ambiguous `ChsItem`) and integ (link errors) |
| T3 | test-gap | various | No tests for S1-S4 paths (S1 now in tests/review), SP2 MPU block, real MdlEnter/ExitSgMode, User/Audio save, OnHScroll |
| W1 | wire-difference (UNSURE, rebuild safer) | 0x4273c7/0x427843/0x427d6f / mpu_viewer_dlgs.cpp:301,339,379 | The original sscanf's an uninitialised buffer that could override the model value |
| W2 | wire-difference (UNSURE) | 0x418e56 / maint_dlgs.cpp:107 | ClearFailures loop counter is uninitialised in the original |
| W3 | wire-difference (rebuild safer) | 0x42f27d / ProcedureRunner.cpp:76,201 | SG toggle registers are uninitialised in the original; the rebuild uses -1 and skips them |
| N1..N8 | nit | see below | Bounds guards that refuse instead of sending; uninitialised locals made 0 |

## Findings in detail

### S1: stale write after a failed read-back (unsafe-original-behaviour). Original 0x40c1c0, rebuild src/core/ecs/ecs_bus.cpp:486-566 (send at :549-554)

This is the known bug, but it is worse than the rebuild notes say. The notes call it "error path only" and
say it sends "stale data for a block". In fact:

1. **Success is reported.** If the stale write is ACKed, `local_f0` becomes 1, WriteRegRaw returns 1, and
   WriteReg does not retry and shows no box. The caller (slider, procedure JOB_WRITE, Load, service list)
   logs success. The register never received its new value, and every other register in the block got the
   stale bytes.
2. **The stale data can come from a different block.** After a NAK (reply byte 0 = 0x60), EcsCheckReply2
   returns before copying any data. So `m_dataBuf` (+0x228) still holds the previous operation's data,
   for example the 13-byte COLOR block, and that data is written to the UMT block.
3. **A bad checksum writes corrupt data.** EcsCheckReply2 copies every data byte to `m_dataBuf` before it
   checks the checksum. A one-bit line error in the read-back therefore gets written back to the monitor.
4. **Masked byte fields overwrite the whole byte.** For mode-0 masked registers, the merge is skipped and
   `m_dataBuf[woff]` is not set, so the whole byte at the address gets the leftover value. Example: CR1
   0x9F holds Key on/off (bit 1) and Aging on/off (bit 0); 0x9C holds Auto_Dega, Stat_cv and Dyna_cv.
5. **A rejected stale write is sent twice.** WriteReg's 2-try loop repeats read + stale write.

Evidence (original 0x40c1c0):
```c
  if (local_c == 1) { local_f0 = ReadRegRaw(this,param_1,param_2,&local_a4,param_4); }
  if (local_f0 == 1) { ...merge... }
  ...
  if (local_f0 == 1) { this[local_f4 + 0x228] = SUB41(param_3,0); }
  this[local_8 + 0x328] = SUB41(param_3,0);
  if ((param_4 & 1) != 0) {                       // not gated on local_f0
    local_f0 = CEcsPort::Transact(this,local_d8,(char)local_d7,(char)param_2,this + 0x228,local_c4);
  }
  if (local_f0 == 1) { ...pending state...; }     // success if the stale write was ACKed
```
and EcsCheckReply2 0x40e1d0: `if (*param_2 == '`') { return code; }` comes before any copy. The data copy
loop runs before `if ((ushort)(byte)param_2[local_1c] != (local_14 & 0xff)) local_28 = 0x20000002;`.

The rebuild (ecs_bus.cpp:545-554) reproduces this exactly. The mask path at :513-518 also merges from a
failed read (faithful).

**Shown by** `tests/review/test_review_stale_write.cpp`, 4 tests, all passing (they describe how the code
behaves today). Build command:
```
PATH=$HOME/tools/mingw64/bin:$PATH g++ -std=c++17 -O1 -g -Isrc/core -Itests/common -Itests/ecs \
  -o build/test_review.exe src/core/common/types.cpp tests/common/minitest_main.cpp \
  src/core/ecs/ecs_bus.cpp src/core/ecs/ecs_port.cpp src/core/ecs/serial_port.cpp \
  tests/review/test_review_stale_write.cpp && ./build/test_review.exe
```
- `review_block_write_after_nak_sends_other_blocks_data`: COLOR bytes C1..C4 are sent to UMT
  (F1 0A 15 61 00 C1 C2 C3 C4 +sum), and WriteReg returns 1.
- `review_block_write_after_bad_checksum_sends_corrupt_data`.
- `review_masked_write_after_nak_overwrites_whole_byte`: the CONTRAST value 0x40 is written to 0x9F.
- `review_retry_sends_stale_write_twice`.

**Suggested fix (deviation, owner decision already pending in PROGRESS.md):** in WriteRegRaw, gate the
final Transact on `result == 1` (`if ((flags & 1) && result == 1)`). Keep the `m_flags = 0xFFFFFFFF` on
failure. Optionally also stop ReadRegRaw from caching the raw value and copying `m_dataBuf` to the shadow
on failure (ecs_bus.cpp:595-612). Make it a build or run-time switch ("faithful wire" vs "safe") so the
golden-trace comparison against the original still works. Then invert the four review tests.

### S2: Save drops a value on a failed row-block read, and Load then writes shifted values (unsafe-original-behaviour). Original 0x43c6db, rebuild data_dlgs.cpp:302-317

Original (decomp lines 301-316): the `else` branch of `if (local_8c == 1)` only logs. It does not do the
two `+0x40` CFile::Write calls that the non-row path makes for `=err=`. A NAK or format error on any
register in a row block (UMT/TDT etc.) leaves the file 7 bytes short. On Load (0x41b858) the next registers
of that row read their successors' values and get written. The last one reads `=Mode` and atoi gives 0,
which is written too. Then the 4-character `=Mod` header check fails and Load aborts without the postReg
Service Save. So the monitor RAM is left misadjusted.

Fix: in Save, write `=err=` plus the separator on that branch, as the non-row branch does. This changes
only the file, not the wire, and keeps files compatible with the original Load. Also consider having Load
check the full block label and refuse a file whose total size does not match the std layout, before it
writes anything.

### S3: selector register "restored" from a failed read (unsafe-original-behaviour)

In Load types 2/3/4 (0x41acfc, 0x41a735, 0x41a1db; data_dlgs.cpp:878/907, 925/955, 973/1000) and Save types
2/3/4 (0x43bd2f, 0x43b8b5, 0x43b43b; data_dlgs.cpp:414/438, 454/476, 491/513), the code does
`ReadReg(h[0], &saved, 1)` and ignores the result, and later does `WriteReg(h[0], saved, 1)`. If the read
failed, ReadRegRaw has stored whatever `m_dataBuf[roff]` held. If the flush failed, `saved` is uninitialised
in the original and 0 in the rebuild. That value is then written to the selector. Fix: skip the restore
(and warn) when the initial read failed.

### S4: special-block Load writes the previous value for `=err=` (unsafe-original-behaviour). 0x41b224/0x41acfc/0x41a735/0x41a1db, data_dlgs.cpp:813

`sscanf("%d")` fails on `=err=` and the local keeps the previous register's value, which is written to this
register. For the first register the original's local is uninitialised; the rebuild uses 0. The normal-block
loader skips `=err=` correctly. Fix: skip the write when sscanf fails, as the normal path does.

Related nit (rebuild safer): the original's 8-byte value buffers are not cleared before `Read(…,5)`, so
`atoi`/`sscanf` can read stack leftovers after a 5-character value (for example `65000` followed by a
leftover digit). The rebuild zeroes them (data_dlgs.cpp:617). Keep that.

### S5–S7: procedure runner (unsafe-original-behaviour; from the prc sub-review, spot-checked)

- **S5** 0x434e11 / ProcedureRunner.cpp:1349-1365: after OnOK, CANCEL falls through to `RunSteps()`. On a
  0x1E step the polarity sweep runs again, toggles every bit back, writes the reset register again and
  writes handle 1 again. In debug mode CANCEL also repeats JOB_WRITE, REG_WRITE and the save jobs.
  PreTranslateMessage's `pressById` has no `break`, so duplicate ids press twice. Fix: an opt-in safe mode
  that returns after OnOK.
- **S6** 0x437ea5 / :1268-1298: group ArgB is left at `modeCount-1`, so later writes to those groups go to
  the last mode. The sweep always ends with `WriteReg(1, last, 1)`. The original sends an uninitialised value
  when no read succeeded; the rebuild sends 0. Fix: restore ArgB afterwards (deviation) or at least document
  and log it.
- **S7** 0x43339f / :1135-1140: `WriteReg(base + k, …)` has no carry check, so an index past 0xFF writes into
  the next block. Only `base == 0` ends the list. Fix: refuse when `(base & 0xFF) + k > 0xFF`.

### S8: dialogs (unsafe-original-behaviour; from the dialog sub-review)

- MpuWriteBlockType2/3/4 (0x4273c7/0x427843/0x427d6f; mpu_viewer_dlgs.cpp:307,343,383) return on
  0x20000001 without restoring `h[0]`. Type 2 has already power-cycled, so the monitor is left OFF with the
  selector changed. The data_dlgs Load/Save types behave the same way (data_dlgs.cpp "Check RS232C" returns).
- CFactPresetSimpleDlg (0x4182a1 / fact_preset_simple_dlg.cpp:359, 0x417bc2 / :326): after OnSave the state
  is 9 ("Restore"), so a second Enter runs OnRestore: Item 0x1a := 0, plus power off/on on ECS2. Closing the
  dialog never calls MdlExitSgMode or MonitorExitService (vtable+0xcc = CDialog::OnOK 0x4496d4).
- MonitorExitService (0x43ded7 / monitor_ops.cpp:144) does not report a comm failure on a -9xy entry
  (already marked in the code).

### T1: simulator uses the wrong group byte (test-gap). integ/prc_hook.cpp:110 vs 0x437ea5

0x437ea5 copies the group to `local_84` (ebp-0x84) and sets `local_6e` (ebp-0x6e), which is offset
**+0x16** (ArgB). The real host `src/ui/StepDlg.cpp:35` uses `raw[0x16]`, but the simulator host uses
`g.raw[0x12] = m`. So integration goldens for 0x1E/0x1F steps never vary ArgB per mode, and they also
corrupt byte 2 of the +0x10 field. Fix: use `raw[0x16]` and regenerate the affected goldens.

### T2: the test build is broken (test-gap)

`mingw32-make test` fails at the moment: `src/core/dlgdata/maint_dlgs.cpp:196` has an ambiguous `ChsItem`
(an anonymous-namespace function vs `enum windas::ChsItem` in chs_data.h), and test_integ.exe fails to link
(`prc::SignExtend8`, `prc::g_prcButtonLabels` undefined). This is probably a mid-edit by another session.
With `-k`, ecs 32/32, data 22/22, prc 33/33, sg 24/24, app 32/32 and dlgpreset 17/17 pass. The stale
02:31 dlgdata exe passes 17/17. Note that the test exes need the mingw `bin` directory on PATH; without it,
test_ecs.exe exits with a segfault (missing runtime DLL).

### T3: untested risky paths (test-gap)

There are no tests for S1 (now added under tests/review), S2's shifted Load, S3/S4, the SP2 MPU block
(selector save/restore, power order), the real MdlEnterSgMode/MdlExitSgMode, JOB_USER_SAVE/JOB_AUDIO_SAVE,
OnHScroll / slider-Enter / linked-register writes, or WriteProductInfo's six writes. The existing ECS tests
cover the happy paths, NAK/format/timeout codes and retries, but never assert what is **sent** after a failed
read.

### W1–W3: possible wire differences (UNSURE; in every case the rebuild is the safer one)

- **W1** MpuWriteBlockType2/3/4: after loading each model value, the original runs
  `sscanf(local_98, "%d", &value)` on an 8-byte stack buffer that nothing in the function writes, so
  leftover stack bytes could replace the model value. The rebuild always sends the model value. This can
  only be settled with an emulated or traced run.
- **W2** CFailureDlg::ClearFailures 0x418e56 / maint_dlgs.cpp:107: the loop counter `[ebp-4]` is
  uninitialised. Depending on the leftover value, the original zeroes only the first entry, or runs past
  5 entries. The rebuild zeroes 5 (already marked UNSURE).
- **W3** CStepDlg +0x138..0x142 (SG type-9 toggle registers) are uninitialised in the original, so it may
  toggle handle 0x0000 or garbage. The rebuild uses -1 and skips them.

### Nits

- N1 Transact (ecs_port.cpp:331,371) refuses packets that would overflow the buffers or run off the template.
  The original would send them. No shipped template reaches this.
- N2 ReadRegRaw/ReadRegDirect send zeros where the original passes an uninitialised 256-byte stack buffer as
  send data. No read template in CR1.ec2 or G1.bus has a data token, so nothing different is sent.
- N3 WriteRegRaw's reply buffer is 256 bytes; the original's is 32 bytes (`local_c4`) and is followed by the
  read-back and the command copy. A write reply with more than 32 data bytes would corrupt the original's
  locals. No CR1/G1 write reply has data.
- N4 CEcsBus default ctor / GetCommand / GetBlockStart / BufGet/BufSet bounds guards: out-of-range values
  read as 0 and writes are dropped. With shipped data the offsets are 0..14.
- N5 MonitorEnter/ExitService -9xy entries write the negative list value itself (for example -911 = 0xFC71)
  to the register. This is faithful, but worth knowing.
- N6 UmtInit / MpuData out-of-range indexes send value 0 where the original sends adjacent model bytes.
  Better: refuse.
- N7 WriteProductInfo cuts text at 11 characters (the original's strcpy overflows). OnHScroll from an
  unknown scroll bar is ignored (the original writes the old slider's register). The CFactPreset `m_sel<0`
  guards drop a write to handle `timing.count`.
- N8 CExpertDlg::OnWrite uses the ECS type captured at construction, not at click time.

## Checked and found identical

**Wire layer (src/core/ecs).** Each item was compared line by line with the pseudo-C, plus disassembly where noted.
- CSerialPort ctor `"COM%d"`, CreateFileA(GENERIC_READ|WRITE, 0, NULL, OPEN_EXISTING, 0, NULL).
- Configure: DCB fields; timeouts ReadInterval = ReadTotalConstant = 3000, multipliers `2*(10000/baud)+2`,
  WriteTotalConstant = timeout/100.
- ReadByte / WriteByte: one byte per call; a short transfer is a failure, and the buffer is untouched on failure.
- Purge `PurgeComm(…, 3)` before every packet, result ignored.
- CEcsPort ctor: Configure(9600, 8, 0, 0, 3000) and logging off.
- Transact type 1: literal tokens `(int)tok < 0x100`, 0x1000 = A, 0x4000 = B, 0x2000|n nibble expansion
  (hi>>4, lo&0xF), odd tail sent as a whole byte, 0xFF terminator, other tokens skipped.
- Transact type 2: raw data, 16-bit running sum, low byte appended. Nothing writes the length byte; it comes
  from the template literal.
- Error mapping: send fail and receive fail both give 0x20000001; check fail gives 0x20000002; a type-2 NAK
  stays 0x20001000+code.
- SendPacketRaw: type 1 stops after 0xFF, type 2 at index `(short)(buf[1]-1)`, log text "=> ".
- RecvPacket: endIdx is taken from byte[1] after it is read; a failed read is logged before the break; CRLF;
  0x20000003.
- EcsCheckReply1 (including the odd-tail original bug) and EcsCheckReply2 (NAK first, the 16-token limit,
  the "Format FIX data is missing!" box, checksum compare).
- ShortPacketGet; LoadCommands / SaveCommands.
- Shipped CR1/G1 templates: every write reply is `50 03 +SUM` / `50 +FF` (no data). Read sends have no data
  tokens. Every type-2 length literal equals the template length + 1.

**Register layer.**
- ReadReg / WriteReg: handle split, group 0 is a no-op, timeout class 6 → 20000 ms then always back to 3000,
  2 tries, box conditions (WriteReg skips 0x20000001).
- FlushPendingWrite condition, compared with all three inlined copies.
- WriteRegRaw: mode 1 reads first; mask path with re-fetched REG; 16-bit mode 0 sends the high byte at
  A / data[0], then low at A+1; 16-bit word: woff/woff+1; shadow writes; pending state with the incremented A.
- ReadRegRaw: shadow hit condition, 16-bit big-endian, mode-0 second read plus the Shift-JIS box, SetReg of
  the raw value, `m_flags = flags` on success.
- ReadRegDirect (A low / A+1 high quirk, compared against the pending *write* triple).
- ClearCache.

**Backup/restore (data_dlgs.cpp).**
- LoadToMonitor 0x41b858: header checks, std check, flag -1 / -99 order (non-row: flag first; row: `=err=`
  first), `atoi`, deferred `WriteReg(h, v, 0)`, abort on 0x20000001 only, SelectRow (+0x16 when +0x10 is
  nonzero), postReg `(short)` + Sleep(2000), final `WriteReg(1, last, 1)`, ClearCache, RunStdSequenceB.
  **Service Save after restore:** it comes from each block's postReg and from std sequence B, exactly as in
  the original; nothing is missing.
- LoadBlock 0x41b600 (postReg only for type 1); LoadBlockType1-4 (ClearCache placement, Sleep 3000/2000/1000,
  power-cycle order, loop bounds, postReg per row in types 3/4, `h[1]` := 0 in type 3, final restore).
- SaveFromMonitor 0x43c6db and SaveBlock / SaveBlockType1-4 (the `regCount < 1` guards are present in all
  four originals; Sleep 3000/2000).

**Service and app ops (monitor_ops.cpp).**
- MonitorEnterService 0x43dab2 (−9xy retry arithmetic, Timer still written, KeyOnOffB at the end) and
  MonitorExitService 0x43ded7.
- MonitorPowerOn/Off (`#` → 0 / handle+1) and Key/UMT On/Off A/B (`!` inversion, item offsets 0x64/0x66/0x68).
- RunStdSequenceA/B (8-byte entries, Timer, abort on 0x20000001).
- DownloadPresetTimings 0x40b074: offsets mdl+0x50/0x51/0x52/0x2c/0x30 and chs+0xe8 confirmed;
  `(f + 0.0005) * 10.0` and `* 100.0` confirmed from constants at 0x4505d0/0x4505c8/0x44f6b0; write order
  Erase_UMT, 5×deferred per preset, N_FACT_PRE, Restore (ECS2 only), NEXT_U_MODE, Service Save.

**Procedure runner (sub-review).**
- Service/User/Color/Audio save (chs +0x14/+0x16/+0x22/+0x18, value 0, flags 1, skipped when the handle is 0).
- JOB_WRITE, JOB_REG_WRITE, JOB_RSV_WRITE, JOB_SG_SET, DCNV_RST offsets, JobPolaritySweep/Show.
- ApplySliderStep (0x1D trigger offsets confirmed by disassembly), OnHScroll, slider Enter, WriteProductInfo
  (ClearCache before each of the six writes), SetInternalColor, RunSteps gating, PrcWait table.

**Dialogs (sub-review).**
- CFactPresetDlg and CFactPresetSimpleDlg (OnSave register +0x16 confirmed by disassembly).
- CControlSgDlg, CContSgPatternDlg (all 30 thunks), CUmtInitDlg::OnGo, CExpertDlg, CAboutDlg ETI, CFailureDlg,
  CMaintenanceDlg, CMpuDlg / MpuWriteDefaults / Type3/4.
- MdlEnter/ExitSgMode, UploadPresetTimings, ReadEtiRaw.

## Top three fixes

1. **S1**: gate WriteRegRaw's final Transact on `result == 1`, behind a "safe" switch, and invert
   tests/review.
2. **S2/S3/S4**: make backup/restore robust: Save writes `=err=` for failed row reads; Load and Save skip
   the selector restore after a failed read; special-block Load skips the write for `=err=`.
3. **T1/T2**: fix prc_hook's +0x12 → +0x16 and regenerate the polarity goldens; get `make test` building
   again (maint_dlgs `ChsItem` clash, integ link errors) so the safety tests actually run.
