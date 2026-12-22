# Translation units and link order (Track A, part 1)

Source: `original/windas/windas.exe.bak` only. Regenerate everything with
`python -I matching/tools/tu_map.py` (writes `tu_map.csv` and prints the cross-checks) and
`python -I matching/tools/flags_check.py` (per-TU codegen statistics).
Helpers: `matching/tools/tu_common.py` (PE + function loader), `matching/tools/disasm.py <va> [n]`,
`matching/tools/tu_features.py` (per-function features as JSON).

## Result in one paragraph

`.text` 0x401000-0x44674a is **52 user C++ objects with code**, linked in **case-insensitive alphabetical
file order** (the usual VC6 `.dsp` order). Every boundary is *sure*. Five independent signals agree
with no exceptions. Then come the HASP library objects (0x44674b-0x4494ab, built with an older compiler),
the import thunks and static CRT/MFC objects (0x4494ac-0x44a07f), and `.text$x`, which holds the EH funclets
and handler stubs in the same TU order (0x44a080-0x44e5b0). With the two user objects that have no code
(`StdAfx.cpp` and, very likely, ClassWizard's empty `rowcursor.cpp`), that makes **54 objects**, which matches
the Rich header's `Utc12_CPP build 8966 x54`. Most proposed **file names** are guesses. The alphabetical order
limits them, but string evidence fixes only a few, such as `EcsFormat.cpp`.

## How the boundaries were found

1. **No /Gy, so each object's code sits in one `.text` section.** Functions inside an object are packed back to
   back with no padding (e.g. 0x404950, 0x40497b, 0x40499f). Each object's `.text` starts 16-byte aligned, and
   the linker fills the gap with `0xCC`.
2. **COMDAT tails.** Inline functions that /Od does not inline (CString `operator LPCTSTR` 0x404940,
   `operator==` 0x406de0, `CObject::operator delete` 0x406d40, inline control ctors such as 0x406e80 or
   `CProgressCtrl::SetPos` 0x40b840) and compiler-generated ones (scalar deleting dtors such as 0x404910,
   implicit dtors such as 0x409dc0) are COMDATs. Each one is 16-aligned and 0xCC-padded, and it follows the
   body of the *first* object that used it. Each TU therefore looks like `[aligned body][aligned COMDAT, COMDAT, ...]`.
   The `kind` column of `tu_map.csv` marks these as `comdat` (heuristic: the trailing run of aligned, padded
   functions). There are 160 of them.
3. **Static initializers come at the top of the file.** VC6 emits `$E1` (15 bytes: `call $E2; call $E3`),
   `$E2` (construct), `$E3` (`push $E4; call atexit`), and `$E4` (destroy) where the global is defined. The
   `.CRT$XCU` table at 0x459004..0x45905c lists them in link order. Every entry falls at or right after a TU
   start (ConfigDlg x4, EcsFormat, FactPresetDlg, ManualSgDlg x2, Message, ModelSelDlg x2, ProcSelDlg,
   ProcStepDlg x3, SaveDataDlg, Service x5, WINDAS). The first entry, 0x44a061, is appmodul's
   `AfxInitialize` thunk.
4. **String literals.** VC6 without /GF puts literals in `.data`, per object, in source order. The `.data`
   string ranges of consecutive TUs never overlap. Every TU's range starts after the previous TU's range ends.
5. **Vtables / message maps / CRuntimeClass in `.rdata`** also climb with TU index (rdata_max column below).
   The 4 "slot 54" entries that docs/map.md could not explain are really the first word of the *next* TU's
   `AFX_MSGMAP`, i.e. `_GetBaseMessageMap` of the next class (e.g. 0x443d30 = `CWINDASApp::_GetBaseMessageMap`,
   which `CWINDASApp::messageMap` 0x452258 points to). That is more proof that `.rdata` follows TU order.
6. **EH tables.** `.text$x` holds 306 `__ehhandler$` stubs (`mov eax, FuncInfo; jmp __CxxFrameHandler`).
   Their owner functions run in strictly non-decreasing TU order (0 violations), and each TU's `.text$x`
   block is padded to 16 bytes. Every TU change in `.text$x` falls on a 16-byte boundary with 0xCC fill, and
   no unexplained padding appears *inside* a TU. This is what exposed the hidden boundary at 0x404330: the
   AstroSg body ends exactly on a 16-byte boundary after its jump table, so `.text` shows no 0xCC there.
7. **Class shape.** Each small non-dialog class TU starts with `ctor` (sets vtable), `dtor` 0x17 bytes later,
   then methods, then its `??_G` COMDAT (e.g. 0x404330/0x404347 ... 0x404910).
8. **Import-thunk order (supporting only).** MFC42 thunks are emitted in symbol-resolution order: 134 of the
   137 thunks that app code calls are in non-decreasing first-caller-TU order. The rest were pulled in
   first by vtable/msgmap references.
9. **Alphabetical file order.** The known names fall in case-insensitive order: ChsData, ConfigDlg,
   ControlSgDlg, ContSgPatternDlg, DcnvPointDlg, DownloadTimingDlg, EcsFormat, EtiDlg, ExpertDlg, FactPresetDlg,
   FailureDlg, font, LoadDataDlg, MainFrm, ManualSgDlg, MdlData, ModelSelDlg, MpuDlg, msflexgrid, PasswordDlg,
   picture, ProcSelDlg, SaveDataDlg, StdData, UmtInitDlg, ViewerDlg, WINDAS, WINDASDoc, WINDASView. The
   lower-case ClassWizard files fall in place, so the sort is case-insensitive. Each unknown name below is
   therefore pinned between its neighbours.

No THIS_FILE / `__FILE__` strings exist (NDEBUG build). The only file-name string is
"shortPacetGet in EcsFormat.cpp" (0x459aca), used by 0x40e673.

## TU list in link order

conf = confidence of the *boundary* / of the *file name*. "n" = functions in `tu_map.csv` assigned to the TU
(body + COMDAT + catch funclets, without `.text$x` funclets). rdata_max = highest `.rdata` address the TU
references, usually its own vtable.

| # | .text range | bytes | n | proposed file | classes / contents | evidence | conf |
|---|---|---|---|---|---|---|---|
| 1 | `401000-40432f` | 13104 | 17 | AstroSg.cpp | free functions: Astro Design VG signal-generator driver (calls TRANSDLL `VG_*`) | strings "ASTRO SG ... ERROR" 0x459070-0x459424; EH block 1; body ends on a 16-byte boundary after a jump table (no 0xCC) | sure / guess |
| 2 | `404330-40494f` | 1568 | 13 | Chassis.cpp | mdlsel.cya reader class (vt 0x44f6b8; ctor 0x404330, dtor 0x404347) + COMDATs `??_G` 0x404910, CString `operator LPCTSTR` 0x404940 | strings "CHASSIS File ..."; separate `.text$x` block | sure / guess |
| 3 | `404950-4050bf` | 1904 | 10 | ChsData.cpp | `CChsData` (vt 0x44f6bc) | ctor at aligned start | sure / likely |
| 4 | `4050c0-4052df` | 544 | 5 | Codec.cpp | `CNibbleCodec` (vt 0x44f6c0; name invented), NibbleSwapEncode/Decode | no strings, no EH; 0xCC on both sides | sure / guess |
| 5 | `4052e0-40552f` | 592 | 8 | Comm.cpp | `CSerialPort` (vt 0x44f6c4) | | sure / guess |
| 6 | `405530-405b3f` | 1552 | 12 | ComType.cpp | mdlsel.cmm reader (vt 0x44f6c8) | "COMTYPE File ..." | sure / guess |
| 7 | `405b40-406f5f` | 5152 | 48 | ConfigDlg.cpp | `CConfigDlg` + 4 static CString tables (SG names, COM ports, ISA nos.) | XCU 0x459008-14; 19 COMDATs (control ctors, CString inlines) | sure / likely |
| 8 | `406f60-4087bf` | 6240 | 46 | ControlSgDlg.cpp | `CControlSgDlg` | | sure / likely |
| 9 | `4087c0-40a01f` | 6240 | 37 | ContSgPatternDlg.cpp | `CContSgPatternDlg`; implicit dtor COMDAT 0x409dc0 | | sure / likely |
| 10 | `40a020-40a62f` | 1552 | 12 | Customer.cpp | mdlsel.cus reader (vt 0x450258) | "CUSTOMER File ..." | sure / guess |
| 11 | `40a630-40ae7f` | 2128 | 19 | DcnvPointDlg.cpp | `CDcnvPointDlg` | | sure / likely |
| 12 | `40ae80-40b86f` | 2544 | 16 | DownloadTimingDlg.cpp | `CDownloadTimingDlg`; COMDAT `CProgressCtrl` ctor/SetPos | | sure / likely |
| 13 | `40b870-40be9f` | 1584 | 11 | Ecs.cpp | `CEcsMonitor` (vt 0x450698) | must sort before #14 and EcsFormat.cpp | sure / guess |
| 14 | `40bea0-40d92f` | 6800 | 39 | EcsDevice.cpp | `CEcsBus` (vt 0x45069c) register cache | | sure / guess |
| 15 | `40d930-40eb0f` | 4576 | 29 | EcsFormat.cpp | `CEcsPort` (vt 0x4506a0), EcsCheckReply1/2, log/type globals; static CFile at 0x45f920 | **string "shortPacetGet in EcsFormat.cpp"**; XCU 0x459018 | sure / **sure** |
| 16 | `40eb10-40ec7f` | 368 | 7 | EtiDlg.cpp | `CEtiDlg` | | sure / likely |
| 17 | `40ec80-410b5f` | 7904 | 31 | ExpertDlg.cpp | `CExpertDlg` | | sure / likely |
| 18 | `410b60-41573f` | 19424 | 48 | FactPresetDlg.cpp | `CFactPresetDlg`; static CFont; GDI COMDATs (CGdiObject/CFont/CBrush/CPen inline ctors/dtors) | XCU 0x45901c | sure / likely |
| 19 | `415740-4186bf` | 12160 | 19 | FactPresetDlg2.cpp | `CFactPresetSimpleDlg` | name must sort between FactPresetDlg and FailureDlg | sure / guess |
| 20 | `4186c0-41906f` | 2480 | 13 | FailureDlg.cpp | `CFailureDlg` | | sure / likely |
| 21 | `419070-4192ef` | 640 | 16 | font.cpp | `COleFont`: ClassWizard MSFlexGrid wrapper, 8 Get/Set pairs via Get/SetProperty | no strings, no callers (dead wrapper code) | sure / likely |
| 22 | `4192f0-41996f` | 1664 | 12 | Help.cpp | dashlp.txt / catshlp.txt reader (vt 0x451060); CStdioFile COMDATs | | sure / guess |
| 23 | `419970-41caff` | 12688 | 20 | LoadDataDlg.cpp | `CLoadDataDlg` | | sure / likely |
| 24 | `41cb00-41dbbf` | 4288 | 39 | MainFrm.cpp | `CMainFrame` (CreateObject first = IMPLEMENT_DYNCREATE) | CRuntimeClass "CMainFrame" | sure / sure |
| 25 | `41dbc0-41ea6f` | 3760 | 14 | ManualSgDlg.cpp | `CManualSgDlg` + 2 static CString tables | XCU 0x459020/24 | sure / likely |
| 26 | `41ea70-42050f` | 6816 | 10 | MdlData.cpp | `CMdlData` | | sure / likely |
| 27 | `420510-4215af` | 4256 | 13 | MenteDlg.cpp | `CMaintenanceDlg` | sorts *after* MdlData and before #28/#29, so the file is not "Maintenance*"; "Mente" (Japanese-English for maintenance) fits | sure / guess |
| 28 | `4215b0-42234f` | 3488 | 17 | Message.cpp | windas_*.msg table class (vt 0x451798) + static CString table | XCU 0x459028 | sure / guess |
| 29 | `422350-42295f` | 1552 | 12 | MiconVer.cpp | mdlsel.mai reader (vt 0x45179c) | "MiconVer File ..."; 0x422340 is a COMDAT of #28 | sure / guess |
| 30 | `422960-42472f` | 7632 | 29 | ModelSelDlg.cpp | `CModelSelDlg` + static model-name table and display-table object | XCU 0x45902c/30 | sure / likely |
| 31 | `424730-42589f` | 4464 | 6 | ModelSelDb.cpp | model database (mdlsel.sel/.ins) class (vt 0x451938) | | sure / guess |
| 32 | `4258a0-425f6f` | 1744 | 5 | ModelSelDisp.cpp | `CModelDisplayTable` (vt 0x45193c) | | sure / guess |
| 33 | `425f70-42824f` | 8928 | 16 | MpuDlg.cpp | `CMpuDlg` | | sure / likely |
| 34 | `428250-42a13f` | 7920 | 171 | msflexgrid.cpp | `CMSFlexGrid` ClassWizard wrapper (CreateObject + ~165 InvokeHelper methods) | | sure / likely |
| 35 | `42a140-42a4df` | 928 | 6 | PassKey.cpp | `CServiceKey` (vt 0x451a98), FindServiceKeyFile (srvkey.key) | name must sort between msflexgrid and PasswordDlg | sure / guess |
| 36 | `42a4e0-42a6df` | 512 | 9 | PasswordDlg.cpp | `CPasswordDlg` | | sure / likely |
| 37 | `42a6e0-42a7af` | 208 | 6 | picture.cpp | `CPicture` wrapper (6 accessors, no callers) | | sure / likely |
| 38 | `42a7b0-42d30f` | 11104 | 15 | ProcSelDlg.cpp | `CProcSelDlg` + one static GDI object (COMDAT ctor 0x4153c0, probably CFont) | XCU 0x459034 | sure / likely |
| 39 | `42d310-43892f` | 46624 | 68 | ProcStepDlg.cpp | `CStepDlg` (procedure runner) + static GDI objects (5 + 1) and a CString label table | XCU 0x459038-40; name must sort after ProcSelDlg and before #40, so it is not "StepDlg" | sure / guess |
| 40 | `438930-439d4f` | 5152 | 13 | QdSg.cpp | free functions: Quantum Data 801 driver (`IMGL`, `FMTL`, `HRAT` ... commands) | | sure / guess |
| 41 | `439d50-43ab7f` | 3632 | 13 | Release.cpp | windas.rls / serv.exp reader (vt 0x451eb4) | docs/map.md gives CGlobals' vtable as 0x451eb4; it is 0x451ff8 (#43) | sure / guess |
| - | (no code) | 0 | 0 | rowcursor.cpp | ClassWizard `CRowCursor` stub (empty .cpp) | inferred: MSFlexGrid wrapper set = msflexgrid/font/picture/rowcursor | likely |
| 42 | `43ab80-43d7bf` | 11328 | 21 | SaveDataDlg.cpp | `CSaveDataDlg` + static CString | XCU 0x459044 | sure / likely |
| 43 | `43d7c0-43eb3f` | 4992 | 49 | Service.cpp | `CGlobals` (vt 0x451ff8), Monitor* service helpers, registry PREV_* | XCU 0x459048-58 | sure / guess |
| 44 | `43eb40-43f66f` | 2864 | 19 | SgCtrl.cpp | `CSgCtrl` (vt 0x451ffc) | | sure / guess |
| 45 | `43f670-43f9ef` | 896 | 6 | SgMode.cpp | `CSgModeGuard` (vt 0x45200c), MdlEnterSgMode/MdlExitSgMode | | sure / guess |
| - | (no code) | 0 | 0 | StdAfx.cpp | PCH object (/Yc) | always present in an AppWizard project | sure |
| 46 | `43f9f0-43febf` | 1232 | 13 | StdData.cpp | `CStdData` | | sure / likely |
| 47 | `43fec0-44047f` | 1472 | 6 | UmtInitDlg.cpp | `CUmtInitDlg` | | sure / likely |
| 48 | `440480-44205f` | 7136 | 4 | VgVtg.cpp | free functions: VTG card pattern driver (SG\\*.vtp/.vtc/.vtt) | name must sort between UmtInitDlg and ViewerDlg (so not "Vtg*" unless the sort were case-sensitive, and it is not) | sure / guess |
| 49 | `442060-443d2f` | 7376 | 14 | ViewerDlg.cpp | `CViewerDlg` | | sure / likely |
| 50 | `443d30-444c6f` | 3904 | 23 | WINDAS.cpp | `CWINDASApp` (+ theApp), `CAboutDlg` | XCU 0x45905c; AppWizard layout (msgmap, ctor, InitInstance, CAboutDlg) | sure / sure |
| 51 | `444c70-445b8f` | 3872 | 16 | WINDASDoc.cpp | `CWINDASDoc` | CRuntimeClass "CWINDASDoc" | sure / sure |
| 52 | `445b90-44674a` | 3003 | 33 | WINDASView.cpp | `CWINDASView` | CRuntimeClass "CWINDASView" | sure / sure |

### Non-user objects after the user TUs

| range | contents | evidence |
|---|---|---|
| `44674b-4494ab` | Aladdin HASP API library (`hasp()` entry 0x44674b, MD5-style init 0x4467a4, dispatcher 0x448b99 ...) | starts unaligned right after a COMDAT (section alignment 1). Codegen is not VC6: hand asm (`pusha`-style push of all registers) and C with `push ebx/esi/edi` always saved plus a `leave` epilogue (old-MSVC /Od style). This explains part of the Rich header's 21 objects with no comp.id. |
| `4494ac-449c73` | import thunks (`jmp [IAT]`): TRANSDLL `VG_*`, QDMGEN32 `port_*`, MFC42 by ordinal, MSVCRT | first-use order (see above) |
| `449c74` | msvcrt.lib atonexit.obj (`_onexit`/`atexit`) | |
| `449cb2` | `eh vector constructor iterator` + unwind helper (ehvecctr) | used by `$E2` of global CString arrays |
| `449db0` | `_chkstk` (MASM: Rich `Masm613`) | 3 callers with frames > 4 KB |
| `449ddf` | second eh vector iterator (ehvccctr) | |
| `449e6e` | crtexe.obj `WinMainCRTStartup` (entry), `_initterm` on 0x459000..0x459060 and 0x459064..68 | |
| `449ff0-44a005` | `_setdefaultprecision` (`_controlfp(0x10000,0x30000)`), `_matherr`/dummy stubs | |
| `44a020-44a077` | mfcs42.lib appmodul.obj: `_WinMain@16` -> AfxWinMain, `AfxInitialize(FALSE, 0x600)` + its XCL init 0x44a061 | |
| `44a080-44e5b0` | `.text$x`: unwind funclets and `__ehhandler$` stubs for TUs 1-52 in link order (assigned per TU in `tu_map.csv`, kind `eh_funclet`) | |

Catch blocks (`Catch_*`, 17) are emitted inline in `.text` after their function (kind `catch_funclet`).
Switch jump tables are also inline, after the function that uses them (the non-0xCC "gaps" in `.text`).

## The count: 54

The Rich header (via `pefile.parse_rich_header`) reads:

| comp.id (prodid, build) | count | interpretation |
|---|---|---|
| 0x0b Utc12_CPP, **8966** | **54** | **user C++ objects**: 52 with code + StdAfx.obj + rowcursor.obj |
| 0x0a Utc12_C 8047 / 0x0b Utc12_CPP 8047 / 0x0e Masm613 7299 / 0x0c AliasObj60 7291 | 11 / 3 / 2 / 1 | msvcrt.lib static startup objects (crtexe, atonexit, chkstk, fp10, ehvec*, ...) |
| 0x0b Utc12_CPP 8569 / 0x04 8569 | 3 / 2 | mfcs42.lib (appmodul.obj ...) |
| 0x04 8047 / 0x04 8168 / 0x13 8034 / 0x01 Import0 | 2 / 5 / 6 / 401 | import-library members (import descriptors, thunks). UNSURE of the per-lib split |
| 0x00 (no id) | 21 | objects without a comp.id: the HASP library (older compiler/MASM) and old-style import members. UNSURE of the split |
| 0x06 Cvtres 1735 | 1 | the .res object |

UNSURE: the 54th object. `StdAfx.obj` is certain. `rowcursor.obj` is inferred: VC6's "Insert ActiveX
Control -> Microsoft FlexGrid" generates msflexgrid/font/picture/rowcursor .cpp/.h, three of those are
present, and rowcursor.cpp has no member functions. The other way to reach 54 is a project .cpp that
compiles to no code (a data-only or `#if 0` file), or a TU split that left no trace. The EH-padding check
rules out a split between any two functions that have EH frames. A split could still hide only in a stretch
with no EH frames, no 0xCC padding, no class ctor and no static initializer. If a byte-matching build
comes out one object short or long, look at these first: AstroSg (#1, 13 KB of free functions),
QdSg (#40), VgVtg (#48), Service (#43).

## Notes for the rebuild

- Link order = the order of the table above (alphabetical .dsp order). Put the HASP lib after the objects,
  then the default libs (mfc42.lib, mfcs42.lib, msvcrt.lib ...).
- COMDAT placement follows "first user in link order", so splitting or reordering files moves COMDATs (e.g.
  CString `operator LPCTSTR` must stay in Chassis.cpp's object, the first CString user).
- Each object's `.data` holds its literals in source order. Literals are not pooled: the same text appears
  many times (e.g. "ASTRO SG  ERROR" at 0x45914c, 0x45915c, ...).
