# Matching source: SG back ends + procedure step dialog (TU #1, #39, #40, #44, #45, #48)

Same method, conventions and tools as `pilot.md` (read that first). This wave covers six TUs:

| TU | file | class / contents | range | functions written | compiled |
|---|---|---|---|---|---|
| #45 | `src/SgMode.cpp` / `SgMode.h` | CSgModeGuard (model SG-mode enter/exit lists) | 0x43f670-0x43f9ef | 5 (+1 COMDAT) | ok |
| #48 | `src/VgVtg.cpp` / `VgVtg.h` | VTG card back end (free functions) | 0x440480-0x44205f | 4 | ok |
| #40 | `src/QdSg.cpp` / `QdSg.h` | Quantum Data back end (free functions) | 0x438930-0x439d4f | 13 | ok |
| #44 | `src/SgCtrl.cpp` / `SgCtrl.h` | CSgCtrl + SG globals | 0x43eb40-0x43f66f | 18 (+1 COMDAT) | ok |
| #1  | `src/AstroSg.cpp` / `AstroSg.h` | Astro/Sony VG back end (TRANSDLL) | 0x401000-0x40432f | 17 | ok |
| #39 | `src/ProcStepDlg.cpp` / `ProcStepDlg.h` | CStepDlg (= CPrcRunDlg), procedure runner dialog | 0x42d310-0x43892f | 43 (+12 `$E`, +2 message-map, +11 COMDAT) | ok |

In total: 100 hand-written functions, all compile with MSVC 14.44 x86 + MFC 14 and are compared.
Compiler-generated functions (static-init `$E`, BEGIN_MESSAGE_MAP's two functions, scalar deleting
dtors and MFC-inline COMDATs) have comment-only tags. Shared helper header: `src/SgPrcShared.h`
(MDL_BLOCK / MDL_TIMING and the `g_mdlBlock` / `g_pEcs` externs, stand-ins until the data TUs' headers
can be included; see "Open items").

## Build and scoring

- Build: `powershell -ExecutionPolicy Bypass -File matching\tools\pilot_build_sgprc.ps1 [-Tu ...]`. It is
  `pilot_build.ps1` plus **`/arch:IA32`**: MSVC 14 x86 defaults to SSE2, VC6 only emits x87, so without it
  every float function is incomparable (QdSg TimingToPixels 53 -> 73, SgCheckTimingLimits 41 -> 78 shape).
- Scores: `bytes %` and `shape %` are `pilot_compare.py`'s. `adj. shape %` is pilot_compare's
  normalisation plus folds that carry no source information (helper `sgprc_shape.py`, kept in the session
  scratchpad, not in the repo; worth folding into pilot_compare.py):
  - both sides cut after the single `ret` (pilot_compare decodes inline switch jump tables as code: T1);
  - `[ebp + r - N]` folded like `[ebp-N]` (T2);
  - CV #8 constant-index byte-store sequences folded;
  - ProcStepDlg only: member displacements >= 0x40 on a non-ebp base and `add r, imm >= 0x60` folded
    (CV #27: MFC 14's CWnd is 0x80 bytes and CDialog 0xa8, MFC 4.2's 0x40 / 0x60, so every CStepDlg
    member offset differs).
- Regenerate: `python -I matching/tools/pilot_compare.py matching/src/<TU>.cpp --md`.

## Results

| TU | n | bytes % median | shape % median | adj. shape % median | shape >= 90 | adj. >= 90 | MATCH |
|---|---|---|---|---|---|---|---|
| SgMode | 5 | 68.8 | 90.9 | 90.9 | 3 | 3 | 1 |
| VgVtg | 4 | 40.3 | 94.9 | 98.8 | 3 | 4 | 0 |
| QdSg | 13 | 77.5 | 100 | 100 | 10 | 11 | 0 |
| SgCtrl | 18 | 65.6 | 100 | 100 | 13 | 15 | 3 |
| AstroSg | 17 | 71.5 | 86.1 | 100 | 2 | 17 | 0 |
| ProcStepDlg | 43 | 48.6 | 88.5 | 92.1 | 19 | 24 | 0 |
| **all** | 100 | 59.1 | 90.4 | 99.5 | 50 | 74 | 4 |

- All 100 functions compile. Medians: bytes 59.1, shape 90.4, adj. shape 99.5.
- Every function below 90 (shape and adj. shape) was read in the normalised diff (`--diff=0x..`). No source
  difference is left open: every remaining gap is a pilot.md CV row or one of the new rows 18-35 /
  tool artefacts T1-T3 below. The per-TU tables give the row for each function.
- ProcStepDlg is the weakest (adj. median 92.1, raw 88.5): every member access carries CV #27, and its
  large functions are dense in CV #8 (constant array indices) and CV #28 (16-bit constant stores).

### Source fixes found

For the matching source:
- 0x435ddf JobMath: the first tokeniser test is materialised as 0/1 and then compared with 0. It is written
  `if ((isalnum(c) || c == '_') != 0)`; a plain `if (isalnum(c) || c == '_')` branches directly.
- VG_* (TRANSDLL) results: SgCtrl.cpp first used `BYTE` returns plus a hypothetical VC6 temp (its pattern B);
  AstroSg.cpp used `int` returns with an explicit `n = VG_x(); c = n & 0xff;`. Both TUs now use the explicit
  form: it reproduces the target sequence with plain source, and SgOpen's shape went 81.3 -> 84.9. The other
  reading (BYTE return plus a VC6 conversion temp) is still possible. UNSURE until VC6 decides.

For the portable rebuild (R/src/core). These were not edited, only reported:
- **0x43955f RoundHalfUp** (`QdRoundPixels` in src/core/sg/sg_qd.cpp): the original runs
  `fld v; fadd qword [0.5]; call _ftol`, so it rounds half up (values in [0, 0.5) give 0). The portable
  truncates (`SgFtol(v)` without the + 0.5), and its comment calls the function truncation. Every QD pixel
  value (HRES/HTOT/HSPD/HSPW, and the FREE_IRE box through g_qdHRes) can come out 1 short.
- 0x434682 SetupSliders writes `g_nLinked[i + 1] = -1`, so for i == 7 it writes one short past the 8-entry
  array, into g_nProductRegs[0] (0x4602f0). This is an original bug and the matching source reproduces it. The
  portable should keep a bounds-safe form; check that it does.
- 0x434f0b WriteProductInfo reads "%d" into `short` year/week with sscanf (4-byte writes into 2-byte
  slots). Original behaviour; the portable should use int.
- To check in src/ui/StepDlg.cpp (behaviour notes, not bugs): 0x42e3e7 gives the 4 read-back statics the
  same control IDs (0x99+i) as the slider-name statics; 0x42fde8 tests the '#' prefix of chs item 0x15
  (H freq) for the V-frequency sign too, not item 0x16; 0x433dde hides the read-back rows (named
  HideMessageRows in NAMES.md); 0x435381 replaces signal 201 by mdl defaultPre before the range check, and
  pattern 14 forces IRE 100 / area 50 and sends pattern 13.

### Cross-TU decisions made while assembling (after the per-TU work)

- One name per shared global across the six TUs: `g_jobState` 0x4606d0 and `g_jobColorState` 0x4606d4
  (both defined in SgCtrl.cpp), `g_dQdVersion` 0x4606c8 (SgCtrl.cpp), `g_vtgCard` 0x45e4f0 (SgCtrl.cpp),
  `g_nSgIreLevel` / `g_nSgIreBox` 0x4606b0 / 0x4606b2 (extern everywhere; owner TU unknown).
- QdSg.h, VgVtg.h and AstroSg.h include SgCtrl.h instead of their stand-in SG_TIMING / SG_PATTERN /
  CSgCtrl declarations. Field names follow SgCtrl.h. Scores were unchanged except SgOpen (see above).
- ProcStepDlg was written in four parts. The parts' declarations of other TUs (record struct, stand-in
  classes, externs) were merged into ProcStepDlg.h: one `PRC_REC` (0x82-byte record with a union per step
  code) and `STEPREC(n)`, plus PRC_HEADER for record 0.
- `OnGotoStep` is `afx_msg void (WPARAM, LPARAM)`: 0x434c47 never sets eax. VC6's ON_MESSAGE C-style cast
  accepts that; MFC 14's does not, so the map has an `#if _MSC_VER > 1200` entry for the check build.
- .bss order: this TU's .bss is laid out in reverse declaration order. The `$E` order runs g_stepFont1..5,
  g_fontStepBig, g_prcButtonLabels from high to low addresses. ProcStepDlg.cpp defines its globals in reverse
  address order. The zero dwords 0x460514..0x460530 are `""` literals (VC6 put all-zero literals in .bss),
  not globals. UNSURE: both rules are inferred from this one TU.

## New compiler-version patterns (continuing pilot.md's CV list)

Only VC6 can remove these; do not chase them in source under MSVC 14.

| # | VC6 (target) | MSVC 14 | folded in adj. shape? | first seen |
|---|---|---|---|---|
| 18 | x87 only | x86 default `/arch:SSE2` | build flag `/arch:IA32` | all FP code |
| 19 | float constants as `dword` (`fmul dword [100.0f]`); float intermediates stay on the x87 stack; `(float)` cast = `fst` | `/fp:precise` widens exact float constants to `qword`, rounds intermediates through memory (`fstp`/`fld`), spills an `fild` result before `sqrt` | no | VgVtg, QdSg, SgCtrl, AstroSg |
| 20 | `fld a; fcomp b; fnstsw; test ah,1/0x41` | operands swapped, NaN-aware `test ah,5; jp` | no | QdSg SetPattern, RoundHalfUp |
| 21 | double argument from memory pushed as two dword `push`es | `sub esp,8; fld qword; fstp qword [esp]` | no | QdSg FreeIre |
| 22 | switch jump table right after `ret` | aligned with `lea r,[r]` filler | yes (cut at ret) | QdSg |
| 23 | `movsx eax,ax` after a 16-bit `_ftol` result | `cwde` | no | VgVtg |
| 24 | `short` function returning an int global: `mov ax, word [m]` | `movsx eax, word [m]` | no | SgCtrl GetSgType (also pilot GetRegMax) |
| 25 | switch with shared targets: byte index table + short dword table | flat dword table | partly (cut at ret) | SgCtrl SgOpen/SgApply |
| 26 | float constant stored to a float global as `mov dword [m], imm32` | loaded from a `__real@` constant (`fld`/`fstp`) | no | SgCtrl SgSetDefaultTiming |
| 27 | MFC 4.2 sizes: CWnd 0x40, CDialog 0x60 | MFC 14: CWnd 0x80, CDialog 0xa8: every member displacement and embedded-control `add ecx, off` differs | yes (ProcStepDlg adj.) | ProcStepDlg |
| 28 | `mov word ptr [m], imm16` (also 0 and 0xffff) | through a register: `mov r,imm; mov [m],r16`, `xor r,r`, `or r,-1` (extends #16 to shorts and non-zero values) | no | SgMode, ProcStepDlg (very frequent) |
| 29 | `delete p` (virtual deleting dtor): p copied to two temps, `call [edx+4]` | one temp, call through a register | no | ~CStepDlg |
| 30 | CButton/CEdit/CStatic/CScrollBar::Create non-virtual (mfc42 thunk) | virtual in MFC 14 (vtable loads) | no | OnInitDialog |
| 31 | `void` call used as a `?:` operand: eax stored to a per-`?:` temp | no store | no | ProcStepDlg part A |
| 32 | `CString::Find(LPCTSTR)` | MFC 14 `Find(LPCTSTR, int iStart = 0)`: one more `push 0` | no | ProcStepDlg part C |
| 33 | byte field of an array-of-struct element: struct offset folded into the displacement (`[this + r + 0x188]`) | `lea r,[this + n*0x82 + 0x15e]` then `[r + i + 0x2a]` | no | ExecStep |
| 34 | each full-expression CString temporary (Mid/Left/operator+) gets its own EH state | no EH states for them | no | JobMath (maxState 12) |
| 35 | MFC 4.2 CString operators: stdcall/thiscall, BOOL result `and eax,0xff` | CStringT cdecl templates (`add esp,N`), bool results (`movzx`) | no | JobMath |

Tool artefacts (no compiler meaning; pilot_compare.py could fold them):
- **T1** inline switch jump/index tables are decoded as instructions: the target's absolute addresses never
  match the candidate's relocated zeros. Up to 30 points of shape on small switch functions (SgClose has
  identical code but scores 66.7; AstroSg's raw shape median is 86.1, its adj. median 100).
- **T2** locals addressed with an index register (`[ebp + r - N]`) keep their displacement, so slot order
  (CV #1) shows up as shape loss.
- **T3** a relocated global array with zero displacement in the .obj prints as `[r*2]` (or `[r*2 - R]` for a
  folded `a[n-1]`), the target as `[r*2 + R]`.

## Open items

- `SgPrcShared.h` defines MDL_BLOCK/MDL_TIMING itself. The other agent's `MdlData.h` defines MDL_TIMING too,
  so the two cannot be included together. Once MdlData.h is final, replace SgPrcShared.h's types by it
  (SgMode.cpp; ProcStepDlg.cpp uses a CMdlData stand-in). ProcStepDlg.h includes the other agent's
  `ChsData.h` (CChsData, CHS_DATA) read-only.
- Stand-in classes in ProcStepDlg.h, each under the guard its real header will use: CDcnvPointDlg,
  CFailureDlg, CFactPresetDlg, CFactPresetSimpleDlg, CManualSgDlg, CGlobals, CMsgFile, CStdData (+ STD_*).
  Drop them when those headers exist. Sizes are padded to the VC6 sizes; under MFC 14 they come out larger
  (CV #27).
- `g_savedTimingName` (0x45f8f8) belongs to a TU between #7 and #15 by .data position and is extern in
  SgMode.cpp.
- `CStepDlg::m_byRec` is declared `BYTE [0x100][0x82]` with `STEPREC()`. Word fields are addressed in the
  struct-member form, so the original was probably `PRC_REC m_rec[0x100]` (only STEPREC changes).
- VC6 checks to run first, in addition to pilot.md's list:
  - the VG_* return type (int + explicit mask vs BYTE);
  - .bss reverse declaration order;
  - `""` literals in .bss;
  - OnGotoStep void;
  - `/arch` has no VC6 equivalent, so drop it.

## Per-function tables

`adj. shape %` is defined under "Build and scoring". The narrative notes under each table were written
when the TU was finished. Where they quote scores taken before `/arch:IA32` was added to the build script,
or before the header unification, the table values are the final ones.

#### TU #45 SgMode.cpp (CSgModeGuard)

Files: `src/SgMode.cpp` / `SgMode.h` (+ `SgPrcShared.h`). The class has no data members (vtable 0x45200c
only). Callers build it on the stack and call the members (CControlSgDlg::OnInitDialog 0x4073ce:
`FUN_0043f670(&local_34); FUN_0043f69b(1)`), so MdlEnterSgMode/MdlExitSgMode are thiscall members
(this at [ebp-0x10]). Class and method names are invented (UNSURE).

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x43f670 | 23 | CSgModeGuard() | ok | 71.9 | 100 | 100 | DIFF | `this` slot | - |
| 0x43f687 | 20 | ~CSgModeGuard | ok | 100 | 100 | 100 | **MATCH** |  | - |
| 0x43f69b | 389 | EnterSgMode | ok | 31.0 | 89.9 | 89.9 | DIFF | `spA[0][1]`/`spB[n][0]` constant indices (CV #8); `i = 0` short store via register (CV #28) | CV |
| 0x43f820 | 355 | ExitSgMode | ok | 29.6 | 89.0 | 89.0 | DIFF | same as EnterSgMode | CV |
| 0x43f983 | 46 | EmptyLoop15 | ok | 68.8 | 90.9 | 90.9 | DIFF | short zero store via register (CV #28) | CV |

Not compared: 0x43f9c0 scalar deleting dtor (COMDAT).

- EnterSgMode/ExitSgMode: `switch (nMode)` with cases 0/1 leaves `nSel` uninitialised for other modes
  (original behaviour); the `nSel == 7` branch is a one-case `switch` (second switch temporary at
  [ebp-0x18]).
- 0x43f983 (NAMES.md `_StaticCtor_15Objects`) is a thiscall member with one unused argument and an empty
  15-step loop, not a static initialiser.
- Portable rebuild: no fix. Its range guard on `which` is a documented deviation.

#### TU #48 VgVtg.cpp (VTG card back end: free functions, 0x440480-0x44205f)

Files: `src/VgVtg.cpp` / `src/VgVtg.h`. 4 functions, all compile (pilot flags, `pilot_build_sgprc.ps1 -Tu VgVtg`).
No globals defined (the TU's .data is only its strings 0x45ebf0-0x45f213). `g_vtgCard` (0x45e4f0), `g_nIreLevel`
(0x4606b0) and `g_nIreBoxPct` (0x4606b2) are extern. VgVtg.h carries a stand-in `CSgCtrl` / `SG_TIMING` /
`SG_PATTERN` declaration inside `#if !defined(AFX_SGCTRL_H__WINDAS__INCLUDED_)`; once SgCtrl.h exists, include it
before VgVtg.h and the stand-in drops out. VTG32 imports declared there as `extern "C" short __stdcall`.


| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x440480 | 2890 | VtgSg_SetPattern | ok | 35.9 | 88.8 | 98.2 | DIFF | path buffers indexed as `[ebp+r-disp]` (slot order leaks into shape, CV-N5, ~19 sites); jump-table bytes decoded as code (CV-N6); `mov word [m],1` via register (CV #16) | CV |
| 0x44102a | 911 | VtgSg_WriteBoxFile | ok | 58.7 | 95.4 | 95.8 | DIFF | SSE2 (CV-N1); float const as qword, `fst` vs `fstp/fld`, fild spill (CV-N2, N3); `movsx r,ax` vs `cwde` (CV-N4); `[ebp+r-disp]` (CV-N5) | CV |
| 0x4413b9 | 885 | VtgSg_WriteIreFile | ok | 38.7 | 94.4 | 99.3 | DIFF | jump-table bytes (CV-N6); `mov [m],2` via register (CV #16); `[ebp+r-disp]` (CV-N5) | CV |
| 0x44174a | 2322 | VtgSg_WriteTimingFile | ok | 41.9 | 99.3 | 99.5 | DIFF | SSE2 (CV-N1); `fdiv/fmul qword` const (CV-N2); load scheduling of `pT` before `fld` (x1); `[ebp+r-disp]` (CV-N5) | CV |

Medians (pilot flags): bytes 40.7, shape 93.1. With /arch:IA32: shape 94.9.
Read source facts:
- Pattern switch: cases 0..12 (DAS_P1..P13), 13 (IRE window: box + IRE colour files), 15, 16; 14 has no case (jump
  table points at the break label). Colour switch code order is 0,1,2,5,6,4,3 (source order; both SetPattern and
  WriteIreFile), and each colour case is `inv ? strcat(..I..) : strcat(..)` (a `?:` statement: a per-case result temp).
- WriteIreFile has no `case 3`: RGB uses `default`.
- Box percentages: `(float)(10.0 - sqrt(pct)) * 5.0f` and `(float)sqrt(pct) * 10.0f` (VC6 `fst` to a float temp then
  `fmul dword`).

New compiler-version patterns (not in pilot.md's CV list):
- **CV-N1** MSVC14 x86 defaults to `/arch:SSE2`: float code comes out as `movss/mulss/cvttss2si`, VC6 uses x87. Add
  `/arch:IA32` to the check-build flags for TUs with float math (it changes nothing else here; the other TUs are
  unaffected by it).
- **CV-N2** float constants in float expressions: VC6 `fmul/fdiv dword [__real@4@...]`; MSVC14 (/arch:IA32) uses
  the qword double constant when the value is exact.
- **CV-N3** `(float)` cast of an x87 value: VC6 `fst dword [tmp]` and keeps st0; MSVC14 `fstp` + `fld`. Also
  MSVC14 spills an `fild` result to a qword temp before passing it to `sqrt`.
- **CV-N4** sign-extending a 16-bit `ftol` result: VC6 `movsx eax,ax`, MSVC14 `cwde`.
- **CV-N5** (shape-tool limit) locals addressed with an index register (`buf[n] = 0` -> `mov byte [ebp+r-0x110],0`)
  keep their displacement after normalisation, so the slot-order difference (CV #1) shows up as shape loss.
- **CV-N6** (shape-tool limit) switch jump tables sit inside the function span; capstone decodes the table as
  instructions; the target's absolute addresses and the candidate's zero (relocated) entries never match.

Source fixes for the portable rebuild (src/core/sg/sg_vtg.cpp): none needed; its behaviour matches. Notes only:
the portable's colour table puts the RGB entry at index 3 explicitly; the original reaches RGB in WriteIreFile via
`default` (same output for 3; any value > 6 also gives RGB there, while in SetPattern > 6 keeps color.vtc, as the
portable already does).

Final scores (4 functions, built with pilot_build_sgprc.ps1 incl. /arch:IA32): bytes median 40.3, shape median 94.9 (min 88.8), adj. shape median 98.8 (min 95.8); 3 of 4 at shape >= 90, 4 at adj. shape >= 90; 0 byte MATCH.

#### TU #40 QdSg.cpp (Quantum Data back end, free functions; 0x438930-0x439d4f)

Files: `src/QdSg.cpp` / `src/QdSg.h`. 13 functions, all compile and are compared. EH funclets
0x44d930/0x44d946/0x44d95c/0x44d96f (`.text$x`, one `CSgCtrl` local each, maxState 1) have no tags.

**Build flag needed: `/arch:IA32`.** MSVC 14.44 x86 defaults to SSE2, so every float/double
expression comes out as `cvtss2sd/comisd/cvttsd2si` and cannot be compared with VC6's x87 code.
The numbers below are from the pilot flags plus `/arch:IA32` (VC6 has no such switch; it only ever
emits x87). `pilot_build_sgprc.ps1` should get `/arch:IA32` added (this fork was not allowed to edit
it; I built with a scratch copy of the script that differs only by that flag). With the script as it
is, TimingToPixels/RoundHalfUp/FreeIre score 52.9/55.8/60.8 shape.

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x438930 | 66 | QdSg_TestImageStub | ok | 77.5 | 100 | 100 | DIFF | padding | - |
| 0x438972 | 558 | QdSg_SetTimingAndPattern | ok | 55.4 | 98.6 | 98.6 | DIFF | `pPix[0]` index form | CV #8 |
| 0x438ba0 | 1705 | QdSg_SetTiming | ok | 51.3 | 95.2 | 97.9 | DIFF | `pPix[0..3]` index forms; WORD load `xor r,r; mov r16` vs `movzx` (16-bit, not folded); jump-table alignment | CV #8, #2, A3 |
| 0x439265 | 451 | QdSg_SetPattern | ok | 71.0 | 77.8 | 95.1 | DIFF | x87 compare form (x3); `mov word [m],imm` via register (x2); jump-table alignment padding | CV A1, #16, A3 |
| 0x439460 | 121 | QdSg_SetInvert | ok | 69.5 | 100 | 100 | DIFF | slot | - |
| 0x4394d9 | 134 | QdSg_TimingToPixels | ok | 26.0 | 73.4 | 73.4 | DIFF | `fld1; fdivrp` vs `fdivr [1.0]`; float quotient stored and reloaded before the push (x4); `pPix[i]` index forms | CV A2, #8 |
| 0x43955f | 69 | RoundHalfUp | ok | 82.5 | 91.3 | 91.3 | DIFF | `test ah,5` vs `test ah,1`; `0.0f` compared as a double constant | CV A1, A2 |
| 0x4395a4 | 490 | QdSg_FreeIre | ok | 71.0 | 83.6 | 83.6 | DIFF | float intermediates rounded through memory (`fstp/fld`, x6), float constants widened to double (x3); `sqrt` double argument pushed as `sub esp,8; fld; fstp` vs two dword pushes (x2) | CV A2, A4 |
| 0x43978e | 122 | QdSg_TestImage2 | ok | 92.2 | 100 | 100 | NEAR |  | - |
| 0x439808 | 332 | QdSg_Image4x3Linearity | ok | 97.6 | 100 | 100 | NEAR |  | - |
| 0x439954 | 388 | QdSg_Image5x4Linearity | ok | 96.0 | 100 | 100 | NEAR |  | - |
| 0x439ad8 | 119 | QdSg_Image6PctWhite | ok | 89.8 | 100 | 100 | DIFF | `Sleep` import form | - |
| 0x439b4f | 500 | QdSg_Image24x24 | ok | 99.0 | 100 | 100 | NEAR |  | - |

Medians: bytes 77.5, shape 100.0 (min shape 73.4). 8 of 13 at shape 100, 10 of 13 at >= 90.
All three functions under 90 % were read in full (`--diff`): every remaining line is one of the CV
rows cited; no SRC difference is open.

New compiler-version patterns (add to the CV list; none folded in the shape score):

| # | VC6 (target) | MSVC14 `/arch:IA32` | seen in |
| A1 | x87 compares `fld a; fcomp b; fnstsw ax; test ah,1/0x41; jne` | operands swapped and NaN-aware: `fld b; fcomp a; test ah,5; jp` | SetPattern (`v > 2.982`), RoundHalfUp |
| A2 | float expressions stay on the x87 stack; float constants used as `dword` (`fdiv [100.0f]`, `fcomp [0.0f]`); `1.0/x` is `fdivr qword [1.0]` | `/fp:precise` rounds each float intermediate through a stack slot (`fstp/fld`), widens float constants to `qword`, `fld1; fdivrp` | TimingToPixels, RoundHalfUp, FreeIre |
| A3 | switch jump table right after the `ret`, no padding | table aligned with `lea r,[r]` filler | SetPattern, SetTiming |
| A4 | double argument from memory pushed as two dword `push`es (high, low) | `sub esp,8; fld qword; fstp qword [esp]` | FreeIre (`sqrt(g_qdArea)`) |
| A5 | VC6 emits x87 only | MSVC14 x86 defaults to SSE2: needs `/arch:IA32` for any comparison | every FP function |

(`/fp:fast` was tried as well: FreeIre 91.0, TimingToPixels 81.2, but RoundHalfUp drops to 82.6; not adopted.)

Notes:
- Each string literal is a separate .data string in the original (no `/Gf`): the three
  `"IMGL Linearty"`, the many `"%s%d"`, `"IMGB"`, `"IMGE"` all have their own addresses.
- Switch cases are written in the original code order (jump tables 0x439249 colour, 0x439428
  pattern): colour 0,1,2,5,6,4,3; pattern 1,2,3,5,6,{0,7},8,9,13,10,11,{4,12}.
- SetTiming's polarity flip is written `p->x ? (p->x = 0) : (p->x = 1);`: the asm stores the
  member inside each arm and then the unused value of the whole `?:` to a temporary
  ([ebp-0xa8]/[ebp-0xac]). `x = x ? 0 : 1` would store the temporary first. UNSURE but shape 100 there.
- Globals defined here (only this TU references them): g_qdBoxX/W/Y/H 0x460534..0x46053a,
  g_qdBoxOffset 0x46053c, g_qdBoxSize 0x460540, g_qdVRes 0x460544, g_qdHRes 0x460546,
  g_qdLevel 0x4606a0, g_qdArea 0x4606a8. Extern (other TUs read them too): g_jobState 0x4606d0,
  g_sgColorSame 0x4606d4, g_sgIreLevel 0x4606b0, g_sgIreArea 0x4606b2, g_qdVersion 0x4606c8.
  The extern names must be used by whichever TU defines them (SgCtrl.cpp / ProcStepDlg.cpp).
- `SG_TIMING`, `SG_PATTERN_STATE` and a minimal `CSgCtrl` are declared in QdSg.h inside
  `#if !defined(AFX_SGCTRL_H__WINDAS__INCLUDED_)`; replace with `#include "SgCtrl.h"` once it exists.
- port_open/port_close/port_command are declared `extern "C" __stdcall` without dllimport (the
  original calls the import thunk 0x449512).

Source fixes the portable rebuild should also get:
- **0x43955f RoundHalfUp** (src/core/sg/sg_qd.cpp `QdRoundPixels`): the original adds 0.5 before
  `_ftol` (`fld [ebp+8]; fadd qword [0.5]; call ftol`), so it really rounds half up for v >= 0.5
  (and v < 0). The portable returns `SgFtol(v)` without the `+ 0.5`, i.e. truncates: every QD pixel
  count (HRES/HTOT/HSPD/HSPW, and the FREE_IRE box via g_qdHRes) can come out one pixel short.
  The comment there ("looks like rounding but is truncation") is wrong.
- 0x4395a4 FreeIre: no fix needed. The `fst dword [ebp-0xa8]` after `10.0 - sqrt()` is a dead
  float temporary (the division continues from ST0), so the portable's order gives the same value
  up to x87-vs-double precision.

Final scores (13 functions, built with pilot_build_sgprc.ps1 incl. /arch:IA32): bytes median 77.5, shape median 100 (min 73.4), adj. shape median 100 (min 73.4); 10 of 13 at shape >= 90, 11 at adj. shape >= 90; 0 byte MATCH.

#### TU #44 SgCtrl.cpp (CSgCtrl)

Files: `src/SgCtrl.cpp` / `SgCtrl.h` (SG_TIMING / SG_PATTERN types, the driver-DLL imports and the
other SG TUs' entry points are declared in SgCtrl.h). Range 0x43eb40-0x43f66f, 18 functions + 1 COMDAT.
Globals defined here (this TU's .data block 0x45e4f0-0x45e70b and .bss block 0x4606b4-0x4606d7):
g_vtgCard, g_sgTiming (initialised to the VGA default), g_sgLimits[11][5], g_sgPatternState,
g_sgPatternNames[21] (no code refs), g_sgPort, g_sgType, g_sgIsaNo, g_sgLimitMsg (short), g_dQdVersion
(double), g_jobState, g_jobColorState. (Final numbers: built with /arch:IA32; pattern B below was withdrawn, see "Source fixes found".)

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x43eb40 | 23 | CSgCtrl() | ok | 71.9 | 100 | 100 | DIFF | `this` slot | - |
| 0x43eb57 | 20 | ~CSgCtrl | ok | 100 | 100 | 100 | **MATCH** |  | - |
| 0x43eb6b | 17 | GetSgType | ok | 37.5 | 87.5 | 87.5 | DIFF | `return (short)intGlobal`: VC6 `mov ax,word [m]`, MSVC14 `movsx eax,word [m]` | CV (new A) |
| 0x43eb7c | 21 | SetSgName | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43eb91 | 21 | SetSgPort | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43eba6 | 21 | SetSgIsaNo | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43ebbb | 21 | SgSetInvert | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43ebd0 | 21 | SgSetColor | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43ebe5 | 21 | SgSetPattern | ok | 65.6 | 100 | 100 | DIFF |  | - |
| 0x43ebfa | 16 | SgGetTiming | ok | 100 | 100 | 100 | **MATCH** |  | - |
| 0x43ec0a | 16 | SgGetPatternState | ok | 100 | 100 | 100 | **MATCH** |  | - |
| 0x43ec1a | 703 | SgOpen | ok | 64.4 | 84.9 | 99.7 | DIFF | two-level switch (byte index table) vs flat table; BYTE return spilled to an int temp + `and 0xff` (x4); jump-table bytes disassembled | CV (new B, C, D; #10) |
| 0x43ef24 | 132 | SgClose | ok | 75.7 | 66.7 | 100 | DIFF | code identical; only the 7-entry jump table (data) differs in the disassembly | CV (new D) |
| 0x43efa8 | 496 | SgApply | ok | 53.4 | 91.0 | 99.6 | DIFF | two-level switch; jump-table bytes | CV (new C, D) |
| 0x43f198 | 140 | SgReset | ok | 89.6 | 100 | 100 | NEAR |  | - |
| 0x43f224 | 287 | SgSetDefaultTiming | ok | 73.4 | 69.0 | 69.0 | DIFF | float constant stores: VC6 `mov dword [m],imm32`, MSVC14 `movss`/`fld`+`fstp` from a constant (x9) | CV (new E) |
| 0x43f343 | 739 | SgCheckTimingLimits | ok | 56.0 | 78.1 | 78.1 | DIFF | SSE2 code (default /arch); with /arch:IA32: 78.1, rest = float consts widened to double, int->float spill, imul folding, `[0]`/`[1]` index forms | CV (new F, G; #8, #9) |
| 0x43f626 | 23 | SgSetDebug | ok | 71.9 | 100 | 100 | DIFF |  | - |

Not compared: 0x43f640 scalar deleting dtor (COMDAT). EH funclets 0x44dd90 (SgApply's CString) and
0x44dda3 (SgReset's local CSgCtrl) match the source's one destructible local each (maxState 1).

Medians (18 functions): bytes 65.6, shape 100. 12 of 18 at shape 100; 3 MATCH.

New compiler-version patterns (to add to pilot.md's CV list):
- **A** `return g_int;` from a `short` function: VC6 loads the low word (`mov ax,word [m]`); MSVC14 `movsx`.
- **B** call returning `BYTE` assigned to a `char` local: VC6 /Od stores eax to an int temp, reloads it, masks
  `and eax,0xff` and stores al; MSVC14 stores al directly (same family as #10). UNSURE that the VG_* imports
  return BYTE; this is the only declaration found that explains the temp.
- **C** a switch whose cases share targets (0-3, 4-5, ...): VC6 emits a byte index table + a short dword table
  (`mov cl,[idx+r]; jmp [tbl+ecx*4]`); MSVC14 /Od a flat dword table. Not source.
- **D** tool artifact: jump tables at the end of a function are disassembled as junk instructions; target and
  candidate tables differ in length/relocation masks, so shape loses up to ~30 points on small switch functions
  (SgClose: code identical, 67.4). pilot_compare.py should cut the span at the first jump-table address.
- **E** storing a float constant to a float global: VC6 `mov dword ptr [m], 0x41c96666`; MSVC14 loads it from
  a `__real@` constant (`movss`, or `fld`/`fstp` with /arch:IA32).
- **F** build flag: MSVC 14 defaults to /arch:SSE2, VC6 has x87 only. Every float function compiles to SSE.
  Recommend adding `/arch:IA32` to the check build (pilot_build*.ps1); SgCheckTimingLimits goes 41.3 -> 78.1.
- **G** with /arch:IA32 /fp:precise MSVC14 still widens float-typed constants (`x + 1`, `x / 1000` on a float,
  and also `1.0f`) to qword constants and rounds every `fild` result through a float temp (`fstp`/`fld`);
  VC6 uses dword constants (`fadd dword [1.0f]`) and keeps the fild on the stack. Tested: `1.0f` literals give
  the same MSVC14 output as int literals, so the source keeps int literals (float context) for 1/2/1000/1e6
  and double literals for 0.5/0.0005 (the target's qword constants).

Source fixes for the portable rebuild (src/core/sg): none found. Checked against sg_ctrl.cpp: SgOpen
(0x43ec1a) uninitialised status on the "not used" paths, SgApply (0x43efa8) case 8 skipping the Sleep, SgReset
(0x43f198) clearing 0x4606d0/0x4606d4 and running default timing + apply through a local CSgCtrl, SgCheckTiming
(0x43f343) arithmetic order and the V-frequency /1000 bug all agree. Notes only: the original's float constants
1, 2, 1000, 1e6 are float-typed (x87 extended evaluation, so no numeric difference); g_sgTiming's .data
initial value is the same VGA default SgSetDefaultTiming writes.

Final scores (18 functions, built with pilot_build_sgprc.ps1 incl. /arch:IA32): bytes median 65.6, shape median 100 (min 66.7), adj. shape median 100 (min 69.0); 13 of 18 at shape >= 90, 15 at adj. shape >= 90; 3 byte MATCH.

#### TU #1 AstroSg.cpp (Astro / Sony VG generators via TRANSDLL, 0x401000-0x40432f)

Files: `src/AstroSg.cpp`, `src/AstroSg.h`. 17 hand-written functions, all compile (MSVC 14.44, pilot flags via
`tools/pilot_build_sgprc.ps1 -Tu AstroSg`). No globals are defined: the TU's .data is only its string literals
(0x459070-0x459433, one copy per use); g_jobState 0x4606d0 and the IRE level/box shorts 0x4606b0/0x4606b2
are extern. AstroSg.h also carries a minimal CSgCtrl declaration, SG_TIMING / SG_PATTERN_STATE, the VG_*
argument blocks and the 15 TRANSDLL `__stdcall` import prototypes (replace CSgCtrl/SG_* by SgCtrl.h once it exists).

`shape %` is pilot_compare's score. `shape2 %` is the same normalisation plus three folds that carry no source
information (scratchpad helper `shape2.py`, not in the repo): (a) both sides cut after the single `ret`,
because pilot_compare decodes the inline switch jump table after the epilogue as instructions
(see the new CV/tool row T1 below); (b) `[ebp + r - N]` (local array, variable index) folded like `[ebp-N]`
(CV #1); (c) CV #8 constant-index sequences folded.

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x401000 | 286 | AstroSg_SetTimingAndPattern | ok | 71.5 | 74.0 | 100 | DIFF | jump table decoded as code (T1) | CV |
| 0x401156 | 2171 | AstroSg_SetTiming | ok | 29.9 | 96.5 | 96.5 | DIFF | x87 `fld/fmul/call __ftol` vs SSE2 `movss/mulss/cvttss2si` (new #18); `imul r,[m],K` (CV #9) | CV |
| 0x4019d1 | 621 | AstroSg_PtnCrosshatch | ok | 71.5 | 84.8 | 100 | DIFF | T1; keys[] displacement (CV #1) | CV |
| 0x401c5a | 621 | AstroSg_PtnWhite | ok | 72.1 | 86.1 | 100 | DIFF | T1; CV #1 | CV |
| 0x401ee3 | 708 | AstroSg_PtnGrayscale | ok | 72.6 | 86.8 | 100 | DIFF | T1; CV #1 | CV |
| 0x4021c3 | 496 | AstroSg_PtnBlack | ok | 74.8 | 83.8 | 100 | DIFF | T1; CV #1 | CV |
| 0x4023cf | 659 | AstroSg_PtnGray30Ire | ok | 71.6 | 87.3 | 100 | DIFF | T1; CV #1 | CV |
| 0x40267e | 734 | AstroSg_PtnWindow13 | ok | 38.1 | 86.1 | 99.0 | DIFF | T1; `(double)short` + sqrt in SSE2 (#18); with /arch:IA32 only an extra `fstp/fld` spill of the cast remains (#19) | CV |
| 0x402978 | 659 | AstroSg_Ptn6PctWhite | ok | 71.6 | 86.1 | 100 | DIFF | T1; CV #1 | CV |
| 0x402c27 | 621 | AstroSg_PtnChecker | ok | 72.1 | 86.3 | 100 | DIFF | T1; CV #1 | CV |
| 0x402eb0 | 621 | AstroSg_Ptn4x3Hatch | ok | 71.5 | 84.4 | 100 | DIFF | T1; CV #1 | CV |
| 0x403139 | 621 | AstroSg_Ptn5x4Hatch | ok | 71.5 | 85.0 | 100 | DIFF | T1; CV #1 | CV |
| 0x4033c2 | 621 | AstroSg_PtnSmallHatch | ok | 71.5 | 85.3 | 100 | DIFF | T1; CV #1 | CV |
| 0x40364b | 603 | AstroSg_PtnUser1 | ok | 71.2 | 86.3 | 100 | DIFF | T1; CV #1 | CV |
| 0x4038c2 | 673 | AstroSg_PtnColorBar | ok | 71.5 | 85.7 | 99.4 | DIFF | T1; frame size `sub esp` 0x74 vs 0x54 (CV #1) | CV |
| 0x403b7f | 322 | AstroSg_SelectProgram | ok | 62.2 | 98.8 | 98.8 | DIFF | frame size 0x60 vs 0x50 (CV #1) | CV |
| 0x403cc1 | 1612 | AstroSg_PtnMeme | ok | 5.6 | 26.9 | 100 | DIFF | 133 constant-index byte stores `byChar[r][c] = v` in the CV #8 form; T1 | CV |

Medians: bytes 71.5, shape 85.9, shape2 100. 14 of 17 have shape2 100; all 17 have shape2 >= 93.6.
Every function under shape 90 was inspected: no SRC difference is open.

Notes on the source:
- The VG_* argument blocks are structs of named dwords (`hatch.d0 = 0x40`), not `DWORD[n]` arrays. VC6 emits
  the same code for both; MSVC 14 /Od would emit CV #8 for every constant-index array element. Meme's 0x400-byte
  glyph buffer stays a `BYTE[64][16]` array (CV #8 accepted).
- SetTiming's final result test is a `switch (cRet)` with `case 0` first, then `case (char)0xd0` falling into
  `default` (code order of the case bodies and the byte-sized switch temporary give this); both error bodies
  re-test `cRet != 0`.
- Every DLL result goes through `nRet = VG_x(); cRet = nRet & 0xff; if (cRet != 0)` (int temp, then an
  explicit `& 0xff` into a char). Meme alone keeps the reduced value in an int (`movsx` into a dword slot).
- `VG_SetPtnCharacter` results are not even stored (three call sites); the other VG_SetPtn* results are stored
  and never tested.
- Per-function differences in where the parameter block is filled are reproduced: before the colour switch
  (most), after the keys (character patterns), or as an initialiser before the CSgCtrl ctor (Ptn4x3Hatch).

New compiler-version patterns (not in pilot.md's CV list):
- **#18 x87 vs SSE2.** VC6 does float math on the x87 stack (`fld`, `fmul`, `call __ftol`, `fild` of an int
  temporary). MSVC 14 x86 defaults to /arch:SSE2 (`movss`, `mulss`, `cvttss2si`, `cvtsi2sd`). **Fixable in the
  check build:** compiling with `/arch:IA32` gives back the x87 sequence (SetTiming shape2 93.6 -> 96.5,
  Window13 96.8 -> 99.0). Recommend adding `/arch:IA32` to the pilot flags for every TU with float code
  (MSVC-14-only flag, so it does not touch the VC6 source).
- **#19 float temporaries under /arch:IA32.** Even with /arch:IA32, MSVC 14 multiplies a float by a `100.0f`
  constant as `fmul qword` (double constant) where VC6 uses `fmul dword` (`__real@4@...`), and it spills a
  `(double)` cast result (`fstp qword [t]; fld qword [t]`) before passing it to `sqrt`.
- **T1 (tool, not compiler).** pilot_compare decodes the inline switch jump table that VC6 and MSVC 14 both place
  after the function's `ret` as instructions (target: table bytes; candidate: zero bytes under relocations). Each
  7-entry colour switch costs about 14 shape points in a 600-byte function. Suggested fix for pilot_compare:
  stop the normalised list at the jump-table start (or at the final `ret` for /Od functions).

Fixes the portable rebuild (R/src/core/sg/sg_astro.cpp) should get:
- None that change behaviour. Two documentation-level corrections:
  - 0x403cc1 AstroPtnUserChar: rows 3-17 of the glyph write 7 bytes, not 8 (byte 7 is uninitialised stack in
    the original); the portable zero-fills, so its output is the same.
  - 0x401156 AstroSetTiming: the result of VG_SetPtnSelect is tested as `0 -> ok`, `-0x30 -> error`,
    `anything else -> error`, with the error message and VG_Close the same in both error paths; this is what the
    portable does.

Final scores (17 functions, built with pilot_build_sgprc.ps1 incl. /arch:IA32): bytes median 71.5, shape median 86.1 (min 26.9), adj. shape median 100 (min 96.5); 2 of 17 at shape >= 90, 17 at adj. shape >= 90; 0 byte MATCH.

#### TU #39 ProcStepDlg.cpp (CStepDlg, a.k.a. CPrcRunDlg)

Files: `src/ProcStepDlg.cpp` / `ProcStepDlg.h`. The class is a VC6 ClassWizard CDialog (IDD_STEP 135):
- AFX_DATA, AFX_VIRTUAL and AFX_MSG blocks.
- The message map has the 9 entries of msgmaps_ordered.md in the original order: OnCtlColor, OnHScroll,
  OnButton1..5 (ON_COMMAND 129..133), OnTimer, then ON_MESSAGE(WM_USER+0x64, OnGotoStep).
- Virtual overrides follow vtable 0x451db8.
- Members and offsets come from layouts/prc.h, with two corrections:
  - 0x144 is `short m_nLayout[10]`, the saved slider layout;
  - `short m_n8368` at 0x8368.
- Resource IDs come from src/ui/resource.h.

Globals: the TU's .bss 0x460058-0x460533 is defined at the top in reverse address order (fonts, brushes,
g_prcButtonLabels[24], interpreter state V[], Vset, RSV, button/jump/message/register lists, DCNV table,
g_pStepDlg). That produces the 12 `$E` functions 0x42d310..0x42d56c (comment-only tags). 0x460358, 0x46032c,
0x460306 and 0x460316 are elements of neighbouring arrays, not separate globals. Shared state of the
CFactPresetDlg TU (0x460590..0x4605c8) is extern.

The TU was written in four address-ordered parts (A ctor..ShowSignalStatus, B ExecStep, C
ShowMessages..OnHScroll, D JobMath..JOBTOKEN COMDATs) and assembled into one file.

##### Part A

| 0x42d584 | 2019 | CStepDlg() | ok | 33.7 | 92.3 | 95.4 | DIFF | vptr store after member ctors (VC6); CV-S16 short-immediate stores; CV #8 `m_pProductEdit[0..2]` | CV |
| 0x42dd67 | 1498 | ~CStepDlg | ok | 18.0 | 79.6 | 83.9 | DIFF | CV-DEL (VC6 `delete p` copies p through two temps, calls `call [r+4]`); EH state 6 store at entry (CV #13); CV #8 | CV |
| 0x42e341 | 140 | DoDataExchange | ok | 86.8 | 89.1 | 100 | DIFF | CV-M only (embedded-control offsets) | CV |
| 0x42e3cd | 10 | _GetBaseMessageMap | n/a | | | | | BEGIN_MESSAGE_MAP, comment-only tag | - |
| 0x42e3d7 | 16 | GetMessageMap | n/a | | | | | BEGIN_MESSAGE_MAP, comment-only tag | - |
| 0x42e3e7 | 3188 | OnInitDialog | ok | 46.6 | 79.4 | 81.5 | DIFF | CV-S16 (x30), CV #7 (short `+=`), CV #8 (`m_nLayout[k]`), CV #9 (`imul r,[m],K`), CV-VIRT (CButton/CEdit/CStatic/CScrollBar::Create are virtual in MFC 14: extra vtable loads) | CV |
| 0x42f05b | 25 | OnTimer | ok | 59.4 | 100 | 100 | DIFF |  | - |
| 0x42f074 | 521 | LoadPrc | ok | 48.6 | 95.7 | 97.0 | DIFF | CString passed through `...` (Format("%-15s", g_strPrcPath) / str.Mid(2)) codegen; slot order | CV |
| 0x42f27d | 1506 | SetInternalColor | ok | 19.0 | 69.2 | 69.2 | DIFF | every `m_nToggleFlag[0..2]` / `m_nToggleReg[0..2]` access is CV #8 (`mov r,2; imul r,r,0` / `shl r,1`); the diff aligns no other difference; byte switch temp | CV |
| 0x42f85f | 1370 | RunSteps | ok | 45.4 | 78.9 | 86.3 | DIFF | CV-S16 / `or r,-1` stores, CV #8 (`m_pButton[0]`, `g_nBtnIds[k]`), `cwde` (VgVtg N4), BYTE->short arg promoted twice; jump table after `ret` cut by shape2 | CV |
| 0x42fde8 | 1274 | ShowSignalStatus | ok | 40.6 | 91.8 | 92.1 | DIFF | VC6 stores the (void) result of each `?:` Format branch to a temp ([ebp-0x64..0x70]); x87 float constants | CV |

- Part A: 9 functions with code + 2 comment-only message-map tags; all compile (warnings only: C4244 LONG->short in OnInitDialog's layout math, as in the original).
- shape-d median 92.1 (min 69.2); raw shape median 89.1. No SRC difference left: every function under 90 was read in the normalised diff.
- New CV patterns found in part A:
  - **CV-M** MFC 14 class sizes (CWnd 0x80, CDialog 0xa8 vs 0x40 / 0x60): all CStepDlg member displacements and embedded-control `add ecx, off` differ. Folded by sgprc_shape.py `--d`.
  - **CV-S16** MSVC 14 stores a 16-bit immediate through a register (`mov r,imm; mov word [m],r16`, `xor r,r` for 0, `or r,-1` for -1); VC6 uses `mov word ptr [m], imm16`. Extends pilot CV #16 to shorts and non-zero values; very frequent in this TU.
  - **CV-DEL** `delete p` (virtual deleting dtor): VC6 copies p to two frame temps before the null test and calls `call dword ptr [edx+4]`; MSVC 14 keeps one temp and calls through a register.
  - **CV-VIRT** CButton/CEdit/CStatic/CScrollBar::Create are virtual in MFC 14, non-virtual (direct mfc42 thunk) in MFC 4.2.
  - **CV-TERN** VC6 stores eax after a `void` call used as a `?:` operand (temp slot per `?:`); MSVC 14 does not.
- Header / prelude changes (ProcStepDlg.h, prelude.cpp): `m_byUnk144[0x1a]` -> `short m_nLayout[10]` (0x144, saved slider layout, also read by SetupSliders) + `BYTE m_byUnk158[6]`; new `short m_n8368` at 0x8368 (OnInitDialog sets 1; OnGotoStep uses it); `g_nDcnv4f4` retyped `CStepDlg*` (OnInitDialog stores `this`); g_n074..g_n09a renamed g_nBtnLeft..g_nPrdRight (control layout).
- partA preamble defines `PRC_HEADER` / `PRC_STEP` (record views of m_byRec, with a `p.dcnvTable` union member) and externs g_bProcOpen 0x46058e, g_focusState, g_curItem, g_bDebug, g_chsItems, g_strPrcPath, plus `#include "SgCtrl.h"`. Other parts may define their own record struct: dedupe when hoisting.
- The message map uses an `#if _MSC_VER > 1200` entry for OnGotoStep (now declared `void` by part C): MFC 14's ON_MESSAGE static_casts the handler, VC6's C-style cast accepted it.
- Portable-rebuild notes (behaviour, no fix strictly needed): 0x42e3e7 creates the 4 read-back statics with the same control IDs (0x99+i) as the slider-name statics; 0x42fde8 tests the '#' register-name prefix of chs item 0x15 (H freq) for the V-frequency sign too, not item 0x16. Check src/ui/StepDlg.cpp reproduces both.

##### Part B


| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x4302e2 | 14328 | ExecStep | ok | 36.6 | 82.0 | 89.3 | DIFF | the call skeleton is identical: 315 calls in both, and the gaps between successive calls have the same length except where CV #8 constant indices appear (g_nMonRegs[0]/[1], g_nRgbVals[0..2], m_nToggleReg[0..2], g_nBtnIds[4], g_nAdjRegs[4], nList[0], g_manualSgText[0]). Also: CV #16 (`mov word [m],0xffff` / `,1` emitted as `or r,-1` / `mov r,1` + store); CV-M (member displacements, e.g. m_listLog 0x83ec vs 0x84b8); and N-B1 below (struct field offsets folded into the index) | CV |

- Method: shape-d plus a scratch fold that also drops CV #8 `mov r,K; imul/shl r,..` pairs and `[ebp+r*2-N]` slots, which gives 94.1%. A per-call gap comparison found no difference in statement order or branch shape. Every case body is emitted in the original's case order (1, 1D, 1C, 1B, 2, 3..C, E, F, 10, 11, 15, 12, 13, 14, 16..19, 1E, 1F), so the source lists the cases in that order.
- New CV pattern **N-B1**: VC6 folds the struct offset of a byte field in an array-of-struct element into the displacement: `mov r,i; add r,cur*0x82; movzx [this + r + 0x188]` (0x15e + 0x2a). MSVC14 /Od emits `lea r,[this + cur*0x82 + 0x15e]` and then `[r + i + 0x2a]`. Word fields use the lea form in both compilers.
- Record access: a `PRC_REC` typedef (0x82 bytes, a union per step code, offsets from layouts/prc.h) and `#define STEPREC(n) (((PRC_REC*)m_byRec)[n])` are in the PREAMBLE. UNSURE: the original member was probably `PRC_REC m_rec[0x100]`, because word fields are addressed as `lea r,[this+cur*0x82+0x15e]; mov ax,[r+i*2+0x34]`. Changing the member only requires redefining STEPREC.
- Header and prelude fixes I made (ProcStepDlg.h + psd/prelude.cpp):
  - `g_byVSet` (0x460170) and `g_byRsvValid` (0x460106) changed from BYTE to `char`, because every read is `movsx byte`.
  - `g_n358` removed: 0x460358 is `g_nBtnIds[4]`, which ExecStep case 0x19 sets to 0 after its 5-button loop. The same pattern applies to 0x46032c = `g_nAdjRegs[4]`, 0x460306 = `g_nMonDelays[1]` and 0x460316 = `g_nMonRegs[1]`.
  - `int DrawGrid()` (0x40a7c8) and `void MarkPoint(short,short)` (0x40aa6e) added to the CDcnvPointDlg stand-in.
- `CFactPresetDlg` member +0x60 is written with a 16-bit store (`mov word [ebp-0x1898],0`), so it is `short`. layouts/dlgpreset.h has s32.
- Stack objects of other TUs (CFailureDlg, CFactPresetDlg, CFactPresetSimpleDlg, CManualSgDlg, CGlobals) are declared as stand-ins in the PREAMBLE, each under its future header guard. CSgCtrl comes from SgCtrl.h.
- Portable-rebuild fixes: none. ProcedureRunner.cpp's handlers agree with the original, including the tie rules in the RGB min/max jumps (0x4323e2 / 0x432959), RSV_SET continuing past -1, and ABL's box not stopping the job. The deviations it documents (V index > 100, MAX_MIN tail) are original behaviour.

##### Part C


shape-d = shape with CStepDlg member displacements folded (scratchpad sgprc_shape.py --d; CV-M: MFC14 CWnd 0x80 / CDialog 0xa8 vs MFC 4.2 0x40 / 0x60).

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x433b56 | 648 | ShowMessages | ok | 46.0 | 92.0 | 93.1 | DIFF | MFC14 `CString::Find(psz, iStart=0)` pushes an extra 0 (CV-F); bool temp of `operator==` (CV #10); slots | CV |
| 0x433dde | 113 | HideMessageRows | ok | 75.8 | 94.3 | 100 | DIFF | member offsets only (CV-M) | - |
| 0x433e4f | 134 | HideSliderRows | ok | 81.2 | 92.5 | 100 | DIFF | CV-M | - |
| 0x433ed5 | 107 | HideButtons | ok | 66.4 | 94.3 | 100 | DIFF | CV-M | - |
| 0x433f40 | 893 | ShowButtons | ok | 44.4 | 81.3 | 86.7 | DIFF | `m_byRec[cur][0x19]` constant 2nd index (CV #8); zero stores (CV #16); global-array reloc display (CV-R) | CV |
| 0x4342e8 | 647 | ShowReadback | ok | 44.8 | 79.5 | 81.9 | DIFF | constant indexes `m_byRec[cur][0x4a]`, `m_pReadbackValue[2]`, `g_nMonVals[0]` (CV #8); CV #16 | CV |
| 0x43456f | 166 | ShowProductInfo | ok | 34.8 | 65.4 | 65.4 | DIFF | `m_pSliderName[0]` etc.: constant member-array index (CV #8) | CV |
| 0x434615 | 109 | HideProductInfo | ok | 30.1 | 67.6 | 67.6 | DIFF | same (CV #8) | CV |
| 0x434682 | 1477 | SetupSliders | ok | 25.4 | 73.2 | 76.6 | DIFF | `m_nLayout[k]` constant index (CV #8); `add r,[m]` (CV #9); CV #16 | CV |
| 0x434c47 | 223 | OnGotoStep | ok | 43.4 | 82.9 | 87.8 | DIFF | `mov [ebp-L],1` via register (CV #16); `m_byRec[k][0x19]` (CV #8) | CV |
| 0x434d26 | 21 | OnButton1 | ok | 53.1 | 100 | 100 | DIFF |  | - |
| 0x434d3b | 21 | OnButton2 | ok | 53.1 | 100 | 100 | DIFF |  | - |
| 0x434d50 | 21 | OnButton3 | ok | 53.1 | 100 | 100 | DIFF |  | - |
| 0x434d65 | 21 | OnButton4 | ok | 53.1 | 100 | 100 | DIFF |  | - |
| 0x434d7a | 21 | OnButton5 | ok | 53.1 | 100 | 100 | DIFF |  | - |
| 0x434d8f | 130 | FixupButtonJumps | ok | 66.0 | 80.0 | 80.0 | DIFF | CV #16; global-array reloc display (CV-R) | CV |
| 0x434e11 | 250 | OnStepButton | ok | 49.3 | 84.0 | 90.1 | DIFF | CV #16; `g_nBtnIds[n-1]` folded -2 displacement shown as `[r*2 - R]` (CV-R) | CV |
| 0x434f0b | 512 | WriteProductInfo | ok | 49.6 | 89.8 | 89.8 | DIFF | `nYear -= 1990` 16-bit (CV #7); CV #16; `g_nProductRegs[0]/[1]` (CV #8) | CV |
| 0x43510b | 41 | SignExtend8 | ok | 33.3 | 96.8 | 96.8 | DIFF | `test` dropped after `and r,0x80` (CV #4, not folded when no cmp) | CV |
| 0x435134 | 19 | OnOK | ok | 46.9 | 100 | 100 | DIFF |  | - |
| 0x435147 | 11 | OnCancel | ok | 68.8 | 100 | 100 | DIFF |  | - |
| 0x435152 | 502 | OnCtlColor | ok | 55.6 | 88.5 | 88.5 | DIFF | `m_pSlider[0..7]` constant index (CV #8) | CV |
| 0x435348 | 57 | ResetJobRegs | ok | 68.8 | 57.1 | 57.1 | DIFF | `mov word [m],0xffff` vs `or r,-1; mov [m],r` (CV-N, new) | CV |
| 0x435381 | 1254 | SgSetSignalPatternRgb | ok | 38.5 | 93.9 | 93.9 | DIFF | `nRgb -= 10` 16-bit (CV #7); CV #16 | CV |
| 0x435867 | 633 | PrcWait | ok | 58.5 | 64.2 | 98.9 | DIFF | jump table decoded as code (CV-J); cut in shape-d | CV |
| 0x435b80 | 583 | OnHScroll | ok | 53.9 | 86.7 | 94.8 | DIFF | CV #16; jump table (CV-J) | CV |

Medians: bytes 53.1, shape 90.9, shape-d 94.3; 16 of 26 have shape-d >= 90. Every gap read is CV; no SRC open.

- New CV patterns:
  - CV-N: VC6 stores a constant -1 to memory as `mov word ptr [m], 0xffff`; MSVC14 /Od uses `or r,-1; mov [m],r` (sibling of CV #16).
  - CV-F: MFC14 `CString::Find(LPCTSTR, int iStart = 0)` has a second (defaulted) parameter; MFC 4.2's has one, so every Find call pushes an extra `push 0`.
  - CV-R (tool): a global array indexed by a register shows as `[r*2 + R]` in the target but `[r*2]` (disp in the relocation) or `[r*2 - R]` (folded `a[n-1]`) in the candidate; pilot_compare does not fold it.
  - CV-J (tool): inline switch jump/index tables (PrcWait, OnHScroll, ShowButtons) decoded as instructions.
- Source/layout notes for the parent:
  - Header: OnGotoStep changed to `afx_msg void OnGotoStep(WPARAM, LPARAM)` (0x434c47 never sets eax; a `return` would emit one). VC6's ON_MESSAGE casts any member pointer; MFC14's checks the type, so part A's message-map entry needs a cast under `_MSC_VER > 1200`.
  - The 0x433dde function hides the READ-BACK rows (m_pReadbackValue/m_pReadbackName 0..3), not message rows; name kept (HideMessageRows), UNSURE.
  - SetupSliders writes `g_nLinked[i + 1] = -1`, so for i == 7 it writes one short past g_nLinked[8] (into g_nLinked's neighbour 0x4602f0 = g_nProductRegs[0]): original bug reproduced (portable rebuild should keep the bounds-safe form).
  - WriteProductInfo reads "%d" into `short` year/week (sscanf writes 4 bytes; harmless with the frame layout): original behaviour, MSVC14 warns C4477.
  - Preamble includes SgCtrl.h and ChsData.h; MdlData.h cannot be included next to SgPrcShared.h (both define MDL_TIMING), so CMdlData is a stand-in.
- Portable rebuild (R/src/core) items to check (not edited): 0x434682 slider-pair overflow above; 0x433dde hides read-back rows; 0x435381 signal 201 is replaced by mdl defaultPre before the range check, pattern 14 forces IRE 100 / area 50 and sends pattern 13.

##### Part D

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x435ddf | 3655 | JobMath | ok | 27.1 | 79.0 | 83.3 | DIFF | CV-M; imm16 stores via register (CV-N1); `[ebp+r*8-N]` token-array slots not folded by the tool; MSVC14 CString operators are cdecl templates (`add esp`), friend `operator!=` returns bool (`movzx` vs `and 0xff`); no EH state stores for Mid() temporaries (CV-N3); CV #8 (`szOp[1]=0`), jump-table junk | CV |
| 0x436cc3 | 1408 | ApplySliderStep | ok | 46.7 | 83.9 | 85.7 | DIFF | relocated zero-disp `[r*2+g]` printed as `[r*R]` (tool, CV-N2); imm16 stores (CV-N1); CV #9 imul folding; CV-M | CV |
| 0x437243 | 373 | ApplySliderEdit | ok | 58.3 | 88.5 | 90.7 | DIFF | Left() temp without EH state (CV-N3); bool return `and 0xff` vs movzx; CV-N2 | CV |
| 0x4373b8 | 1555 | HandleTabKey | ok | 53.1 | 70.6 | 85.4 | DIFF | CV #8 (`m_pButton[0]`, `m_pProductEdit[0]`); imm16 stores incl. `or r,-1` for 0xffff (CV-N1); jump-table junk; CV-M | CV |
| 0x437a15 | 930 | PreTranslateMessage | ok | 50.1 | 67.4 | 86.7 | DIFF | 14 x imm16 store (CV-N1); CV-N2 on `g_nBtnIds[i]` and the index table; jump-table junk | CV |
| 0x437ea5 | 1333 | JobPolaritySweep | ok | 45.5 | 93.0 | 93.0 | DIFF | CV #9 (`imul r,[m],0x21c`), CV #8 (`g_chsItems[6]`), CV #11 struct-copy order, CV #10 BYTE/WORD loads | CV |
| 0x4383da | 964 | JobPolarityShow | ok | 42.9 | 91.8 | 92.2 | DIFF | same as JobPolaritySweep | CV |

Medians (7 functions): bytes 46.7, shape 83.9, shape-d 86.7. All compile.

Not compared (compiler-generated / MFC inline COMDATs, comment-only tags): 0x4387a0 scalar deleting dtor,
0x4387d0 CRect::operator LPRECT, 0x4387e0 CString::GetAt, 0x438800 operator!=(LPCTSTR, const CString&),
0x438820 / 0x438840 JOBTOKEN implicit ctor / dtor (NAMES.md "ConstructElement" / "DestructElement": they
are the element ctor/dtor passed to `eh vector constructor iterator' for JobMath's two JOBTOKEN[30]
arrays), 0x438860 CWnd::MoveWindow(LPCRECT,BOOL), 0x4388a0 GetWindowRect, 0x4388c0 GetClientRect,
0x4388e0 CWnd::OnTimer, 0x438900 CDialog::Create(UINT,CWnd*). Part D's code naturally produces GetAt,
operator!= and the JOBTOKEN pair; the others come from other parts' calls.

- **Source fix found (SRC)**: JobMath's first tokeniser test is materialised (0/1 temp, then `cmp 0`) in
  the original; a plain `if (isalnum(c) || c=='_')` branches directly. Written as
  `if ((isalnum(c) || c == '_') != 0)`; MSVC14 then produces the same materialised form (verified on a test file).
- **"Empty string" .bss dwords 0x460514..0x460530 are `""` literals**, not globals: VC6 emits all-zero
  string literals into .bss (4-byte aligned, after the TU's globals, in source order: ExecStep's
  SetWindowText("") = 0x460514, JobMath's 7 = 0x460518..0x460530). Removed the 7 g_szEmpty5xx definitions
  from the prelude and the externs from ProcStepDlg.h, except `g_szEmpty514` (marked TO REMOVE, still
  used by partB: replace with "").
- **New CV patterns**:
  - CV-N1: VC6 stores 16-bit constants as `mov word ptr [m], imm16`; MSVC14 /Od goes through a register
    (`mov eax,imm; mov [m],ax`, `xor`/`or r,-1` for 0/0xffff). Extends pilot CV #16 to all short stores.
  - CV-N2 (tool): a relocated global array with zero displacement in the .obj is printed `[r*2]` by capstone,
    so the shape compares `[r*R]` with the target's `[r*R + R]` (also `byte ptr [r]` for jump index tables).
  - CV-N3: MSVC14 does not emit EH state stores for full-expression CString temporaries (Mid/Left/operator+
    results); VC6 gives each its own state (JobMath maxState 12 = 6 locals + 6 temporaries).
  - CV-N4: MSVC14's CStringT operators (+, !=, ==) are cdecl template functions (`add esp,N` after the
    call) and the comparison friends return bool (`movzx`), VC6 MFC 4.2 uses `and eax,0xff`.
- **Portable-rebuild notes** (behaviour already as the portable has it, no fix needed): JobMath's evaluate
  loop runs to the token count n, not the postfix count (0x436830); JobMath stores Vn only for n < 100 while
  reads allow n <= 100 (0x436b22); JobPolaritySweep writes register code 1 with the last value read after
  the post-register pulse (0x43834f) (the portable reproduces it).

Final scores (43 functions, built with pilot_build_sgprc.ps1 incl. /arch:IA32): bytes median 48.6, shape median 88.5 (min 57.1), adj. shape median 92.1 (min 57.1); 19 of 43 at shape >= 90, 24 at adj. shape >= 90; 0 byte MATCH.
