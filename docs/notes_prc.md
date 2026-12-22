# .prc procedure files and the procedure interpreter

Source: windas.exe.bak only (decomp/raw plus capstone checks of the format-string pushes Ghidra dropped).
Parser/dumper: `tools/prc.py`. CR1 dump: `docs/dump_cr1_prc.txt`.

Confidence overall: **sure** for the file layout, the loader, the step loop and the field offsets of every
step type (all read straight from the code). **likely/guess** for some step meanings where the exe has no
name string (marked `?`) and for the purpose of a few fields (marked UNSURE below).

## 1. Result of the all-files check

`python -I tools/prc.py --check original/windas/WinDAS` → **501 files, 0 problems.**

Every file:
- is an exact multiple of 0x80 bytes, at most 256 records (= loader limit 1 header + 255 steps);
- has header `step_count` == number of records − 1;
- has header bytes 0x2C..0x7F all 0xCD, step byte 0x18 = 0xCD and step bytes 0x7E..0x7F = 0xCD;
- uses only known step codes, and ends with exactly one 0x28 (END) record;
- has every jump target ≤ step_count, and every JOB_MATH string < 60 chars.

Byte accounting over all 2,744,960 bytes: 1,085,362 are read by the exe; of the rest, 1,304,974 are
0xCD heap fill, 143,525 are 0x00 padding, 211,099 are stale editor data. "Stale" bytes all sit in areas
the exe does not read for that step type. They look like data the editor (DasEdit) left behind from an
earlier step type in the same slot, or from a longer earlier name. Each record seems to be one union
struct that is written to disk whole. Use `--raw` to print them. No file has unexplained structure.

## 2. Where the code is

Flow, from menu to step execution:

1. Menu handlers set `g_prcListMode` (0x46058c): 0x41d33a = 1 (adjustment procedures), 0x41d3ab = 2
   (touch-up), 0x41d67f = 3 (DCnv, the files named `*dcnv.PRC`).
2. Procedure list dialog, `OnInitDialog` 0x42abbe. The list of procedure names comes from the chassis/model
   data loaded by 0x41fbb8 (`====PRC_DATA====`: up to 30 adjustment names at +0x7ed8 (count at +0x7ed4),
   up to 5 touch-up names at +0x80bc (count at +0x80b8), 16 bytes per name). For each name it builds
   `<dir> + name + ".PRC"` into `g_prcPath` 0x460654, opens the file, reads **only the 0x80-byte header**,
   and lists `"%2d:%-12s:" + "%-30s"(header+0x0C)`. If the open fails it shows `"%s.prc file is not opend."`.
   Mode 2 skips names ending in `dcnv.PRC` (0x406e00, Right(8) compare); mode 3 keeps only those (0x406da0).
   UNSURE: the exact directory prefix in `0x460650`. It is built from GetModuleFileName plus a constant;
   the files live in `WinDAS\<chassis>\`.
3. Select: 0x42d197 → 0x42b8f2. This rebuilds the path, runs `DoModal` on the **runner dialog** (ctor 0x42d584,
   object 0x84b0 bytes), marks the procedure done (`0x45ffac[i]=1`) and redraws the list with an
   "Adjusted procedure" section.
4. Runner `OnInitDialog` 0x42e3e7: lays out the controls, points `this+0x8360` at `this+0x15e` (record array),
   presets every slot 1..255 with `name[0]=0, op=0x63`, clears V-flags and the reserve list, calls the
   **loader 0x42f074**, sets `g_stepCount` (0x46035a) = header.step_count, `g_curStep` (0x46035c) = 1,
   then calls the **step loop 0x42f85f**.
5. Loader 0x42f074: `CFile::Open(g_prcPath)`, `Read(rec[0], 0x80)`, then for i = 1..255:
   `Read(rec[i], 0x80)` until a short read. **In memory each record takes 0x82 bytes** (stride 0x82). The
   two extra bytes per slot are never filled and never read. Window title = `"%-15s"(path) " %-12s:"
   "%-30s"(title)`. No other header field is checked: chassis name, size and count are not validated.

## 3. File layout

### Header (record 0, 0x80 bytes)
| Off | Size | Type | Meaning | Read by exe? |
|---|---|---|---|---|
| 0x00 | 0x0C | char[12] | chassis file name, e.g. `CR1.chs`, NUL-terminated; after the NUL: 0x00 or 0xCD | **no** (only DasEdit uses it). UNSURE whether it is char[12] or char[8]+pad; the longest seen is `19N3P.chs` (10 bytes with NUL) |
| 0x0C | 0x1E | char[30] | procedure title, NUL-terminated, zero-padded | yes (`%-30s` in list and window title) |
| 0x2A | 2 | int16 | `step_count` = number of step records **including** the final END record | yes → `g_stepCount` |
| 0x2C | 0x54 | — | 0xCD fill (uninitialized) | no |

### Step record (records 1..N, 0x80 bytes)
| Off | Size | Type | Meaning |
|---|---|---|---|
| 0x00 | 0x14 | char[20] | step name shown as `" %-20s"`. Bytes after the NUL are padding or stale. name[0]=0 just means "no name"; the step still runs |
| 0x14 | 1 | u8 | **signal (timing) no.** for the pattern generator. 1..n = preset (n = model+0x10), 101..100+m = user timing (m = model+0x12), 201 (0xC9) = the model's default timing (model+0x14), 255 = leave unchanged. Others: error box `SIGNAL No.[%3d] is not allowed` |
| 0x15 | 1 | u8 | **pattern no.** 0..16, 255 = unchanged. 14 is special: IRE=100, box=50, sends pattern 13 (0x435381) |
| 0x16 | 1 | u8 | **RGB/colour no.** 0..6 or 10..16 (≥10: subtract 10 and set a second flag 0x460360), 255 = unchanged. With SG type 9 only 0 and 3 do anything (0x42f27d toggles registers inside the monitor) |
| 0x17 | 1 | u8 | **wait code** before the step runs: 1..40 → 10 ms … 30 s (table in tools/prc.py `WAIT_MS`, switch at 0x435867); other values = no wait |
| 0x18 | 1 | — | always 0xCD, never read (padding) |
| 0x19 | 1 | u8 | **step code ("JOB")**, see the table below |
| 0x1A | 0x64 | union | parameters, layout depends on the step code |
| 0x7E | 2 | — | always 0xCD, never read (the union is 0x64 bytes) |

Register ids are u16 little-endian: high byte = register group, low byte = index in group. They are resolved
by `FUN_0040d07e(group)+index` against the command table (`RegRead` 0x40b8d0 / `RegWrite` 0x40ba83 →
0x40c637 / 0x40c1c0 → `CEcsPort::Transact` 0x40dab2). The dump prints them as `GG:II`.
Message ids are u16: high byte 'A'..'R' picks the message table (probably `windas_a.msg`..`windas_r.msg`),
low byte is the index (0x421da8). The dump prints e.g. `B67`.

### Common "screen" block (step codes 1, 2, 0x1B–0x1F)
| Off | Type | Meaning |
|---|---|---|
| 0x1A | u16[8] | message ids shown in the text pane, ending at 0xFFFF |
| 0x2A | u8[5] | button ids for F1..F5, ending at 0. Labels: 0 NON, 1 OK, 2 CANCEL, 3 READJUST, 4 FAIL_INFO, 5 TEST, 6 BYPASS, 7 CONTINUE, 8 VERIFY, 9 MAGENTA, 10 WHITE, 11 PIN, 12 KEY, 13 TILT, 14 OTHER, 15 LCC, 16 ADJUST, 17 PREVIOUS, 18 RED, 19 GREEN, 20 BLUE, 21 NEXT, 22 HIGH, 23 LOW (0x42d3ed) |
| 0x2F | u8[5] | jump target (step no.) for each button. 0 = next step. Button id 2 (CANCEL) always closes the dialog |

## 4. Step codes

"Waits" = the loop stops after the step and waits for an F-key/button (`g_autoAdvance`=0). Every other code
runs and moves on, except in debug mode (0x460696), where every step stops with OK/CANCEL.
Names in capitals without `?` are the exe's own log strings (`=== JOB_xxx done ===`). Names with `?` are ours.
Handler = the case in `ExecStep` 0x4302e2 unless stated.

| Code | Name | Waits | Parameters (offsets in the record) | What it does | Helpers |
|---|---|---|---|---|---|
| 0x01 | ADJUST? | yes | common block; 0x34 u16[8] registers to adjust (list ends at the first value < 1) | Shows the messages and up to 8 sliders. Each slider reads its register, takes its range from the command table, and writes on every change (0x436cc3 → RegWrite). A linked register from the model table (model+0x548/+0x5ac) gets the same value | 0x433f40, 0x434682(0), 0x433b56, 0x436cc3 |
| 0x02 | MESSAGE? | yes | common block | Messages and buttons only (operator instruction or question) | 0x433f40, 0x433b56 |
| 0x03 | JOB_SERVICE_SAVE | no | — | RegWrite(model+0x14 register, 0); "not registered" if that register is 0 | 0x40ba83 |
| 0x04 | JOB_USER_SAVE | no | — | same with model+0x16 | |
| 0x05 | JOB_COLOR_SAVE | no | — | same with model+0x22 | |
| 0x06 | JOB_AUDIO_SAVE | no | — | same with model+0x18 (not used in any file) | |
| 0x07 | JOB_READ | no | 0x1A u16[25] regs (end 0xFFFF); 0x4C u8[25] V index | V[idx[i]] = RegRead(reg[i]); idx must be 1..100 | 0x40b8d0 |
| 0x08 | JOB_WRITE | no | same layout | RegWrite(reg[i], V[idx[i]]); error if V was never set | 0x40ba83 |
| 0x09 | JOB_REG_WRITE | no | 0x1A u16[25] regs; 0x4C s16[25] values | RegWrite(reg[i], value[i]) | 0x40ba83 |
| 0x0A | JOB_FACTORY | no | — | modal dialog: SG type 9 → dialog at 0x415740, else 0x410b9f | |
| 0x0B | JOB_FAIL_INFO | no | — | modal dialog 0x4186c0 | |
| 0x0C | JOB_MATH | no | 0x1A char[] expression, NUL-terminated | Parses `Vn=expr` with + − * / & and ( ). Each V token becomes its value (0 if unset), the expression is converted to RPN and evaluated in float, and `V[n]=ftol(result)` for n 1..99 | 0x435ddf |
| 0x0D | SKIP? | no | — | logs `=== SKIP done ===`. Unlike every other code, it skips the SG/wait prologue | in 0x42f85f |
| 0x0E | JOB_ABL | no | 0x1A u8 V index | V[idx] = RegRead(model+0x28 register) | |
| 0x0F | JOB_RSV_SET | no | 0x1A u16[25] regs | copies the list to the reserve list 0x46013c | |
| 0x10 | JOB_RSV_READ | no | — | reads each reserve register into 0x460108, sets "reserve valid" 0x460106 | |
| 0x11 | JOB_RSV_WRITE | no | — | writes 0x460108 back to the reserve registers (only if valid) | |
| 0x12 | JOB_RGB_MIN_JMP | no (jumps) | 0x1A u16[3] regs; 0x20 u8[3] step nos. | reads the 3 registers and jumps to the step paired with the smallest value. Each target must be 1..step_count−1 | |
| 0x13 | JOB_RGB_MAX_JMP | no (jumps) | same | same, largest value. (Its error text says "Write access" but it reads) | |
| 0x14 | JOB_IRE_SET | no | 0x1A s16 IRE 0..100; 0x1C s16 box % 0..100 | sets generator window level and size, pattern 13; SG type 8 shows a dialog | 0x43efa8 |
| 0x15 | JOB_MAX_MIN | no | 0x1A s16 mode (1 = max, 2 = min); 0x1C u8[25] V list (end 0); 0x35 u8 result V | V[result] = max or min of the V list | |
| 0x16 | JOB_SG_SET | no | 0x1A u16 register; 0x1C/0x1E/0x20 u16 registers A/B/C | if 0x1A ≠ 0xFFFF: RegWrite(reg, 1). A/B/C (if ≠ 0xFFFF) are stored in this+0x13e/0x140/0x142 and later toggled by 0x42f27d to produce colours when SG type is 9. UNSURE: what A/B/C are (probably the monitor's internal R/G/B or test-pattern switches) | 0x42f27d |
| 0x17 | JOB_DCNV_COND | no | 0x1A u8 grid columns; 0x1B u8 grid rows; 0x1C u8[15] per-row jump; 0x36 u16 reset register | draws a convergence grid ((cols+1)×(rows+1) cells, 0x40a7c8) and sets "DCNV condition set" 0x4600fc. Row jump[y−1] becomes the target of a BYPASS button (id 6) in slot 4 of DCNV_ADJUST steps on row y (0x433f40). The reset register gets 0 written by 0x40ab9a | |
| 0x18 | JOB_DCNV_RST | no | 0x1A u16[11] base registers (end 0); 0x30 s16[11] values; 0x46 u8[11] counts | for each i: RegWrite(base+k, value) for k < count. CR1: 128 → 180 registers from 0F:00 | |
| 0x19 | DCNV_ADJUST? | yes | 0x1A u8 x; 0x1B u8 y; 0x1C u16[8] adjust registers; 0x2C u8[5] buttons; 0x31 u8[5] jumps; 0x36 u16[5] messages | convergence-point adjust at grid cell (x,y); sliders like ADJUST. Special jumps: PREVIOUS (17) in slot 3 → previous step; BYPASS in slot 4 → row jump; button 14 in slot 5 → current step. If no JOB_DCNV_COND has run: error box, only 2 buttons | 0x433f40 |
| 0x1A | DCNV_TABLE? | no (handled in 0x42f85f) | 0x1A s16 column 1..4; 0x1C u16[48] | fills one column of the 48×4 table 0x460368. 0x434c47 uses it to jump to the DCNV_ADJUST step whose first register matches an entry | 0x434c47 |
| 0x1B | ADJUST_MONITOR? | yes | common; 0x34 u16[8] adjust regs; 0x44 u16[8] read-back regs (only 4 used); 0x54 s16[8] delay ms per read-back | ADJUST plus up to 4 read-back registers, re-read (after the delay) on each change | 0x434682(1), 0x4342e8 |
| 0x1C | PRODUCT_INFO? | yes | common; 0x34 u16 year reg; 0x36 u16 week reg; 0x38 u16[4] serial regs | YEAR/WEEK/SERIAL entry. On a button press (0x434f0b): year−1990 → year reg, week 0..53 → week reg, serial as 4 bytes LSB first | 0x43456f, 0x434f0b |
| 0x1D | ADJUST_RESULT? | yes | common; 0x34 u16[8] adjust regs; 0x46 u16[2] read-back regs; 0x4A u16 trigger reg; 0x4C s16 trigger value | ADJUST. After each change: RegWrite(trigger, value), 300 ms wait, show the 2 read-back regs ("Result") | 0x4342e8, 0x436cc3 |
| 0x1E | POLARITY_SWEEP? | yes | common | per-mode loop over a model table (0x460660, 0x21c-byte entries): reads registers and flips one; logs `===== %s =====`. UNSURE: what it is for (sync polarity?) | 0x437ea5 |
| 0x1F | POLARITY_SHOW? | yes | common | similar loop, logs `Mode1 Polality(H) : %d` | 0x4383da |
| 0x28 | END? | — | — | last record of every file. Never executed: the loop stops once `g_curStep >= step_count`, and this record is at index step_count | — |
| 0x63 | (empty) | — | — | value preset into unused memory slots. Treated like SKIP. Never on disk | — |

Codes 0x20–0x27 and 0x29–0x62 are not handled: they fall through the switch and act like a step with no
action plus auto-advance. None occur in the files.

## 5. Step loop (0x42f85f), per pass
1. Show `" Step No = %3d "` and the step name. If `cur >= step_count`, finish: in debug mode, if cur == count,
   show "Debug Mode : Procedure END"; if cur > count, show `JUMP NO is NG / PRC JMP NO / PRC END NO`. Then close
   the dialog (vtable+0xCC; UNSURE whether that is OnOK or OnCancel).
2. Codes 0x0D and 0x63: log "SKIP done", auto-advance.
3. Otherwise run the prologue:
   - pattern generator: if SG type (0x4606b8) is 9, use the internal colour toggle 0x42f27d(rgb); otherwise
     `SgSet(signal, pattern, rgb)` 0x435381;
   - `Wait(code)` 0x435867;
   - `ShowSignalStatus` 0x42fde8, which reads the model's sync/H-freq/V-freq/mode registers over the ECS link
     **every step**;
   - reset the UI.
4. Decide whether to wait: codes 1, 2, 0x19, 0x1B–0x1F wait; everything else auto-advances (0x0A/0x0B count as
   waiting in debug mode). Code 0x1A is handled here directly.
5. `ExecStep` 0x4302e2.
6. If auto-advancing: `cur++` and go back to 1. If waiting: return, and the dialog waits for input.

Input (PreTranslateMessage 0x437a15):
- F1..F5 (VK 0x70–0x74) press button slots 1–5. 'K', 'C', 'J' press the slot holding OK, CANCEL, READJUST.
- Enter presses the focused slot.
- PgUp/PgDn/Home/End/Up/Down step the active slider by ±20, ±32000 or ±1.
- Esc closes the dialog.

A slot press (0x434e11): button 2 closes the dialog. Otherwise `cur = jump`, or `cur+1` if jump is 0, and the
loop runs again. (0x434d8f sets OK with jump 0 to cur+1 and CANCEL's jump to 0.)

Interpreter state: V[1..100] s16 at 0x4601d8 with set-flags at 0x460170; reserve regs 0x46013c (25) and
values 0x460108; button ids 0x460350[5] and jumps 0x460344[5]; message ids 0x460334[8]; adjust regs
0x460324[8]; read-back regs 0x460314 and delays 0x460304; DCNV table 0x460368.

## 6. Quirks in the original (keep them in a faithful rebuild)
- DCNV_ADJUST copies only 5 message ids, but the message display reads up to 8 from 0x460334, so entries
  5–7 can be left over from an earlier step unless the 6th entry happens to be 0xFFFF. In the files, the
  editor always writes a 6th word (0x40), but the exe does not copy it. UNSURE whether this shows in practice.
- JOB_MATH copies the expression with `strcpy` into a 60-byte stack buffer (the field allows 100 bytes).
  No file comes close.
- JOB_MATH can store only into V1..V99; JOB_READ and JOB_ABL accept V1..V100.
- The step count includes the END record, so the last real step is step_count−1. A button jump to step_count
  ends the procedure normally; RGB_MIN/MAX jumps reject it.
- On a code-1 step with no adjust registers, the slider list stops at the first value < 1, so register id
  0x0000 can never be adjusted.

## 7. Proposed NAMES (address | name | confidence | evidence)
| Address | Name | Conf. | Evidence |
|---|---|---|---|
| 0x41d33a | `OnMenuAdjustProcedures` (prc list mode 1) | likely | sets 0x46058c=1 |
| 0x41d3ab | `OnMenuTouchUp` (mode 2) | likely | sets 0x46058c=2; list header "Touch up procedure" |
| 0x41d67f | `OnMenuDcnv` (mode 3) | likely | sets 0x46058c=3; `dcnv.PRC` filter |
| 0x41fbb8 | `SerializePrcList` (part of chassis/model loader) | guess | uses `====PRC_DATA====`, reads +0x7ed4/+0x7ed8/+0x80b8/+0x80bc |
| 0x42abbe | `CPrcSelectDlg::OnInitDialog` | likely | reads 0x80-byte header of each .prc, the "not opend" message |
| 0x42b8f2 | `CPrcSelectDlg::RunSelected` | likely | builds path, DoModal of the runner, "Adjusted procedure" list |
| 0x42d197 | `CPrcSelectDlg::OnOK` (or list double-click) | guess | gets the selection, calls 0x42b8f2 |
| 0x42d3ed | `InitPrcButtonLabels` (static init) | sure | 24 CStrings NON..LOW into 0x46009c |
| 0x42d584 | `CPrcRunDlg::CPrcRunDlg` | likely | constructs the 0x84b0-byte dialog used by 0x42b8f2 |
| 0x42dd67 | `CPrcRunDlg::~CPrcRunDlg` | guess | paired with the ctor on every exit path |
| 0x42e3e7 | `CPrcRunDlg::OnInitDialog` | sure | layout, record presets, calls loader + loop |
| 0x42f074 | `CPrcRunDlg::LoadPrc` | sure | CFile reads 0x80 into stride-0x82 array |
| 0x42f85f | `CPrcRunDlg::RunSteps` | sure | step loop described above |
| 0x42f27d | `CPrcRunDlg::SetInternalColor(rgb)` | guess | toggles 3 registers by state for rgb 0/3 |
| 0x42fde8 | `CPrcRunDlg::ShowSignalStatus` | likely | Sync/HFre/VFre/Mode strings from model registers |
| 0x4302e2 | `CPrcRunDlg::ExecStep` | sure | switch on byte 0x19, JOB_xxx strings |
| 0x433b56 | `CPrcRunDlg::ShowMessages` | likely | message id → 0x421da8 text → log pane |
| 0x433f40 | `CPrcRunDlg::ShowButtons` | likely | sets F-key button labels and jumps |
| 0x434615 | `CPrcRunDlg::HideProductInfo` | likely | hides the YEAR/WEEK/SERIAL edits |
| 0x43456f | `CPrcRunDlg::ShowProductInfo` | likely | YEAR/WEEK/SERIAL labels |
| 0x434682 | `CPrcRunDlg::SetupSliders(wideSpacing)` | likely | reads regs, sets scroll range and position |
| 0x4342e8 | `CPrcRunDlg::ShowReadback` | likely | reads 0x460314 regs, trigger write for 0x1D |
| 0x434c47 | `CPrcRunDlg::DcnvJumpFromTable` | guess | searches code-0x19 steps for a table entry |
| 0x434d8f | `FixupButtonJumps` | likely | OK/0 → cur+1, CANCEL → 0 |
| 0x434e11 | `CPrcRunDlg::OnStepButton(slot)` | sure | close / jump / next, then RunSteps |
| 0x434f0b | `CPrcRunDlg::WriteProductInfo` | likely | "Product Year/Week Err!", 4 serial bytes |
| 0x435381 | `SgSetSignalPatternRgb(sig,pat,rgb)` | likely | "SIGNAL/PATTERN/RGB No. is not allowed" |
| 0x435867 | `PrcWait(code)` | sure | Sleep table 10 ms..30 s |
| 0x435ddf | `CPrcRunDlg::JobMath(expr)` | sure | tokenizer, RPN, `V%-3d:Value = %-6d` |
| 0x436cc3 | `CPrcRunDlg::ApplySliderStep` | likely | step sizes ±1/±20/±32000, RegWrite of the adjust reg |
| 0x437a15 | `CPrcRunDlg::PreTranslateMessage` | sure | F1–F5, Enter, Esc, PgUp... |
| 0x437ea5 | `CPrcRunDlg::JobPolaritySweep` | guess | model table 0x460660 loop, writes inverted value |
| 0x4383da | `CPrcRunDlg::JobPolarityShow` | guess | "Mode1 Polality(H)" |
| 0x40b8d0 | `CEcsPort::RegRead(regId, &val, flag)` | likely | group/index lookup, 2 tries of 0x40c637 |
| 0x40ba83 | `CEcsPort::RegWrite(regId, val, flag)` | likely | same, 0x40c1c0 → Transact 0x40dab2 |
| 0x40c1c0 | `CEcsPort::RegWriteRaw` | guess | calls 0x40dab2 |
| 0x40c637 | `CEcsPort::RegReadRaw` | guess | called by 0x40b8d0 |
| 0x40d792 | `CEcsPort::RegName(regId)` | likely | result printed with %-10s next to register values |
| 0x40d816 / 0x40d884 | `RegRangeHi` / `RegRangeLo` | guess | feed SetScrollRange in 0x434682; which is which is UNSURE |
| 0x43eb6b | `GetSgType()` | sure | returns 0x4606b8 |
| 0x408760 | `LogList_Add(list, -1, text)` | guess | every step log line goes through it into this+0x83ec |
| data 0x46035c | `g_curStep` | sure | |
| data 0x46035a | `g_stepCount` | sure | header +0x2A |
| data 0x46035e | `g_autoAdvance` | sure | |
| data 0x460696 | `g_debugMode` | likely | "Debug Mode" strings |
| data 0x46058c | `g_prcListMode` | sure | |
| data 0x460654 | `g_prcPath` | sure | |
| data 0x4601d8 / 0x460170 | `g_V[101]` / `g_Vset[101]` | sure | |
| data 0x46013c / 0x460108 / 0x460106 | `g_rsvRegs[25]` / `g_rsvVals` / `g_rsvValid` | sure | |
| data 0x460350 / 0x460344 / 0x460334 / 0x460324 | `g_btnIds` / `g_btnJumps` / `g_msgIds` / `g_adjRegs` | sure | |
| data 0x46009c | `g_btnLabels[24]` | sure | |
| data 0x460368 | `g_dcnvTable[48][4]` | likely | |

## 8. Open questions
- Message tables: confirm that id high byte 'A'..'R' maps to `windas_a.msg`..`windas_r.msg` (0x421da8), so the
  dumper can print message text.
- Register names: the dump prints `GG:II`. Resolving names needs the .chs/.bus command table (another task).
- Pattern and signal numbers → actual generator patterns and timings (0x43efa8, 0x420190).
- Meaning of the JOB_SG_SET registers A/B/C, and of step codes 0x1E/0x1F.
