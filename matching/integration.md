# Combined-build check and integration plan (all matching TUs)

This prepares the single VC6 link. Nothing here has been applied to other agents' files yet,
because several agents are still writing. A follow-up session applies section 5 in order and then
re-runs the check in section 6.

## 1. Combined build: current status (2026-12-17)

`tools/build_all.ps1 -Link` compiles every `src/*.cpp` with one shared PCH (a generated
StdAfx.cpp, built with `/Yc"stdafx.h"`; every TU is built with `/Yu`). It uses the pilot flags plus
`/arch:IA32`, puts all objects in one folder, and includes only `resource.h` from `src/ui` (not the
whole folder). It then trial-links all objects.

- **53 / 53 TUs compile**, including ExpertDlg, ProcSelDlg and MpuDlg as they are on disk now.
  No TU had to be skipped. Warnings are C4244 only (double to float in `MdlData.h`
  SelectTiming, ULONGLONG to DWORD from MFC14 `CFile::GetLength`). Both are expected under
  MFC14 and say nothing about VC6.
- **Trial link:** 3 LNK2005 errors and 65 unresolved symbols (156 symbol/obj pairs):
  - 26 are external libraries: TransDll `VG_*` (17), qdmgen32 `port_*` (3), VTG32 (5), plus
    `_hasp`. These are expected and resolve against `stubs/` import libs and the HASP library.
  - 2 are functions (CMsgFile, section 2.1, row 6).
  - The remaining 37 are program globals (sections 3 and 4).
- Every other cross-TU reference resolves. This includes all class methods called across TUs,
  apart from the CMsgFile and dtor items below.

Most shape conflicts are **silent ODR violations**: two headers give one class different members,
and the linker never sees it. The tables below therefore come from reading the headers, not only
from the link output.

## 2. Duplicate class / struct declarations

### 2.1 Different shape (these change code or break the link)

| # | type | declared in | difference | which is right | effect |
|---|---|---|---|---|---|
| 1 | `STD_BLOCK` / `STD_SEQ` | StdData.h vs ProcStepDlg.h | ProcStepDlg.h uses `STD_BLOCK` for the **whole 0x404c block** (StdData.h calls it `STD_DATA`) and `STD_MPUBLOCK` for the 0x21c block (StdData.h calls it `STD_BLOCK`). Members are renamed too: `nCount`/`nBlockCount`, `blocks`/`block`, `szBusFile`/`szBusName` | StdData.h (the owner TU) | `g_stdBlock` mangles differently, so ProcStepDlg's reference is unresolved |
| 2 | `MDL_TIMING` | MdlData.h vs SgPrcShared.h | same offsets, but bytes 0x38-0x3b are `char cSyncType, cFlag1..3` in MdlData.h and `BYTE bySyncType, byFlag39..3b` in SgPrcShared.h | MdlData.h (char). DownloadTimingDlg reads them through MdlData.h. UNSURE: re-check movsx vs zero-extend at each SG-TU read before renaming | char vs BYTE changes codegen at every read (pilot.md "Types") |
| 3 | `MDL_BLOCK` vs `MDL_DATA` | SgPrcShared.h vs MdlData.h | same 0x8c00 layout under different type names. Member names differ: `szChsFile`/`szChsName`, `w16`/`nReserved`, `curTiming` (BYTE[0x74]) vs `cur` (MDL_CURTIMING), `spA..spD`/`nSpA..nSpD`, explicit `pad88da`/`pad8bfe` | MdlData.h | `g_mdlBlock` is `MDL_BLOCK*` in SgMode and ProcStepDlg but `MDL_DATA*` in Service.obj, so the link fails |
| 4 | `CFactPresetDlg`, `CFactPresetSimpleDlg`, `CFailureDlg` | ProcStepDlg.h stand-ins vs FactPresetDlg.h / FactPresetDlg2.h / FailureDlg.h | the stand-ins declare no destructor, so MSVC emits an implicit inline dtor in ProcStepDlg.obj | real headers (out-of-line dtors 0x41117e, 0x415cb7, FailureDlg's) | **LNK2005 x3**. ProcStepDlg's code also differs: the original calls the real dtors |
| 5 | `CManualSgDlg` | ProcStepDlg.h vs ManualSgDlg.h | the stand-in declares an out-of-line `~CManualSgDlg()` (0x415370); the real header declares none (implicit dtor, a COMDAT emitted at 0x415370 inside FactPresetDlg's range) | ManualSgDlg.h (implicit; 0x415370 lies in FactPresetDlg.cpp's range, so it is a COMDAT) | wrong call form in ProcStepDlg |
| 6 | `CMsgFile` | ProcStepDlg.h vs Message.h | stand-in: `GetMessage(short, short, CString&)`, non-virtual dtor, `BYTE m_byData[4]`. Real: `LoadMsg(short, short, CString*)`, `virtual ~CMsgFile()`, vptr only | Message.h (prototypes.csv 0x421da8: 3rd arg is `CString*`; vtable has ??_G 0x422310) | **unresolved** `CMsgFile::GetMessageA` (the windows.h macro renames it) and `~CMsgFile` |
| 7 | `CMdlData` | ProcStepDlg.h stand-in vs MdlData.h | the stand-in declares `SelectTiming` out of line; settled in session 6: 0x420190 is an ordinary function at the end of MdlData.cpp | MdlData.cpp | resolved |
| 8 | `CStdData` | ProcStepDlg.h stand-in vs StdData.h | the stand-in has no vptr and no `m_pData` (only `GetBlockCount`) | StdData.h | none today (it is only called through a pointer), but the ODR is violated |
| 9 | `CDcnvPointDlg` | ProcStepDlg.h stand-in vs DcnvPointDlg.h | the stand-in pads to 0x16c with `m_byRest` and declares `int DrawGrid()` | DcnvPointDlg.h | the guard already prefers the real header when it comes first, but ProcStepDlg.cpp does not include it |
| 10 | dialog stand-ins (`UI_STANDIN_DLG` x11 + `CFactPresetDlg`) | UiFrameDlgs.h (MainFrm.cpp, WINDASView.cpp) vs ConfigDlg.h, ControlSgDlg.h, ContSgPatternDlg.h, ExpertDlg.h, FactPresetDlg2.h, LoadDataDlg.h, ModelSelDlg.h, MpuDlg.h, ProcSelDlg.h, SaveDataDlg.h, ViewerDlg.h, FactPresetDlg.h | stand-ins hold only ctor/dtor + a BYTE pad to the VC6 size. `CFactPresetDlg+0x60` is `m_bFromProc` there but `m_nMode` in FactPresetDlg.h and ProcStepDlg.h | real headers | MainFrm/WINDASView stack frames are sized by the stand-in (VC6 size). With real headers the size comes from real members: check that each real header gives the same sizeof under VC6 |
| 11 | `CStepDlg` | ProcSelDlg.h stand-in (size 0x84b0) vs ProcStepDlg.h | stand-in, used because ProcStepDlg.h drags in SgPrcShared.h (`g_mdlBlock` clash, row 3) | ProcStepDlg.h | goes away with row 3 |

### 2.2 Same shape, duplicated (ODR-clean, but they must become one)

| type | declared in | note |
|---|---|---|
| `CGlobals` | Service.h, UiShared.h, ProcStepDlg.h (subset, guarded by `AFX_GLOBALS_H__`, a guard **no header defines**) | Method lists match. `m_nState` is protected in Service.h and public in ProcStepDlg.h. Only the dtor is virtual, so the vtable is the same |
| `CWINDASDoc` | Service.h stand-in vs WINDASDoc.h | `m_byRest[0x14]` stands in for `m_pEcs..m_nUnused64` (5 x 4 bytes), so `m_strMdlFile` lands at sizeof(CDocument)+0x14 in both. Same shape |
| `CMSFlexGrid` | UiShared.h (subset, `#ifndef UISHARED_NO_MSFLEXGRID`) vs msflexgrid.h (TU #34) | Same mangled out-of-line methods. ExpertDlg.h already defines `UISHARED_NO_MSFLEXGRID` |
| `CNibbleCodec` | was in Chassis.h, now only in Codec.h | **done** this session |

## 3. Globals: type mismatches, aliases, wrong owner

### 3.1 Same name, different type (the mangled names differ, so the link fails)

| global | addr | declarations | fix |
|---|---|---|---|
| `g_mdlBlock` | 0x46067c | `MDL_DATA*` (Service.h, UiShared.h; defined in Service.cpp) / `MDL_BLOCK*` (SgPrcShared.h: SgMode, QdSg, ProcStepDlg) | `MDL_DATA*` everywhere (2.1 row 3) |
| `g_stdBlock` | 0x460660 | `STD_DATA*` (Service) / `STD_BLOCK*` (ProcStepDlg.h, meaning the whole block) | `STD_DATA*` (2.1 row 1) |
| `g_nDcnv4f4` | 0x4604f4 | `CStepDlg*` (ProcStepDlg.h, defined there) / `CWnd*` (DcnvPointDlg.h) | one type. Proposal: `class CStepDlg;` + `extern CStepDlg* g_nDcnv4f4;` in ProcStepDlg.h. UNSURE: check how CDcnvPointDlg::OnClickGrid 0x40ac6a uses it (CWnd-only use means a forward declaration is enough; a CStepDlg member call needs the include) |

### 3.2 One address, two names (merge to one name; the definition stays with the owner)

| addr | names | defined today in | keep |
|---|---|---|---|
| 0x460548 | `g_bDownloadListShown` (DownloadTimingDlg) / `g_bDataListShown` (MpuDlg.h, SaveDataDlg.h) | DownloadTimingDlg.cpp (wrong TU, see 3.3) | one name, e.g. `g_bDataListShown`. All accesses are dword (`mov dword [0x460548]`), so `BOOL` is right; data_map's "short, size 2" is wrong |
| 0x4605d8 | `g_regNameStrings` (Service.h) / `g_factPresetMarks` (FactPresetDlg.h) | Service.cpp | one name (Service.cpp owns it through the $E functions at 0x43d8bc..) |
| 0x45fc3c | `g_bManualSgInfo` (ManualSgDlg.h) / `g_nManualSgIre` (ProcStepDlg.h) | ManualSgDlg.cpp (right: .data, ManualSgDlg run) | `g_bManualSgInfo` |
| 0x4605a4 | `g_nRegMin[8]` (FactPresetDlg.h) / `g_nSliderMin[8]` (ProcStepDlg.h) | nowhere | one name |
| 0x4605b4 | `g_nRegMax[8]` / `g_nSliderMax[8]` | nowhere | one name |
| 0x4605c4 | `g_nStep` (FactPresetDlg.h) / `g_nKeyDelta` (ProcStepDlg.h) | nowhere | one name |

### 3.3 How the owner TU is found: .bss / late .data order = link order

The late-data run 0x45f7e0-0x460000 (inside raw .data, past the string literals) and the whole
.bss 0x460000-0x4607dc rise **monotonically with TU number**. Owners that are certain (by $E
functions or a single referencing TU): ConfigDlg #7 0x45f7f0.., ControlSgDlg #8 0x45f908,
EcsFormat #15 0x45f918, ExpertDlg #17 0x45f934, FactPresetDlg #18 0x45fbb8, ManualSgDlg #25
0x45fc28, MenteDlg #27 0x45fe60, Message #28 0x45fe80, ModelSelDlg #30 0x45fee8, ProcSelDlg #38
0x45ff20-0x460057, ProcStepDlg #39 0x460058-0x460533, QdSg #40 0x460534-0x460547, SaveDataDlg #42
0x46055c-0x46056b, Service #43 ..0x46069a, SgCtrl #44 ..0x4606d7, ViewerDlg #49, WINDAS #50,
WINDASDoc #51, WINDASView #52, then the CRT at 0x4607dc. TUs #1-#37 have **no** variables in
0x460000+.

Further facts used below:
- Inside one TU, VC6 assigns addresses in **reverse declaration order**. Service's $E order
  (g_strModelName first, at the highest address 0x46065c) and SaveDataDlg (`g_szSaveDataDir`
  declared first, at 0x460564 above its CStrings) both show this. Definition order in each owner
  .cpp must follow this. UNSURE until VC6 confirms. SgCtrl.cpp currently defines in ascending
  order: check it.
- A section's alignment is the largest alignment of its contents. SgCtrl has `double`s
  (0x4606a8, 0x4606c8), so its .bss starts 8-aligned. That explains the 6-byte gap
  0x46069a-0x46069f after Service's last short.

Globals defined in the wrong TU today (they compile and link, but the layout would be wrong):

| global | addr | defined in | should be | evidence |
|---|---|---|---|---|
| `g_bDownloadListShown`, `g_nGroupCount` | 0x460548, 0x46054c | DownloadTimingDlg.cpp (#12) | **SaveDataDlg.cpp** (#42), extern elsewhere | lies between QdSg #40 and SaveDataDlg's own 0x46055c. QdSg and Release never reference it. Likely |
| `g_nHaspDocCheck`, `g_nHaspFrameCheck`, `g_nHaspViewCheck` | 0x460586, 0x460588, 0x46058a | WINDASDoc.cpp, MainFrm.cpp, WINDASView.cpp | the 0x46056c-0x4605d4 block owner (see 4, group B) | between SaveDataDlg #42 and Service #43, far from #24/#51/#52's own .bss |

## 4. Globals declared `extern` but defined nowhere

Recommended owners (from 3.3). Groups A and C are likely. Group B is UNSURE between two TUs, and
the whole block must go to one of them.

| group | globals (addr) | users | owner TU |
|---|---|---|---|
| A | `g_bDataListShown` 0x460548 (see 3.2), `g_nUserModes` 0x460550, `g_nDataRegCount` 0x460554, `g_nDataBlockCount` 0x460558 | Expert, LoadData, Mpu, SaveData, Viewer | **SaveDataDlg.cpp** (#42), declared after its two CStrings (reverse order puts them below 0x46055c). Likely |
| B | `g_pBrush56c..g_pBrush580` 0x46056c-0x460580; `g_nHaspKeyCheck` 0x460584 (+ the 3 hasp checks in 3.3); `g_nProcMode` 0x46058c; `g_bProcOpen` 0x46058e; `g_bShiftDown` 0x460590; `g_focusState` 0x460592; `g_nSliderPos[8]` 0x460594; `g_nRegMin[8]` 0x4605a4; `g_nRegMax[8]` 0x4605b4; `g_nStep` 0x4605c4; `g_nNewValue` 0x4605c6; `g_curItem` 0x4605c8; `g_nPresetSel` 0x4605cc; `g_nCurTiming` 0x4605d0; `g_bModified` 0x4605d4 | dialogs, MainFrm, ProcSel, ProcStep, WINDASDoc | **Service.cpp** (#43; it is the "program globals" TU, and FactPresetDlg.h argues the same), declared after `g_regNameStrings`. Alternative: SaveDataDlg.cpp, declared before `g_szSaveDataDir`. UNSURE: no alignment gap separates the two TUs here. **Not** FactPresetDlg (ProcStepDlg.h's comment is wrong) and **not** ProcSelDlg (UiShared.h's guess for g_nProcMode is wrong) |
| C | `g_nSgIreLevel` 0x4606b0, `g_nSgIreBox` 0x4606b2, and the unnamed 0x4606a0 (int) and 0x4606a8 (8 bytes, QdSg) | AstroSg, QdSg, VgVtg, ProcStepDlg | **SgCtrl.cpp** (#44), at the top of its declarations (lowest addresses come last in source). Likely (8-alignment gap) |
| D | `g_nGridCols` 0x45bab4, `g_nGridRows` 0x45bab6 (initialized .data, both = 3) | DcnvPointDlg, ProcStepDlg | **ProcStepDlg.cpp** (#39): `short g_nGridCols = 3; short g_nGridRows = 3;` before its first string literal (0x45bab8 "NON"). Likely. UNSURE: could be the tail of ProcSelDlg's .data |
| E | `g_savedTimingName[16]` 0x45f8f8 | SgMode only | **ConfigDlg.cpp** (#7) or **ControlSgDlg.cpp** (#8), not SgMode (#45). It sits exactly between ConfigDlg's last item 0x45f8f4 and ControlSgDlg's 0x45f908. UNSURE which |
| F | `g_factPresetMarks`, `g_nKeyDelta`, `g_nSliderMin/Max`, `g_nManualSgIre` | | aliases: rename them (3.2) |
| G | `g_mdlBlock` (MDL_BLOCK*), `g_stdBlock` (STD_BLOCK*), `g_nDcnv4f4` (CWnd*) | | type mismatches: fix the type (3.1) |

Non-global unresolved symbols: `CMsgFile::~CMsgFile` and `CMsgFile::GetMessageA` (2.1 row 6).
The DLL imports and `_hasp` are expected (section 1).

## 5. Header consolidation plan (to apply when the agents are done)

Target: one `<Class>.h` per original class, as a VC6 ClassWizard project has. Program globals are
declared `extern` in the **owner TU's header** and defined in its .cpp, in reverse address order.
The helper headers `UiShared.h`, `UiFrameDlgs.h` and `SgPrcShared.h` are deleted, and so are the
stand-ins inside ProcStepDlg.h, ProcSelDlg.h and Service.h. UNSURE: the original header names
are unknown; the TU file names are tu_map guesses.

Apply in this order (rebuild with `build_all.ps1` after each step):

1. **Data types.** `MdlData.h` and `StdData.h` become the only definitions.
   - Delete the `MDL_TIMING`/`MDL_BLOCK` block from SgPrcShared.h.
   - In SgMode.cpp (about 10 uses) and ProcStepDlg.cpp (about 13 uses), rename `MDL_BLOCK` to
     `MDL_DATA` and its members (`curTiming` to `cur.*`, `spB` to `nSpB`, ...), and `STD_BLOCK` (whole)
     to `STD_DATA`, `STD_MPUBLOCK` to `STD_BLOCK`, `nCount` to `nBlockCount`, `blocks` to `block`,
     `szBusFile` to `szBusName`.
   - Check the `char`/`BYTE` flag fields against the asm (2.1 row 2).
   - Then SgPrcShared.h keeps only `extern` lines. Move those into Service.h and include it.
2. **Service.h** becomes the globals header for Service.cpp's block: CGlobals, the existing
   externs, plus group B of section 4 (definitions move to Service.cpp, or to SaveDataDlg.cpp if
   VC6 says otherwise). Remove its `CWINDASDoc` stand-in and `#include "WINDASDoc.h"` instead.
   WINDASDoc.h then needs only forward declarations of CEcsMonitor/CMdlData/CChsData/CStdData.
3. **UiShared.h is removed.** Each user includes `Service.h`, `msflexgrid.h` (drop the subset
   CMSFlexGrid and `UISHARED_NO_MSFLEXGRID`), `SgCtrl.h` and `resource.h` directly. The `hasp()`
   prototype moves into one header (Service.h already has it). Users: DcnvPointDlg,
   DownloadTimingDlg, EtiDlg, FailureDlg, MainFrm, ManualSgDlg, MenteDlg, PasswordDlg,
   UmtInitDlg, WINDAS, WINDASDoc, WINDASView, and the headers ConfigDlg.h, ExpertDlg.h,
   FactPresetDlg.h, ProcSelDlg.h.
4. **UiFrameDlgs.h is removed.** MainFrm.cpp and WINDASView.cpp include ConfigDlg.h,
   ControlSgDlg.h, ContSgPatternDlg.h, ExpertDlg.h, FactPresetDlg.h, FactPresetDlg2.h,
   LoadDataDlg.h, ModelSelDlg.h, MpuDlg.h, ProcSelDlg.h, SaveDataDlg.h and ViewerDlg.h. Use the
   real member name at `CFactPresetDlg+0x60` (`m_nMode`). Before deleting, compare each real
   header's VC6 sizeof with the stand-in size (0x160, 0x7e0, 0x320, 0xa5c, 0x1b0, 0xa0, 0x130,
   0xc64). Any mismatch is a missing or extra member in the real header.
5. **ProcStepDlg.h.** Delete the stand-ins for CDcnvPointDlg, CMdlData, CStdData/STD_*, CGlobals,
   CMsgFile, CFailureDlg, CFactPresetDlg, CFactPresetSimpleDlg and CManualSgDlg. Include
   DcnvPointDlg.h, MdlData.h, StdData.h, Service.h, Message.h, FailureDlg.h, FactPresetDlg.h,
   FactPresetDlg2.h and ManualSgDlg.h.
   - Change the CMsgFile call to `LoadMsg(nTable, nIdx, &str)`. Pointer and reference compile to
     the same code.
   - Rename the alias globals (3.2).
   - Move ProcStepDlg's own globals that DcnvPointDlg uses (`g_nDcnv4e8..4f4`,
     `g_nDcnvResetReg`, `g_nGridCols/Rows`) into ProcStepDlg.h. DcnvPointDlg.h then includes it,
     or keeps identical externs.
   - Result: LNK2005 x3 and the CMsgFile unresolved symbols go away.
6. **ProcSelDlg.h:** delete the CStepDlg stand-in and include ProcStepDlg.h (possible once step 1
   has removed the `g_mdlBlock` clash).
7. **Globals ownership** (sections 3.3 and 4):
   - Move `g_bDownloadListShown`/`g_nGroupCount` to SaveDataDlg.cpp under one name, and add group
     A there.
   - Move the three hasp checks to the group B owner.
   - Add group C to SgCtrl.cpp, group D to ProcStepDlg.cpp, group E to ConfigDlg.cpp (or
     ControlSgDlg.cpp).
   - Each owner header carries the externs. Remove the duplicate `extern` lines from the users'
     headers: today the same extern is repeated in up to 7 headers, e.g. `g_pBrush56c` in
     ConfigDlg.h, FactPresetDlg.h, FailureDlg.h, ModelSelDlg.h, MpuDlg.h, SaveDataDlg.h and
     ViewerDlg.h.
8. **CNibbleCodec**: done (Codec.h; Chassis.h includes it).

Proposed header map (one class each; free-function TUs keep their header for the API):
AstroSg.h (free SG functions), Chassis.h CMdlSelCya, ChsData.h CChsData, Codec.h CNibbleCodec,
Comm.h CSerialPort, ComType.h CMdlSelCmm, ConfigDlg.h CConfigDlg, ControlSgDlg.h CControlSgDlg,
ContSgPatternDlg.h CContSgPatternDlg, Customer.h CMdlSelCus, DcnvPointDlg.h CDcnvPointDlg,
DownloadTimingDlg.h CDownloadTimingDlg, Ecs.h CEcsMonitor, EcsDevice.h CEcsBus, EcsFormat.h
CEcsPort, EtiDlg.h CEtiDlg, ExpertDlg.h CExpertDlg, FactPresetDlg.h CFactPresetDlg,
FactPresetDlg2.h CFactPresetSimpleDlg, FailureDlg.h CFailureDlg, font.h COleFont, Help.h
CHelpTextFile, LoadDataDlg.h CLoadDataDlg, MainFrm.h CMainFrame, ManualSgDlg.h CManualSgDlg,
MdlData.h CMdlData (+ MDL_*), MenteDlg.h CMaintenanceDlg, Message.h CMsgFile, MiconVer.h
CMdlSelMai, ModelSelDb.h CModelDb, ModelSelDisp.h CModelDisplayTable, ModelSelDlg.h
CModelSelDlg, MpuDlg.h CMpuDlg, msflexgrid.h CMSFlexGrid, PassKey.h CServiceKey, PasswordDlg.h
CPasswordDlg, picture.h CPicture, ProcSelDlg.h CProcSelDlg, ProcStepDlg.h CStepDlg (+ PRC_REC),
QdSg.h (free), Release.h CReleaseFile, rowcursor.h CRowCursor, SaveDataDlg.h CSaveDataDlg,
Service.h CGlobals (+ program globals), SgCtrl.h CSgCtrl, SgMode.h CSgModeGuard, StdData.h
CStdData (+ STD_*), UmtInitDlg.h CUmtInitDlg, VgVtg.h (free), ViewerDlg.h CViewerDlg, WINDAS.h
CWINDASApp, WINDASDoc.h CWINDASDoc, WINDASView.h CWINDASView.

## 6. Re-check after applying

```
powershell -File matching\tools\build_all.ps1 -Link
```

Done means:
- every TU compiles;
- the trial link shows **0 LNK2005**;
- the only unresolved symbols are the 25 DLL imports and `_hasp`, which resolve once the stub
  import libs (`stubs/*.def`) and a hasp stub are added to the link line.

After that, re-run `pilot_compare.py` on ProcStepDlg, SgMode, QdSg, MainFrm and WINDASView
(the TUs whose headers change most) to confirm that shapes did not drop. Header changes should
move only the call forms named in 2.1.

## 7. Integration applied (2026-12-17)

Section 5 is applied. `build_all.ps1 -Link` now compiles **53 / 53 TUs** and links them into one
32-bit `src\obj\all\windas_trial.exe` (MSVC 14.44 + MFC14): link exit code 0, **0 LNK2005, 0
unresolved, 0 linker warnings**. This is a structural check only: the exe is never run.

### Headers

- **Deleted:** `UiShared.h`, `UiFrameDlgs.h`, `SgPrcShared.h`, and every stand-in in ProcStepDlg.h
  (CDcnvPointDlg, CMdlData, CStdData/STD_*, CGlobals, CMsgFile, CFailureDlg, CFactPresetDlg,
  CFactPresetSimpleDlg, CManualSgDlg), ProcSelDlg.h (CStepDlg) and Service.h (CWINDASDoc).
  Each class now has exactly one declaration, in its own header (the section 5 header map).
- **Kept layouts:** MdlData.h (`MDL_DATA`, `MDL_TIMING` with `char` flags) and StdData.h (`STD_DATA`,
  `STD_BLOCK`, `STD_SEQ`). Renames forced by this: SgMode.cpp `spA/spB/spC` -> `nSpA/nSpB/nSpC`;
  ProcStepDlg.cpp `g_stdBlock->blocks[` -> `block[`. 2.1 row 2 (char vs BYTE): no SG TU reads the
  sync/flag bytes (only MdlData.h's SelectTiming does), so there was nothing to re-check.
- **Real headers vs. the stand-in sizes** (step 4): the last annotated member of every real header
  ends at the stand-in's VC6 size (0x160, 0x7e0, 0x320, 0xa5c, 0x1b0, 0xa0, 0x130, 0xc64). The
  target frame of CWINDASView::OnKeyF5FactPreset (`sub esp,0xc68` = 0xc64 + 4) confirms 0xc64.
- `CFactPresetDlg+0x60` is `m_nMode` everywhere (MainFrm.cpp's `dlg.m_bFromProc = 0` changed).
- CMsgFile (row 6): ProcStepDlg.cpp calls `msgFile.LoadMsg(nTable, nIdx, &strMsg)`; the virtual
  `~CMsgFile` and `LoadMsg` resolve against Message.obj.
- VC6 ClassWizard `//{{AFX_INCLUDES()` blocks (`#include "msflexgrid.h"`) added to DcnvPointDlg.h
  and ManualSgDlg.h, the two dialog headers with an embedded FlexGrid that did not include it.
- WINDASDoc.h: forward declarations of CEcsMonitor/CMdlData/CChsData/CStdData; it declares `g_pDoc`.
  ProcStepDlg.h forward-declares CDcnvPointDlg (pointer member only); ProcStepDlg.cpp includes the
  real headers. Each .cpp that used UiShared.h includes `resource.h`, `Service.h` and, where used,
  `SgCtrl.h`, `SaveDataDlg.h`, `ProcStepDlg.h` directly.
- Duplicate `extern` lines were removed from every non-owner header (e.g. the brushes from 7 headers).

### Globals: one definition each, owner TU per sections 3-4 (reverse address order in .bss)

| global(s) | owner now | was |
|---|---|---|
| group B 0x46056c-0x4605d4 (brushes, hasp checks, g_nProcMode, g_bProcOpen, g_bShiftDown, g_focusState, g_nSliderPos, g_nRegMin/Max, g_nStep, g_nNewValue, g_curItem, g_nPresetSel, g_nCurTiming, g_bModified) | Service.cpp, after the CStrings. UNSURE (alternative SaveDataDlg.cpp) | nowhere; hasp checks in WINDASDoc/MainFrm/WINDASView.cpp |
| group A 0x460548-0x460558 (g_bDataListShown, g_nGroupCount, g_nUserModes, g_nDataRegCount, g_nDataBlockCount) | SaveDataDlg.cpp, after its CStrings. Likely | DownloadTimingDlg.cpp (2) / nowhere |
| group C g_nSgIreLevel/Box 0x4606b0/2, g_qdArea 0x4606a8 (double), g_qdLevel 0x4606a0 (float, data_map type) | SgCtrl.cpp, last. Likely. SgCtrl's .bss reordered to descending | nowhere / QdSg.cpp |
| group D `g_nGridCols = 3; g_nGridRows = 3;` | ProcStepDlg.cpp (.data, ascending). UNSURE | nowhere |
| group E g_savedTimingName[16] 0x45f8f8 | ControlSgDlg.cpp after g_pSgPattern. UNSURE: ConfigDlg's "" literals (0x45f8f0/4) close ConfigDlg's block, which favours ControlSgDlg | nowhere |
| QdSg's own .bss 0x460534-0x460547 | QdSg.cpp, reordered to descending | ascending |

Aliases merged (3.2): `g_bDataListShown` (was g_bDownloadListShown), `g_factPresetMarks` (was
g_regNameStrings in Service.cpp; its only user's name), `g_bManualSgInfo` (was g_nManualSgIre),
`g_nRegMin/g_nRegMax/g_nStep` (were g_nSliderMin/g_nSliderMax/g_nKeyDelta in ProcStepDlg.cpp).
Types (3.1): `g_mdlBlock` MDL_DATA*, `g_stdBlock` STD_DATA*, `g_nDcnv4f4` CStepDlg* (OnClickGrid only
calls CWnd::SendMessage, so DcnvPointDlg.cpp includes ProcStepDlg.h; same code as CWnd*).
Not reordered: TUs whose .bss order already matched, and FactPresetDlg.cpp's `= NULL` .data block
(ascending, unlike MenteDlg's): left as written. UNSURE until VC6: the reverse-order rule itself.

### Link inputs (build_all.ps1 -Link)

- Stub-DLL import libraries: `tools/make_stub_defs.py` derives `src\obj\all\lib\{transdll,qdmgen32,
  vtg32}.def` from `stubs\*.def` (not modified) with the decorated stdcall names the objects use
  (`VG_Open@0 @101 NONAME`, ...), then `lib /DEF /MACHINE:X86`. All three import by ordinal.
  Known difference: the original imports VTG32.DLL by name; lib.exe cannot give a decorated
  stdcall symbol an undecorated import name from a .def, and the stub vtg32.def has the real
  ordinals, so ordinals are used.
- `src\stub_hasp.c`: **NOT original**, a 9-argument `hasp()` that zeroes its four results, only so
  that `_hasp` resolves. Not a TU: no tags, built only by the -Link step, skipped by
  shape_snapshot.py and every pilot script.
- Resources: `rc /I src\ui` on `src\ui\windas.rc` (read only) -> `windas.res`.
- pilot_build_sgprc.ps1 now adds `/I src\ui` (for resource.h), as the ui/misc/dlgdata/preset scripts do.

### Shape check (all 7 pilot_build*.ps1 scripts, then pilot_compare on every TU)

New helpers: `tools/pilot_build_every.ps1` (runs all pilot scripts into one folder) and
`tools/shape_snapshot.py` (per-function snapshot + `--diff`). 796 compared functions: mean shape
93.50 -> 93.50, median 96.5 -> 96.5, 351 at 100% before and after. **793 unchanged, 0 up, 3 down**,
all CV (MFC version), not source:

| function | shape | cause |
|---|---|---|
| CMainFrame::OnContSg 0x41d13d | 97.3 -> 96.7 | the frame is now sized by the real dialog classes. MFC14's CWnd is larger than MFC 4.2's, so the frame passes 4 KB and MSVC14 emits `mov eax,N; call __chkstk` instead of `sub esp,N`. The stand-ins were padded to the VC6 sizes, which hid this. Under VC6 the real headers give the target sizes |
| CWINDASView::OnKeyF5FactPreset 0x446525 | 95.8 -> 93.9 | same (target `sub esp,0xc68`) |
| CWINDASView::OnKeyF6ContSg 0x44658d | 95.7 -> 94.6 | same |

Unchanged non-results: Codec has no pilot script (no obj), rowcursor has no tagged function, and the
4 `BEGIN_MESSAGE_MAP` rows are tag-parser artefacts. Compiler warnings (MSVC14): C4244/C4267
conversions (incl. MdlData.h SelectTiming, as before), C4477 (sscanf %d into a short), C4700 (two
uninitialised locals in DownloadTimingDlg/FailureDlg bodies) and C4060 (an empty switch in
MainFrm); all point into function bodies or MdlData.h, none into a declaration this pass changed.

### Left open

- VC6 still has to confirm the reverse .bss order and the UNSURE owners (group B vs SaveDataDlg,
  group D, group E).
- Header file names remain tu_map guesses.
