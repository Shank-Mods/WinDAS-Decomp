# Pilot: data / config dialogs (SaveDataDlg, LoadDataDlg, ConfigDlg, ExpertDlg, ProcSelDlg)

Same method and table format as pilot.md. Build: `matching/tools/pilot_build_dlgdata.ps1` (copy of
pilot_build.ps1; default `-Tu` = these 5 TUs; adds `/arch:IA32` and `/I src\ui`). Compare:
`python -I matching/tools/pilot_compare.py matching/src/<TU>.cpp [--diff=0xaddr]`.
Matching source reproduces the ORIGINAL behaviour only (no DEVIATION / SAFETY SWITCH code from the
portable rebuild).

| TU | files | class | range | functions compared (+ comment-only tags) | compile |
|---|---|---|---|---|---|
| #42 | `src/SaveDataDlg.cpp` / `.h` | CSaveDataDlg | 0x43ab80-0x43d7bf | 14 (+`$E`, msgmap, COMDAT) | ok |
| #23 | `src/LoadDataDlg.cpp` / `.h` | CLoadDataDlg | 0x419970-0x41caff | 15 (+msgmap, 3 COMDAT) | ok (C4477 sscanf short*, intentional) |
| #7 | `src/ConfigDlg.cpp` / `.h` | CConfigDlg + 4 static CString tables | 0x405b40-0x406f5f | 11 (+`$E`, msgmap, COMDATs) | ok |
| #17 | `src/ExpertDlg.cpp` / `.h` | CExpertDlg | 0x40ec80-0x410b5f | 23 (+msgmap, event sink map, 4 COMDAT) | ok |
| #38 | `src/ProcSelDlg.cpp` / `.h` | CProcSelDlg | 0x42a7b0-0x42d30f | 8 (+4 `$E`, msgmap, COMDAT) | ok (C4267 strlen->short, intentional) |

Totals: 71 functions compared, all compile. Median bytes 51.4 %, median shape 90.0 %
(36 of 71 at >= 90 %). Every function is verdict CV: no remaining difference needs a source change.
One SRC fix for the portable rebuild (ProcSel, see the end).

## SaveDataDlg (#42)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x43abd3 | 576 | CSaveDataDlg::CSaveDataDlg | yes | 42.91 | 94.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43ae13 | 453 | CSaveDataDlg::~CSaveDataDlg | yes | 23.84 | 80.0 | CV | D2 delete-global form, #13 dtor EH states, D1 | no |
| 0x43afd8 | 140 | CSaveDataDlg::DoDataExchange | yes | 40.28 | 89.1 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43b07e | 957 | CSaveDataDlg::OnInitDialog | yes | 48.48 | 90.5 | CV | D3 CFileDialog ctor/m_ofn, D1 | no |
| 0x43b43b | 1146 | CSaveDataDlg::SaveBlockType4 | yes | 32.81 | 86.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43b8b5 | 1146 | CSaveDataDlg::SaveBlockType3 | yes | 33.77 | 86.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43bd2f | 1118 | CSaveDataDlg::SaveBlockType2 | yes | 35.96 | 86.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43c18d | 951 | CSaveDataDlg::SaveBlockType1 | yes | 39.21 | 85.4 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43c544 | 391 | CSaveDataDlg::SaveBlock | yes | 50.46 | 91.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43c6db | 3930 | CSaveDataDlg::SaveFromMonitor | yes | 36.49 | 86.5 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43d635 | 19 | CSaveDataDlg::OnGo | yes | 46.88 | 100.0 | CV | - | no |
| 0x43d648 | 74 | CSaveDataDlg::OnDisplayData | yes | 87.50 | 90.0 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43d692 | 141 | CSaveDataDlg::OnCtlColor | yes | 77.08 | 98.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x43d71f | 101 | CSaveDataDlg::OnOK | yes | 72.32 | 100.0 | CV | - | no |

## LoadDataDlg (#23)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x419970 | 576 | CLoadDataDlg::CLoadDataDlg | yes | 42.91 | 94.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x419bb0 | 453 | CLoadDataDlg::~CLoadDataDlg | yes | 23.84 | 80.0 | CV | D2 delete-global form, #13 dtor EH states, D1 | no |
| 0x419d75 | 140 | CLoadDataDlg::DoDataExchange | yes | 40.28 | 89.1 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x419e1b | 960 | CLoadDataDlg::OnInitDialog | yes | 48.12 | 90.5 | CV | D3 CFileDialog ctor/m_ofn, D1 | no |
| 0x41a1db | 1370 | CLoadDataDlg::LoadBlockType4 | yes | 37.74 | 89.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41a735 | 1479 | CLoadDataDlg::LoadBlockType3 | yes | 39.08 | 88.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41acfc | 1320 | CLoadDataDlg::LoadBlockType2 | yes | 38.33 | 89.4 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41b224 | 988 | CLoadDataDlg::LoadBlockType1 | yes | 41.25 | 87.0 | CV | D1, #8, #16, #10, slot order (diffed) | no |
| 0x41b600 | 584 | CLoadDataDlg::LoadBlock | yes | 48.12 | 92.1 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41b858 | 4248 | CLoadDataDlg::LoadToMonitor | yes | 37.55 | 87.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41c8f0 | 19 | CLoadDataDlg::OnGo | yes | 46.88 | 100.0 | CV | - | no |
| 0x41c903 | 19 | CLoadDataDlg::OnCancel | yes | 46.88 | 100.0 | CV | - | no |
| 0x41c916 | 74 | CLoadDataDlg::OnDisplayData | yes | 87.50 | 90.0 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41c960 | 141 | CLoadDataDlg::OnCtlColor | yes | 77.08 | 98.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41c9ed | 101 | CLoadDataDlg::OnOK | yes | 72.32 | 100.0 | CV | - | no |

## ConfigDlg (#7)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x405edb | 540 | CConfigDlg::CConfigDlg | yes | 43.75 | 95.8 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x4060f7 | 417 | CConfigDlg::~CConfigDlg | yes | 22.30 | 81.4 | CV | D2 delete-global form, #13, D1 | no |
| 0x406298 | 117 | CConfigDlg::DoDataExchange | yes | 39.84 | 89.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x406327 | 1471 | CConfigDlg::OnInitDialog | yes | 57.09 | 83.2 | CV | D7 virtual profile calls, sgprc#35 operator!= byte, D1, #8 | no |
| 0x40690a | 80 | CConfigDlg::OnSelchangeEcsPort | yes | 75.00 | 95.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40695a | 346 | CConfigDlg::OnSelchangeSgName | yes | 53.26 | 71.1 | CV | D1 offsets + D5 jump table after function (diffed) | no |
| 0x406ab4 | 80 | CConfigDlg::OnSelchangeSgPort | yes | 75.00 | 95.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x406b04 | 30 | CConfigDlg::OnSelchangeSgIsaNo | yes | 87.50 | 90.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x406b22 | 370 | CConfigDlg::OnOK | yes | 66.11 | 94.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x406c94 | 55 | CConfigDlg::OnCancel | yes | 70.31 | 90.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x406ccb | 53 | CConfigDlg::OnCtlColor | yes | 77.08 | 100.0 | CV | - | no |

(ConfigDlg was rebuilt and re-compared after the string tables got explicit trailing "" initializers; same numbers.)

## ExpertDlg (#17)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40ec80 | 278 | CExpertDlg::CExpertDlg | yes | 51.39 | 80.6 | CV | D1 offsets, D8 vptr store placement (diffed) | no |
| 0x40ed96 | 282 | CExpertDlg::DoDataExchange | yes | 34.72 | 87.5 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40eeca | 143 | CExpertDlg::OnInitDialog | yes | 55.00 | 98.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40ef59 | 115 | CExpertDlg::OnViewer | yes | 54.78 | 96.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40efcc | 115 | CExpertDlg::OnDownTiming | yes | 54.78 | 96.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40f03f | 773 | CExpertDlg::OnReleaseVer | yes | 61.12 | 81.7 | CV | D1, sgprc#35 CString operators, #8 | no |
| 0x40f344 | 1399 | CExpertDlg::OnTimingEdit | yes | 48.67 | 85.1 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40f8bb | 101 | CExpertDlg::OnOK | yes | 72.32 | 100.0 | CV | - | no |
| 0x40f93a | 412 | CExpertDlg::OnClickGrid | yes | 54.63 | 93.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40fad6 | 486 | CExpertDlg::OnRead | yes | 62.50 | 84.3 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40fcbc | 255 | CExpertDlg::OnWrite | yes | 65.07 | 90.2 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x40fdbb | 234 | CExpertDlg::OnHPlus | yes | 58.09 | 83.6 | CV | #8 const-index imul, D1 (diffed) | no |
| 0x40fea5 | 234 | CExpertDlg::OnHMinus | yes | 58.09 | 83.6 | CV | #8 const-index imul, D1 | no |
| 0x40ff8f | 234 | CExpertDlg::OnVPlus | yes | 59.19 | 83.6 | CV | #8 const-index imul, D1 (diffed) | no |
| 0x410079 | 234 | CExpertDlg::OnVMinus | yes | 59.19 | 83.6 | CV | #8 const-index imul, D1 | no |
| 0x410163 | 253 | CExpertDlg::OnHPolarity | yes | 62.15 | 83.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x410260 | 253 | CExpertDlg::OnVPolarity | yes | 58.68 | 83.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41035d | 403 | CExpertDlg::OnSync | yes | 60.94 | 84.0 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x4104f0 | 184 | CExpertDlg::HideTimingEdit | yes | 83.33 | 78.4 | CV | only D1 member offsets (diffed) | no |
| 0x4105a8 | 184 | CExpertDlg::ShowTimingEdit | yes | 83.33 | 78.4 | CV | only D1 member offsets (diffed) | no |
| 0x410660 | 27 | CExpertDlg::ShowGrid | yes | 65.62 | 90.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x41067b | 411 | CExpertDlg::OnKeyDownGrid | yes | 50.00 | 93.6 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x410816 | 474 | CExpertDlg::OnKeyPressGrid | yes | 48.24 | 89.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |

## ProcSelDlg (#38)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x42a7ef | 530 | CProcSelDlg::CProcSelDlg | yes | 41.73 | 97.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x42aa01 | 373 | CProcSelDlg::~CProcSelDlg | yes | 30.03 | 88.2 | CV | D2 delete-global form, #13, D1 | no |
| 0x42ab76 | 46 | CProcSelDlg::DoDataExchange | yes | 46.88 | 94.4 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x42abbe | 3380 | CProcSelDlg::OnInitDialog | yes | 41.57 | 92.7 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x42b8f2 | 6309 | CProcSelDlg::RunSelectedProcedure | yes | 39.71 | 88.8 | CV | D1, sgprc#35 operator+ cdecl `add esp`, D4-style table address, #1 (diffed) | no |
| 0x42d197 | 37 | CProcSelDlg::OnOK | yes | 52.08 | 93.3 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |
| 0x42d1bc | 139 | CProcSelDlg::OnCancel | yes | 70.14 | 100.0 | CV | - | no |
| 0x42d247 | 153 | CProcSelDlg::OnCtlColor | yes | 77.08 | 98.9 | CV | D1 member offsets, #1 slots, #8/#9/#10/#16, D6 short locals | no |

## New CV patterns (D-numbers, to avoid clashing with the per-file numbering of the other pilots)

| # | VC6 (target) | MSVC14 | folded in shape? | seen in |
|---|---|---|---|---|
| D1 | MFC 4.2 sizes: member offsets 0x60, 0xa0, 0xe0, 0x120, 0x160, 0x1a0, 0x2e0 | 0xa8, 0x128, 0x1a8, 0x228, 0x2a8, 0x328, 0x5a8 (= pilot_sgprc #27) | no | all |
| D2 | `delete g_p` (CBrush*): pointer copied to two temporaries, `call [edx+4]`; dtor keeps EH frame + states | one temporary, `mov r,[edx+4]; call r` (= sgprc #29, ui #26) | no | all dtors |
| D3 | MFC 4.2 CFileDialog ctor (6 args), m_ofn at its 4.2 offset, smaller frame | MFC14 ctor has extra args (dwSize, bVistaStyle), other m_ofn offset | no | Save/Load OnInitDialog |
| D4 | `block[i].byField[k]` / `&g_table[i]` folded into one displacement | `lea` + separate offset / reloc-relative form (cf. sgprc #33) | no | Load/Save block fns, ProcSel |
| D5 | switch jump table placed elsewhere (no bytes after the function) | jump table after the function: compare disassembles it as junk | no | ConfigDlg OnSelchangeSgName |
| D6 | short / BYTE locals rounded to 4-byte slots; `sub esp` differs | packed differently | no | several |
| D7 | MFC 4.2 CWinApp Get/WriteProfileString/Int: direct thunk calls | virtual calls in MFC14 | no | ConfigDlg OnInitDialog/OnOK |
| D8 | ctor: vptr store after member ctors as VC6 orders it | vptr store earlier | no | ExpertDlg ctor |
| D9 | discarded `c ? (s = "a") : (s = "b")` value materialised in a temporary | no temporary (cf. sgprc #31) | no | ExpertDlg OnTimingEdit/OnRead/OnKeyDownGrid |
| D10 | all-zero `""` literals go to zero data after the TU's globals (e.g. 0x460048/4c/50 in ProcSel, 0x45fba8.. in ExpertDlg) | in .rdata | n/a (data) | Config, Expert, ProcSel |

## Notes

- Globals defined per TU (UNSURE where the owner TU is only inferred from .bss placement):
  SaveDataDlg: g_bDataListShown 0x460548, brushes 0x46056c..0x460580, g_szSaveDataDir 0x460564 (UNSURE type).
  ConfigDlg: g_sgNames[15], g_sgPortNames[10], g_sgIsaNames[10], g_ecsPortNames[10], port/name selections
  0x45f7f0..0x45f80c. ExpertDlg: g_expertTable[5][30] 0x45f940, g_nGridKey/Col/Row 0x45f934..3c,
  g_nExpertMode 0x45fb98. ProcSelDlg: g_fontProcSel 0x460040, CBrush* 0x460024..0x460038,
  g_nPrcIndex[35] 0x45ff20, g_nPrcStatus[30] 0x45ffac (names ours; owner of the two tables UNSURE).
- Extra externs kept in my own headers (not in stdafx.h / UiShared.h): SaveDataDlg.h (data-file globals,
  ECS_OK / ECS_ERR_LINK), ConfigDlg.h (HASP check words 0x460584..0x46058a; g_nHaspKeyCheck owner UNSURE),
  ExpertDlg.h (grid/table globals; includes TU #34's msflexgrid.h with UISHARED_NO_MSFLEXGRID),
  ProcSelDlg.h (g_strPrcPath extern + a CStepDlg stand-in, size 0x84b0, because ProcStepDlg.h's
  SgPrcShared.h declares g_mdlBlock as MDL_BLOCK* while UiShared.h uses MDL_DATA*; unify these two
  declarations, then include ProcStepDlg.h instead).
- Stand-ins to replace: the UI_STANDIN_DLG declarations in UiFrameDlgs.h for CConfigDlg (0x160),
  CExpertDlg (0x320), CLoadDataDlg (0x1b0), CProcSelDlg (0xa0) and CSaveDataDlg (0x1b0) should be replaced by
  ConfigDlg.h, ExpertDlg.h, LoadDataDlg.h, ProcSelDlg.h and SaveDataDlg.h. The CGlobals stand-in in UiShared.h
  is not from these TUs.
- UNSURE throughout: local slot order (pilot.md "Local order"); array sizes of handle buffers
  (SaveDataDlg/LoadDataDlg nHandle); ID names 1002/1003 in ConfigDlg (resource.h calls them scrollbars).

## Original behaviour worth knowing (reproduced, not fixed)

- Save: a failed read in a row block writes nothing for the row; the selector register is restored even if
  the read failed; the file is left open on a comm error; returns 1 silently if the file cannot be created.
- Load: LoadToMonitor returns 0 with the file still open on model / std mismatch, label or mode errors and
  link errors; only the first label character and "=Mod" are compared; FRUSH writes the last nValue
  (uninitialised if none was read); sscanf "%d" into a short.
- Config: an ECS/SG port clash resets only the stored selection (the combo still shows the choice); a HASP
  failure calls OnCancel() but OnInitDialog continues.
- Expert: OnSync's counter (0x459b24) is never read.
- ProcSel: the exe folder is found by cutting 10 characters off the module path (assumes "windas.exe");
  GetCurSel() = LB_ERR indexes g_nPrcIndex[-1]; the tables have no bounds checks; in the "Adjusted" part a
  row is counted even when its file cannot be opened, so later rows map to the wrong .prc; CStepDlg runs
  inside a constructed-but-unused CGlobals; each CProcSelDlg construction leaks the previous font/brushes.
  The portable rebuild's procsel_logic.cpp already guards the index/bounds/exe-name cases (DEVIATIONs).

## SRC fix for the portable rebuild

- 0x42b8f2 RunSelectedProcedure, modes 2/3 (loops at 0x42c2c7, 0x42c6a5, 0x42ca94, 0x42ce72): the original
  tests `g_nPrcStatus[i]` FIRST (`continue`), and only then builds g_strPrcPath and tests "dcnv.PRC"; in mode 3
  it `break`s at the first matching entry that passed the status test. src/ui/procsel_logic.cpp tests the
  dcnv match first and breaks at the first dcnv entry whatever its status. Same result with one dcnv.PRC in
  the touch-up list; differs with two or more (original lists the next not-yet-adjusted one), and the final
  g_strPrcPath differs (original: last entry that passed the status test). Also resolves its UNSURE: the
  adjusted touch-up number is i + 1 (0x42c876), DCnv uses 1 (0x42d043, short local = 1).
