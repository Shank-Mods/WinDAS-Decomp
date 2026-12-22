# Rebuild notes: dlgdata

Files: `src/core/dlgdata/{dlg_common,data_dlgs,service_dlgs}.{h,cpp}`, `tests/dlgdata/{fakes.h,test_data_dlgs.cpp,test_service_dlgs.cpp}`,
`tools/backup_file.py`, `layouts/dlgdata.h`. Build/test: `mingw32-make test-dlgdata` (17 tests, 0 failed checks).

## Status per dialog

| Dialog | Status | Logic class / view |
|---|---|---|
| CSaveDataDlg | done (14 functions) | `CSaveDataDlg` / `ISaveDataView` (show/text/box, log list, progress, file dialog); file I/O through `IDlgFile` |
| CLoadDataDlg | done (15) | `CLoadDataDlg` / `ILoadDataView` |
| CAboutDlg | done (7) | `CAboutDlg` / `IAboutView` (+ control rects, password and ETI dialogs); `IReleaseInfo` for the release records |
| CConfigDlg | done (9) | `CConfigDlg` / `IConfigView` (combos); `IConfigOps` (SG reopen, CWINDASDoc::ReopenEcsPort 0x445308); `ConfigGlobals` = 0x45f7f0..0x45f80c |
| CExpertDlg | partly (13 of 27) | `CExpertDlg` / `IExpertView` (FlexGrid calls); `ExpertGlobals` = table 0x45f940, mode 0x45fb98. Done: ctor, DDX, Init, OK, Viewer, DownTiming, TimingEdit, ClickGrid, Read, Write, Hide/Show timing edit, ShowGrid. NOT done: OnReleaseVer 0x40f03f, OnKeyDownGrid 0x41067b, OnKeyPressGrid 0x410816, OnH/VPlus/Minus 0x40fdbb..0x410079, OnH/VPolarity 0x410163/0x410260, OnSync 0x41035d |
| CMaintenanceDlg, CFailureDlg, CMpuDlg, CViewerDlg, CModelSelDlg, CProcSelDlg | NOT rebuilt | layouts recorded in `layouts/dlgdata.h`; disassembly call lists were collected but not turned into code |

Logic classes hold behaviour, register I/O (`CEcsBus` via `DlgGlobals::ecs`), file I/O (`IDlgFile`) and settings
(`ISettingsStore`); views get only UI calls. CGlobals helpers (MonitorEnterService, RunStdSequenceA/B, power on/off)
are the `IMonitorOps` interface (app area).

## Backup file (.dat) format — CSaveDataDlg 0x43c6db / CLoadDataDlg 0x41b858

No block table: the layout comes from the model's .std block list (CStdData), in block order. All text, no newlines.

| Offset | Size | Content | Writer | Load check |
|---|---|---|---|---|
| 0x00 | 16 | model, `Format("%-15s").Left(15)` + NUL | g_strModelName | strcmp; differs -> "Now  model = ...\nSave model = ...\n\nLoad OK?" Yes/No |
| 0x10 | 16 | .mdl file, same format | g_strMdlFile | not checked |
| 0x20 | 16 | .std file (chs+0), same format | | strcmp; differs -> "Now using std = ...\nSave data std = ...\n\nSave format is different !" and stop |
| per block | 16 | label `"=%-14s"` of block name, strcpy'd into a 24-byte buffer, 16 bytes written | | only `label[0]=='='` ("Label data different") |
| rows==0 | 7 x n | value `"%5d"` of (short)v, 5 bytes, + `"  "`; `"=err="` on read error; flag -1 -> 0, flag -99 -> 1 | | `"=err="` -> skipped ("=err= Pass"); else atoi, WriteReg(h, v, 0) (deferred) |
| rows>0, per row | 16 | `"=Mode = %-5d"` + NUL from the label buffer (bytes 14-15 = leftover label bytes) | | first 4 chars ("Mode data different") |
| | 7 x n | values as above; flag -1 -> 0; read error -> nothing written | | as above, row selected via group arg B |
| SP blocks | | name "SP<t>"/"sp<t>": label + values in SaveBlockType1..4 order (selector loops, see code) | | |

After the last block Save/Load call `WriteReg(0x0001 "FRUSH", lastValue, 1)` (flushes the deferred write),
Load also writes each block's post register (`postReg`, 0, flags 1) followed by Sleep(2000).
A failed open returns 1 silently in both.

## Owner's backup Fw900.dat (read only)

`python -I tools/backup_file.py ".../FW900 Backup Maybe/Fw900.dat"`: header GDM-FW900 / 3536.mdl / G1W.std; 14637 bytes =
exactly what G1W.std predicts (13 blocks: REG 254, SCAP x3 63, UMT 25x16, TDT 30x14, COLOR 4x17, Fact Free 2x4,
Conv x4 144, Power off 0). All labels and row headers well formed, 1915 values, no `=err=`, no possibly-truncated
negatives, no flag -1/-99 violations. **It is a valid CSaveDataDlg backup of a GDM-FW900 (G1W chassis).**
The test `owner_fw900_backup_loads` loads it through the fake bus with the real G1W tables (no box, every
register written once) and saves it back byte-identical.

## ORIGINAL BUG (reproduced)

- Save: values are `"%5d"` of a short but only 5 bytes are written: -32768..-10000 (raw 0x8000..0xD8F0) lose the last digit.
- Save: a failed read inside a row block writes nothing, so the rest of the file is shifted 7 bytes.
- Save/Load: CR1 SCAP blocks use group 5 (the row group) with arg B left at the last TDT row (29).
- SP load types never check `"=err="`: sscanf fails and the previous register's value is written.
- Save/Load on "Check RS232C line" return with the file open (closed by ~CFile).
- SaveBlockType2 / LoadBlockType2 do not restore the selector register on a comm error.
- Config OnInitDialog has no case 10 (VG-802_PCI) in the enable switch (OnSelchangeSgName has).
- Ctor creates 6 brushes, dtor deletes 5; About leaks its release records.

## DEVIATION (guards on bad input)

- Load value buffer NUL-terminated (original: 3 uninitialised bytes after the 5 read); header buffers 17 bytes.
- SP handle arrays (10 / 30 entries on the original stack) are vectors; uninitialised "previous value" locals start at 0.
- Block loop stops at 30 (std table size); block names bounded to their 20-byte field.
- SpecialBlockType: failed sscanf -> type 0 (original switches on an uninitialised short).
- Config: registry indexes out of table range show "" instead of reading past the table.
- StdioDlgFile::Open closes an open file first.

## UNSURE

- OnCtlColor list-box branch calls CDC vtable +0x38 with 0: taken as SetTextColor(0).
- Config "INIT" GetProfileString default pushed as NULL (treated as "").
- Expert grid column 6 texts come from .bss buffers 0x45fba8 / 0x45fbac that no code writes: "".
- IMonitorOps::MonitorPowerOn/Off: which of 0x43e21d / 0x43e299 is on.

## Proposed changes outside the area

- common/: none required. `IMonitorOps`, `IReleaseInfo`, `IConfigOps` should be implemented by the app area.

# Wave 3

All remaining functions of CFailureDlg, CMaintenanceDlg, CPasswordDlg, CEtiDlg, CMpuDlg (with MpuWriteDefaults
and MpuWriteBlock / Type2 / Type3 / Type4), CViewerDlg, CModelSelDlg and the rest of CExpertDlg (ReleaseVer,
the grid KeyDown / KeyPress handlers, H/V +/-, polarity, Sync) are rebuilt, plus CMsgFile in the prc area.
That is 111 original functions, counting message-map, DDX, dtor and scalar-dtor tags. The rest of CConfigDlg
(dtor, OnCtlColor, GetMessageMap) and the Expert/Config dtors and maps were already tagged in src/ui/DataDlgs.cpp
by the ui agent, so they are not tagged again here. Every function the coverage tool listed for these classes
is now covered.

| File | Contents |
|---|---|
| `maint_dlgs.h/.cpp` | CFailureDlg, CMaintenanceDlg (+ `MaintGlobals` 0x45fe64/0x45fe60), CPasswordDlg, CEtiDlg, `ManualSgPrepare` |
| `mpu_viewer_dlgs.h/.cpp` | CMpuDlg + MpuWriteDefaults/MpuWriteBlock*, CViewerDlg (+ `ViewerGlobals` 0x4606d8/0x4606dc) |
| `model_sel_dlg.h/.cpp` | CModelSelDlg (`IModelSelView` grid calls, `IModelSelOps`) over data/model_db |
| `service_dlgs.*` | CExpertDlg handlers; `ExpertGlobals` gained keyRow/keyCol/keyCode/syncCount |
| `dlg_common.*` | message-map / event-sink structs (`DlgMsgMap`, `DlgEventSinkMap`) with the original handler addresses, VK/DISPID constants, `IServiceSgOps`, `DlgCtlColor3`, `DlgGlobals::stateFlag46058e`, `IMonitorOps::MonitorPowerOn/OffResult` |
| `prc/MsgFile.h/.cpp` | CMsgFile::ReadAllLines / FindLine, g_msgFileNames quartet (reuses `CMsgTable::FileName` / `ResolvePath`) |

Interface changes are additive, so existing ui code keeps building. The new virtuals are defaulted:
`IExpertView::GridSetCellAlignment/GridGetCol/GridGetText/GridSetRowSel` and `IReleaseInfo::ReadRecords`. The
`CExpertDlg` ctor has a new optional `IReleaseInfo*` argument, and `IMonitorOps` gained `MonitorPowerOnResult` /
`MonitorPowerOffResult`.

## Behaviour notes
- Failure: reads each chs failure register (chs+0x2b8, up to 5, reg 0 ends) with flags 1 and logs
  `== <reg> ==` followed by `"%-15s  : Error "` or `"%-15s  : Normal"` for each named bit. Refresh = clear (write 0
  to each register) -> wait cursor -> PowerOff, 1 s, PowerOn, 2 s -> read -> "=== Refresh done ===".
  `0x46058e` != 0 skips Enter/ExitService.
- Failure / Maintenance OnInitDialog with SG type 8 (MANUAL): SelectTiming(mdl defaultPre),
  SgLoadTimingFromModel, timing+0x20 = 0xC9, SgOutput, CManualSgDlg. All of these go through `IServiceSgOps`.
- Maintenance: Monitor ID `"%4X"`. Factory ID is 4 registers shown as `%c%c%c%c` + `%C` + `%d%d%d`. Power state
  is `v&3` on eVilla (2 = on) and `v&1` otherwise. Aging = write, wait 200 ms, read back, up to 3 tries.
  Switching it on also waits 3 s. OnOK switches aging off before ExitService.
- MpuWriteDefaults: ClearCache, SeqA, ERASE_UMT := 0. Then for each block: read the pre register (a nonzero
  value limits the rows), write the values (flags 0, deferred), and if there is a post register write 0 to it
  and wait 2 s. Then handle 1 := last value, then SeqB. Single-page blocks take MPU_DATA page `page++`; row
  blocks take MPU_MODE `mode++` and set the group arg B to the row. -1 = SKIP, -99 = log 1 with no write.
  0x20000001 shows "Check RS232C line" and returns 0. SP2 uses a selector + power cycle; SP3 has rows 1..n with
  regs 2..; SP4 has rows 0..n-1 with regs 1...
- Viewer: walks the .dat in std order exactly like Load and lists only the double-clicked block. A model
  mismatch asks once per session; a std mismatch stops.
- ModelSel: FillGrid sizes the grid from the record count (+0x6a); the `count` argument (0 from
  OnInitDialog) is not used for that. Double-click / Enter calls EcsSetType(record comType), ECS_TYPE, sets
  g_strModelName and g_strMdlFile (".mdl" appended), then SaveLastModelToRegistry and ReloadCurrentModel.
  The dialog stays open.

## ORIGINAL BUG (reproduced / noted)
- ModelSel FillGrid loops `0..count` inclusive, one row past the table (DEVIATION: stops at count-1).
- Viewer: only SP1/SP3 are read. An SP2/SP4 block shifts the rest of the file. "No" / std mismatch return
  with the file open.
- MpuWriteBlockType2 does not restore the selector after a comm error.
- Expert OnReleaseVer with no windas.rls: SetRows(0) (here SetRows(1)).

## DEVIATION
- Uninitialised "last value" / read buffers start at 0. Out-of-table MPU page/mode/row indexes give 0. The
  Viewer value buffer is NUL-terminated. Expert KeyPress row 31 is guarded. ModelSel double-click on the
  header row is ignored. CMsgFile bounds its output buffer and cuts lines at 255 characters.

## UNSURE
- Failure ClearFailures loop counter is uninitialised in the original (modelled as 0..4).
- Mpu Type2/3/4 run `sscanf` on an uninitialised stack buffer (a leftover) and are assumed not to parse.
- Maintenance `%1C` taken as `%c`. Viewer SAVE_PATH default NULL taken as "".
- CMsgFile::FindLine on a short line scans the stale buffer bytes in the original; here the scan stops at the NUL.

## Tests (tests/dlgdata/test_wave3_dlgs.cpp, tests/prc/test_msgfile.cpp)
- Failure read / Refresh register and monitor sequences (CR1); the MANUAL SG path.
- Maintenance init / aging / OnOK / power (G1).
- MpuWriteDefaults on CR1 (3549.mdl) and G1 (9186.mdl): each register op is checked against a sequence built
  independently from the std/mdl tables (including the pre-register row limit). Also the comm error path and
  M1_Box SP3.
- Viewer over a file written by CSaveDataDlg.
- ModelSel with the real mdlsel.ins: grid calls, the name and customer sorts, and selection of CPD-G520 ->
  3549.mdl, P1130 -> 9328.mdl and P1110 -> 9186.mdl.
- Expert: the release grid call sequence and the edit handlers.
- Password / Eti.
- CMsgFile on the shipped WinDAS/Msg files.

## Layouts
`layouts/dlgdata.h`:
- added L_CEtiDlg and L_CPasswordDlg;
- renamed CModelSelDlg +0x94 to m_nDisplay (display row count, not a selection);
- added a globals note.

`layouts/sg.h` (appended to the leftovers pass's file): L_SgTiming 0x80, L_SgModelTiming 0x60, L_SgLimits,
L_SgPatternState and the Astro argument blocks. Row 11 of `kSgLimits` in sg_ctrl.cpp is not a real row: it is
the padding and g_sgPatternState read as shorts.

## Proposed changes outside the area
- app/ui: implement `IServiceSgOps`, `IModelSelOps`, `IReleaseInfo::ReadRecords` (ReadReleaseRecords 0x439d7b)
  and the new grid view calls.
- common/: none.

## Wave 3 safety (2026-12-17): backup/restore behind the strict-writes switch (review S2, S3, S4)

One switch for all of it: `m_g.ecs->GetStrictWrites()` (the same `CEcsBus` switch as S1, default
`kEcsStrictWritesDefault = false` in `src/core/ecs/ecs_bus.h`; see rebuild_ecs.md "Wave 3 safety"). Read once
per call through the private `Strict()` of CSaveDataDlg / CLoadDataDlg. Only `src/core/dlgdata/data_dlgs.*`
changed.

**OFF (default):** byte-identical to the original. Every original path is still there and tagged
`ORIGINAL BUG` where it is unsafe. Checked against digests of complete traces (every register op, file byte,
message box, log line, view call, progress step, monitor call, sleep, return code) made with the pre-change
data_dlgs.cpp for 10 scenarios (clean and failing, CR1 3549, G1 9186, SLM1 SP1, ST21 SP2, M1_Box SP3/SP4),
with the switch at its default and with an explicit `SetStrictWrites(false)`.

**ON** (all marked `DEVIATION (SAFETY SWITCH)`):
- **S2** SaveFromMonitor: a failed read in a row block writes `=err=` + `"  "` (as the single-page path
  does), so the file keeps its size and alignment. Load already passes over `=err=`. The wire is unchanged.
- **S3** Save/Load types 2/3/4: the result of the initial selector `ReadReg(h[0])` is kept. If it failed,
  the final `WriteReg(h[0], saved)` is not sent; the log gets `<name>:Read =err= : NOT restored` and a
  message box says `Selector <name> (<h>H) could not be read (error <rc>H),\nso it was NOT restored after
  the block. Check its value.` (the selector is left at the last row/selection). A good read restores as before.
- **S4** Load types 1..4: a value that is `=err=` (or does not parse) is not written; it is logged as
  `%3d:%-15s:=err= Pass` like the normal-block loader. (OFF: the previous register's value is written.)
- **Comm error on Load:** any `ECS_ERR_COMM` (value write, selector read/write, post register write, the
  per-row `h[1]` write of type 3, the restore write, FRUSH) stops the whole load at once: no further register
  op, no post register (Service Save) for that or any later block, no FRUSH, no RunStdSequenceB, return 0.
  The single message box is `CLoadDataDlg::kStrictCommStopText`: "Check RS232C line" + "Load stopped at this
  communication error. Nothing more was written to the monitor and no Service Save was sent after it. The
  monitor may hold a partly loaded setting: load the file again." The log gets "Load stopped: communication
  error". (OFF: a comm error inside a special block returns from that block only; LoadBlock still writes the
  SP1 post register and the load goes on with the next blocks, FRUSH and sequence B. A comm error on a post
  register or FRUSH is ignored.)
- **Comm error on Save, special blocks** (beyond the brief, same reasoning): a comm error on a selector
  read/write or a value read stops the whole Save (return 0, "Check RS232C line", file left open as on the
  normal-block comm path, no FRUSH / sequence B). OFF: the original goes on with the next block.
- `CommAborted()` (both classes) tells whether the last run stopped that way. `m_commAbort` is a
  rebuild-only member; layouts/dlgdata.h is unchanged on purpose.
- With no failure the strict path is identical to OFF (checked: full traces equal).

**Not changed:** a non-comm write error (NAK etc.) is still logged as `Write =err=` and the load goes on;
"Label/Mode data different" still stop as before (Service Save of earlier blocks already sent). The Load
file-size / full-label check suggested in review_safety.md S2 is not done.

**Tests** (`tests/dlgdata/test_data_strict.cpp`, 17 tests; generated backups only, the owner's Fw900.dat
is not used): default off; OFF goldens (10 scenarios); clean save -> load -> save round trip byte-identical,
and identical OFF/ON traces, on CR1 3549, G1 9186 and the SP1/SP2/SP3/SP4 chassis; S2 on CR1 and G1 (OFF
7 bytes short, ON aligned, `=err=` not written on Load, all other registers restored); S3 on SP2 and
SP3/SP4, Save and Load (OFF writes 0 back, ON no restore write + one box per block), good read still
restored; S4 on SP1..SP4 (OFF writes the previous value, ON no write); comm stop on a CR1 Reg_16_1
deferred write (no 0x0300 Service Save), on FRUSH (no sequence B), on an SP1 write (no further op), on the
SP2/SP3/SP4 selector read (the read is the last op), on an SP3 value write; Save comm stop in SP2.
The test fake `InjBus` adds write failures on any row, and failures only for flags 1 (the special blocks
share handles with normal blocks: SLM1 SP1 lies inside Reg_8_1, ST21 SP2 inside REG).
`mingw32-make test-dlgdata`: 48 tests, 0 failed checks, no warnings.
