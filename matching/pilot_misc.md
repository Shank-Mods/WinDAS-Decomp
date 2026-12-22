# Matching source: misc TUs (Message, Service, ActiveX wrappers, ModelSel / Viewer / Mpu dialogs)

Continues pilot.md / pilot_data.md / pilot_sgprc.md with the same per-function table format.

| TU | files | class | functions | status |
|---|---|---|---|---|
| #28 | `src/Message.cpp` / `.h` | CMsgFile (+ g_msgFileNames[26]) | 5 (+4 `$E`, +2 COMDAT) | ok |
| #43 | `src/Service.cpp` / `.h` | CGlobals + program globals | 28 (+`$E`, +1 COMDAT) | ok |
| #21 | `src/font.cpp` / `.h` | COleFont (ClassWizard wrapper) | 16 | ok |
| #37 | `src/picture.cpp` / `.h` | CPicture (ClassWizard wrapper) | 6 | ok |
| - | `src/rowcursor.cpp` / `.h` | CRowCursor (empty wrapper) | 0 | ok |
| #34 | `src/msflexgrid.cpp` / `.h` | CMSFlexGrid (ClassWizard wrapper) | 167 | ok |
| #30 | `src/ModelSelDlg.cpp` / `.h` | CModelSelDlg (+ 2 static tables) | 16 (+8 `$E`, +2 msg/sink map, +1 COMDAT) | ok |
| #49 | `src/ViewerDlg.cpp` / `.h` | CViewerDlg | 11 (+1 msg map, +1 COMDAT) | ok |
| #33 | `src/MpuDlg.cpp` / `.h` | CMpuDlg | 13 (+1 msg map, +1 COMDAT) | ok |

## Build and scoring

- Build: `powershell -ExecutionPolicy Bypass -File matching\tools\pilot_build_misc.ps1 -Tu <TU>` (one `-Tu`
  per call). It is `pilot_build.ps1` plus `/arch:IA32` (x87 only, as VC6) and `/I src\ui` (read-only
  `src/ui/resource.h` for the dialog IDs).
- Scores: `python -I matching/tools/pilot_compare.py matching/src/<TU>.cpp --md`.
- `adj. shape %` (dialog TUs only) is pilot_compare's normalisation plus: both sides cut after the first
  `ret` (sgprc T1), and candidate member displacements mapped back to MFC 4.2 offsets (sgprc CV #27:
  CDialog 0x60 -> 0xa8, embedded CWnd-derived controls 0x40 -> 0x80 bytes, so each control has its own
  delta). The helper was a scratch script and is not in the repo.

## Results

| TU | n | bytes % median | shape % median | adj. shape % median (>= 90) | shape >= 90 | MATCH |
|---|---|---|---|---|---|---|
| Message | 5 | 40.4 | 92.4 | - | 3 | 1 |
| Service | 28 | 68.4 | 99.2 | - | 19 | 6 |
| font | 16 | 68.8 | 100.0 | - | 16 | 1 |
| picture | 6 | 87.5 | 100.0 | - | 6 | 0 |
| msflexgrid | 167 | 81.2 | 100.0 | - | 167 | 1 |
| ModelSelDlg | 16 | 46.9 | 87.2 | 98.1 (12) | 7 | 0 |
| ViewerDlg | 11 | 43.8 | 92.2 | 98.4 (9) | 7 | 0 |
| MpuDlg | 13 | 43.8 | 91.0 | 98.6 (12) | 9 | 0 |
| **all** | 262 | 75.0 | 100.0 | | 234 | 9 |

- All 262 functions compile (MSVC 14.44 x86 + MFC, pilot flags + `/arch:IA32`).
- Every function below 90 shape was read in the normalised diff. No source difference is left open:
  each remaining gap is a CV row (pilot.md #1-#17, pilot_data.md #18-#25, pilot_sgprc.md #18-#35; note
  pilot_data and pilot_sgprc number their rows independently, so the file is named with each row) or one
  of the new rows M1-M7 below.

### Source fixes found (also needed in the portable rebuild)

- **0x429ea3 CMSFlexGrid::SetDataSource** uses `DISPATCH_PROPERTYPUT` (src/ui/msflexgrid.cpp had
  `SetRefDataSource` / `DISPATCH_PROPERTYPUTREF`).
- **CModelSelDlg layout**: there is a 2-byte member at +0x92 (m_nDisplay is at +0x94, m_nRows at +0x90);
  layouts/dlgdata.h calls it padding. Without it MSVC packs m_nDisplay at +0x92 (found in ~CModelSelDlg).
- **CMpuDlg::MpuWriteDefaults / MpuWriteBlockType2/3/4**: after a WriteReg the `nRet == 1` and error
  branches each do their own `InsertString` (the code is duplicated in both branches, not shared after
  the if/else). Shape +1 to +1.5 per function.
- Behaviour worth knowing (kept as in the binary, all `// UNSURE:`):
  - `sscanf("%d")` into a `short` (writes 4 bytes) in CMsgFile::LoadMsg, CViewerDlg::ViewBlock,
    CMpuDlg::MpuWriteDefaults and CMpuDlg::MpuWriteBlock.
  - MpuWriteBlockType2/3/4 call `sscanf(szVal, "%d", &nVal)` on a buffer that is never filled, right after
    loading nVal from the model.
  - MpuWriteDefaults ends with `WriteReg(1, <last value>, 1)`.
  - CModelSelDlg::OnDblClickGrid accepts row -1 (header row) and indexes model record -1.
  - CModelSelDlg::OnClickGrid sorts only when `GetRow() - 1 == 0`.

## New compiler-version patterns (M = misc; continue whichever global numbering is chosen)

| # | VC6 (target) | MSVC 14 | first seen |
|---|---|---|---|
| M1 | MFC 4.2 `operator+(const CString&, ...)` is AFXAPI (stdcall) | CStringT `operator+` is cdecl: extra `add esp,0xc` (same family as sgprc #35) | Message ReadAllLines / LoadMsg |
| M2 | `CStdioFile f(path, mode)`: ctor argument `operator LPCTSTR` is called and stored to a temp before `push 0` | evaluated in a different order | Message readers |
| M3 | function returning CString by value (NRV): EH state numbering for the return object | different state ids / one fewer state store | font GetName, msflexgrid string getters (94-95 %) |
| M4 | float struct-member copy with integer `mov` | `fld` / `fstp` | Service SgLoadTimingFromModel |
| M5 | MFC 4.2 class sizes for CDocument (member at +0x68) | MFC 14 CDocument is larger (member at +0xec); same idea as sgprc #27 for CWnd/CDialog | Service ReloadCurrentModel / SaveLast |
| M6 | `CWinApp::WriteProfileString` / `WriteProfileInt` non-virtual (thunk call) | virtual in MFC 14 (vtable load) | Service SaveLast, ModelSelDlg OnDblClickGrid |
| M7 | by-value CString argument: member address computed before `push ecx; mov ecx,esp` | after it | Service LoadPrev |

## Notes

- **Service.h vs UiShared.h**: both declare `CGlobals` with the same method names (UiShared.h belongs to
  the UI agent). They must not both be included in one TU; Service.h is used by Service, ModelSelDlg,
  ViewerDlg and MpuDlg.
- **CWINDASDoc stand-in** in Service.h (guarded by `AFX_WINDASDOC_H__WINDAS__INCLUDED_`): only
  `LoadModel(CString)` and `m_strMdlFile` at MFC 4.2 offset +0x68 (padding `m_byRest`). Drop it once
  WINDASDoc.h exists.
- **Globals ownership** (UNSURE): g_bExpert / g_bDebug are defined in Service.cpp; the shared .bss block
  0x460548..0x460580 (g_bDataListShown, g_nGroupCount, g_nUserModes, g_nDataRegCount, g_nDataBlockCount,
  data-file CStrings, six brushes) is extern in my headers under the names of SaveDataDlg.h /
  FailureDlg.h. ViewerDlg.cpp defines g_nViewerSel (0x4606dc) and g_bViewerModelOk (0x4606d8);
  ModelSelDlg.cpp defines g_unusedModelNames[8], g_modelDisplayTableObj, g_modelDisplayTable,
  g_nModelGridRows (.data 0x45fee8..0x45ff14).
- `ECS_ERR_LINK` is also defined (guarded) in MpuDlg.h, as in SaveDataDlg.h.
- CMsgFile's reader is named `LoadMsg` (GetMessage is a windows.h macro).
- Message-map / event-sink-map functions (`_GetBaseMessageMap`, `GetMessageMap`, ...) have comment-only
  tags; the macro line is padded out of pilot_compare's 5-line tag window, so they show as
  compiler-generated rows.
- Dialog `OnCtlColor` functions are at 98.9 % (only the MFC14 CDC::SetTextColor vtable slot differs).

### Per-function table

#### TU #28 Message.cpp (CMsgFile, 0x4215b0-0x42234f)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x421774 | 23 | CMsgFile::CMsgFile | ok | 71.88 | 100.0 | DIFF | pilot #5 (thunk vs import) | no |
| 0x42178b | 20 | CMsgFile::~CMsgFile | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x42179f | 460 | CMsgFile::ReadAllLines | ok | 40.36 | 89.2 | DIFF | M1 operator+ cdecl; M2 ctor temp/LPCTSTR order; pilot_data #20 catch layout | no |
| 0x4219cf | 720 | CMsgFile::FindLine | ok | 31.98 | 87.7 | DIFF | pilot_data #18 (16-bit imm), pilot #8, #20 | no |
| 0x421da8 | 1123 | CMsgFile::LoadMsg | ok | 32.58 | 92.4 | DIFF | M1, pilot #8, pilot_data #20 | no |

#### TU #43 Service.cpp (CGlobals, 0x43d7c0-0x43eb3f)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x43d912 | 23 | CGlobals::CGlobals | ok | 71.88 | 100.0 | DIFF |  | no |
| 0x43d929 | 20 | CGlobals::~CGlobals | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43d93d | 31 | CGlobals::SetEcs | ok | 78.12 | 100.0 | NEAR |  | no |
| 0x43d95c | 31 | CGlobals::SetChsIndex | ok | 78.12 | 100.0 | NEAR |  | no |
| 0x43d97b | 37 | CGlobals::SetStd | ok | 77.08 | 100.0 | DIFF |  | no |
| 0x43d9a0 | 103 | CGlobals::SetChs | ok | 91.96 | 100.0 | DIFF |  | no |
| 0x43da07 | 52 | CGlobals::SetMdl | ok | 81.25 | 100.0 | DIFF |  | no |
| 0x43da3b | 16 | CGlobals::GetEcs | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43da4b | 16 | CGlobals::GetChsIndex | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43da5b | 16 | CGlobals::GetStd | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43da6b | 16 | CGlobals::GetChs | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43da7b | 16 | CGlobals::GetMdl | ok | 100.00 | 100.0 | MATCH |  | no |
| 0x43da8b | 22 | CGlobals::SetState | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x43daa1 | 17 | CGlobals::GetState | ok | 53.12 | 100.0 | DIFF |  | no |
| 0x43dab2 | 1061 | CGlobals::MonitorEnterService | ok | 48.32 | 93.6 | DIFF | pilot #8, sgprc #28 | no |
| 0x43ded7 | 838 | CGlobals::MonitorExitService | ok | 45.28 | 96.9 | DIFF | pilot #8, sgprc #28 | no |
| 0x43e21d | 124 | CGlobals::MonitorPowerOn | ok | 48.75 | 85.7 | DIFF | pilot #8 (pointer[const] via imul) | no |
| 0x43e299 | 127 | CGlobals::MonitorPowerOff | ok | 48.12 | 86.0 | DIFF | pilot #8 | no |
| 0x43e318 | 138 | CGlobals::MonitorKeyOnOffA | ok | 46.02 | 83.0 | DIFF | pilot #8 | no |
| 0x43e3a2 | 138 | CGlobals::MonitorKeyOnOffB | ok | 46.02 | 83.0 | DIFF | pilot #8 | no |
| 0x43e42c | 138 | CGlobals::MonitorUmtOnOffA | ok | 46.02 | 83.0 | DIFF | pilot #8 | no |
| 0x43e4b6 | 138 | CGlobals::MonitorUmtOnOffB | ok | 46.02 | 83.0 | DIFF | pilot #8 | no |
| 0x43e540 | 347 | CGlobals::RunStdSequenceA | ok | 47.55 | 98.4 | DIFF | CV (see section) | no |
| 0x43e69b | 350 | CGlobals::RunStdSequenceB | ok | 47.83 | 98.4 | DIFF | CV (see section) | no |
| 0x43e7f9 | 47 | CGlobals::ReloadCurrentModel | ok | 68.75 | 78.8 | DIFF | pilot #17 + M5 (CDocument member at 0xec vs 0x68) | no |
| 0x43e828 | 98 | CGlobals::SaveLastModelToRegistry | ok | 67.97 | 86.7 | DIFF | M5 + M6 (WriteProfileString virtual in MFC14) | no |
| 0x43e88a | 209 | CGlobals::LoadPrevModelFromRegistry | ok | 56.67 | 93.2 | DIFF | M7 (by-value CString arg order), sgprc #35 | no |
| 0x43e95b | 423 | CGlobals::SgLoadTimingFromModel | ok | 19.39 | 66.2 | DIFF | M4 (float copy mov vs fld/fstp) + pilot #8 | no |

#### TU #21 font.cpp (COleFont wrapper)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x419070 | 120 | COleFont::GetName | ok | 53.91 | 94.3 | DIFF | M3 (NRV CString return EH states) | no |
| 0x4190e8 | 33 | COleFont::SetName | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x419109 | 48 | COleFont::GetSize | ok | 81.25 | 94.7 | DIFF | float return (x87) ordering, minor | no |
| 0x419139 | 33 | COleFont::SetSize | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x41915a | 32 | COleFont::GetBold | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x41917a | 33 | COleFont::SetBold | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x41919b | 32 | COleFont::GetItalic | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x4191bb | 33 | COleFont::SetItalic | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x4191dc | 32 | COleFont::GetUnderline | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x4191fc | 33 | COleFont::SetUnderline | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x41921d | 32 | COleFont::GetStrikethrough | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x41923d | 33 | COleFont::SetStrikethrough | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x41925e | 33 | COleFont::GetWeight | ok | 64.58 | 92.9 | DIFF | sgprc #24 (short return mov ax vs movsx) | no |
| 0x41927f | 34 | COleFont::SetWeight | ok | 70.83 | 100.0 | DIFF |  | no |
| 0x4192a1 | 33 | COleFont::GetCharset | ok | 64.58 | 92.9 | DIFF | sgprc #24 | no |
| 0x4192c2 | 34 | COleFont::SetCharset | ok | 100.00 | 100.0 | MATCH |  | no |

#### TU #37 picture.cpp (CPicture wrapper)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x42a6e0 | 32 | CPicture::GetHandle | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x42a700 | 32 | CPicture::GetHPal | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x42a720 | 33 | CPicture::SetHPal | ok | 68.75 | 100.0 | DIFF |  | no |
| 0x42a741 | 33 | CPicture::GetType | ok | 64.58 | 92.9 | DIFF | sgprc #24 | no |
| 0x42a762 | 32 | CPicture::GetWidth | ok | 87.50 | 100.0 | DIFF |  | no |
| 0x42a782 | 32 | CPicture::GetHeight | ok | 87.50 | 100.0 | DIFF |  | no |

#### rowcursor.cpp / rowcursor.h (CRowCursor)

Empty ClassWizard wrapper (no methods). Its LPDISPATCH ctor folds into COleFont's at 0x42a120 (linker COMDAT folding), so there is nothing to compare.

#### TU #34 msflexgrid.cpp (CMSFlexGrid wrapper; only rows below 100% shape listed)

| addr | size | function | compiled | bytes % | shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|
| 0x428416 | 41 | CMSFlexGrid::GetVersion | ok | 81.25 | 94.4 | DIFF | CV (see section) | no |
| 0x42843f | 127 | CMSFlexGrid::GetFormatString | ok | 47.92 | 94.9 | DIFF | CV (see section) | no |
| 0x4286d4 | 127 | CMSFlexGrid::GetText | ok | 47.92 | 94.9 | DIFF | CV (see section) | no |
| 0x428ae5 | 127 | CMSFlexGrid::GetCellFontName | ok | 47.92 | 94.9 | DIFF | CV (see section) | no |
| 0x429348 | 41 | CMSFlexGrid::GetCellAlignment | ok | 81.25 | 94.4 | DIFF | CV (see section) | no |
| 0x4293ee | 41 | CMSFlexGrid::GetCellPictureAlignment | ok | 81.25 | 94.4 | DIFF | CV (see section) | no |
| 0x429442 | 127 | CMSFlexGrid::GetClip | ok | 47.92 | 94.9 | DIFF | CV (see section) | no |
| 0x429958 | 135 | CMSFlexGrid::GetTextArray | ok | 50.69 | 95.1 | DIFF | CV (see section) | no |
| 0x429a0d | 50 | CMSFlexGrid::GetColAlignment | ok | 75.00 | 95.0 | DIFF | CV (see section) | no |
| 0x429d04 | 139 | CMSFlexGrid::GetTextMatrix | ok | 45.62 | 95.3 | DIFF | CV (see section) | no |
| 0x429f91 | 41 | CMSFlexGrid::GetGridLineWidth | ok | 81.25 | 94.4 | DIFF | CV (see section) | no |
| 0x429fe5 | 50 | CMSFlexGrid::GetFixedAlignment | ok | 75.00 | 95.0 | DIFF | CV (see section) | no |

#### TU #30 ModelSelDlg.cpp (CModelSelDlg, 0x422960-0x42472f)

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x422a55 | 894 | CModelSelDlg::CModelSelDlg | ok | 59.96 | 90.4 | 98.2 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes) | no |
| 0x422dd3 | 581 | CModelSelDlg::~CModelSelDlg | ok | 34.42 | 83.1 | 92.3 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), sgprc #29 (delete temps), pilot #13 | fixed: +0x92 member |
| 0x423018 | 96 | CModelSelDlg::DoDataExchange | ok | 76.79 | 90.6 | 100.0 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes) | no |
| 0x423092 | 157 | CModelSelDlg::OnInitDialog | ok | 55.00 | 92.5 | 100.0 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes) | no |
| 0x42312f | 1594 | CModelSelDlg::FillGrid | ok | 44.99 | 79.4 | 98.5 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9 | no |
| 0x423769 | 141 | CModelSelDlg::OnCtlColor | ok | 77.08 | 98.9 | 98.9 | DIFF | CV (see section) | no |
| 0x4237f6 | 19 | CModelSelDlg::OnCancel | ok | 46.88 | 100.0 | 100.0 | DIFF |  | no |
| 0x423809 | 19 | CModelSelDlg::OnOK | ok | 46.88 | 100.0 | 100.0 | DIFF |  | no |
| 0x42381c | 688 | CModelSelDlg::LoadLookups | ok | 31.51 | 83.8 | 98.0 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot_data #23 | no |
| 0x423acc | 367 | CModelSelDlg::SaveLookups | ok | 39.25 | 89.1 | 96.4 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot_data #23 | no |
| 0x423c55 | 630 | CModelSelDlg::SortByName | ok | 21.27 | 82.9 | 87.3 | DIFF | pilot #9, sgprc #28 | no |
| 0x423ecb | 633 | CModelSelDlg::SortByChassis | ok | 19.91 | 85.2 | 89.5 | DIFF | pilot #9, sgprc #28 | no |
| 0x424144 | 633 | CModelSelDlg::SortByCustomer | ok | 19.91 | 85.2 | 89.5 | DIFF | pilot #9, sgprc #28 | no |
| 0x4243bd | 251 | CModelSelDlg::OnClickGrid | ok | 60.29 | 94.3 | 100.0 | DIFF | CV (see section) | no |
| 0x4244b8 | 340 | CModelSelDlg::OnDblClickGrid | ok | 61.36 | 84.7 | 89.4 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9, M6 (WriteProfileInt virtual) | no |
| 0x42460c | 244 | CModelSelDlg::PreTranslateMessage | ok | 60.00 | 77.7 | 96.2 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), MFC14 vtable slots (OnOK 0xcc vs 0x188), sgprc #25/T1 switch tables | no |

#### TU #49 ViewerDlg.cpp (CViewerDlg, 0x442060-0x443d2f)

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x442060 | 540 | CViewerDlg::CViewerDlg | ok | 43.75 | 95.8 | 98.6 | DIFF | CV (see section) | no |
| 0x44227c | 417 | CViewerDlg::~CViewerDlg | ok | 22.30 | 81.4 | 85.1 | DIFF | sgprc #29, pilot #13 | no |
| 0x44241d | 93 | CViewerDlg::DoDataExchange | ok | 39.29 | 90.6 | 100.0 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes) | no |
| 0x442494 | 752 | CViewerDlg::OnInitDialog | ok | 44.41 | 92.2 | 94.6 | DIFF | CV (see section) | no |
| 0x442784 | 154 | CViewerDlg::OnDblclkList | ok | 55.11 | 92.7 | 100.0 | DIFF | CV (see section) | no |
| 0x44281e | 884 | CViewerDlg::ViewBlockType3 | ok | 34.39 | 87.2 | 91.9 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #8/#10, pilot #14 (CFile vtable), sgprc #28 | no |
| 0x442b92 | 882 | CViewerDlg::ViewBlockType1 | ok | 37.82 | 85.3 | 89.6 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #8/#10/#14, sgprc #28 | no |
| 0x442f04 | 440 | CViewerDlg::ViewBlock | ok | 49.57 | 97.6 | 98.4 | DIFF | CV (see section) | no |
| 0x4430bc | 2976 | CViewerDlg::ViewFile | ok | 37.90 | 86.2 | 91.5 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9, sgprc #33, #35, pilot #14 | no |
| 0x443c5c | 19 | CViewerDlg::OnCancel | ok | 46.88 | 100.0 | 100.0 | DIFF |  | no |
| 0x443c6f | 141 | CViewerDlg::OnCtlColor | ok | 77.08 | 98.9 | 98.9 | DIFF | CV (see section) | no |

#### TU #33 MpuDlg.cpp (CMpuDlg, 0x425f70-0x42824f)

| addr | size | function | compiled | bytes % | shape % | adj. shape % | verdict | remaining difference | SRC? |
|---|---|---|---|---|---|---|---|---|---|
| 0x425f70 | 540 | CMpuDlg::CMpuDlg | ok | 43.75 | 95.8 | 98.6 | DIFF | CV (see section) | no |
| 0x42618c | 417 | CMpuDlg::~CMpuDlg | ok | 22.30 | 81.4 | 85.1 | DIFF | sgprc #29, pilot #13 | no |
| 0x42632d | 117 | CMpuDlg::DoDataExchange | ok | 39.84 | 89.7 | 100.0 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes) | no |
| 0x4263bc | 302 | CMpuDlg::OnInitDialog | ok | 58.44 | 92.7 | 99.3 | DIFF | CV (see section) | no |
| 0x4264ea | 3063 | CMpuDlg::MpuWriteDefaults | ok | 42.70 | 87.8 | 90.7 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9, #10, #11, sgprc #33 | fixed: per-branch InsertString |
| 0x4270e1 | 19 | CMpuDlg::OnGo | ok | 46.88 | 100.0 | 100.0 | DIFF |  | no |
| 0x4270f4 | 74 | CMpuDlg::OnDisplayData | ok | 87.50 | 90.0 | 100.0 | DIFF | CV (see section) | no |
| 0x42713e | 141 | CMpuDlg::OnCtlColor | ok | 77.08 | 98.9 | 98.9 | DIFF | CV (see section) | no |
| 0x4271cb | 101 | CMpuDlg::OnOK | ok | 72.32 | 100.0 | 100.0 | DIFF |  | no |
| 0x427230 | 407 | CMpuDlg::MpuWriteBlock | ok | 48.15 | 97.5 | 97.5 | DIFF | CV (see section) | no |
| 0x4273c7 | 1148 | CMpuDlg::MpuWriteBlockType2 | ok | 38.68 | 91.0 | 92.2 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9/#10 | fixed: per-branch InsertString |
| 0x427843 | 1324 | CMpuDlg::MpuWriteBlockType3 | ok | 38.14 | 89.5 | 90.8 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9/#10, sgprc #28 | fixed: per-branch InsertString |
| 0x427d6f | 1201 | CMpuDlg::MpuWriteBlockType4 | ok | 36.14 | 90.1 | 91.3 | DIFF | sgprc #27 (MFC14 CDialog/CWnd sizes), pilot #9/#10 | fixed: per-branch InsertString |
