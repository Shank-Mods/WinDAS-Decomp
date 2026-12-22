# Session 5 consolidation: names and reference docs

This pass collected names and facts that agents had left in their own notes and put them into the shared
files: NAMES.md (via tools/resolve_names.py), docs/map.md, docs/protocol.md, tools/rsrc_dump.py and
docs/dump_rsrc.txt. Ground truth for every decision: windas.exe.bak (raw bytes / decomp/raw) and the
matching/ facts, which were generated from the exe.

## Result

| | before | after |
|---|---:|---:|
| NAMES.md rows with an address | 967 | 1284 (+317) |
| ghidra/names.tsv entries (`python -I tools/resolve_names.py`) | 894 | **1212** |
| CONFLICT rows left | 0 | 0 |
| Addresses with more than one row | 0 | 0 (the script now reports any as `CONFLICT:`) |
| Rows renamed or corrected by RESOLVE in this pass | - | 59 (57 + 2 later; the script is idempotent: a 2nd run changes 0 rows) |

72 NAMES.md rows still have names that are not plain identifiers (``X::`scalar deleting destructor'``,
`g_sgNames[15]`, "call site" rows), so the script leaves them out of names.tsv. That was true before too.

## Method

1. Extracted every (address, name) pair from docs/rebuild_*.md (all 9; table rows, `` `Name` 0x... `` and
   `0x... Name` prose), matching/tu_map.md, matching/data_map.md (+ data_map.csv, which it describes),
   matching/prototypes.csv (name + class column), matching/vtables_ordered.md, matching/msgmaps_ordered.md and
   all 1231 `// Original: 0x... Name` tags under src/ (scratch script, not kept).
2. Compared base names (parameters stripped) with NAMES.md: 188 addresses missing, 181 with a different name.
   Most differences are rebuild-side names for the same thing (e.g. `CProcedureRunner::LoadPrc` for
   0x42f074), FUN_ placeholders in prototypes.csv, or table-parsing noise. The rest are decided below.
3. Missing names went into the new NAMES.md section "Session 5 consolidation" (317 rows). Disagreements went
   into `RESOLVE` in tools/resolve_names.py, which now also overrides non-CONFLICT rows (keeps the evidence,
   prefixes "Session 5 consolidation: was `old`.") and `EVIDENCE_FIX` for wrong evidence text.

## Decisions (all recorded in RESOLVE)

### ECS classes: Ecs.cpp = CEcsMonitor, EcsDevice.cpp = CEcsBus

Evidence: matching/tu_map.md proves the object boundaries (sure): TU 13 `0x40b870-0x40be9f` holds the
CEcsMonitor ctors/dtor (vtable 0x450698) and TU 14 `0x40bea0-0x40d92f` holds CEcsBus (vtable 0x45069c).
Without /Gy, a class's member bodies sit in the object of the .cpp that defines them.

| Address | Was | Now | Other proposals | Notes |
|---|---|---|---|---|
| 0x40b895 | "ctor of a class derived from CEcsDevice" | `CEcsMonitor::CEcsMonitor()` likely | rebuild_ecs same | stores 0x450698 |
| 0x40b8d0 | `CEcsBus::ReadReg` | `CEcsMonitor::ReadReg` likely | rebuild_ecs/map.md: CEcsBus (ReadItem) | body in TU 13. UNSURE: a .cpp may define another class's members, but nothing else in this program does |
| 0x40ba83 | `CEcsBus::WriteReg` | `CEcsMonitor::WriteReg` likely | same | same |
| 0x40bc39 | `CEcsDevice::ReadRegDirectH` (?) | `CEcsMonitor::ReadRegDirectH` likely | rebuild_ecs: CEcsBus | same |
| 0x40bdf1 | `CEcsDevice::LoadFile` thunk | `CEcsMonitor::LoadFile` likely | rebuild_ecs same | |
| 0x40bfae | `CEcsDevice::CEcsDevice()` | `CEcsBus::CEcsBus()` likely | rebuild_ecs same | stores 0x45069c |
| 0x40cd89, 0x40ce02, 0x40cecc, 0x40cfa9, 0x40cfd6, 0x40d017, 0x40d098, 0x40d29c, 0x40d4f9 | `CEcsDevice::X` | `CEcsBus::X` (same method names and confidences) | rebuild_ecs same | "CEcsDevice" never had a vtable of its own |

Consequence for the rebuild (not changed here; src/ belongs to other agents): src/core/ecs keeps
ReadReg/WriteReg in CEcsBus. Behaviour is the same (CEcsMonitor derives from CEcsBus), but a byte-matching
build needs them in CEcsMonitor's .cpp.

### Data classes: one naming scheme

CMdlData, CChsData and CStdData are clearly one template (ctor, dtor, GetData, Clear, Load(path),
Read(CFile*), Save(path), Write(CFile*)). NAMES.md had three different spellings and rebuild_data proposed
a fourth (LoadFile/SaveFile for the CFile* pair, which clashes with `CEcsBus::LoadFile(path)`). Chosen:
**Load/Save take a path, Read/Write take a CFile\*, Clear resets**.

| Address | Was | Now | rebuild_data proposal |
|---|---|---|---|
| 0x41ead0 | `CModel::Clear` | `CMdlData::Clear` sure | same |
| 0x41f5ae | `CModel::Load(CFile*)` | `CMdlData::Read(CFile*)` sure | `CMdlData::Load(CFileReader&)` |
| 0x41fbb8 | `CMdlData::Save` (session 4 RESOLVE) | `CMdlData::Write` sure | `Save(CFileWriter&)` |
| 0x41fb06 | `CMdlData::SaveFile(path)` | `CMdlData::Save` likely | `SaveFile(path)` |
| 0x420190 | `CModel::SelectTiming` | `CMdlData::SelectTiming` likely | - (in MdlData.cpp, TU 26) |
| 0x4049b0 | `CChsData::SetDefaults` (guess) | `CChsData::Clear` likely | `Clear` |
| 0x43fabf | `CStdData::SaveFile(path)` | `CStdData::Save` likely | `Save` |
| 0x43fd3e | `CStdData::SetDefaults` (guess) | `CStdData::Clear` likely | `Clear` |

Kept: `CChsData::Read/Write/Save/WaitSgSettle`, `CStdData::Read/Write/SetBlockCount/GetBlockCount/
GetBusName/SetBusName` (rebuild aliases LoadFile/SaveFile/WaitSg/SetCount/GetCount/GetBusFile/SetBusFile).

### SG control: CSgCtrl members

Evidence: all of 0x43eb6b..0x43f626 are in SgCtrl.cpp (TU 44, vtable 0x451ffc, stored by CSgCtrl's
ctor/dtor) and are `__thiscall` with ecx live-in (prototypes.csv; e.g. 0x43f626 "2/2 callers load ecx").
rebuild_sg independently made them CSgCtrl members.

| Address | Was | Now | rebuild_sg / rebuild_prc |
|---|---|---|---|
| 0x43ebbb / 0x43ebd0 / 0x43ebe5 | `SgSetInvert/SgSetColor/SgSetPattern` | `CSgCtrl::SetSgInvert/SetSgColor/SetSgPattern` likely | `CSgCtrl::SetSgInverse/SetSgColor/SetSgPattern` |
| 0x43ebfa / 0x43ec0a | `SgGetTiming/SgGetPatternState` | `CSgCtrl::GetSgTiming/GetSgPatternState` likely | same |
| 0x43ec1a / 0x43ef24 | `SgOpen/SgClose` | `CSgCtrl::SgOpen/SgClose` likely | same |
| 0x43efa8 | `SgApply` | `CSgCtrl::SgApply` likely | `SgOutput` (sg), `SgSend` (prc) |
| 0x43f198 | `SgReset` | `CSgCtrl::SgReset` likely | `SgInit` |
| 0x43f224 | `SgSetDefaultTiming` | `CSgCtrl::SgSetDefaultTiming` likely | same |
| 0x43f343 | `SgCheckTimingLimits` (guess) | `CSgCtrl::SgCheckTimingLimits` likely | `SgCheckTiming` |
| 0x43f626 | `SgSetDebug` (guess) | `CSgCtrl::SetSgLimitMsg` likely | `SgSetLimitMsg` |

0x43f626 sets 0x4606c0, whose only reader is SgCheckTimingLimits, where it gates the two "SG can't set this
Timing ... Convert" boxes (decomp/raw/0043f343). Its caller is the About box Deb button, but the flag's
effect is the limit messages, so the global is now `g_sgLimitMsg` (layouts/data_map: `g_sgDebug`, guess).
Method stems kept from NAMES.md (SgApply, SgReset, SetSgInvert ...) to match the existing
`CSgCtrl::SetSgName/SetSgPort/SetSgIsaNo` pattern and the many NAMES.md evidence texts that cite them.

### Procedure dialog: CStepDlg

The class with vtable 0x451db8 / msgmap 0x451cc0 / IDD 135 is `CStepDlg` (map.md, vtables_ordered.md);
`CPrcRunDlg` was a session-2 working name. All 16 remaining `CPrcRunDlg::` rows became `CStepDlg::`
(0x42dd67 dtor, 0x42f27d, 0x42fde8, 0x4302e2, 0x433b56, 0x433f40, 0x4342e8, 0x43456f, 0x434615, 0x434682,
0x434f0b, 0x435ddf, 0x436cc3, 0x437a15, 0x437ea5, 0x4383da), method names unchanged. Also:

| Address | Was | Now | Evidence |
|---|---|---|---|
| 0x42dd67 | `CPrcRunDlg::~CPrcRunDlg` guess | `CStepDlg::~CStepDlg` likely | second vtable-store site of 0x451db8 (map.md dtor column) |
| 0x433dde | `CStepDlg::HideMessageRows` | `CStepDlg::HideReadbackRows` sure | hides the +0xe8/+0x108 statics of rows n..4 (decomp/raw/00433dde), the same controls ShowReadback 0x4342e8 fills; rebuild_prc `HideReadbacksFrom` |
| 0x435348 | `CStepDlg::ResetJobRegs` guess | `CStepDlg::ResetSgCache` likely | 0x460360..0x460366 are the last-sent SG values compared in SgSetSignalPatternRgb 0x435381 (decomp/raw/00435381 lines 129-136); rebuild_prc `ResetSgCache`, rebuild_sg `SgResetLastValues` |
| 0x42d197 | `CPrcSelectDlg::OnOK` guess | `CProcSelDlg::OnOK` sure | vtable 0x451be8 slot 51 (vtables_ordered.md); src tag agrees |

Kept NAMES.md names where the rebuild uses synonyms: ApplySliderEdit (rebuild OnSliderEditEnter),
HandleTabKey (FocusNext), InitPrcButtonLabels (ButtonLabel), HideSliderRows/HideButtons (Hide*From),
OnInitDialog/LoadPrc (CProcedureRunner::*, CPrcFile::*), PrcWait (WaitCodeToMs), JobMath (JobMathEval),
`CMsgFile::GetMessage` 0x421da8 (rebuild `CMsgTable::LoadMsg`), SgLoadTimingFromModel 0x43e95b (rebuild
`SgCopyTiming`), `CMdlSelCya/Cmm/Cus/Mai::GetCount/Read` (rebuild free functions `CyaDb_*` etc.; the
originals are `__thiscall` in each reader class's object).

### Other corrections

| Address | Was | Now | Evidence |
|---|---|---|---|
| 0x46058e | `gUnrelatedStateFlag` likely | `g_bProcOpen` sure | rebuild_prc: CStepDlg ctor sets 1, dtor 0; CFactPresetDlg::OnInitDialog 0x411b39 skips MonitorEnterService and CFactPresetDlg::OnOK 0x413e63 / CFailureDlg::OnOK 0x418ebe skip MonitorExitService while it is set |
| 0x44445f | `CAboutDlg::OnOK` likely (row had a stray extra column) | `CAboutDlg::OnOK` sure | vtable 0x4523cc slot 51 (vtables_ordered.md); row repaired |
| 0x43d912 | evidence "vtable 0x451eb4" | evidence "vtable 0x451ff8" | the ctor stores 0x451ff8 (vtables_ordered.md "stored by 0x43d912"); 0x451eb4 is CReleaseFile's (stored by 0x439d50/0x439d67). Reported by rebuild_app and tu_map |
| 0x4244b8 | "model-select handler ..." (names.tsv carried `ECS_TYPE`, a word from that description) | `CModelSelDlg::OnDblClickGrid` sure | event-sink entry 0x4517e8: control 1102 DISPID_DBLCLICK (-601) -> 0x4244b8 (data_map.csv); also called on Enter by PreTranslateMessage 0x42460c. notes_models had this name, map.md said SelectModelRow, rebuild_data flagged the ECS_TYPE label |

Not adopted:
- AstroSg_*/QdSg_*/VtgSg_* names (NAMES.md session 5) vs rebuild_sg's Astro*/Qd*/Vtg* names. Both are
  verified; NAMES.md names the user-visible pattern from ExecStep-style switch cases and the Control SG radio
  labels (e.g. 0x401c5a AstroSg_PtnWhite), rebuild_sg names the VG call (AstroPtnCharacter7F). Kept NAMES.md
  (more useful when reading callers); the rebuild names are listed in docs/rebuild_sg.md.
- prototypes.csv class `CObject` for the inline control/GDI scalar deleting destructors (0x406ea0 ...): that
  is data_map's guessed owner of the shared vtable; NAMES.md's specific classes (CComboBox, CStatic ...) stay.
- Rebuild-only names for one original function (CSerialPort/Win32SerialTransport split of 0x4052f7/0x405388,
  CProcedureRunner, CPrcFile, CMsgTable, ModelDb_LoadAll ...): they describe the rebuild, not the original.

## Names added (NAMES.md section "Session 5 consolidation", 317 rows)

| Group | Rows | Source | Confidence |
|---|---:|---|---|
| CMSFlexGrid wrapper methods + `COleFont::COleFont` 0x42a120 | 152 | `// Original:` tags in src/ui/msflexgrid.cpp/.h (dispid order of the VC6 wrapper, e.g. 0x428372 GetFixedRows = InvokeHelper dispid 6) | likely |
| ExecStep case labels `CStepDlg::ExecStep_<Job>` (30), its jump table 0x433ada, PreTranslateMessage key table/index 0x437db7/0x437e1f | 33 | rebuild_prc function table; jump table bytes checked (0x433ada -> 0x4303eb, 0x430af5, 0x430bfc, 0x430c87 ...) | sure / likely. Code labels, not functions |
| vtables `X::vftable` (incl. CSgCtrl 0x451ffc, CMsgFile 0x451798), `X::messageMap`, `X::classX` | 77 | data_map.csv, vtables_ordered.md | sure (CPasswordDlg likely, CMsgFile guess) |
| Globals (layouts/globals.h names via data_map, plus g_sgTiming, g_sgLimits, g_pStepDlg, g_sgLimitMsg) | 52 | data_map.csv, rebuild_sg, rebuild_prc | as listed |
| `CModelSelDlg::DoDataExchange` 0x423018, `CGdiObject::CGdiObject` 0x4153e0, `CWnd::MoveWindow` 0x438860 | 3 | map.md slot table / Ghidra FID single matches (prototypes.csv) | sure |

Renamed while adding: data_map gives `g_modelDisplayTable` to both 0x45feec and 0x45fef0; 0x45fef0 became
`g_modelDisplayTableObj` (guess) to keep names unique.

## Doc fixes

- **tools/rsrc_dump.py**: ACCEL fVirt bits were swapped (FCONTROL is 0x08, FALT 0x10). Checked against the
  raw ACCEL 128 bytes of windas.exe.bak (e.g. `0b 00 43 00 22 e1` = VIRTKEY|NOINVERT|CONTROL 'C' ->
  ID_EDIT_COPY; `13 00 51 00 11 80` = ALT 'Q' -> 0x8011). docs/dump_rsrc.txt regenerated; only the
  accelerator lines changed. The table is the AppWizard Ctrl+C/N/O/P/S/V/X/Z set plus a dead **Alt+Q**
  (rebuild_ui.md reported the same).
- **docs/map.md**: accelerator table added to section 1, "Ctrl+Q" -> Alt+Q and "Alt+O" -> Ctrl+O in
  section 3 and the open questions; the "slot 54" paragraph replaced (54 slots in every CDialog subclass; the
  extra word is the next class's AFX_MSGMAP `_GetBaseMessageMap`: 0x411b1f CFactPresetDlg, 0x418a9e
  CFailureDlg, 0x42e3cd CStepDlg, 0x443d30 CWINDASApp); source-file column (tu_map.md) added to both class
  tables, 16 more non-MFC classes listed; CGlobals vtable 0x451ff8, CSgCtrl vtable 0x451ffc; section 7
  marked historical.
- **docs/protocol.md**: port details, reconfigure after every register call, timeout class 6, ECS type 0,
  type-1 0xFF bugs, NAK/error-box details, exact log format, a register-layer section (deferred writes, read
  cache, block/masked RMW, 16-bit order, re-flush hazard, stale-write bug), procedure facts (procedure-open
  flag, Service Save, CANCEL re-run, duplicate-button and SetInternalColor bugs) and a summary of what the
  86 simulated procedure runs write (write-before-confirm list; only cr1_etup among fin/tup/wb), each tagged
  with its source.

## Open points (for whoever picks these up)

1. src/core/ecs: ReadReg/WriteReg/ReadRegDirectH live in CEcsBus; the original has them in CEcsMonitor's
   object (see above). Matters only for byte matching.
2. The `__thiscall` functions of Service.cpp (MonitorEnterService ... LoadPrevModelFromRegistry,
   SgLoadTimingFromModel, SetChassisGlobals) have no class in NAMES.md. CGlobals is the only class in that
   object, so they are probably CGlobals members. Not applied: no source proposed it.
3. `SgSetSignalPatternRgb` 0x435381 and `FixupButtonJumps` 0x434d8f are `__thiscall` in ProcStepDlg.cpp:
   probably CStepDlg members. Not applied for the same reason.
4. The 72 non-identifier rows (scalar deleting destructors etc.) never reach Ghidra. If wanted, the script
   could export them as e.g. `X::scalar_deleting_destructor`.
5. ghidra/names.tsv was regenerated by the requested script run; decomp/ was not regenerated.


## NAMES.md de-duplication (08:55)
Dropped 65 older duplicate rows; kept the newest row per address (final sweep / later evidence).
Rows whose name differed from the kept one:

| addr | dropped | kept |
|---|---|---|
| 0x408760 | `LogList_Add(list, -1, text)` | `CListBox::InsertString` |
| 0x41db80 | `CWnd::OnKeyDown/OnChar (inline Default)` | `CWnd::OnKeyDown` |
| 0x422340 | `AfxTryCleanup thunk (END_CATCH)` | `AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK` |
| 0x4387d0 | `CRect::operator LPRECT` | `CRect::CRect()` |
| 0x438820 | `ConstructElement(CString*)` | `Token::Token` |
| 0x438840 | `DestructElement(CString*)` | `Token::~Token` |
| 0x446700 | `CViewChildCtrl::CViewChildCtrl` | `CAnimateCtrl::CAnimateCtrl` |
| 0x446720 | `CViewChildCtrl::` | `CAnimateCtrl::` |
