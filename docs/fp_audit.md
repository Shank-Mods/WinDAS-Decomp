# Floating-point audit (x87 vs portable rebuild)

Why: Ghidra's pseudo-C dropped an `fadd qword [0x451ea8]` (+0.5) in 0x43955f, so the rebuild truncated where
the original rounds. Every function of the program's own code (0x401000-0x44674a) that does floating-point
work was re-checked against the **disassembly** (capstone on `original/windas/windas.exe.bak`), not the pseudo-C.

Rerun: `python -I tools/fp_audit.py` (table) / `python -I tools/fp_audit.py --ops [0xADDR ...]` (x87 op
sequence with constants read from the image, and the format string of each sprintf/sscanf/Format call).
It lists every function with an x87 instruction or a call to `_ftol`, `sqrt`, `sprintf`, `sscanf`, `fprintf`,
`atof`, `_controlfp` (CString::Format is shown but alone does not qualify).

## Precision model of the original

- The CRT startup (0x449ff0) calls `_controlfp(0x10000, 0x30000)` = `_PC_53`: the x87 rounds every result to a
  53-bit mantissa. Register values therefore equal C `double` results (only the exponent range is wider, which
  matters only on overflow/underflow). So a `double` expression in the rebuild matches an x87 sequence exactly
  as long as every `fstp dword` (store to float) is a `(float)` in the rebuild and nothing else is.
- A single +, -, *, / of two floats computed in double and then rounded to float equals the float operation
  (53 >= 2*24+2), so float arithmetic in the rebuild is fine where the original stores each result to float.
- What is NOT equivalent: a float division/multiplication in the rebuild where the original keeps the
  quotient in the register (passes it to printf as a double, or uses it in a further operation), and a
  rebuild float temporary where the original keeps a double.
- `_ftol` truncates toward zero (chop mode); `SgFtol(double)` = `(int)v` and `FtolShort` do the same.
  No `fistp`/`frndint` occurs in the program's own code.

## Results (49 functions)

Rebuilt locations are the `// Original:` tags in `src/` (line of the tag).

| addr | name | rebuilt file:line | verdict | evidence |
|---|---|---|---|---|
| 0x401156 | AstroSetTiming | src/core/sg/sg_astro.cpp:83 | identical | 5x `fld float; fmul dword 100.0f; _ftol` = `SgFtol((double)x * 100.0f)` |
| 0x40267e | AstroPtnIreWindow | src/core/sg/sg_astro.cpp:207 | identical | `fild area; sqrt; fmul qword 100.0; _ftol` |
| 0x40b074 | DownloadPresetTimings | src/core/app/monitor_ops.cpp:386 | identical | `fld fH; fadd qword 0.0005; fmul qword 10.0; _ftol`, same for fV with 100.0 |
| 0x40ebb7 | CEtiDlg::OnInitDialog | src/core/dlgdata/maint_dlgs.cpp:437 | identical | float hours -> double, `%-10.1f` |
| 0x4133da | CFactPresetDlg::ShowSignalInfo | src/core/dlgpreset/fact_preset_dlg.cpp:331 | identical (output); code made exact | `fild v; fdiv 10.0f; fst dword f; fstp qword`: the FIRST Format gets the unrounded double, later ones the float. Rebuild used the float for all; no visible difference at `%3.2f` for 16-bit v (n/10, n/100 are never near a .xx5 boundary). Now passes the double first. No test (not observable). |
| 0x41a1db, 0x41a735, 0x41acfc, 0x41b224, 0x41b600 | CLoadDataDlg::LoadBlock* | src/core/dlgdata/data_dlgs.cpp:1139/1079/1021/974/893 | identical | no x87; sscanf/Format formats are integer/hex only |
| 0x41e217 | CManualSgDlg::OnInitDialog | src/core/dlgpreset/sg_dlgs.cpp:467 | **FIXED** | row 6 is `fld hFreq; fdiv dword 1000.0f; fstp qword` -> Format gets the double quotient. Rebuild did `hFreqHz / 1000.0f` in float: 15000.5 Hz showed "15.000" instead of "15.001". Test: `manual_sg_grid` (tests/dlgpreset). Other rows: float -> double, identical. |
| 0x420190 | CModel::SelectTiming | src/core/app/monitor_ops.cpp:255 | **FIXED** | `fld 1000.0f; fdiv fH; fidiv h0; fstp QWORD [ebp-0x58]`, then 6x `fild h[k]; fmul qword [ebp-0x58]; fstp dword`. Rebuild kept us-per-pixel as a float and multiplied in float: the SG H times (hTotal/hBlank/hFP/hSync/hBP/hActive us) could differ in the last float bit, which can move `_ftol(x*100)` (Astro) or QD pixel rounding by 1. Test: `select_timing_h_times_use_double_us_per_pixel` (tests/app; checks all PRE timings of 3549.mdl and that the old formula differs for some). |
| 0x421da8 | MsgTable load | src/core/prc/MsgTable.cpp:125 | identical | no x87 (integer sscanf) |
| 0x42312f | CModelSelDlg::FillGrid | src/core/dlgdata/model_sel_dlg.cpp:78 | identical | no x87 |
| 0x4264ea, 0x427230, 0x4273c7, 0x427843, 0x427d6f | MPU write/viewer | src/core/dlgdata/mpu_viewer_dlgs.cpp:162/272/282/323/364 | identical | no x87 (integer sscanf/Format) |
| 0x428a8e, 0x428ab6, 0x428b8e, 0x428bb6, 0x428d2d, 0x428d55 | CMSFlexGrid Get/Set(Cell)FontWidth etc. | src/ui/msflexgrid.cpp:378/386/412/420/497/505 | identical | VT_R4 property get (`fld` return) / put (float promoted to double for varargs) |
| 0x42fde8 | CPrcRunDlg::ShowSignalStatus | src/core/prc/ProcedureRunner.cpp:395 | identical | `fild; fdiv 10.0f / 100.0f; fstp dword` then each Format reloads the float: rebuild `(float)((double)v/10.0)` |
| 0x434f0b | WriteProductInfo | src/core/prc/ProcedureRunner.cpp:611 | identical | no x87 |
| 0x435ddf | CPrcRunDlg::JobMath | src/core/prc/JobMath.cpp:73 | identical | A[k] at ebp-0x2f4+4k; `fld A[k-2]; fop A[k-1]; fstp dword A[k-2]` (operand order checked for - and /); `&`: `_ftol` both, movsx, and, fild -> float; result `_ftol(A[1])` -> short. sscanf "%f" note: MSVC converts the digits straight to float; the rebuild goes strtod -> float, which can differ only for decimal numbers > 2^24 that are ties after double rounding (tokens are V values and small literals). |
| 0x438ba0 | QdSetTiming | src/core/sg/sg_qd.cpp:78 | identical | float hFreq -> double, `%s%6.0f` |
| 0x439265 | QdSelectImage | src/core/sg/sg_qd.cpp:140 | identical | `fcomp qword 2.982; test ah,0x41; jne Linearty` = `qdVersion <= 2.982` (NaN would also pick Linearty; atof never returns NaN) |
| 0x4394d9 | QdCalcHPixels | src/core/sg/sg_qd.cpp:26 | identical | `fdivr qword 1.0` -> float pixUs; each `x / pixUs` rounded to float arg; out[1]=0x2c, out[0]=0x40, out[2]=0x34, out[3]=0x38 |
| 0x43955f | QdRoundPixels | src/core/sg/sg_qd.cpp:16 | identical (fixed earlier) | `v<0.5 ? (v<0 ? round : 0) : round`, round = `_ftol(v + 0.5 qword)` |
| 0x4395a4 | QdIreBox | src/core/sg/sg_qd.cpp:182 | **FIXED** | `sqrt; fst dword (unused); fdiv dword 10.0f; fstp dword size`: divides the unrounded sqrt. Rebuild rounded sqrt to float first: qdBoxSize differs for ireArea 2, 6, 8, 13, 17, ... (6 is pattern 0xb). Offset `(10 - sqrt)/20` was already right. Searched: no RECT W/H value changes for widths 1..2048, so the generator commands were not affected. Test: `sg_qd_ire_box_size_uses_unrounded_sqrt` (tests/sg). |
| 0x43b43b, 0x43b8b5, 0x43bd2f, 0x43c18d, 0x43c544, 0x43c6db | Save data | src/core/dlgdata/data_dlgs.cpp:556/501/441/389/364/223 | identical | no x87 |
| 0x43ec1a | SgOpen | src/core/sg/sg_ctrl.cpp:49 | identical | `atof` -> `fstp qword qdVersion` |
| 0x43f343 | SgCheckTiming | src/core/sg/sg_ctrl.cpp:219 | identical | all 11 `_ftol` sites and every operand order checked (`fdivr dot` = dot / (fH/1000); `fdivr hTotal` = hTotal / n; float stores of pix, dot, newPix and the 6 H times; `+0.5`/`+0.0005` qword constants). Old UNSURE about extended precision replaced: the original runs at PC_53. |
| 0x43fd3e | StdData | src/core/data/std_data.cpp:30 | identical | no x87 |
| 0x44102a | VtgWriteBoxFile | src/core/sg/sg_vtg.cpp:117 | identical | `(10 - sqrt) * 5.0f` and `sqrt * 10.0f` computed in double, stored float, `_ftol` |
| 0x4413b9 | VtgWriteColorFile | src/core/sg/sg_vtg.cpp:138 | identical | no x87 |
| 0x44174a | VtgWriteTimingFile | src/core/sg/sg_vtg.cpp:64 | **FIXED** | H freq line `fld; fdiv dword 1000.0f; fstp qword` -> double quotient; rebuild divided in float (15000.5 Hz -> "15.000" instead of "15.001" in DAS_VTG.vtt). `%5.0f` line `((dot/fH)*1e6*hAct)/hTot` was right. Test: `sg_vtg_timing_file_hfreq_double_quotient` (tests/sg). |
| 0x44281e, 0x442b92, 0x442f04 | Viewer | src/core/dlgdata/mpu_viewer_dlgs.cpp:623/588/576 | identical | no x87 |
| 0x44459e | CAboutDlg::PreTranslateMessage | src/core/dlgdata/service_dlgs.cpp:61 | identical | `fild v; fdiv qword 2.0; fstp dword`; rebuild `(float)v / 2.0f`: /2 is exact, both round once |

## Effect on monitor traffic

None of the fixes changes bytes sent to the monitor. SelectTiming feeds the SG timing (pattern generator
commands, and the Astro program's `_ftol(us*100)` values); QdIreBox / ManualSg / VTG affect generator-side
values and display text only.

## matching/src (not edited, report only)

matching/src is compiled with VC6 x87, where a float expression stays in the 53-bit register until stored,
so `pT->fHFreq / 1000.0f` passed to sprintf (VgVtg.cpp:341, ManualSgDlg.cpp:144) and
should generate the original's code; they would only be wrong if built with SSE. UNSURE:
`(float)sqrt(g_qdArea) / 10.0f` and `(float)(10.0 - sqrt(...)) / 20.0f` (QdSg.cpp:325-326; also VgVtg.cpp:212-213)
must produce `fst dword [tmp]` followed by an `fdiv` on the UNROUNDED st0; whether VC6 (no /Op) emits that for
an explicit cast, or reloads the rounded temp, is for the byte-match check to confirm. MdlData.h SelectTiming
already keeps `dUsPerDot` as double. No certain matching/src difference found.
