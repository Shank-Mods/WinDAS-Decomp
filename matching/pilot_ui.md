# Matching-source pilot, UI part: dialogs and the app frame (12 TUs)

Same method and conventions as `pilot.md` (read that first). The 8 small dialog TUs come first,
then the AppWizard frame (app, document, frame window, view). Each TU is checked with MSVC 14.44
x86 + MFC14 using the pilot flags (`tools/pilot_build_ui.ps1`, a copy of `pilot_build.ps1` that
also adds `/I src\ui` for `resource.h`), then compared per function with
`tools/pilot_compare.py`.

| TU | file | class | range | functions written | comment-only tags | compiled |
|---|---|---|---|---|---|---|
| #47 | `src/UmtInitDlg.cpp` / `.h` | CUmtInitDlg | 0x43fec0-0x44047f | 3 | 3 | ok |
| #36 | `src/PasswordDlg.cpp` / `.h` | CPasswordDlg | 0x42a4e0-0x42a6df | 5 | 4 | ok |
| #16 | `src/EtiDlg.cpp` / `.h` | CEtiDlg | 0x40eb10-0x40ec7f | 3 | 4 | ok |
| #25 | `src/ManualSgDlg.cpp` / `.h` | CManualSgDlg (+ 3 globals) | 0x41dbc0-0x41ea6f | 3 | 11 (8 `$E`) | ok |
| #12 | `src/DownloadTimingDlg.cpp` / `.h` | CDownloadTimingDlg (+ 2 globals) | 0x40ae80-0x40b86f | 8 | 8 | ok |
| #11 | `src/DcnvPointDlg.cpp` / `.h` | CDcnvPointDlg | 0x40a630-0x40ae7f | 7 | 12 | ok |
| #17 | `src/FailureDlg.cpp` / `.h` | CFailureDlg | 0x4186c0-0x41906f | 10 | 3 | ok |
| #26 | `src/MenteDlg.cpp` / `.h` | CMaintenanceDlg (+ 8 globals) | 0x420510-0x4215af | 10 | 3 | ok |
| #51 | `src/WINDAS.cpp` / `.h` | CWINDASApp, CAboutDlg (+ theApp) | 0x443d30-0x444c6f | 11 | 12 | ok |
| #52 | `src/WINDASDoc.cpp` / `.h` | CWINDASDoc (+ 2 globals) | 0x444c70-0x445b8f | 7 | 9 | ok |
| #23 | `src/MainFrm.cpp` / `.h` | CMainFrame (+ 1 global) | 0x41cb00-0x41dbbf | 26 | 13 | ok |
| #53 | `src/WINDASView.cpp` / `.h` | CWINDASView (+ 2 globals) | 0x445b90-0x44674a | 22 | 11 | ok |

In total: 115 hand-written functions and 93 comment-only tags (message-map and
IMPLEMENT_DYNCREATE pairs, scalar deleting dtors, implicit dtors, `$E` static init, MFC inline
COMDATs). Every address that `matching.csv` gives these 12 TUs has a tag (checked by script).
All 12 TUs compile. The only warnings are C4244 from `MdlData.h`, two C4700s for uninitialised
locals that the original also reads (see "Source findings"), and C4060 for an empty switch.

## Shared header and stand-ins (my files, not stdafx.h)

- `src/UiShared.h`: includes `resource.h`, `Ecs.h`, `StdData.h`, `ChsData.h`, `MdlData.h`,
  `SgCtrl.h`. It declares:
  - `CGlobals` (Service.cpp helper, vtable 0x451ff8). Service.h now also declares it, so the
    two headers must not meet in one TU.
  - `CMSFlexGrid` (unless `UISHARED_NO_MSFLEXGRID` is defined).
  - The `extern` globals these TUs read (`g_pEcs`, `g_chsItems`, `g_mdlBlock`, `g_chsBlock`,
    `g_bDebug`, `g_chsFailure`, `g_strPrcDir`, `g_strMdlFile`, `g_strModelName`, `g_bProcOpen`,
    `g_bExpert`, `g_bEcsLinkFailed`, `g_pMdl`, `g_pDoc`, `g_nProcMode`, `hasp()`), with the same
    names as Service.h / FactPresetDlg.h.
- `src/UiFrameDlgs.h`: stand-in declarations for the 12 dialogs from other TUs that
  CMainFrame / CWINDASView open (ctor(CWnd*), out-of-line dtor, size padding). Swap in the real
  headers when those TUs are finished.
- Globals defined here (all UNSURE owner TU): `g_bDownloadListShown`, `g_nGroupCount`
  (DownloadTimingDlg); `g_manualSgLabels`, `g_bManualSgInfo`, `g_manualSgText` (ManualSgDlg);
  `g_pMenteBrush68..7c`, `g_nPowerState`, `g_nAgingState` (MenteDlg); `theApp`,
  `g_nAboutSwitchBits` (WINDAS); `g_pDoc`, `g_nHaspDocCheck` (WINDASDoc); `g_nHaspFrameCheck`
  (MainFrm); `g_pView`, `g_nHaspViewCheck` (WINDASView).

## Results

| metric | min | median | mean | max |
|---|---|---|---|---|
| bytes % | 15.6 | 50.9 | 54.3 | 100.0 |
| insn % | 14.4 | 45.2 | 48.1 | 100.0 |
| **shape %** | 63.2 | 91.7 | 91.2 | 100.0 |

115 functions compared; 19 have shape 100%, 70 have shape 90% or more; 1 MATCH, 2 NEAR.

Per TU (shape median): UmtInitDlg 88.0, PasswordDlg 88.9, EtiDlg 91.7, ManualSgDlg 88.9, DownloadTimingDlg 89.8, DcnvPointDlg 85.9, FailureDlg 96.8, MenteDlg 89.2, WINDAS 88.9, WINDASDoc 91.3, MainFrm 95.8, WINDASView 95.8

### Per-function table

`SRC?`: **CV** = compiler-version only (normalized diff inspected, pattern cited); **-** = shape 100%.

#### TU #47 UmtInitDlg.cpp (CUmtInitDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x43fec0 | 113 | CUmtInitDlg | ok | 57.8 | 87.1 | DIFF | #18, #19 | CV |
| 0x43ff31 | 69 | DoDataExchange | ok | 46.2 | 92 | DIFF | #18 | CV |
| 0x43ff90 | 1208 | OnGo | ok | 43.2 | 88 | DIFF | #8, #9, #11, #20, #21; frame 0xa0 vs 0x9c | CV |

#### TU #36 PasswordDlg.cpp (CPasswordDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x42a4e0 | 95 | CPasswordDlg | ok | 58.0 | 88.9 | DIFF | #18, #19 | CV |
| 0x42a53f | 84 | ~CPasswordDlg | ok | 26.2 | 70.3 | DIFF | explicit empty dtor: #23 | CV |
| 0x42a593 | 46 | DoDataExchange | ok | 46.9 | 94.4 | DIFF | #18 | CV |
| 0x42a5db | 142 | OnOK | ok | 54.4 | 90 | DIFF | #22 (CString == convention) | CV |
| 0x42a669 | 28 | OnCancel | ok | 43.8 | 87 | DIFF | #16, #18 | CV |

#### TU #16 EtiDlg.cpp (CEtiDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40eb10 | 95 | CEtiDlg | ok | 58.0 | 88.9 | DIFF | #18, #19 | CV |
| 0x40eb6f | 46 | DoDataExchange | ok | 46.9 | 94.4 | DIFF | #18 | CV |
| 0x40ebb7 | 71 | OnInitDialog | ok | 48.8 | 91.7 | DIFF | #18 | CV |

#### TU #25 ManualSgDlg.cpp (CManualSgDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x41e16d | 98 | CManualSgDlg | ok | 60.7 | 88.9 | DIFF | #18, #19 | CV |
| 0x41e1cf | 46 | DoDataExchange | ok | 46.9 | 94.4 | DIFF | #18 | CV |
| 0x41e217 | 2086 | OnInitDialog | ok | 38.2 | 63.2 | DIFF | #8 (global 2-D CString array), #24 (jump tables), #18 | CV |

#### TU #12 DownloadTimingDlg.cpp (CDownloadTimingDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40ae80 | 152 | CDownloadTimingDlg | ok | 57.5 | 84.6 | DIFF | #18, #19 | CV |
| 0x40af18 | 117 | DoDataExchange | ok | 39.8 | 89.7 | DIFF | #18 | CV |
| 0x40afa7 | 205 | OnInitDialog | ok | 57.6 | 90.6 | DIFF | #18 | CV |
| 0x40b074 | 1330 | DownloadPresetTimings | ok | 48.7 | 84.1 | DIFF | #8 (nVal[k] stores), #9, #11, #18 | CV |
| 0x40b5a6 | 19 | OnGo | ok | 46.9 | 100 | DIFF | slots / encoding | - |
| 0x40b5b9 | 74 | OnDisplayData | ok | 87.5 | 90 | DIFF | #16 | CV |
| 0x40b603 | 19 | OnOK | ok | 46.9 | 100 | DIFF | slots / encoding | - |
| 0x40b616 | 209 | GetMpuData | ok | 22.3 | 87 | DIFF | #8 (items[6]), #16, #21 | CV |

#### TU #11 DcnvPointDlg.cpp (CDcnvPointDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x40a630 | 164 | CDcnvPointDlg | ok | 55.1 | 83.3 | DIFF | #18, #19 | CV |
| 0x40a6d4 | 117 | DoDataExchange | ok | 39.8 | 89.7 | DIFF | #18 | CV |
| 0x40a763 | 101 | OnInitDialog | ok | 59.8 | 79.3 | DIFF | #16, #18 | CV |
| 0x40a7c8 | 678 | DrawGrid | ok | 39.9 | 85.9 | DIFF | #16, #18 | CV |
| 0x40aa6e | 300 | MarkPoint | ok | 43.4 | 84.6 | DIFF | #18 | CV |
| 0x40ab9a | 182 | OnSave | ok | 63.5 | 98 | DIFF | #18 | CV |
| 0x40ac6a | 91 | OnClickGrid | ok | 84.4 | 88 | DIFF | #18 | CV |

#### TU #17 FailureDlg.cpp (CFailureDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x4186c0 | 522 | CFailureDlg | ok | 43.6 | 96.4 | DIFF | #18, #19 | CV |
| 0x4188ca | 399 | ~CFailureDlg | ok | 20.8 | 82.2 | DIFF | #23, #25, #26 | CV |
| 0x418a59 | 69 | DoDataExchange | ok | 46.2 | 92 | DIFF | #18 | CV |
| 0x418ab8 | 341 | OnInitDialog | ok | 47.2 | 94 | DIFF | #18, #28 | CV |
| 0x418c0d | 420 | ReadFailures | ok | 38.8 | 93.8 | DIFF | #18 | CV |
| 0x418db1 | 165 | OnRefresh | ok | 80.7 | 97.6 | DIFF | #18 | CV |
| 0x418e56 | 104 | ClearFailures | ok | 81.2 | 97.1 | DIFF | #18 | CV |
| 0x418ebe | 112 | OnOK | ok | 67.2 | 100 | DIFF | slots / encoding | - |
| 0x418f2e | 183 | OnCtlColor | ok | 69.3 | 98.3 | DIFF | #18 | CV |
| 0x418fe5 | 77 | PreTranslateMessage | ok | 66.2 | 98.1 | DIFF | #18 | CV |

#### TU #26 MenteDlg.cpp (CMaintenanceDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x420510 | 576 | CMaintenanceDlg | ok | 42.9 | 94.7 | DIFF | #18, #19 | CV |
| 0x420750 | 453 | ~CMaintenanceDlg | ok | 23.8 | 80 | DIFF | #23, #25, #26 | CV |
| 0x420915 | 164 | DoDataExchange | ok | 36.9 | 88.7 | DIFF | #18 | CV |
| 0x4209d3 | 1633 | OnInitDialog | ok | 47.5 | 87.5 | DIFF | #8 (items[n], byMaint[n]), #18, #26, #28 | CV |
| 0x421034 | 51 | OnDegauss | ok | 67.2 | 88.9 | DIFF | #8 | CV |
| 0x421067 | 441 | OnPower | ok | 65.4 | 95.2 | DIFF | #8, #18 | CV |
| 0x421220 | 379 | OnAging | ok | 42.9 | 85.2 | DIFF | #8, #27 | CV |
| 0x42139b | 128 | OnCtlColor | ok | 96.9 | 100 | NEAR | slots / encoding | - |
| 0x42141b | 267 | OnOK | ok | 50.7 | 89.5 | DIFF | #8, #27 | CV |
| 0x421526 | 77 | PreTranslateMessage | ok | 66.2 | 98.1 | DIFF | #18 | CV |

#### TU #51 WINDAS.cpp (CWINDASApp, CAboutDlg)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x443d4a | 33 | CWINDASApp | ok | 68.8 | 100 | DIFF | #18, #19 | - |
| 0x443daa | 607 | InitInstance | ok | 48.1 | 91.5 | DIFF | #11 (new temp), #29, #21 | CV |
| 0x444009 | 217 | CAboutDlg | ok | 52.7 | 81.5 | DIFF | #18, #19 | CV |
| 0x4440e2 | 226 | ~CAboutDlg | ok | 35.0 | 64.6 | DIFF | #23 (free in dtor) | CV |
| 0x4441c4 | 211 | DoDataExchange | ok | 35.3 | 88.1 | DIFF | #18 | CV |
| 0x4442b1 | 97 | OnAppAbout | ok | 55.7 | 95.5 | DIFF | #18 | CV |
| 0x444312 | 333 | OnInitDialog | ok | 46.9 | 87.9 | DIFF | #18, #21 | CV |
| 0x44445f | 40 | OnOK | ok | 68.8 | 88.9 | DIFF | #16 | CV |
| 0x444487 | 177 | OnDeb | ok | 70.8 | 88.9 | DIFF | #16, #18 | CV |
| 0x444538 | 102 | OnLog | ok | 74.1 | 92.9 | DIFF | #18 | CV |
| 0x44459e | 1579 | PreTranslateMessage | ok | 38.1 | 88.2 | DIFF | #8, #18, #16 | CV |

#### TU #52 WINDASDoc.cpp (CWINDASDoc)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x444d08 | 1189 | CWINDASDoc | ok | 41.0 | 89.2 | DIFF | #26, #29, #16 | CV |
| 0x4451ad | 347 | ~CWINDASDoc | ok | 30.6 | 80.6 | DIFF | #23, #25, #26 | CV |
| 0x445308 | 197 | ReopenEcsPort | ok | 34.6 | 87.2 | DIFF | #25, #26, #29 | CV |
| 0x4453cd | 32 | OnNewDocument | ok | 100.0 | 100 | MATCH | slots / encoding | - |
| 0x4453ed | 21 | Serialize | ok | 65.6 | 100 | DIFF | slots / encoding | - |
| 0x445402 | 412 | OnFileOpen | ok | 44.7 | 93 | DIFF | #29, #18 | CV |
| 0x44559e | 1364 | LoadModel | ok | 40.4 | 91.3 | DIFF | #29, #18 | CV |

#### TU #23 MainFrm.cpp (CMainFrame)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x41cb9b | 381 | CMainFrame | ok | 55.5 | 86.3 | DIFF | #19, #8, #18 | CV |
| 0x41cd18 | 154 | ~CMainFrame | ok | 35.1 | 68.7 | DIFF | #23 (free in dtor) | CV |
| 0x41cdb2 | 200 | OnCreate | ok | 58.5 | 92.5 | DIFF | #18 | CV |
| 0x41ce7a | 78 | PreCreateWindow | ok | 97.5 | 100 | NEAR | slots / encoding | - |
| 0x41cec8 | 104 | OnModelSel | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41cf30 | 104 | OnConfig | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41cf98 | 421 | OnFactPreset | ok | 38.2 | 90.8 | DIFF | #18, #9 | CV |
| 0x41d13d | 301 | OnContSg | ok | 56.6 | 97.3 | DIFF | #18 | CV |
| 0x41d26a | 104 | OnFailure | ok | 50.0 | 95.8 | DIFF | #18 | CV |
| 0x41d2d2 | 104 | OnMaintenance | ok | 50.0 | 95.8 | DIFF | #18 | CV |
| 0x41d33a | 113 | OnProcedure | ok | 54.0 | 90.2 | DIFF | #16 | CV |
| 0x41d3ab | 113 | OnTouchUp | ok | 54.0 | 90.2 | DIFF | #16 | CV |
| 0x41d41c | 104 | OnLoadData | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41d484 | 104 | OnSaveData | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41d4ec | 104 | OnViewer | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41d554 | 104 | OnMpu | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41d5bc | 104 | OnExpert | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x41d624 | 50 | OnUpdateExpert | ok | 43.8 | 95.5 | DIFF | #26 | CV |
| 0x41d656 | 41 | OnKeyDown | ok | 72.9 | 100 | DIFF | slots / encoding | - |
| 0x41d67f | 113 | OnDcnv | ok | 54.0 | 90.2 | DIFF | #16 | CV |
| 0x41d6f0 | 421 | OnUpdateDcnv | ok | 46.1 | 92.6 | DIFF | #26, #29, #22 | CV |
| 0x41d895 | 114 | OnUpdateFailure | ok | 59.4 | 97.2 | DIFF | #26 | CV |
| 0x41d907 | 55 | OnUpdateFactPreset | ok | 17.7 | 82.4 | DIFF | #8 (byMenu[1][1]), #26 | CV |
| 0x41d93e | 55 | OnUpdateMaintenance | ok | 15.6 | 82.4 | DIFF | #8 (byMenu[1][2]), #26 | CV |
| 0x41d975 | 99 | OnUmtInit | ok | 48.2 | 95.7 | DIFF | #18 | CV |
| 0x41d9d8 | 77 | OnUpdateUmtInit | ok | 22.5 | 85.7 | DIFF | #21, #26 | CV |

#### TU #53 WINDASView.cpp (CWINDASView)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x445c2b | 184 | CWINDASView | ok | 69.3 | 82.6 | DIFF | #18, #19 | CV |
| 0x445ce3 | 159 | ~CWINDASView | ok | 36.5 | 64.6 | DIFF | empty dtor: #23 | CV |
| 0x445d82 | 143 | DoDataExchange | ok | 89.6 | 89.1 | DIFF | #18 | CV |
| 0x445e11 | 25 | PreCreateWindow | ok | 78.1 | 100 | DIFF | slots / encoding | - |
| 0x445e2a | 727 | OnInitialUpdate | ok | 43.4 | 91.1 | DIFF | #18, #26, #7 | CV |
| 0x446101 | 25 | OnPreparePrinting | ok | 78.1 | 100 | DIFF | slots / encoding | - |
| 0x44611a | 13 | OnBeginPrinting | ok | 81.2 | 100 | DIFF | slots / encoding | - |
| 0x446127 | 13 | OnEndPrinting | ok | 81.2 | 100 | DIFF | slots / encoding | - |
| 0x446134 | 13 | OnPrint | ok | 81.2 | 100 | DIFF | slots / encoding | - |
| 0x446141 | 20 | GetSelf | ok | 56.2 | 88.9 | DIFF | #18 | CV |
| 0x446155 | 115 | LoadModel | ok | 58.6 | 90.6 | DIFF | #29 | CV |
| 0x4461c8 | 133 | OnUpdate | ok | 61.1 | 85.7 | DIFF | #18 | CV |
| 0x44624d | 108 | OnCtlColor | ok | 92.9 | 100 | DIFF | slots / encoding | - |
| 0x4462b9 | 13 | OnDraw | ok | 81.2 | 100 | DIFF | slots / encoding | - |
| 0x4462c6 | 11 | OnButton1 | ok | 68.8 | 100 | DIFF | slots / encoding | - |
| 0x4462d1 | 77 | OnKeyDown | ok | 47.5 | 100 | DIFF | slots / encoding | - |
| 0x44631e | 311 | PreTranslateMessage | ok | 44.9 | 91.1 | DIFF | #24 (jump table) | CV |
| 0x446455 | 104 | OnKeyF2ModelSel | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x4464bd | 104 | OnKeyF3Config | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x446525 | 104 | OnKeyF5FactPreset | ok | 50.9 | 95.8 | DIFF | #18 | CV |
| 0x44658d | 194 | OnKeyF6ContSg | ok | 53.6 | 95.7 | DIFF | #18 | CV |
| 0x44664f | 25 | OnHelpInfo | ok | 78.1 | 100 | DIFF | slots / encoding | - |

## New CV patterns (continuing the pilot.md list)

| # | VC6 (target) | MSVC14 | folded in shape? |
|---|---|---|---|
| 18 | MFC 4.2 object sizes: CDialog 0x60, CWnd-derived controls 0x40, CFormView 0x80 | MFC14: CDialog 0xa8, controls 0x80, etc.; every member displacement moves (+0x60 to +0xa8, +0xa0 to +0x128, ...) | no |
| 19 | ctor stores the vptr after the member ctors | vptr stored before the member ctors | no |
| 20 | element of a byte array inside an array of structs: indices added, constant offsets folded into one displacement | element address built with `lea`, then indexed | no |
| 21 | `unsigned short` load as `xor r,r; mov r16,[m]` | `movzx` (16-bit form of #2; the normalizer folds only the 8-bit form) | no |
| 22 | MFC 4.2 `operator==(const CString&, LPCTSTR)` is an AFXAPI (stdcall) inline returning bool: caller does `and eax,0xff` | MFC14's is cdecl: `add esp,8` plus `movzx` of the bool | no |
| 23 | explicit (even empty) dtor keeps an EH frame and state stores (extends #13) | no EH frame | no |
| 24 | switch jump tables placed after the function body | tool artifact: the table bytes are decoded as junk instructions in the target shape | no |
| 25 | `delete p`: the pointer is copied into two frame temporaries before the null test | one temporary | no |
| 26 | virtual call as `call dword ptr [reg+off]` | `mov reg,[reg+off]; call reg` | no |
| 27 | `while (n--)`: old value kept in a register, `test r,r` | old value spilled to a frame temporary, `cmp [tmp],0` | no |
| 28 | short argument from a struct member pushed through a frame temporary (`mov r16,[m]; mov [t],r16; mov r16,[t]; push r32`), e.g. `SelectTiming(g_mdlBlock->nDefaultPre)` | `movsx; push` | no |
| 29 | by-value CString argument: source address computed before `push ecx; mov ecx,esp`, copy-ctor result stored to a temporary | address computed after, result not stored | no |

Also noticed: VC6 emits each `""` literal as its own 4-byte object (no /GF, data_map lists
them as `.bss` zero objects), and `.data` objects seem to be laid out in reverse order of
definition.

Every shape below 90% was checked against a normalized diff. All of them are explained by the
patterns above plus #8, #9, #11, #13 and #16 from pilot.md. No SRC difference is left open.
The lowest score, ManualSgDlg::OnInitDialog (63.2), is almost all #8 (constant-index access
to the global `CString[29][3]` table) plus #24.

## Source findings (the portable rebuild and other headers should get these too)

- MDL `nUmtNo` (mdl+0x8bfc) is `unsigned short`, not `short`: it is loaded zero-extended in
  CUmtInitDlg::OnGo 0x43ff90 and CMainFrame::OnUpdateUmtInit 0x41d9d8 (enabled for 1..30).
- CHS `byMaint[4]` (chs+0x858) and `byMenu[5][10]` (chs+0x1b8) are `char`, not `BYTE`: they are
  loaded with `movsx` (CMaintenanceDlg::OnInitDialog 0x4209d3, CMainFrame::OnUpdateFactPreset
  0x41d907, OnUpdateMaintenance 0x41d93e).
- `g_downloadListShown` (0x460548) is an int (dword accesses in 0x40afa7 / 0x40b5b9), not short
  as data_map says.
- Behaviour to keep (original quirks, reproduced):
  - CUmtInitDlg::OnGo 0x43ff90 uses the loop index after the loop for `nPostReg`, and writes
    register handle 1 with the last value.
  - CDownloadTimingDlg::DownloadPresetTimings 0x40b074: the Restore line writes item 13 but logs
    the name of item 10. The N_User line logs an uninitialised short.
  - CFailureDlg::ClearFailures 0x418e56: the loop counter is never initialised.
  - CManualSgDlg::OnInitDialog 0x41e217: the " dummy " branches overwrite the H-polarity row,
    and the colour switch has no case 3.
  - CMaintenanceDlg::OnPower 0x421067 sends PowerOff when the state says 2 ("POWER OFF" shown),
    and OnOK 0x42141b switches aging back on before leaving service mode.
  - CWINDASView::OnCtlColor 0x44624d creates a new brush on every call (GDI leak), and
    OnKeyDown 0x4462d1 still shows two Shift-JIS debug message boxes.
  - CAboutDlg::PreTranslateMessage 0x44459e: SW1 + SW2 right clicks unlock Deb/Log; a right
    click on the icon plus password "GET_ETI" shows the ETI hour meter (register pair
    items[26]/[27], half hours).
- The three HASP checks (CMainFrame ctor 0x41cb9b, CWINDASDoc ctor 0x444d08, CWINDASView::
  OnInitialUpdate 0x445e2a) only store derived values in globals (0x460588, 0x460586,
  0x46058a). Nothing in these TUs reads them.

## Open points

- Stand-in classes in `UiFrameDlgs.h` and the duplicate `CGlobals` in `UiShared.h` must be
  reconciled with the other agents' headers before anything is linked.
- Defining TU of the `.bss` globals listed above is unknown. They may be communal.
