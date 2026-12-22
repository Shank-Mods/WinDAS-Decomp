# Rebuild notes: integration test bench (`src/core/integ`, `tests/integ`)

This area rebuilds no original functions (no `// Original:` tags). It is the bench that runs the finished
layers (data load chain -> CEcsBus -> wire) against a simulated monitor and pins the exact bytes.
Build and test: `PATH=$HOME/tools/mingw64/bin:$PATH mingw32-make test-integ` (14 tests, 0 failed
checks, no warnings; also clean with `-Wpedantic -Wshadow`).

## Files

| File | Contents |
|---|---|
| `src/core/integ/sim_monitor.h/.cpp` | `SimMonitor : ITransport`, the C++ twin of `tools/fake_monitor.py` (+ a small JSON reader) |
| `src/core/integ/sim_session.h/.cpp` | `SimSession`: SelectModel -> EcsSetType -> SimMonitor + CEcsMonitor on the bus file -> in-memory ecs2.log |
| `src/core/integ/golden_trace.h/.cpp` | golden file format, step runner (`RunGolden`), WinDAS log parser (`ParseWinLog`), `ReplayTransport` |
| `src/core/integ/prc_hook.h` | **PRC HOOK**: inactive hook for the procedure engine (see below) |
| `tests/integ/test_integ.cpp` | the tests |
| `tests/integ/run_fake.py` | batch/replay driver for `tools/fake_monitor.py` (imports it, does not modify it) |
| `tests/integ/golden/*.txt` | 8 golden traces (6 sim, 2 replay) |

## 1. SimMonitor design

- **Command table**: `LoadCommandFile(path, etype)` reads the FOR section with the finished loader
  (`CEcsPort::LoadCommands` on a temporary `CEcsPort`; logging is switched off around it because
  `~CEcsPort` would otherwise close the caller's ECS log). Type detection is `ecs_cmds.detect_type`
  (any 0x8000 token in the 32 template dwords -> ECS2). Each command is decoded like `fake_monitor.Command`
  (templates cut at the end token within 16 dwords, `complete`, `space`).
- **ITransport**: `WriteByte` feeds the packet framer (`Feed`, same framing as `FakeMonitor.feed`, including
  the ECS2 one-byte resync on a length < 3); replies of completed packets are queued and handed out by
  `ReadByte` (empty queue = timeout, returns false). `Purge` drops queued reply bytes (WinDAS purges RX
  before each send), it does not touch the monitor's own receive buffer. `Configure` only records baud /
  timeout (`LastBaud`, `LastTimeoutMs`, `ConfigureCount`).
- **Packet handling** is a line-by-line port of `handle_packet` / `match` / `_match_one` / `build_reply`
  / `nak_packet`, including the order: drop beats everything, unmatched -> `unknown_nak` (ECS2) or nothing,
  matched -> NAK queue, then per-command NAK, then the reply. Dropped and NAK'd writes do not store.
  Cell keys are `"<space>:<block>:<addr>"` with the address not wrapped at 0xFF (Python `addr + i`).
- **Faults**: `NakNext(code, n)`, `SetNak/ClearNak(cmd)`, `DropNext(n)`, `SetUnknownNak/ClearUnknownNak`,
  plus two bench extensions that `run_fake.py`'s `BenchMonitor` subclass implements identically:
  `BadChecksumNext(n)` (last byte of the next built replies XOR 0x01) and `ScriptValues(space, block, addr,
  values)` (each reply read of the cell takes the next value, which then stays in memory).
- **Memory JSON**: `MemoryJson()` is exactly `json.dump({"default", "cells": sorted}, indent=1)`;
  `SaveMemory` writes in text mode like Python's `open(path, "w")`, so the files are byte-identical on the
  same platform (tested). `ParseMemoryJson/LoadMemory` follow `load_memory` (`int(v) & 0xFF`, default not
  masked, other keys ignored).
- **Log**: `Log()` (and optionally `SetLogFile`) is the monitor-side log, `hexlog(pkt) + "=> "` and
  `hexlog(reply) + "\r\n"`, identical to the Python fake's.
- **Session script**: every change to the monitor (default byte, pokes, loaded cells, faults, received
  bytes) is recorded as text lines (`Script()`); `RunScript` replays it, and so does `run_fake.py`.
  Grammar: `rx HH..`, `poke SPACE BLOCK ADDR HH..`, `values ...`, `cell KEY V`, `clear_cells`, `default N`,
  `nak CODE [N]`, `nakcmd ID CODE`, `nakcmd_clear ID`, `drop [N]`, `badsum [N]`, `unknown_nak CODE|none`.
  SPACE uses `.` for blanks (`01.05`) and `-` for the empty space.

## 2. Cross-check C++ / Python

`run_fake.py CMDFILE --type T --script S --log L --memory-out M` runs a session script through
`FakeMonitor` (subclassed only for the two extensions) and writes its log and memory file. The tests call
it with `python -I` (override with `WINDAS_PYTHON`; if Python can't run, the cross-checks print SKIP) and
require **identical log bytes and identical memory-file bytes**:

- `crosscheck_cr1_fuzz_session` / `crosscheck_g1_fuzz_session`: 6 rounds over every command of CR1.ec2
  (ECS2) and G1.bus (ECS), sent by the real `CEcsPort::Transact` with pseudo-random A/B/data, with NAKs,
  drops, bad checksums, per-command NAKs, pokes, unknown packets and an ECS2 resync mixed in (~8 KB / 11 KB
  of log each).
- `crosscheck_memory_file_start`: a session that starts from a memory JSON.
- `golden_traces`: every sim-mode golden scenario is also replayed through the Python fake.

Run by hand: `python -I tests/integ/run_fake.py original/windas/data/CR1.ec2 --type 2 --script s.txt
--log py.log --memory-out py.json` (the test leaves its scripts and logs in `%TEMP%\windas_integ`).

## 3. End-to-end tests

`SimSession::Open(root, "3549")` = `SelectModel` (model DB, .mdl, .chs, .std, ECS type) -> `EcsSetType` ->
`CEcsMonitor(&sim)` + `LoadFile(busPath)` -> log capture. Covered for 3549 (CPD-G520, CR1.ec2, ECS2),
9328 (P1130, CR1.ec2, ECS2) and 9186 (P1110, G1.bus, ECS): CONTRAST via the chassis item table
(chs+0x12c, 0x1128 / 0x02B9) and by name, 16-bit (CR1 `Reg_16_1 3/4` word mode, G1 CONTRAST nibbles),
8-bit (G1 SCAP19), block registers (CR1 `COL 03` read-modify-write of the 13-byte block, G1 `COL 05` in
a 4-byte block, CR1 `UMT_H Fre` masked 16-bit field), cached flags-0 reads, register memory contents
after each write, NAK (with the "ECS2 ERROR Code :05" box), timeouts (retry, box rules for read vs write),
bad checksum, and that WinDAS's own ecs2.log equals the monitor's log whenever every packet is answered.

## 4. Golden traces

`tests/integ/golden/<name>.txt`: header lines (LF) then the exact WinDAS log (CR LF), see
`golden_trace.h`. Header: `# model: <mdl base>`, `# mode: sim|replay`, `# step: ...`, then the marker
`# --- log ---`. Steps: `write REG VALUE [flags=F] [rc=CODE]`, `read REG [flags=F] [expect=V] [rc=CODE]`,
`clearcache`, `boxes N`, `mem SPACE BLOCK ADDR HH..` (sim only), and any session-script command (sim
only: faults, pokes, default). REG = name (trailing blanks of the shipped names ignored, quote names with
spaces: `"COL 03"`) or a handle (`0x1128`). Defaults: flags=1, rc=1.

The test compares this build's WinDAS-side log (`CEcsPort` log capture, i.e. what ecs2.log would
contain) with the stored bytes and fails on any difference (first differing byte is printed).

- **New scenario**: write the header without the marker line; the next test run generates the log
  (prints `golden <name>: generated`). Review the log, keep the file.
- **Intended change**: `WINDAS_UPDATE_GOLDEN=1 mingw32-make test-integ` rewrites every sim golden.
- **Real captures from the owner's monitor**: set `# mode: replay`, write the steps that match what was
  done in WinDAS (e.g. `write CONTRAST 0x80`, `read CONTRAST`), add the marker line, then append the
  captured `ecs2.log` / `ecs.log` bytes unchanged, e.g. `copy /b header.txt + ecs2.log
  tests\integ\golden\real_contrast.txt`. Use `expect=`/`rc=` only for values seen in the capture. In
  replay mode the monitor's answers come from the capture (`ReplayTransport`), so the test checks that
  the rebuild sends the same packets, in the same order, and logs identically (stale bytes of timed-out
  reads included); unused or extra exchanges fail. Start WinDAS logging before the session so the capture
  begins at a clean packet boundary.
- **Keep the files binary**: the log part must keep its CR LF. Git-bash `sed -i` strips the CRs (seen
  while testing); edit headers with a tool that preserves line endings, or regenerate.

Goldens: `cr1_contrast_3549`, `cr1_reg16_block_3549`, `cr1_errors_3549`, `cr1_p1130_9328`,
`g1_p1110_9186`, `g1_errors_9186`, and the replay copies `cr1_replay_errors_3549`, `g1_replay_errors_9186`
(same steps answered from the stored logs; they exercise the timeout/stale-byte parsing).

## 5. PRC hook

`src/core/integ/prc_hook.h` (marked `PRC HOOK`) documents and declares, under
`#if defined(WINDAS_INTEG_WITH_PRC)`, `RunProcedureOnSim(SimSession&, prcFile, buttons)`. Nothing includes
or links `src/core/prc`. Once `prc` is in `AREA_DEPS_integ`: implement it in `prc_hook.cpp` (IPrcHost
adapter over SimSession, scripted IProcedureUI, LoggingPatternGenerator, `CProcedureRunner` on
`s.Registers()`), add a `prc` golden step, and enable `prc_hook_pending` in the tests.

## 6. Where the C++ and Python fakes had to agree beyond what the original tells us

All of these are test-model choices; none comes from windas.exe.

1. UNSURE: memory model (space/block/address cells), as `fake_monitor.py`'s docstring.
2. UNSURE: NAK packet `60 04 code sum` (WinDAS reads only bytes 0..2 and the length).
3. UNSURE: `badsum` = last reply byte XOR 0x01. For ECS2 that is a checksum error (0x20000002). For ECS
   it turns the 0xFF terminator into 0xFE, so `RecvPacket` reads on until the timeout: 0x20000001 and an
   extra stale byte in the log (golden `g1_errors_9186`). A real monitor's corrupted reply may look
   different.
4. UNSURE: `values` (scripted reads): a cell's queued value replaces the stored one on each reply read.
5. UNSURE: Purge only discards reply bytes not yet read; a partially received packet stays in the
   monitor's framer (the Python fake has no notion of WinDAS's purge).
6. UNSURE: Configure/baud is ignored by both fakes (CR1 cmd 1 "Mode Cg(FACT)" may switch baud on the
   real monitor).
7. Known difference: on a timeout WinDAS logs the stale buffer byte without CR LF; both fakes log
   nothing for a dropped reply. So the monitor log equals WinDAS's log only in sessions without timeouts
   (the tests check that equality only then).
8. UNSURE: `ParseWinLog` splits "timed-out reply + stale byte + next packet" at the longest suffix that
   matches a send template. A capture where the stale/partial bytes themselves form a valid packet tail
   could split wrongly (would show as a replay mismatch).
9. ECS frames end at any 0xFF; WinDAS's own ECS sender also stops at a 0xFF data byte (ORIGINAL BUG in
   rebuild_ecs.md), so the fuzz sessions avoid whole 0xFF data bytes on ECS.
10. Memory JSON newline translation follows the platform text mode on both sides (CRLF on Windows).

## Proposed common/ changes

None needed.

## Session 5 wave 2: procedures end to end (PRC HOOK active)

`mingw32-make test-integ`: 15 tests, 0 failed checks, no warnings (about 40 s; ~350 procedure runs including
the variants). New/changed files: `src/core/integ/prc_hook.h/.cpp`, `tests/integ/test_prc_runs.cpp`,
`tests/integ/golden/prc/<prc>_<model>.txt` (86 goldens, 3.6 MB), `test_integ.cpp` (`prc_hook_pending` ->
`prc_hook_active`). Still no `// Original:` tags in this area.

### How a run works

`RunProcedureOnSim(session, prcFile, options)` builds, for a fresh `SimSession` (model 3549 = CPD-G520 /
CR1.ec2 / ECS2, model 9186 = P1110 / G1.bus / ECS):
- `RecordingRegs`: IRegisterIO proxy over `session.Bus()`; records every ReadReg/WriteReg with the
  current step, its step code, the *cause* (last operator action: `init` = none yet, `slider`, the label
  of the last button pressed, `esc`) and whether the handle exists in the loaded command file
  (block < R_B count and index < that block's count).
- `SimPrcHost`: GetRegName = the REG record name (copied up to the NUL within the 0x24-byte record;
  UNSURE: the original's %s would read on), GetRegMax/Min/ClearCache from the bus, SetGroupModeIndex on
  the bus GRP table (+0x10 != 0 -> arg B +0x16; was +0x12 until wave 3, see "Wave 3 safety"), RunStdSequenceA/B re-implemented from the .std block
  (same rules as app's 0x43e540/0x43e69b, which integ does not link), SG calls logged. SG type 8 (MANUAL)
  by default.
- `PrcChassisData` from the loaded tables: chs+0x12c items (+0x0c/14/16/18/22/28/2a/2c/2e/32), the
  slider link pairs (chs+0x544..), sgWait (+0x678), mdl nPre/nAdj/defaultPre/umtNo, std MPU blocks as
  `PrcStdModeEntry` (rows != 0 = enabled, n, block, idx[], postReg; offsets +0xb8.. confirmed in
  JobPolaritySweep 0x437ea5).
- `ScriptedPrcUI`: records every IProcedureUI call as an event line; `Sleep` only adds to a virtual clock
  (no real sleeps anywhere); product edits answer "2002", "10", "123456"; the factory / failure / manual-SG
  sub-dialogs are answered OK and **not modelled** (the real CFactPresetDlg/CFailureDlg do register I/O
  of their own; that traffic is not in these traces).
- Message tables from `<root>/WinDAS/Msg`; window title path fixed to `C:\WINDAS\WinDAS\<CHS>\<file>`
  (bench choice, so goldens don't depend on where the originals live).

Operator policy (deterministic): on every screen with sliders, one slider-0 step right then left
(`OnHScroll(1)`, `OnHScroll(0)`: net zero, but 4 writes because OnHScroll's FocusNext re-applies the
value); then a button by preference OK, NEXT, CONTINUE, VERIFY, TEST, ADJUST, WHITE, MAGENTA, RED,
GREEN, BLUE, HIGH, LOW, PIN, KEY, TILT, OTHER, LCC, BYPASS, READJUST, FAIL_INFO, PREVIOUS, CANCEL last.
The k-th visit of the same step takes the k-th preferred button; after `maxVisits` (3) visits the
operator presses CANCEL (Esc if there is none) and the run ends as `loop_guard`. A screen without buttons
is left with Esc. Runaway automatic loops stop after `maxSteps` (20000) step executions (`step_limit`,
thrown from the UI and caught in the hook), and there is a cap of 400 operator actions.
The simulated monitor answers every register with its memory (default byte 0), so data-dependent
branches (RGB_MIN/MAX_JMP, JOB_MAX_MIN ...) follow the all-zero path.

Golden file: `# prc/model/sg_type/title/status/presses...` header, `# --- events ---` (UI calls, `> `
operator actions, `R`/`W` register lines with rc), `# --- log ---` then the WinDAS ecs2.log/ecs.log bytes.
Missing goldens are generated; `WINDAS_UPDATE_GOLDEN=1` rewrites them; any byte difference fails. The
summary of every run is written to `build/prc_runs_summary.txt` (copied below).

### Results

All 86 procedures (51 CR1 on 3549, 35 G1 on 9186) run to completion (`procedure closed itself`): no
crash, no hang, no loop guard, no step limit. **No procedure reads or writes a register that is missing
from the command file, and none touches handle 0xCDCD** (checked for every access of every run and of the
variants). No run showed a message box (no SG/jump/data errors, no ECS errors on the simulated monitor).

### Safety check (for the owner)

Writes with **no operator action before them** (they happen as soon as the procedure is opened, in
automatic JOB_REG_WRITE steps before the first screen):

| Procedure(s) | Writes on opening |
|---|---|
| **cr1_etup** (touch-up), cr1_emax | TABLE_SW (0D9D) = 1, Reg_8_1 59 (0D3B) = 200, Reg_8_1 93 (0D5D) = 131 |
| cr1_ld, cr1_ld_oem, cr1_19ld, cr1_19ld_f, cr1_19ld_jg | CONTRAST (1128) = 255, BRIGHTNESS (1129) = 128, LCC_SW (0D9E) = 0, Auto_Dega on/off (0205) = 1 |
| cr1_max, cr1_max_f, cr1_mid, cr1_min, cr1_min_f, cr1_19max, cr1_19mid, cr1_19min | UMT on/off (0203) = 0 |
| cr1_max_e, cr1_19max_f | UMT on/off (0203) = 0, LCC_SW (0D9E) = 14 |
| cr1_prime, cr1_19prime | TABLE_SW (0D9D) = 1 |
| g1_ld, g1_ld_sgi, g1_ld_sun | CONTRAST (02B9) = 255, LCC_SW (02F8) = 12, FUNCTION_SW (02F5) = 1 |

Of the procedures the owner is likely to run (final setting `*fin*`, touch-up `*tup*`, white balance
`*wb*`), **only cr1_etup writes before any confirmation**. All others write only after a button press.

- **Final setting** (cr1_fin_*, g1_fin_*): first screen "Do you set the final values ?" with OK / CANCEL.
  CANCEL: 0 writes (the CANCEL re-run quirk re-executes only this MESSAGE step, which reads the 4 status
  registers). OK: one automatic JOB_REG_WRITE + JOB_SERVICE_SAVE, no further confirmation. cr1_fin_ibm:
  TABLE_SW=15, SHUTDOWN_LOG, SCAP_FET_STA, LAST_SHUTDWN, LAST_MOD_INF, LAST_FH, LAST_FV, LAST_SYC_INF,
  HI_L_AGING_T = 0 (failure logs and aging timer cleared), CONTRAST=217, BRIGHTNESS=128, FUNCTION_SW=127,
  LCC_SW=143, OPERATION_SW=34, PICTURE_MODE=0, COLOR_INDEX=2, COLOR_MODE=0, then Service Save (0300)=0.
  Some variants add Reg_8_1 59/93 (21e, ebrd) or DRIVE_MAX (fin_c). g1_fin_ibm: SHUTDOWN_LOG_0/1=0,
  FUNCTION_SW=39, TABLE_SW=15, LCC_SW=15, OPERATION_TYPE=0, N_FACT_PRESET=4, NEXT_USER_MODE=4,
  CHARACTER_SW=1, OSD_TYPE=1, KEY_PAD_TYPE=0, VDC_MODE=0, CONTRAST=255, BRIGHTNESS=80, COLOR_INDEX=3,
  Service Save (0100)=0. These are OEM/destination configuration values: running the wrong `_fin_<oem>`
  file sets that OEM's switches.
- **Touch-up** (cr1_tup, cr1_19tup_f, cr1_cv_tup, cr1_etup, g1_tup): menu screen OK/TILT/KEY/PIN/OTHER.
  OK ends with Service Save (CR1 0300=0; g1_tup writes nothing). Each branch writes the slider register
  only when the operator moves it; PIN additionally writes UMT on/off (0203) automatically after PIN and
  again after OK; cr1_19tup_f TILT writes LCC_SW automatically; cr1_cv_tup writes Stat_cv/Dyna_cv on/off
  automatically after OK. CANCEL on the first screen: 0 writes.
- **White balance** (cr1_wb*, g1_wb*): long sequences of confirm screens; every write follows an OK, but
  each OK runs several automatic steps. Notable automatic writes in cr1_wb: **All Reset (0305) = 0** after
  OK on "Color Temp (9300K): You are about to adjust the 9300K Color Temperature" (step 25), BCM (0401)
  = 0, User/Color/Service Save (0301/0302/0300), PICTURE_MODE, COLOR_INDEX/MODE, drive/background/
  contrast-limit registers (11xx) and G2 / BCF / ABL limits (0Dxx). g1_wb: Beam Current (0701) = 0,
  User/Color/Service Save (0101/0102/0100), the 02xx drive/background/contrast tables, ABL limits.
  UNSURE: what writing 0 to "All Reset" / "BCM" / "Beam Current" does on the monitor (command-type
  registers); the procedure data, not the engine, decides it.
- SG type 9 (eVilla / internal pattern) gives exactly the same writes as SG type 8 for every
  owner-relevant procedure (none of them has a JOB_SG_SET, so SetInternalColor never fires).
- Not covered by these traces: register I/O done inside CFactPresetDlg / CFailureDlg (JOB_FACTORY /
  JOB_FAIL_INFO open them), and paths that depend on non-zero monitor read-backs.

### Full run summary (`build/prc_runs_summary.txt`)

Write table columns: total writes / writes with no operator action yet / automatic writes after a button
(the rest are slider writes of the simulated operator).

```
Procedure runs (SimMonitor, SG type 8 MANUAL, scripted operator; see docs/rebuild_integ.md)

== CR1 (model 3549)
  cr1_19conv.prc   completed   presses   7 steps   25 R   111 W   41 boxes  0  
  cr1_19dcnv.prc   completed   presses 108 steps  126 R   652 W  552 boxes  0  
  cr1_19fcs.prc    completed   presses   9 steps   21 R    86 W   14 boxes  0  
  cr1_19fin_bs.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_19fin_fb.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_19fin_gb.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_19fin_jg.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_19ld.prc     completed   presses   5 steps   12 R    36 W    8 boxes  0  
  cr1_19ld_f.prc   completed   presses   6 steps   12 R    45 W   14 boxes  0  
  cr1_19ld_jg.prc  completed   presses   5 steps   12 R    36 W    7 boxes  0  
  cr1_19max.prc    completed   presses   8 steps   34 R   146 W   52 boxes  0  
  cr1_19max_f.prc  completed   presses   8 steps   34 R   146 W   53 boxes  0  
  cr1_19mid.prc    completed   presses   4 steps   11 R    36 W   12 boxes  0  
  cr1_19min.prc    completed   presses   4 steps   15 R    36 W   12 boxes  0  
  cr1_19prime.prc  completed   presses   3 steps    9 R    40 W   12 boxes  0  
  cr1_19tup_f.prc  completed   presses   1 steps    5 R     8 W    1 boxes  0  
  cr1_19wb.prc     completed   presses  36 steps  126 R   587 W  235 boxes  0  
  cr1_19wb_jg.prc  completed   presses  36 steps  126 R   587 W  235 boxes  0  
  cr1_conv.prc     completed   presses   8 steps   25 R   121 W   45 boxes  0  
  cr1_conv_f.prc   completed   presses   8 steps   25 R   121 W   45 boxes  0  
  cr1_cv_tup.prc   completed   presses   6 steps   11 R    60 W   25 boxes  0  
  cr1_dcnv.prc     completed   presses 108 steps  126 R   652 W  552 boxes  0  
  cr1_emax.prc     completed   presses   8 steps   30 R   129 W   55 boxes  0  
  cr1_etup.prc     completed   presses   1 steps    6 R    16 W    7 boxes  0  
  cr1_fcs.prc      completed   presses   9 steps   21 R    86 W   14 boxes  0  
  cr1_fcs_f.prc    completed   presses   9 steps   21 R    86 W   14 boxes  0  
  cr1_fin_21e.prc  completed   presses   2 steps    6 R    16 W   20 boxes  0  
  cr1_fin_c.prc    completed   presses   2 steps    6 R    16 W   19 boxes  0  
  cr1_fin_dell.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fin_ebrd.prc completed   presses   2 steps    6 R    16 W   20 boxes  0  
  cr1_fin_fbrd.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fin_fuji.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fin_gbrd.prc completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fin_ibm.prc  completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fin_sun.prc  completed   presses   2 steps    6 R    16 W   18 boxes  0  
  cr1_fpre.prc     completed   presses   2 steps    7 R    20 W    2 boxes  0  
  cr1_ld.prc       completed   presses   6 steps   12 R    45 W   14 boxes  0  
  cr1_ld_oem.prc   completed   presses   6 steps   12 R    45 W   14 boxes  0  
  cr1_max.prc      completed   presses   8 steps   30 R   129 W   51 boxes  0  
  cr1_max_e.prc    completed   presses   8 steps   30 R   129 W   52 boxes  0  
  cr1_max_f.prc    completed   presses   8 steps   34 R   146 W   52 boxes  0  
  cr1_mid.prc      completed   presses   4 steps   11 R    36 W   12 boxes  0  
  cr1_min.prc      completed   presses   4 steps   15 R    53 W   13 boxes  0  
  cr1_min_f.prc    completed   presses   4 steps   15 R    36 W   12 boxes  0  
  cr1_prep.prc     completed   presses   2 steps    7 R    12 W    0 boxes  0  
  cr1_prime.prc    completed   presses   3 steps    9 R    40 W   12 boxes  0  
  cr1_tup.prc      completed   presses   1 steps    5 R     8 W    1 boxes  0  
  cr1_wb.prc       completed   presses  36 steps  126 R   587 W  235 boxes  0  
  cr1_wb_c.prc     completed   presses  36 steps  126 R   550 W  235 boxes  0  
  cr1_wb_f.prc     completed   presses  36 steps  126 R   587 W  235 boxes  0  
  cr1_wb_sun.prc   completed   presses  36 steps  126 R   587 W  235 boxes  0  

-- registers written (total / with no operator action yet / auto after a button)
  0203 UMT on/off             20    10    10
  0205 Auto_Dega on/of        10     5     5
  0206 Stat_cv on/off         13     0    13
  0207 Dyna_cv on/off         13     0    13
  0300 Service Save          108     0   108
  0301 User Save               8     0     8
  0302 Color Save             42     0    42
  0305 All Reset               6     0     6
  0401 BCM                     6     0     6
  0402 ASC_Adj_Low             3     0     3
  0403 ASC_Adj_Mid             2     0     2
  0404 ASC_Adj_High            6     0     6
  0D00 G2                     30     0     6
  0D01 DRIVE_MAX              13     0    13
  0D02 DRIVE_MIN               6     0     6
  0D03 Reg_8_1 3               1     0     1
  0D04 Reg_8_1 4               1     0     1
  0D05 BRIGHT_CENT             6     0     6
  0D06 BRIGHT_MAX              6     0     6
  0D09 SRGB_CONT              24     0     0
  0D0E PM_CONT_B_1             6     0     6
  0D0F PM_CONT_B_2             6     0     6
  0D11 LCC_NS                 16     0     0
  0D22 HDF_DELAY_LO            3     0     3
  0D24 HDF_DELAY_HI            3     0     3
  0D34 H_SIZE_L_LO             6     0     6
  0D35 H_SIZE_L_MD             6     0     6
  0D37 HLIN_BAL_LO             1     0     1
  0D39 HLIN_BAL_HI             3     0     3
  0D3A H_S_DAC_ORG             6     0     6
  0D3B Reg_8_1 59              6     2     4
  0D3C V_LIN                   6     0     6
  0D3D VLIN_BAL                6     0     6
  0D3F PIN_BAL_LO             12     0     0
  0D40 PIN_BAL_MD              8     0     0
  0D45 VLIN_MAX_FV             6     0     6
  0D49 VAGC                   24     0     0
  0D4C ASC_HFP_O_P             6     0     6
  0D4D ASC_HSBP_O_P            6     0     6
  0D4E ASC_HFP_O_N             6     0     6
  0D4F ASC_HSBP_O_N            6     0     6
  0D53 ASC_ADJ_HS_1            6     0     6
  0D54 ASC_ADJ_HS_2            6     0     6
  0D55 ASC_H_S_1               6     0     6
  0D56 ASC_H_S_2               6     0     6
  0D57 ASC_T_HS_ORG            6     0     6
  0D5A ADJ_V_SIZE              6     0     6
  0D5B VSHP_G_TIME             6     0     6
  0D5D Reg_8_1 93              6     2     4
  0D68 DCONV_SW_FH             3     0     3
  0D6A ABL_SHUTD_L             6     0     6
  0D6B ABL_C_L_93              6     0     6
  0D6C ABL_C_L_50              6     0     6
  0D75 H_DC_D_MIN              3     0     3
  0D76 H_DC_D_MAX              3     0     3
  0D77 HCNV_HT_MIN             3     0     3
  0D78 HCNV_HT_MAX             3     0     3
  0D7B XSC_PIN_TOP            16     0     0
  0D8B GYSC_PIN_T              8     0     0
  0D8D GYSC_CBOW_T             4     0     0
  0D91 XY_DC_W                 3     0     3
  0D92 KB_DC_HST_S             3     0     3
  0D93 KB_DELTA_H              3     0     3
  0D94 KB_DC_FHTX              3     0     3
  0D95 KB_DC_FHTY              3     0     3
  0D96 KB_DC_HST_L             3     0     3
  0D97 KB_DELTA_HR0            3     0     3
  0D9C FUNCTION_SW            18     0    18
  0D9D TABLE_SW               23     4    19
  0D9E LCC_SW                 26     7    19
  0D9F OPERATION_SW           13     0    13
  0DA8 ASC_C_HPHS_G            6     0     6
  0DA9 ASC_C_SCAP_G            6     0     6
  0DAE BCF_G2_CRCT            12     0    12
  0F00 XDC_R01_LO             10     0     2
  0F01 XDC_R11_LO             10     0     2
  0F02 XDC_R21_LO             10     0     2
  0F03 XDC_R31_LO             10     0     2
  0F04 XDC_R41_LO             10     0     2
  0F05 XDC_R51_LO             10     0     2
  0F06 XDC_R61_LO             10     0     2
  0F07 XDC_R71_LO             10     0     2
  0F08 XDC_R81_LO             10     0     2
  0F09 XDC_R02_LO             10     0     2
  0F0A XDC_R12_LO             10     0     2
  0F0B XDC_R22_LO             10     0     2
  0F0C XDC_R32_LO             10     0     2
  0F0D XDC_R42_LO             10     0     2
  0F0E XDC_R52_LO             10     0     2
  0F0F XDC_R62_LO             10     0     2
  0F10 XDC_R72_LO             10     0     2
  0F11 XDC_R82_LO             10     0     2
  0F12 XDC_R03_LO             14     0     2
  0F13 XDC_R13_LO             10     0     2
  0F14 XDC_R23_LO             10     0     2
  0F15 XDC_R33_LO             10     0     2
  0F16 XDC_R43_LO             10     0     2
  0F17 XDC_R53_LO             10     0     2
  0F18 XDC_R63_LO             10     0     2
  0F19 XDC_R73_LO             10     0     2
  0F1A XDC_R83_LO             10     0     2
  0F1B XDC_R04_LO             10     0     2
  0F1C XDC_R14_LO             10     0     2
  0F1D XDC_R24_LO             10     0     2
  0F1E XDC_R34_LO             10     0     2
  0F1F XDC_R44_LO             10     0     2
  0F20 XDC_R54_LO             10     0     2
  0F21 XDC_R64_LO             10     0     2
  0F22 XDC_R74_LO             10     0     2
  0F23 XDC_R84_LO             10     0     2
  0F24 XDC_R05_LO             10     0     2
  0F25 XDC_R15_LO             10     0     2
  0F26 XDC_R25_LO             10     0     2
  0F27 XDC_R35_LO             10     0     2
  0F28 XDC_R45_LO             10     0     2
  0F29 XDC_R55_LO             10     0     2
  0F2A XDC_R65_LO             10     0     2
  0F2B XDC_R75_LO             10     0     2
  0F2C XDC_R85_LO             10     0     2
  0F2D YDC_R01_LO              2     0     2
  0F2E YDC_R11_LO              2     0     2
  0F2F YDC_R21_LO              2     0     2
  0F30 YDC_R31_LO              2     0     2
  0F31 YDC_R41_LO              2     0     2
  0F32 YDC_R51_LO              2     0     2
  0F33 YDC_R61_LO              2     0     2
  0F34 YDC_R71_LO              2     0     2
  0F35 YDC_R81_LO              2     0     2
  0F36 YDC_R02_LO              2     0     2
  0F37 YDC_R12_LO              2     0     2
  0F38 YDC_R22_LO              2     0     2
  0F39 YDC_R32_LO              2     0     2
  0F3A YDC_R42_LO              2     0     2
  0F3B YDC_R52_LO              2     0     2
  0F3C YDC_R62_LO              2     0     2
  0F3D YDC_R72_LO              2     0     2
  0F3E YDC_R82_LO              2     0     2
  0F3F YDC_R03_LO              2     0     2
  0F40 YDC_R13_LO              2     0     2
  0F41 YDC_R23_LO              2     0     2
  0F42 YDC_R33_LO              2     0     2
  0F43 YDC_R43_LO              2     0     2
  0F44 YDC_R53_LO              2     0     2
  0F45 YDC_R63_LO              2     0     2
  0F46 YDC_R73_LO              2     0     2
  0F47 YDC_R83_LO              2     0     2
  0F48 YDC_R04_LO              2     0     2
  0F49 YDC_R14_LO              2     0     2
  0F4A YDC_R24_LO              2     0     2
  0F4B YDC_R34_LO              2     0     2
  0F4C YDC_R44_LO              2     0     2
  0F4D YDC_R54_LO              2     0     2
  0F4E YDC_R64_LO              2     0     2
  0F4F YDC_R74_LO              2     0     2
  0F50 YDC_R84_LO              2     0     2
  0F51 YDC_R05_LO              2     0     2
  0F52 YDC_R15_LO              2     0     2
  0F53 YDC_R25_LO              2     0     2
  0F54 YDC_R35_LO              2     0     2
  0F55 YDC_R45_LO              2     0     2
  0F56 YDC_R55_LO              2     0     2
  0F57 YDC_R65_LO              2     0     2
  0F58 YDC_R75_LO              2     0     2
  0F59 YDC_R85_LO              2     0     2
  0F5A XDC_R01_HI             10     0     2
  0F5B XDC_R11_HI             10     0     2
  0F5C XDC_R21_HI             10     0     2
  0F5D XDC_R31_HI             10     0     2
  0F5E XDC_R41_HI             10     0     2
  0F5F XDC_R51_HI             10     0     2
  0F60 XDC_R61_HI             10     0     2
  0F61 XDC_R71_HI             10     0     2
  0F62 XDC_R81_HI             10     0     2
  0F63 XDC_R02_HI             10     0     2
  0F64 XDC_R12_HI             10     0     2
  0F65 XDC_R22_HI             10     0     2
  0F66 XDC_R32_HI             10     0     2
  0F67 XDC_R42_HI             10     0     2
  0F68 XDC_R52_HI             10     0     2
  0F69 XDC_R62_HI             10     0     2
  0F6A XDC_R72_HI             10     0     2
  0F6B XDC_R82_HI             10     0     2
  0F6C XDC_R03_HI             10     0     2
  0F6D XDC_R13_HI             10     0     2
  0F6E XDC_R23_HI             10     0     2
  0F6F XDC_R33_HI             10     0     2
  0F70 XDC_R43_HI             10     0     2
  0F71 XDC_R53_HI             10     0     2
  0F72 XDC_R63_HI             10     0     2
  0F73 XDC_R73_HI             10     0     2
  0F74 XDC_R83_HI             10     0     2
  0F75 XDC_R04_HI             10     0     2
  0F76 XDC_R14_HI             10     0     2
  0F77 XDC_R24_HI             10     0     2
  0F78 XDC_R34_HI             10     0     2
  0F79 XDC_R44_HI             10     0     2
  0F7A XDC_R54_HI             10     0     2
  0F7B XDC_R64_HI             10     0     2
  0F7C XDC_R74_HI             10     0     2
  0F7D XDC_R84_HI             10     0     2
  0F7E XDC_R05_HI             10     0     2
  0F7F XDC_R15_HI             10     0     2
  0F80 XDC_R25_HI             10     0     2
  0F81 XDC_R35_HI             10     0     2
  0F82 XDC_R45_HI             10     0     2
  0F83 XDC_R55_HI             10     0     2
  0F84 XDC_R65_HI             10     0     2
  0F85 XDC_R75_HI             10     0     2
  0F86 XDC_R85_HI             10     0     2
  0F87 YDC_R01_HI              2     0     2
  0F88 YDC_R11_HI              2     0     2
  0F89 YDC_R21_HI              2     0     2
  0F8A YDC_R31_HI              2     0     2
  0F8B YDC_R41_HI              2     0     2
  0F8C YDC_R51_HI              2     0     2
  0F8D YDC_R61_HI              2     0     2
  0F8E YDC_R71_HI              2     0     2
  0F8F YDC_R81_HI              2     0     2
  0F90 YDC_R02_HI              2     0     2
  0F91 YDC_R12_HI              2     0     2
  0F92 YDC_R22_HI              2     0     2
  0F93 YDC_R32_HI              2     0     2
  0F94 YDC_R42_HI              2     0     2
  0F95 YDC_R52_HI              2     0     2
  0F96 YDC_R62_HI              2     0     2
  0F97 YDC_R72_HI              2     0     2
  0F98 YDC_R82_HI              2     0     2
  0F99 YDC_R03_HI              2     0     2
  0F9A YDC_R13_HI              2     0     2
  0F9B YDC_R23_HI              2     0     2
  0F9C YDC_R33_HI              2     0     2
  0F9D YDC_R43_HI              2     0     2
  0F9E YDC_R53_HI              2     0     2
  0F9F YDC_R63_HI              2     0     2
  0FA0 YDC_R73_HI              2     0     2
  0FA1 YDC_R83_HI              2     0     2
  0FA2 YDC_R04_HI              2     0     2
  0FA3 YDC_R14_HI              2     0     2
  0FA4 YDC_R24_HI              2     0     2
  0FA5 YDC_R34_HI              2     0     2
  0FA6 YDC_R44_HI              2     0     2
  0FA7 YDC_R54_HI              2     0     2
  0FA8 YDC_R64_HI              2     0     2
  0FA9 YDC_R74_HI              2     0     2
  0FAA YDC_R84_HI              2     0     2
  0FAB YDC_R05_HI              2     0     2
  0FAC YDC_R15_HI              2     0     2
  0FAD YDC_R25_HI              2     0     2
  0FAE YDC_R35_HI              2     0     2
  0FAF YDC_R45_HI              2     0     2
  0FB0 YDC_R55_HI              2     0     2
  0FB1 YDC_R65_HI              2     0     2
  0FB2 YDC_R75_HI              2     0     2
  0FB3 YDC_R85_HI              2     0     2
  1001 SHUTDOWN_LOG           13     0    13
  1002 SCAP_FET_STA           13     0    13
  1003 LAST_SHUTDWN           13     0    13
  1004 LAST_MOD_INF           13     0    13
  1005 LAST_FH                13     0    13
  1006 LAST_FV                13     0    13
  1007 LAST_SYC_INF           13     0    13
  1009 HI_L_AGING_T           13     0    13
  1100 R_DRIVE                18     0    18
  1101 G_DRIVE               162     0    18
  1102 B_DRIVE                18     0    18
  1103 R_BKG_B_CENT           90     0    18
  1104 R_BKG_B_MAX            90     0    18
  1105 G_BKG_B_CENT           36     0    36
  1106 G_BKG_B_MAX            18     0    18
  1107 B_BKG_B_CENT           18     0    18
  1108 B_BKG_B_MAX            18     0    18
  1109 CONT_MIN               90     0    18
  110A C_MAX_B_CENT           18     0    18
  110B C_MAX_B_MAX            18     0    18
  110C H_PHASE                50     0     6
  110D H_SIZE                148     0    12
  110E V_CENTER               12     0    12
  110F V_SIZE                 12     0    12
  1110 PIN                    32     0     0
  1118 XSC_DC(H_CNV)          16     0     0
  111C ROTATION               20     0     0
  1124 BCF_R_CRCT              6     0     6
  1125 BCF_G_CRCT              6     0     6
  1126 BCF_B_CRCT              6     0     6
  1128 CONTRAST              232     5   155
  1129 BRIGHTNESS            240     5   163
  1136 COLOR_TEMP              1     0     1
  1137 PICTURE_MODE           31     0    31
  1138 COLOR_INDEX            82     0    82
  1139 COLOR_MODE             37     0    37

-- registers accessed that are not in the command file
  none

-- owner-relevant procedures (fin/tup/wb): writes before any operator action, or after CANCEL/Esc
  cr1_etup.prc: init 0D3B Reg_8_1 59 step 2 code 0x09
  cr1_etup.prc: init 0D5D Reg_8_1 93 step 2 code 0x09
  cr1_etup.prc: init 0D9D TABLE_SW step 2 code 0x09

-- owner-relevant procedures, variants (not golden): A = CANCEL at the first screen (SG 8);
   B = default operator with SG type 9 (eVilla / internal pattern); C(X first) = press first-screen button X,
   then the default operator. Writes are listed as <last operator action> <register> (step code).
  cr1_19tup_f.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_19tup_f.prc B: completed, same 1 writes (handle and value, in order) as with SG type 8
  cr1_19tup_f.prc C(TILT first): completed, 7 writes
      OK 0300 Service Save (code 0x03) x2
      TILT 0D9E LCC_SW (code 0x09)
      slider 0D11 LCC_NS (code 0x01) x4
  cr1_19tup_f.prc C(KEY first): completed, 6 writes
      OK 0300 Service Save (code 0x03) x2
      slider 1112 KEY (code 0x01) x4
  cr1_19tup_f.prc C(PIN first): completed, 21 writes
      OK 0203 UMT on/off (code 0x09)
      OK 0300 Service Save (code 0x03) x3
      PIN 0203 UMT on/off (code 0x09)
      slider 0D3F PIN_BAL_LO (code 0x01) x4
      slider 0D40 PIN_BAL_MD (code 0x01) x4
      slider 1110 PIN (code 0x01) x8
  cr1_19tup_f.prc C(OTHER first): completed, 6 writes
      OK 0300 Service Save (code 0x03) x2
      slider 0D42 S_PIN (code 0x01) x4
  cr1_cv_tup.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_cv_tup.prc B: completed, same 25 writes (handle and value, in order) as with SG type 8
  cr1_etup.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_etup.prc B: completed, same 7 writes (handle and value, in order) as with SG type 8
  cr1_etup.prc C(TILT first): completed, 12 writes
      OK 0300 Service Save (code 0x03) x2
      OK 0D3B Reg_8_1 59 (code 0x09)
      OK 0D5D Reg_8_1 93 (code 0x09)
      OK 0D9D TABLE_SW (code 0x09)
      init 0D3B Reg_8_1 59 (code 0x09)
      init 0D5D Reg_8_1 93 (code 0x09)
      init 0D9D TABLE_SW (code 0x09)
      slider 111C ROTATION (code 0x01) x4
  cr1_etup.prc C(KEY first): completed, 12 writes
      OK 0300 Service Save (code 0x03) x2
      OK 0D3B Reg_8_1 59 (code 0x09)
      OK 0D5D Reg_8_1 93 (code 0x09)
      OK 0D9D TABLE_SW (code 0x09)
      init 0D3B Reg_8_1 59 (code 0x09)
      init 0D5D Reg_8_1 93 (code 0x09)
      init 0D9D TABLE_SW (code 0x09)
      slider 1112 KEY (code 0x01) x4
  cr1_etup.prc C(PIN first): completed, 27 writes
      OK 0300 Service Save (code 0x03) x5
      OK 0D3B Reg_8_1 59 (code 0x09)
      OK 0D5D Reg_8_1 93 (code 0x09)
      OK 0D9D TABLE_SW (code 0x09)
      init 0D3B Reg_8_1 59 (code 0x09)
      init 0D5D Reg_8_1 93 (code 0x09)
      init 0D9D TABLE_SW (code 0x09)
      slider 0D3F PIN_BAL_LO (code 0x01) x4
      slider 0D40 PIN_BAL_MD (code 0x01) x4
      slider 1110 PIN (code 0x01) x8
  cr1_etup.prc C(OTHER first): completed, 12 writes
      OK 0300 Service Save (code 0x03) x2
      OK 0D3B Reg_8_1 59 (code 0x09)
      OK 0D5D Reg_8_1 93 (code 0x09)
      OK 0D9D TABLE_SW (code 0x09)
      init 0D3B Reg_8_1 59 (code 0x09)
      init 0D5D Reg_8_1 93 (code 0x09)
      init 0D9D TABLE_SW (code 0x09)
      slider 0D42 S_PIN (code 0x01) x4
  cr1_fin_21e.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_21e.prc B: completed, same 20 writes (handle and value, in order) as with SG type 8
  cr1_fin_c.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_c.prc B: completed, same 19 writes (handle and value, in order) as with SG type 8
  cr1_fin_dell.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_dell.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_fin_ebrd.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_ebrd.prc B: completed, same 20 writes (handle and value, in order) as with SG type 8
  cr1_fin_fbrd.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_fbrd.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_fin_fuji.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_fuji.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_fin_gbrd.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_gbrd.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_fin_ibm.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_ibm.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_fin_sun.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_fin_sun.prc B: completed, same 18 writes (handle and value, in order) as with SG type 8
  cr1_tup.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_tup.prc B: completed, same 1 writes (handle and value, in order) as with SG type 8
  cr1_tup.prc C(TILT first): completed, 6 writes
      OK 0300 Service Save (code 0x03) x2
      slider 111C ROTATION (code 0x01) x4
  cr1_tup.prc C(KEY first): completed, 6 writes
      OK 0300 Service Save (code 0x03) x2
      slider 1112 KEY (code 0x01) x4
  cr1_tup.prc C(PIN first): completed, 21 writes
      OK 0203 UMT on/off (code 0x09)
      OK 0300 Service Save (code 0x03) x3
      PIN 0203 UMT on/off (code 0x09)
      slider 0D3F PIN_BAL_LO (code 0x01) x4
      slider 0D40 PIN_BAL_MD (code 0x01) x4
      slider 1110 PIN (code 0x01) x8
  cr1_tup.prc C(OTHER first): completed, 6 writes
      OK 0300 Service Save (code 0x03) x2
      slider 0D42 S_PIN (code 0x01) x4
  cr1_wb.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_wb.prc B: completed, same 235 writes (handle and value, in order) as with SG type 8
  cr1_wb_c.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_wb_c.prc B: completed, same 235 writes (handle and value, in order) as with SG type 8
  cr1_wb_f.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_wb_f.prc B: completed, same 235 writes (handle and value, in order) as with SG type 8
  cr1_wb_sun.prc A: completed, 0 writes after the CANCEL/Esc press
  cr1_wb_sun.prc B: completed, same 235 writes (handle and value, in order) as with SG type 8

== G1 (model 9186)
  g1_bkg_brt.prc   completed   presses   2 steps    6 R    16 W    4 boxes  0  
  g1_conv.prc      completed   presses   5 steps   13 R    64 W   23 boxes  0  
  g1_fcs.prc       completed   presses   8 steps   10 R    32 W    0 boxes  0  
  g1_fcs_fbrd.prc  completed   presses   8 steps   10 R    32 W    0 boxes  0  
  g1_fcs_sgi.prc   completed   presses   8 steps   10 R    32 W    0 boxes  0  
  g1_fcs_sun.prc   completed   presses   8 steps   10 R    32 W    0 boxes  0  
  g1_fin_brd.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_cpq.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_ebrd.prc  completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_eoem.prc  completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_fbrd.prc  completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_fuji.prc  completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_ibm.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_oem.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_sgi.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fin_sun.prc   completed   presses   2 steps    6 R    16 W   16 boxes  0  
  g1_fpre.prc      completed   presses   2 steps    5 R    12 W    0 boxes  0  
  g1_ld.prc        completed   presses   6 steps   11 R    41 W   10 boxes  0  
  g1_ld_sgi.prc    completed   presses   6 steps   11 R    41 W   10 boxes  0  
  g1_ld_sun.prc    completed   presses   6 steps   11 R    41 W   10 boxes  0  
  g1_max.prc       completed   presses   7 steps   33 R   136 W   43 boxes  0  
  g1_mid.prc       completed   presses   5 steps    9 R    35 W   14 boxes  0  
  g1_min.prc       completed   presses   5 steps    9 R    35 W   14 boxes  0  
  g1_prep.prc      completed   presses   2 steps    7 R    12 W    0 boxes  0  
  g1_prime.prc     completed   presses   3 steps    7 R    35 W   10 boxes  0  
  g1_prime_sgi.prc completed   presses   3 steps    7 R    35 W   10 boxes  0  
  g1_prime_sun.prc completed   presses   3 steps    7 R    35 W   10 boxes  0  
  g1_tup.prc       completed   presses   1 steps    3 R     4 W    0 boxes  0  
  g1_vdc.prc       completed   presses   5 steps   14 R    52 W   15 boxes  0  
  g1_wb.prc        completed   presses  42 steps  180 R   700 W  291 boxes  0  
  g1_wb2.prc       completed   presses  42 steps  180 R   700 W  291 boxes  0  
  g1_wb_cpq.prc    completed   presses  42 steps  180 R   700 W  291 boxes  0  
  g1_wb_fbrd.prc   completed   presses  42 steps  180 R   700 W  291 boxes  0  
  g1_wb_siem.prc   completed   presses  42 steps  180 R   700 W  291 boxes  0  
  g1_wb_sun.prc    completed   presses  42 steps  180 R   700 W  291 boxes  0  

-- registers written (total / with no operator action yet / auto after a button)
  0100 Service Save           67     0    67
  0101 User Save               9     0     9
  0102 Color Save             36     0    36
  0200 G2                     30     0     6
  0201 DRV_ZERO_LEVEL          6     0     6
  0202 DRIVE_MIN              12     0    12
  0203 DRIVE_MAX              12     0    12
  0206 SRGB_CONT               6     0     6
  0210 OSD_ENLARGE_LIN         1     0     1
  0215 R_DRV_CONT_MIN         38     0    22
  0216 R_DRV_CONT_MAX         50     0    18
  0217 G_DRV_CONT_MIN         36     0    36
  0218 G_DRV_CONT_MAX         18     0    18
  0219 B_DRV_CONT_MIN         88     0    32
  021A B_DRV_CONT_MAX        130     0    18
  021B R_BKG_BRT_CENT         24     0    24
  021C R_BKG_BRT_MAX          90     0    18
  021D G_BKG_BRT_CENT         42     0    18
  021E G_BKG_BRT_MAX          18     0    18
  021F B_BKG_BRT_CENT         96     0    24
  0220 B_BKG_BRT_MAX          18     0    18
  0221 CONT_MIN               36     0    36
  0222 CON_MAX_BR_CENT        18     0    18
  0223 CON_MAX_BRT_MAX        18     0    18
  0224 BRIGHTNESS_CENT        24     0    24
  0225 BRIGHTNESS_MAX         18     0    18
  022D USER_COLOR_FLAG         6     0     6
  022F COLOR_MODE              6     0     6
  0234 LCC_NS                 12     0     0
  0264 V_BLK_WIDTH_MIN         1     0     1
  0265 V_BLK_WIDTH_MAX         1     0     1
  0267 H_PHASE                 3     0     3
  0268 H_SIZE                 42     0     2
  0269 V_CENTER               14     0     2
  026A V_SIZE                  2     0     2
  026B PIN                    12     0     0
  026D KEY                    12     0     0
  0271 H_CENT_LO_FH            4     0     0
  0272 H_CENT_MD_FH            4     0     0
  0273 H_LIN_MD_FH             1     0     1
  0274 H_CENT_HI_FH            4     0     0
  0276 H_LIN_LO_FH             1     0     1
  0278 H_PHASE_SHIFT           4     0     0
  0279 H_SIZE_ORIGIN           1     0     1
  027B VDC_MODE               14     0    14
  027C VDC_INIT_1              4     0     0
  027D VDC_INIT_2              4     0     0
  029B ASC_HFP_OFFSET          1     0     1
  029C ASC_MEAS_TOL            1     0     1
  029D ASC_HSBP_OFFSET         1     0     1
  02A2 ASC_ADJ_H_SIZ_1         1     0     1
  02A3 ASC_ADJ_H_SIZ_2         1     0     1
  02A4 ASC_H_SIZE_1            1     0     1
  02A5 ASC_H_SIZE_2            1     0     1
  02AA ASC_HSIZE_43            1     0     1
  02AB ASC_HSIZE_54            1     0     1
  02AC ASC_HPHS_DEF            1     0     1
  02AD ASC_HPHS_PLUS           1     0     1
  02AE ASC_DISABLE_ACT         1     0     1
  02AF ADJ_V_SIZE              1     0     1
  02B0 ZM_ADJ_V_SIZE_1         1     0     1
  02B1 ZM_ADJ_V_SIZE_2         1     0     1
  02B2 ZM_V_SIZE_1             1     0     1
  02B3 ZM_V_SIZE_2             1     0     1
  02B4 ZM_V_ACT_RATIO          1     0     1
  02B6 BCF_R_CRCT              6     0     6
  02B7 BCF_G_CRCT              6     0     6
  02B8 BCF_B_CRCT              6     0     6
  02B9 CONTRAST              355     3   184
  02BA BRIGHTNESS            342     0   198
  02BB COLOR_INDEX           100     0   100
  02BC H_CONV                  9     0     1
  02BD V_CONV                  1     0     1
  02DB ABL_SHUTDW_LMT          6     0     6
  02DC ABL_CONT_LIMIT          6     0     6
  02F1 SHUTDOWN_LOG_0         10     0    10
  02F2 SHUTDOWN_LOG_1         10     0    10
  02F3 N_FACT_PRESET          10     0    10
  02F4 NEXT_USER_MODE         10     0    10
  02F5 FUNCTION_SW            16     3    13
  02F6 CHARACTER_SW           10     0    10
  02F7 TABLE_SW               10     0    10
  02F8 LCC_SW                 16     3    13
  02F9 OPERATION_TYPE         10     0    10
  02FA OSD_TYPE               10     0    10
  02FB KEY_PAD_TYPE           10     0    10
  0701 Beam Current            6     0     6
  0702 ASC_HPHS_LOW            1     0     1
  0703 ASC_HPHS_MID            1     0     1
  0704 ASC_HPHS_HI             1     0     1

-- registers accessed that are not in the command file
  none

-- owner-relevant procedures (fin/tup/wb): writes before any operator action, or after CANCEL/Esc
  none

-- owner-relevant procedures, variants (not golden): A = CANCEL at the first screen (SG 8);
   B = default operator with SG type 9 (eVilla / internal pattern); C(X first) = press first-screen button X,
   then the default operator. Writes are listed as <last operator action> <register> (step code).
  g1_fin_brd.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_brd.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_cpq.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_cpq.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_ebrd.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_ebrd.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_eoem.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_eoem.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_fbrd.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_fbrd.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_fuji.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_fuji.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_ibm.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_ibm.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_oem.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_oem.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_sgi.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_sgi.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_fin_sun.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_fin_sun.prc B: completed, same 16 writes (handle and value, in order) as with SG type 8
  g1_tup.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_tup.prc B: completed, same 0 writes (handle and value, in order) as with SG type 8
  g1_tup.prc C(TILT first): completed, 5 writes
      OK 0100 Service Save (code 0x03)
      slider 02C0 TILT (code 0x01) x4
  g1_tup.prc C(KEY first): completed, 5 writes
      OK 0100 Service Save (code 0x03)
      slider 026D KEY (code 0x01) x4
  g1_tup.prc C(PIN first): completed, 20 writes
      OK 0100 Service Save (code 0x03) x4
      slider 026B PIN (code 0x01) x16
  g1_tup.prc C(OTHER first): completed, 5 writes
      OK 0100 Service Save (code 0x03)
      slider 028E S_PIN (code 0x01) x4
  g1_wb.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
  g1_wb2.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb2.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
  g1_wb_cpq.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb_cpq.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
  g1_wb_fbrd.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb_fbrd.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
  g1_wb_siem.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb_siem.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
  g1_wb_sun.prc A: completed, 0 writes after the CANCEL/Esc press
  g1_wb_sun.prc B: completed, same 291 writes (handle and value, in order) as with SG type 8
```

## Wave 3 safety (2026-12-17): prc_hook group byte fix (review finding T1)

`src/core/integ/prc_hook.cpp` `SimPrcHost::SetGroupModeIndex` set GRP byte **+0x12** for every group with a
nonzero +0x10 field. The original (JobPolaritySweep 0x437ea5 / JobPolarityShow 0x4383da) copies the group
to `local_84` (ebp-0x84) and sets `local_6e` (ebp-0x6e), i.e. **+0x16** = arg B, the byte CEcsBus uses as
Transact's arg B; the real host `src/ui/StepDlg.cpp` already used +0x16. Fixed to `raw[0x16]`.

**Which goldens changed: none of the existing 94.** SetGroupModeIndex is only called by step codes 0x1E/0x1F,
and no CR1 or G1 procedure contains one (checked over every shipped .prc with `tools/prc.py`: the only
files with these steps are `D1/d1_hinv.prc` and `V3/v3_hinv.prc`, step 3 = 0x1E, step 5 = 0x1F). The 86
CR1/G1 procedure goldens and the 8 scenario goldens were byte-compared with a backup taken before the
change: identical, not rewritten. So the old +0x12 bug never reached any golden; it was untested rather
than pinned wrong.

**New goldens** (so the fix is covered): `tests/integ/test_prc_polarity.cpp`, test
`prc_polarity_steps_set_group_argb`, runs `d1_hinv.prc` on model 3406 (D1.chs) and `v3_hinv.prc` on
model 3445 (V3.chs) and writes `tests/integ/golden/prc/d1_hinv_3406.txt` and `v3_hinv_3445.txt`.
Because the simulated monitor answers 0 everywhere, the mode-count register 0x0271 would make the sweep
loop run zero times; the test first writes 3 to it (that write and its read-back are the first two
exchanges of each golden log), so the sweep and the show both run modes 0, 1, 2. The test also checks
that afterwards each of the 7 groups with a nonzero +0x10 has +0x16 = 2 (the last mode, review S6: it
is never restored) and that no other GRP byte changed (+0x12 included). Cross-check: with +0x12 put back,
the test fails (the +0x16 checks, "GRP n byte +0x12 changed", and both goldens differ), i.e. the
UMT-block reads and toggle writes inside the sweep address arg B = mode only with the fix.

UNSURE (simulator, not the fix): in these D1/V3 runs the status reads 0705/0706 (ShowSignalStatus) return
0x20000002 (reply-format check) on the SimMonitor. Probably a reply-template modelling difference of
SimMonitor for those D1/V3 read commands (not investigated); it only affects the status line text in
these two goldens.

`mingw32-make test-integ`: 16 tests, 0 failed checks, no warnings (86 CR1/G1 procedures + 2 polarity runs).
Strict writes (`docs/rebuild_ecs.md` "Wave 3 safety") stay at their default OFF in every integ test, so
no golden depends on the new switch.
