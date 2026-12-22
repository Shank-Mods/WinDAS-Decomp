# Pilot: preset / SG dialog TUs (FactPresetDlg2, ControlSgDlg, ContSgPatternDlg, FactPresetDlg)

Matching sources: `matching/src/{FactPresetDlg2,ControlSgDlg,ContSgPatternDlg,FactPresetDlg}.cpp/.h`.
Build: `powershell -NoProfile -ExecutionPolicy Bypass -File matching/tools/pilot_build_preset.ps1 [-Tu <TU>]`
(a copy of pilot_build.ps1 with the UI flags: MSVC 14.44 x86, MFC as a DLL (`/D _AFXDLL /MD`), `/Od /GX /arch:IA32`,
include paths `matching/src` and `src/ui`). All four TUs compile with no errors. The only warnings are C4244 from
`MdlData.h`, which is another agent's file.
Compare: `python -I matching/tools/pilot_compare.py matching/src/<TU>.cpp`. The columns are `bytes %` and `shape %`.

## Why there is a shapeM column

These classes are MFC dialogs, and their member offsets differ between MFC 4.2 and MFC 14 (CV pattern (a) below).
Because of this, nearly every `this+off` operand differs, and the official shape is 68-90% even when the source is exact.
To tell source differences from compiler-version (CV) differences, every function was also compared with a
scratch wrapper around pilot_compare. The wrapper is not in the repo; it lives in the session scratchpad, which
gets cleared. The result is **shapeM**. The wrapper:
- maps each MSVC14 member offset to the VC6 offset. It takes the MSVC14 `offsetof` from a small helper exe built
  from the header, and the VC6 offset from the header's `/*0x..*/` comments, which follow layouts/dlgpreset.h;
- folds the known MSVC14-only idioms: #8 (constant-index `mov r,k; imul/shl`), #16/#18 (immediate stored through a
  register), the register-indirect virtual call (c), and the 3-operand `imul r,[mem],imm` (h);
- cuts the jump-table bytes after the last `ret` and repairs the `[r*R]` global-array normalisation artefact;
- compares the virtual-call displacements separately, mapping MFC14 slot 0x188 to VC6 0xcc (OnOK).

shapeM is a diagnostic, not the official metric. A shapeM of 100% means the only differences that remain are CV.

## New compiler-version patterns (see pilot.md #1-17 and pilot_data.md #18-25 for the others)

- **(a) MFC 4.2 vs MFC 14 object layout.** `CDialog` is 0x60 bytes in MFC42 and 0xa8 in MFC14. CWnd-derived control
  members are 0x40 apart in MFC42 and 0x80 in MFC14. Every member operand therefore differs. Real fix: build
  against MFC42 headers.
- **(b) `delete p`.** VC6 copies the pointer into two frame temporaries; MSVC14 uses one.
- **(c) Virtual calls.** VC6 emits `call [reg+disp]`; MSVC14 emits `mov reg,[reg+disp]; call reg`.
- **(d) MFC vtable displacement.** `CDialog::OnOK` is at +0xcc in MFC42 and +0x188 in MFC14.
  `CDC::SetTextColor` is +0x38 in both.
- **(e) AFXAPI CString operators.** MFC42 `operator==(const CString&, LPCTSTR)` and `operator+(const CString&, LPCTSTR)`
  are `__stdcall` (no `add esp`); in MFC14 they are cdecl. VC6 also copies the returned temporary's pointer twice
  and gives the temporary its own EH state.
- **(f) WM_KEYLAST.** It is 0x108 in the VC6 SDK headers and 0x109 in the modern SDK (PeekMessage loops).
- **(g) Extra `jmp` over an `else`.** When the then-block always ends in `return`, MSVC14 still emits a dead `jmp`
  over the else-block. VC6 emits none. Fix: drop the `else`; behaviour is the same (applied in both NextField
  functions).
- **(h) `imul r, dword ptr [mem], imm`.** MSVC14 uses the 3-operand memory form to index the 0x50-byte MDL_TIMING
  array. VC6 loads first, then does `imul r, r, imm`.
- **(i) Widening a returned short.** For a short return value VC6 emits `movsx edx, ax`; MSVC14 emits `cwde`
  (`CSgCtrl::GetSgType() == 8`).
- **(j) x87 float rounding.** For `f = nValue / 10.0f` VC6 emits `fild; fdiv dword [c]; fst f`. MSVC14 (/fp:precise)
  rounds through memory (`fstp/fld`) and divides by a double constant.
- **(k) `cond ? voidcall() : voidcall();`.** VC6 stores `eax` into a frame temporary for each arm; MSVC14 stores 0.
  This also shows that the original used `?:`, not if/else (ShowSignalInfo).
- Normalisation artefacts, not source differences: the data of byte-index jump tables after `ret` is disassembled
  as junk; the operand `byte ptr [r + table]` shows as `[r]` in the candidate (the reloc displacement is 0).

## Notes for all four TUs

- Shared globals (the preset state 0x460590..0x4605d4, the SG brushes 0x46056c..0x460580, g_chsTiming, g_pMdl,
  g_pChs, g_strModelName, g_factPresetMarks[30] ...) are `extern` in **FactPresetDlg.h**. They are not defined in
  these TUs; they belong to Service.cpp's .bss block (UNSURE). The .data globals 0x45fbb8..0x45fbf4 (Courier font,
  monitor mode, the 8 values, 8 brushes, save-prompt flag) are defined in FactPresetDlg.cpp, and g_pSgPattern
  (0x45f908) in ControlSgDlg.cpp.
- Dependencies on other agents' headers (not modified): UiShared.h (CGlobals, program globals), SgMode.h, SgCtrl.h,
  ManualSgDlg.h, MdlData.h, ChsData.h, Ecs.h / EcsDevice.h.
- The handler for button 2 in CFactPresetSimpleDlg is named `OnOk`, not `OnOK`: vtable slot 51 stays CDialog::OnOK.
- No behaviour (SRC) differences were found. Every shape difference that remains is CV.
  Original quirks are reproduced and marked `UNSURE (original behaviour, reproduced)`:
  - index -1 is used when nothing is selected (ApplyEditValue, SelectTiming, OnDblclkTiming in ControlSgDlg);
  - a bare "0" typed in a field is not written;
  - MoveTimingSelection tests `>` nPre, not `>=`, and uses nPre also for the AVPRE list;
  - with the AVPRE list, SelectTiming still selects PRE timing n+1;
  - Shift+Tab's default case focuses the Restore label instead of the Restore button;
  - the letter keys in the simple dialog set focus state 1;
  - only Alt+Q sets the field focus state;
  - CFactPresetDlg's button colour uses CControlSgDlg's brush 0x46057c, which may already be deleted;
  - the global brushes leak when the dialog is constructed again.

## FactPresetDlg2.cpp (CFactPresetSimpleDlg)

16 functions compiled and compared. Medians: bytes 48.3%, shape 80.3%, shapeM 100.0% (lowest shapeM 82.0%).

| addr | size | function | compiled | bytes % | shape % | shapeM % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x415740 | 1399 | CFactPresetSimpleDlg | ok | 37.36 | 84.9 | 99.0 | DIFF | MFC layout (a); EH states of the 8 `new` (#12); folded: 99.0 | CV |
| 0x415cb7 | 1198 | ~CFactPresetSimpleDlg | ok | 28.71 | 70.1 | 82.0 | DIFF | MFC layout (a); `delete` double pointer copy (b); dtor EH state (#13); vcall form (c) | CV |
| 0x416165 | 942 | DoDataExchange | ok | 31.04 | 86.3 | 100.0 | DIFF | MFC layout (a) only | CV |
| 0x41651d | 16 | BEGIN_MESSAGE_MAP | no symbol | | | | | message map data, not compared | - |
| 0x41652d | 1470 | OnInitDialog | ok | 48.14 | 68.1 | 100.0 | DIFF | MFC layout (a); #8 const index; vcall slot OnOK 0xcc/0x188 (d) | CV |
| 0x416aeb | 142 | ReadAllValues | ok | 88.19 | 93.0 | 100.0 | DIFF | global-array `[r*2+disp]` normalisation; `this` slot | CV |
| 0x416b79 | 743 | RefreshValues | ok | 38.16 | 76.4 | 100.0 | DIFF | MFC layout (a) | CV |
| 0x416e60 | 41 | SignExtend8 | ok | 33.33 | 96.8 | 96.8 | DIFF | #4 (test after and) | CV |
| 0x416e89 | 759 | ApplyEditValue | ok | 48.68 | 76.5 | 97.5 | DIFF | MFC layout (a); `operator==` AFXAPI + temp copies (e) | CV |
| 0x4171c0 | 580 | OnHScroll | ok | 45.31 | 73.2 | 100.0 | DIFF | MFC layout (a); jump-table tail | CV |
| 0x41741c | 703 | StepValue | ok | 53.06 | 80.6 | 100.0 | DIFF | MFC layout (a); jump-table tail | CV |
| 0x4176fb | 1159 | NextField | ok | 51.08 | 73.6 | 100.0 | DIFF | MFC layout (a); jump tables. Fixed: `else` removed (g) | CV |
| 0x417bc2 | 1279 | PreTranslateMessage | ok | 53.26 | 76.3 | 99.6 | DIFF | MFC layout (a); vcall (d); byte-table operand | CV |
| 0x41815a | 327 | OnRestore | ok | 59.94 | 87.3 | 98.8 | DIFF | MFC layout (a); WM_KEYLAST 0x108/0x109 (f) | CV |
| 0x4182a1 | 176 | OnSave | ok | 48.44 | 80.0 | 97.9 | DIFF | MFC layout (a); WM_KEYLAST (f) | CV |
| 0x418351 | 688 | OnCtlColor | ok | 41.62 | 85.3 | 100.0 | DIFF | MFC layout (a) | CV |
| 0x418601 | 143 | OnOk | ok | 70.00 | 100.0 | 100.0 | DIFF | slots / bytes only | - |

Shape < 90% investigated. ~CFactPresetSimpleDlg (shapeM 82.0) differs only by (b), the dtor EH state (#13) and (c), so it is CV. One source fix: NextField 0x4176fb, where the `else` was removed (g). Behaviour is unchanged.

## ControlSgDlg.cpp (CControlSgDlg)

30 functions compiled and compared. Medians: bytes 80.6%, shape 100.0%, shapeM 100.0% (lowest shapeM 85.1%).

| addr | size | function | compiled | bytes % | shape % | shapeM % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x406f60 | 577 | CControlSgDlg | ok | 44.09 | 96.0 | 98.7 | DIFF | MFC layout (a); `new` EH states (#12) | CV |
| 0x4071a1 | 417 | ~CControlSgDlg | ok | 22.30 | 81.4 | 85.1 | DIFF | `delete` double copy (b); dtor EH state (#13); vcall form (c) | CV |
| 0x407342 | 114 | DoDataExchange | ok | 39.84 | 89.7 | 100.0 | DIFF | MFC layout (a) only | CV |
| 0x4073be | 16 | BEGIN_MESSAGE_MAP | no symbol | | | | | message map data, not compared | - |
| 0x4073ce | 383 | OnInitDialog | ok | 55.25 | 95.6 | 98.5 | DIFF | MFC layout (a); `imul r,[mem],imm` (h) | CV |
| 0x40754d | 344 | OnDblclkTiming | ok | 54.55 | 97.1 | 98.2 | DIFF | MFC layout (a); `imul r,[mem],imm` (h) | CV |
| 0x4076a5 | 126 | OnPatternCrosshatch | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407723 | 126 | OnPatternMeme | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x4077a1 | 126 | OnPatternGrayscale | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40781f | 126 | OnPatternWhite | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40789d | 126 | OnPatternUser1 | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40791b | 126 | OnPatternChecker | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407999 | 126 | OnPattern4x3Hatch | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407a17 | 126 | OnPattern5x4Hatch | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407a95 | 126 | OnPatternSmallHatch | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407b13 | 126 | OnPatternGray30Ire | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407b91 | 126 | OnPatternBlack | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407c0f | 126 | OnPattern6PctWhite | ok | 89.06 | 100.0 | 100.0 | NEAR | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407c8d | 128 | OnColorRgb | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407d0d | 128 | OnColorR | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407d8d | 128 | OnColorG | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407e0d | 128 | OnColorB | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407e8d | 128 | OnColorRB | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407f0d | 128 | OnColorRG | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x407f8d | 128 | OnColorBG | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40800d | 128 | OnNormal | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40808d | 128 | OnInvert | ok | 80.56 | 100.0 | 100.0 | DIFF | slots; vcall-free; same shape as the other radio handlers | - |
| 0x40810d | 147 | ShowTimingName | ok | 58.12 | 97.5 | 100.0 | DIFF | MFC layout (a) | CV |
| 0x4081a0 | 183 | OnCtlColor | ok | 69.27 | 98.3 | 100.0 | DIFF | vcall form (c) | CV |
| 0x408257 | 124 | OnOK | ok | 83.59 | 100.0 | 100.0 | DIFF | slots / bytes only | - |
| 0x4082d3 | 506 | PreTranslateMessage | ok | 50.60 | 81.7 | 99.2 | DIFF | MFC layout (a); vcall (d); byte-table operand | CV |

The 21 radio handlers are near-identical 126/128-byte bodies. ~CControlSgDlg (shapeM 85.1) differs only by (b), #13 and (c). PreTranslateMessage uses a byte-index jump table for the keys '0'-'9', the numeric keypad digits, Enter and Esc.

## ContSgPatternDlg.cpp (CContSgPatternDlg)

33 functions compiled and compared. Medians: bytes 67.2%, shape 88.9%, shapeM 100.0% (lowest shapeM 98.6%).

| addr | size | function | compiled | bytes % | shape % | shapeM % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x4087c0 | 617 | CContSgPatternDlg | ok | 47.60 | 77.6 | 98.6 | DIFF | MFC layout (a); member-ctor EH states (#12) | CV |
| 0x408a29 | 732 | DoDataExchange | ok | 31.66 | 86.4 | 100.0 | DIFF | MFC layout (a) only | CV |
| 0x408d0f | 16 | BEGIN_MESSAGE_MAP | no symbol | | | | | message map data, not compared | - |
| 0x408d1f | 2668 | OnInitDialog | ok | 47.90 | 76.9 | 100.0 | DIFF | MFC layout (a); #8 const index | CV |
| 0x40978b | 50 | OnPatn1 | ok | 65.62 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4097bd | 51 | OnPatn10 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4097f0 | 51 | OnPatn11 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409823 | 51 | OnPatn12 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409856 | 51 | OnPatn13 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409889 | 51 | OnPatn14 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4098bc | 51 | OnPatn15 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4098ef | 51 | OnPatn16 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409922 | 51 | OnPatn17 | ok | 65.62 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409955 | 51 | OnPatn18 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409988 | 51 | OnPatn19 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4099bb | 51 | OnPatn2 | ok | 65.62 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x4099ee | 51 | OnPatn20 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409a21 | 51 | OnPatn21 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409a54 | 51 | OnPatn22 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409a87 | 51 | OnPatn23 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409aba | 51 | OnPatn24 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409aed | 51 | OnPatn25 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409b20 | 51 | OnPatn26 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409b53 | 51 | OnPatn27 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409b86 | 51 | OnPatn28 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409bb9 | 51 | OnPatn29 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409bec | 51 | OnPatn3 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409c1f | 51 | OnPatn30 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409c52 | 51 | OnPatn4 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409c85 | 51 | OnPatn5 | ok | 65.62 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409cb8 | 51 | OnPatn6 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409ceb | 51 | OnPatn7 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409d1e | 51 | OnPatn8 | ok | 67.19 | 88.9 | 100.0 | DIFF | #8 const index | CV |
| 0x409d51 | 63 | OnPatn9 | ok | 65.62 | 88.9 | 100.0 | DIFF | #8 const index | CV |

No destructor is declared: 0x409dc0 is a compiler-generated COMDAT. The handlers are in message-map (alphabetical) order. OnPatnN writes 1 to g_chsThunkRegs[N-1].

## FactPresetDlg.cpp (CFactPresetDlg)

22 functions compiled and compared. Medians: bytes 53.4%, shape 86.2%, shapeM 99.5% (lowest shapeM 87.2%).

| addr | size | function | compiled | bytes % | shape % | shapeM % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x410b9f | 1503 | CFactPresetDlg | ok | 42.83 | 86.4 | 99.5 | DIFF | MFC layout (a); `new` EH states (#12) | CV |
| 0x41117e | 1310 | ~CFactPresetDlg | ok | 35.27 | 71.0 | 87.2 | DIFF | `delete` double copy (b); dtor EH state (#13); vcall form (c) | CV |
| 0x41169c | 1155 | DoDataExchange | ok | 30.91 | 86.2 | 100.0 | DIFF | MFC layout (a) only | CV |
| 0x411b29 | 16 | BEGIN_MESSAGE_MAP | no symbol | | | | | message map data, not compared | - |
| 0x411b39 | 1884 | OnInitDialog | ok | 48.04 | 71.9 | 99.4 | DIFF | MFC layout (a); #8; vcall (d); `imul r,[mem],imm` (h) | CV |
| 0x412295 | 54 | OnDblclkTiming | ok | 75.00 | 94.1 | 100.0 | DIFF | MFC layout (a) | CV |
| 0x4122cb | 1204 | SelectTiming | ok | 56.40 | 83.0 | 99.2 | DIFF | MFC layout (a); frame size (MFC14 CManualSgDlg); `movsx`/`cwde` (i) | CV |
| 0x41277f | 144 | MoveTimingSelection | ok | 65.62 | 91.8 | 100.0 | DIFF | MFC layout (a); 16-bit short ops (#7) | CV |
| 0x41280f | 608 | OnHScroll | ok | 46.73 | 74.8 | 100.0 | DIFF | MFC layout (a); jump-table tail | CV |
| 0x412a87 | 688 | StepValue | ok | 55.16 | 79.3 | 100.0 | DIFF | MFC layout (a); jump-table tail | CV |
| 0x412d57 | 756 | ApplyEditValue | ok | 49.16 | 76.1 | 97.5 | DIFF | MFC layout (a); `operator==` AFXAPI (e) | CV |
| 0x41308b | 136 | ReadAllValues | ok | 86.11 | 92.7 | 100.0 | DIFF | global-array normalisation | CV |
| 0x413113 | 711 | RefreshValues | ok | 49.42 | 74.5 | 100.0 | DIFF | MFC layout (a); #8 | CV |
| 0x4133da | 998 | ShowSignalInfo | ok | 42.69 | 86.3 | 94.5 | DIFF | MFC layout (a); x87 float rounding (j); void `?:` temporaries (k) | CV |
| 0x4137c0 | 377 | ShowTimingName | ok | 50.50 | 91.9 | 96.7 | DIFF | MFC layout (a); `imul r,[mem],imm` (h); `operator+` AFXAPI (e) | CV |
| 0x413939 | 41 | SignExtend8 | ok | 33.33 | 96.8 | 96.8 | DIFF | #4 (test after and) | CV |
| 0x413962 | 33 | OnChar | ok | 56.25 | 100.0 | 100.0 | DIFF | slots / bytes only | - |
| 0x413983 | 673 | OnCtlColor | ok | 54.36 | 92.1 | 100.0 | DIFF | MFC layout (a); vcall form (c) | CV |
| 0x413c24 | 372 | OnRestore | ok | 60.00 | 87.6 | 98.9 | DIFF | MFC layout (a); WM_KEYLAST (f) | CV |
| 0x413d98 | 203 | OnSave | ok | 53.57 | 82.1 | 98.1 | DIFF | MFC layout (a); WM_KEYLAST (f) | CV |
| 0x413e63 | 228 | OnOK | ok | 69.58 | 100.0 | 100.0 | DIFF | slots / bytes only | - |
| 0x413f47 | 1527 | NextField | ok | 53.15 | 68.3 | 99.4 | DIFF | MFC layout (a); byte-table operand | CV |
| 0x4145bc | 2998 | PreTranslateMessage | ok | 53.77 | 76.0 | 99.5 | DIFF | MFC layout (a); vcall (d); byte-table operand | CV |

~CFactPresetDlg (shapeM 87.2) differs only by (b), #13 and (c). ShowSignalInfo (shapeM 94.5) differs by (j) and (k). SelectTiming's frame is larger because MFC14's CManualSgDlg is bigger.


## Totals

101 functions in 4 TUs, all compiled. Medians over all of them: bytes 67.2%, official shape 88.9%, shapeM 100.0%. Three functions have shapeM < 90%, the three brush-deleting destructors, and all three are CV (b, #13, c).
