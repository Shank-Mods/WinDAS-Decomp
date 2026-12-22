# Rebuild notes: procedure engine (prc)

Private, interoperability-only rebuild of the WinDAS procedure engine (`CStepDlg`, the
dialog NAMES.md also calls `CPrcRunDlg`; the MFC class name is `CStepDlg`, some methods are
named `CPrcRunDlg::` in NAMES.md, and this code keeps both spellings in its `// Original:` lines).
Ground truth: `decomp/raw/*.c` plus the disassembly of `windas.exe` where Ghidra lost
arguments. Nothing here talks to hardware: every register access goes through `IRegisterIO`.

## What is implemented

| File | Contents |
|---|---|
| `src/core/prc/PrcFile.{h,cpp}` | `.prc` loader (`CPrcFile`), `PrcRecord` (0x80-byte record), step-code enum, typed views of every parameter layout (`Prc*Params::Decode`). |
| `src/core/prc/MsgTable.{h,cpp}` | `windas_a.msg`..`windas_z.msg` loader (`CMsgTable::LoadMsg`, case-insensitive file lookup) and `FindMessageInText`. |
| `src/core/prc/JobMath.{h,cpp}` | `JOB_MATH` evaluator (`JobMathEval`), `PrcVars` (V1..V100 + set flags), MSVC `_ftol`/`sscanf %f` emulation. |
| `src/core/prc/ProcedureUI.h` | `IProcedureUI`, the dialog abstraction (contract below). |
| `src/core/prc/PrcHost.h` | `IPrcHost` (register names/limits, cache, SG timing helpers, standard sequences) and `PrcChassisData` (the chassis fields the engine reads). |
| `src/core/prc/ProcedureRunner.{h,cpp}` | `CProcedureRunner`: OnInitDialog, RunSteps, ExecStep with every case 0x01..0x1F, button/slider/read-back/product-info handling, keyboard and focus logic, SG and internal-colour handling. `PrcGlobals` holds the original's interpreter globals. |
| `src/core/prc/PrcFormat.h` | `Fmt()` printf helper. |

Record layout (record offset = dialog offset - 0x15e): header `0x00` chassis char[12],
`0x0C` title char[30], `0x2A` s16 step count (includes END). Step: `0x00` name[20], `0x14`
signal, `0x15` pattern, `0x16` rgb, `0x17` wait code, `0x19` op, `0x1A..` parameters.

## Function → address table

| Rebuild | Original |
|---|---|
| `CPrcFile::PresetSlots` | 0x42e3e7 CStepDlg::OnInitDialog (slot preset loop) |
| `CPrcFile::LoadFromBytes` / `LoadPrc` | 0x42f074 CStepDlg::LoadPrc (file part) |
| `CProcedureRunner::LoadPrc` | 0x42f074 CStepDlg::LoadPrc (window-title part) |
| `CProcedureRunner::OnInitDialog(FromBytes)` | 0x42e3e7 CStepDlg::OnInitDialog |
| `ResetSgCache` | 0x435348 |
| `RunSteps` | 0x42f85f CStepDlg::RunSteps |
| `WaitCodeToMs` / `PrcWait` | 0x435867 PrcWait |
| `SgSetSignalPatternRgb` | 0x435381 |
| `SetInternalColor` | 0x42f27d |
| `ShowSignalStatus` | 0x42fde8 |
| `HideButtonsFrom` / `HideSlidersFrom` / `HideReadbacksFrom` | 0x433ed5 / 0x433e4f / 0x433dde |
| `ShowMessages` | 0x433b56 |
| `ShowButtons` | 0x433f40 |
| `FixupButtonJumps` | 0x434d8f |
| `SetupSliders` | 0x434682 |
| `ShowReadback` | 0x4342e8 |
| `ShowProductInfo` / `HideProductInfo` / `WriteProductInfo` | 0x43456f / 0x434615 / 0x434f0b |
| `ExecStep` (dispatch, jump table 0x433ada) | 0x4302e2 |
| `ExecAdjust` (0x01) | 0x4303eb |
| `ExecMessage` (0x02) | 0x430af5 |
| `JobServiceSave` / `JobUserSave` / `JobColorSave` / `JobAudioSave` (0x03..0x06) | 0x430bfc / 0x430c87 / 0x430d12 / 0x430d9b |
| `JobRead` (0x07) / `JobWrite` (0x08) | 0x430e26 / 0x431158 |
| `JobRegWrite` (0x09) | 0x431575 |
| `JobFactory` (0x0A) / `JobFailInfo` (0x0B) | 0x431771 / 0x4317c2 |
| `JobMathStep` (0x0C) | 0x4317ea |
| SKIP (0x0D), DCNV table (0x1A), unknown | 0x433a60 (no-op) |
| `JobAbl` (0x0E) | 0x43182d |
| `JobRsvSet` / `JobRsvRead` / `JobRsvWrite` (0x0F..0x11) | 0x431a18 / 0x431b02 / 0x431cbf |
| `JobRgbMinJmp` (0x12) / `JobRgbMaxJmp` (0x13) | 0x4323e2 / 0x432959 |
| `JobIreSet` (0x14) | 0x432ed2 |
| `JobMaxMin` (0x15) | 0x431e6b |
| `JobSgSet` (0x16) | 0x4330d8 |
| `JobDcnvCond` (0x17) / `JobDcnvRst` (0x18) | 0x43324b / 0x43339f |
| `ExecDcnvAdjust` (0x19) | 0x4335a8 |
| `ExecAdjustMonitor` (0x1B) | 0x430919 |
| `ExecProductInfo` (0x1C) | 0x4307a6 |
| `ExecAdjustResult` (0x1D) | 0x43056f |
| `ExecPolaritySweep` (0x1E) / `ExecPolarityShow` (0x1F) | 0x433853 / 0x43395c |
| `JobMath` / `JobMathEval` | 0x435ddf |
| `JobPolaritySweep` / `JobPolarityShow` | 0x437ea5 / 0x4383da |
| `OnStepButton` | 0x434e11 |
| `OnGotoStep` | 0x434c47 |
| `ApplySliderStep` | 0x436cc3 |
| `OnHScroll` | 0x435b80 |
| `OnSliderEditEnter` | 0x437243 |
| `FocusNext` | 0x4373b8 |
| `PreTranslateMessage` | 0x437a15 (key jump table 0x437db7, index bytes 0x437e1f) |
| `ButtonLabel` | 0x42d3ed InitPrcButtonLabels (24 labels NON..LOW) |
| `CMsgTable::LoadMsg` / `FindMessageInText` | 0x421da8 LoadMsg |

## IProcedureUI contract

The runner owns all logic; the UI only displays and reports. Everything is synchronous.

- Indices: buttons are slots 0..4 (F1..F5); `OnStepButton` takes 1..5. Sliders 0..7,
  read-backs 0..3 (slot 2 is the 0x1D result), product fields 0..2 (year, week, serial).
- `SetWindowTitle`, `SetStepNoText`, `SetStepNameText`, `ShowDebugPanel`: static texts.
- `ClearLog` / `Log(line)` / `SetLogVisible`: the step log list. One call per original
  `LogList_Add`; message-table text is split at literal `\n` into separate Log calls.
- `SetSignalStatus(text)`: four lines joined with `"\r\n"`.
- `ShowMessageBox(text, type)`: modal; returns the button id (IDYES = 6). Types used:
  `PRC_MB_OK` (0) and `PRC_MB_YESNO_QUEST` (0x24); the runner passes the original's exact
  type value.
- `CloseDialog()`: the original's `CDialog::OnOK`. The runner may keep executing after it
  (see the CANCEL ORIGINAL BUG); a real UI should end the modal loop when control returns.
- `SetFocus(kind, idx)`: moves keyboard focus (log, button, slider, product edit).
- `Sleep(ms)`: all waits (SG settle, wait codes, read-back delays). Fakes record, not sleep.
- `ShowButton(slot,label)` / `HideButton`, `ShowDebugLabel(slot,text)` / `HideDebugLabel`.
- `ShowSlider(i,name,min,max,pos,valueText)` / `HideSlider` / `SetSliderPos` /
  `SetSliderText`; `GetSliderPos(i)` / `GetSliderText(i)` are read back by OnHScroll and
  OnSliderEditEnter (the UI must keep them current).
- `ShowReadbackName(i,name)`, `ShowReadbackValue(i,text)`, `HideReadback(i)`.
- `ShowProductInfo` / `HideProductInfo`, `GetProductInfoText(field)` (read on OK).
- `ShowDcnvDialog(cols,rows,resetReg)` / `SelectDcnvPoint(x,y)`: the modeless DCNV grid;
  the grid calls back `OnGotoStep(row, cols, col)`.
- `RunFactoryDialog(simple)`, `RunFailureDialog()`, `RunManualSgDialog(ireMode,text)`: the
  modal sub-dialogs (implemented by other areas).
- `BeginWaitCursor` / `EndWaitCursor`: optional (default no-op).

Input from the UI: `OnStepButton(slot 1..5)`, `PreTranslateMessage(keyDown, vk)` (returns
whether the key was consumed), `OnHScroll(code,pos,slider)`, `OnSliderEditEnter()`,
`OnGotoStep(...)`.

`IPrcHost` supplies what the original took from the chassis/bus/SG objects: `GetRegName`,
`GetRegMax/Min`, `ClearCache`, `SetGroupModeIndex`, `RunStdSequenceA/B`, `GetSgType`,
`SgSelectTiming`, `SgCopyTiming` (0x43e95b), `SgSend` (0x43efa8), `SgSetIreWindow`.

## UNSURE

- `CPrcFile::LoadPrc`: when the file cannot be opened the original reads from a closed
  `CFile` (exception path unclear); we return false and the dialog shows nothing.
- JobMath `ScanFloat("1e")`: MSVC6 scanf behaviour on an exponent letter without digits.
- JobMath: bytes >= 0x80 reach `isalnum()` as negative ints (undefined); treated as non-alnum.
- JobMath: the evaluation stack `A[]` is uninitialised in the original; we start from zero.
- MsgTable: the "last parsed number" starts as stack garbage; we use INT_MIN.
- ShowSignalStatus/ApplySliderStep/OnHScroll/Polarity jobs/WriteProductInfo: shared,
  uninitialised read buffers or `sscanf` targets; a failed read keeps the previous value,
  first value assumed 0.
- `SetInternalColor`: initial "last colour" is stack garbage; 0 used.
- RGB_MAX_JMP "not registered" / "Jump NG" lines: Ghidra lost one Format argument; the
  RGB_MIN layout (`i + 1`) is assumed.
- `JobPolaritySweep` ends with `WriteReg(1, value)` (block 0 index 1) with the last read
  value; reproduced, purpose unknown.
- `IPrcHost::SetGroupModeIndex`: meaning of the chassis group fields (multi-mode select?).
- Step code 0x1E: what it is for (only a polarity sweep is visible).
- `PRC_FOCUS_BUTTON` with no button shown: which button the original focuses.

## DEVIATION (bounds guards; valid-input behaviour unchanged)

- `PrcRecord::Str`: strings stop at the record end instead of running into the next record.
- `CPrcFile` / `CProcedureRunner::Rec`: step numbers outside 1..255 return a blank code-0x63
  record instead of indexing outside the 256-slot array.
- SG type-9 colour toggle fields (`m_toggleFlag`, `m_toggleReg`) are initialised (0 / -1);
  the original leaves them uninitialised. `SetSgToggleState` lets callers set them.
- `ButtonLabel`: ids outside the 24-entry table return "".
- JobMath: expression cut at 59 chars (original `strcpy` into char[60]); tokens limited to
  30 and to 11 chars; arrays padded; a stray `)` stops at BOTTOM; stack underflow stops.
  All 501 shipped procedures stay below these limits (checked by the tests).
- MsgTable: a line longer than 255 chars is truncated (original `strcpy` into 256 bytes);
  table ids outside 0..25 return "" instead of indexing past the file-name table.
- JOB_DCNV table (0x1A): column values outside 1..4 / point numbers outside 1..48 skipped.
- ShowButtons: DCNV row jumps for y = 0 or y > 15 use 0.
- SetupSliders: the `linked[i+1] = 0xFFFF` write for i = 7 is dropped (past the array).
- WriteProductInfo: only the first 11 chars of each field are parsed.
- JOB_READ/JOB_WRITE/JOB_ABL/JOB_MAX_MIN: V indices > 100 are not read/written past
  `V[100]`/`Vset[100]`; shown as 0.
- JOB_MAX_MIN: after an "is NG" entry the list is cut there (the original then reads
  uninitialised list entries).
- OnStepButton slot outside 1..5, OnGotoStep point outside 1..192, slider index outside
  0..7, scroll bars that are not sliders: ignored.

## ORIGINAL BUG (reproduced)

- `SetInternalColor`: from state (1,0,1) it toggles the 2nd and 3rd registers, reaching
  (1,1,0) on hardware while recording (1,0,0).
- `ShowSignalStatus`: the V-frequency sign is chosen from the H register's polarity bit.
- `OnStepButton`: CANCEL calls OnOK and then falls through to `RunSteps`, so the current
  step is executed once more after the dialog has been asked to close.
- `PreTranslateMessage`: K/C/J loop over all 5 slots with no break, so a procedure with
  the same button id twice presses every one of them.

## Test coverage (`tests/prc`, 29 tests, `mingw32-make test-prc`)

- `test_prcfile.cpp`: loads all 501 shipped `.prc` files (size multiple of 0x80, step count
  valid, record `stepCount` is END, all codes known, longest JOB_MATH < 60 chars); decodes
  `cr1_19wb.prc` fields; short-read and preset behaviour; `FindMessageInText` unit cases;
  real message files (`windas_b` #2 over two lines, upper-case `windas_r.MSG`, missing
  file, out-of-range table).
- `test_jobmath.cpp`: log lines, every shipped expression style, unary minus/`.` dropping,
  unbalanced parentheses, float truncation (`_ftol`), `&` precedence, V ranges, no assignment.
- `test_runner.cpp` with `prc_fakes.h` (FakeRegisterIO / FakePG / FakeHost / FakeUI, CR1
  chassis registers):
  - `cr1_fin_ibm.prc` end to end: SG, wait, signal status text, buttons and messages,
    17 JOB_REG_WRITE writes with exact log lines, JOB_SERVICE_SAVE (`W 03:00 = 0`), close.
  - `cr1_19wb.prc` steps 2→40: save steps, BYPASS jump, auto-run REG_WRITEs and COLOR_SAVE,
    ADJUST keyboard (Tab, Down, W, PgUp, Enter) with exact writes, then the conditional
    JOB_RGB_MIN_JMP → JOB_READ → JOB_MATH → JOB_WRITE → JOB_REG_WRITE → next ADJUST
    sequence, and the CANCEL re-run quirk.
  - Synthetic procedures: RGB MIN/MAX tie rules and bad jumps, READ/WRITE error boxes,
    ABL + MAX_MIN + RSV set/read/write, jump past END, debug mode, IRE/SG_SET/DCNV/product
    info, SG validation and settle sleeps, 0x1D read-back with trigger, the SetInternalColor
    bug, polarity sweep/show, DCNV adjust and OnGotoStep.

## Suggested common/ changes (not made)

- `IRegisterIO` could carry `GetRegName`, `GetRegMin/Max` and `ClearCache` (now in `IPrcHost`).
- `IPatternGenerator` could gain an IRE-window setter and a "commit/send" call (now
  `IPrcHost::SgSetIreWindow` / `SgCopyTiming` / `SgSend`).

## Session 5 wave 2

`mingw32-make test-prc`: 31 tests, 0 failed checks, no warnings (new file `tests/prc/test_entry.cpp`).

### Entry points added to CProcedureRunner

| Rebuild | Original | What it does |
|---|---|---|
| `CProcedureRunner::CProcedureRunner` | 0x42d584 CStepDlg::CStepDlg (state part) | `g_pStepDlg` 0x4604f8 = this (`PrcGlobals::activeRunner`), `gUnrelatedStateFlag` 0x46058e = 1 (`PrcGlobals::procOpen`). Interpreter globals are NOT reset (they persist between procedures, as before). |
| `CProcedureRunner::~CProcedureRunner` | 0x42dd67 CPrcRunDlg::~CPrcRunDlg (state part) | `procOpen` = 0. DEVIATION: `activeRunner` cleared if it still points here (the original leaves g_pStepDlg dangling). |
| `OnButton1`..`OnButton5` | 0x434d26 / 0x434d3b / 0x434d50 / 0x434d65 / 0x434d7a | BN_CLICKED of control ids 129..133 -> `OnStepButton(1..5)` |
| `OnOK` | 0x435134 (vtable slot 51, +0xcc) | only `CDialog::OnOK` -> `IProcedureUI::CloseDialog()` |
| `OnCancel` | 0x435147 (slot 52, +0xd0) | empty: IDCANCEL / the close box do nothing while a procedure runs |
| `OnTimer` | 0x42f05b | only the default `CWnd::OnTimer`; the engine never starts a timer |

The three "close" sites inside the engine (END/jump-past-END in RunSteps 0x42f9fe, the CANCEL button in
OnStepButton 0x434e6d, Esc in PreTranslateMessage 0x437d4a) are virtual calls through slot 0xcc in the
original (checked in the disassembly). They now call `OnOK()` instead of `m_ui.CloseDialog()` directly
(same behaviour; the shell can override nothing here, OnOK is not virtual in the rebuild).

`procOpen` (NAMES.md "gUnrelatedStateFlag", which is a misnomer) is read by other dialogs:
CFactPresetDlg::OnInitDialog 0x411b39 skips `MonitorEnterService`, and 0x413e63 / CFailureDlg::OnOK
0x418ebe skip `MonitorExitService` while a procedure is open (the procedure owns service mode). Areas
dlgpreset/dlgdata/app should read it from the PrcGlobals the shell owns (or from a shared global).

### For the MFC shell (src/ui): pure plumbing left out, exactly what each does

- `CStepDlg::_GetBaseMessageMap` 0x42e3cd: returns `&CDialog::messageMap`.
- `CStepDlg::GetMessageMap` 0x42e3d7 (slot 12): returns the map at 0x451cc0 (entries 0x451cc8):
  `ON_WM_CTLCOLOR` -> 0x435152, `ON_WM_HSCROLL` -> 0x435b80 (`OnHScroll`), `ON_BN_CLICKED(129..133)` ->
  0x434d26..0x434d7a (`OnButton1..5`), `ON_WM_TIMER` -> 0x42f05b, `ON_MESSAGE(WM_USER+0x64)` -> 0x434c47
  (`OnGotoStep`, sent by the DCNV point dialog).
- `CStepDlg::DoDataExchange` 0x42e341 (slot 35): calls the base (FUN_00406e30, CDialog::DoDataExchange
  thunk), then `DDX_Control` 0x42f -> this+0x836c (CEdit, signal status), 0x430 -> +0x83ac (CStatic, step
  name), 0x42d -> +0x83ec (CListBox, log), 0x42e -> +0x842c (CStatic, step no.), IDOK (1) -> +0x846c
  (CButton, debug panel). Dialog template 135 "Step by Step" (327x274, Courier 8): OK, "CANCEL(DEBUG)" (2),
  1070 static, 1069 listbox, 1071 edit, 1072 static.
- `CStepDlg::OnCtlColor` 0x435152: calls `CDialog::OnCtlColor` first; then by nCtlColor:
  4 (CTLCOLOR_DLG) `SetBkMode(TRANSPARENT)`, brush 0x460070 (RGB 0xbe8cc8 as COLORREF);
  3 (CTLCOLOR_BTN) transparent, brush 0x46006c (0xfafa32); 6 (CTLCOLOR_STATIC) transparent, brush 0x46005c
  (0xc8fac8); 2 (CTLCOLOR_LISTBOX) transparent, brush 0x460060 (0xc8fafa); 5 (CTLCOLOR_SCROLLBAR): if the
  control is slider i (this+0x88+4*i, i = 0..7) and i == the selected slider (`PrcGlobals::sel`,
  0x4605c8), brush 0x460058 (0xfac832), no SetBkMode; otherwise the CDialog brush. Brushes 0x460068 and
  0x460064 (both 0xdcb4f0) are created but not used here.
- ctor 0x42d584, UI part: `CDialog(0x87, parent)`; embedded CString +0x8364, CEdit +0x836c, CStatic
  +0x83ac, CListBox +0x83ec, CStatic +0x842c, CButton +0x846c; `new` (0x40 each) 5 CButton +0x60 and
  5 CEdit +0x74; 8 x {CScrollBar-like (FUN_00415670) +0x88, CEdit +0xa8, CStatic +0xc8, CStatic +0xe8,
  CStatic +0x108}; 3 CEdit +0x12c/+0x130/+0x134; six CFonts via FUN_00415560 (CreateFont): 0x4602b0
  "Century" h 0x12 w 6, 0x4602d0 "Century" 0xf/4, 0x4602c8 and 0x4602c0 "Century" 0xf/5, 0x4602b8
  "Courier" 0xf/3 (pitch/family 0x30), 0x4602a8 "Century" 0xf/6, all weight 400; seven CBrush (new 8):
  0x460070..0x460058 with the colours above; `new CDcnvPointDlg(parent)` (0x16c) at +0x128 and
  `Create(0x99, parent)` (modeless).
- dtor 0x42dd67, UI part: deletes the 5+5 buttons/edits, the 8 sliders/edits/names, but only 4 of each
  of the +0xe8/+0x108 statics (ORIGINAL BUG: 2 x 4 CStatic leak per dialog), DeleteObject on the six
  fonts, deletes the 7 brushes and the 3 product edits, `pDcnv->DestroyWindow()` (vtable +0x60) then
  delete, then member destructors.

### Layouts

`layouts/prc.h`: `.prc` header and step records (0x80 on disk, 0x82 in-memory stride, parameter union per
step code with record offsets), and `L_CStepDlg` (size 0x84b0 from the stack frame in
RunSelectedProcedure 0x42b8f2; CDialog base 0x60; vtable 0x451db8 with its 54 slots and the overrides).
The interpreter globals are listed there as a comment for `layouts/globals.h` (owned by app).

## Wave 3 leftovers (2026-12-17)

New `src/core/prc/PrcButtonLabels.h/.cpp` (5 tags, `tests/prc/test_prc_wave3.cpp`, 2 tests):
- **g_prcButtonLabels** CString[24] at 0x46009c: `PrcButtonLabels`, ctor = **InitPrcButtonLabels 0x42d3ed**
  (the $E2 of the global; NON, OK, CANCEL, READJUST, FAIL_INFO, TEST, BYPASS, CONTINUE, VERIFY, MAGENTA, WHITE,
  PIN, KEY, TILT, OTHER, LCC, ADJUST, PREVIOUS, RED, GREEN, BLUE, NEXT, HIGH, LOW), dtor $E4 0x42d56c, global
  definition $E1 0x42d3de / $E3 0x42d55a. `CProcedureRunner::ButtonLabel` now reads it (the private
  kBtnLabels copy is gone).
- **SignExtend8 copy 3, 0x43510b**: a `__thiscall` CStepDlg member that ignores `this` (`ret 4`); now
  `prc::SignExtend8`, called by SetupSliders (it was inline there).
- Nothing touched in MsgTable/CMsgFile. `_StaticCtor_g_msgFileNames` 0x4215bf and its quartet
  (0x4215b0/0x42174a/0x42175c, Message.cpp) belong with CMsgFile and were left to that agent.
