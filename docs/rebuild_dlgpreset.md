# Rebuild notes: dlgpreset (preset / timing / SG dialogs)

Code: `src/core/dlgpreset/`, tests: `tests/dlgpreset/`, layouts: `layouts/dlgpreset.h`.
Build/test: `mingw32-make test-dlgpreset` (17 tests, real CR1 = 3549/CR1.ec2 (ECS2) and G1 = 9186/G1.bus (ECS)
data from `original/windas/data`).

143 original functions are tagged (`// Original:`): all 141 of the eight classes (ctors, dtors,
DoDataExchange, GetMessageMap, _GetBaseMessageMap, GetEventSinkMap, handlers), plus `SignExtend8` 0x413939 and
`_StaticCtor_g_manualSgLabels` 0x41dbcf (the CManualSgDlg label table).
Not tagged here because the app area already rebuilt them (`app/monitor_ops.cpp`): `CModel::SelectTiming`
0x420190 and `DownloadPresetTimings` 0x40b074. The dialogs call them through `IPresetHost`.

## Shared design (`preset_dlg_common.h`)

* `PresetDlgEnv`: the globals the dialogs use: `CEcsBus*` (tables: names, ranges, groups, ClearCache),
  `IRegisterIO*` (all ReadReg/WriteReg go here, so tests see the exact sequence), `CMdlData*`, `CChsData*`,
  `CStdData*`, `CSgCtrl*` + `SgState*` (the SG flags 0x4606d0/0x4606d4 are SgState members).
* `IPresetHost`: helpers of other areas (MonitorEnter/ExitService, PowerOn/Off, UmtOnOffA, RunStdSequenceA/B,
  MdlEnter/ExitSgMode, ModelSelectTiming, DownloadPresetTimings, Sleep, AfxMessageBox without a dialog) and
  globals (g_ecsType, g_bEcsLinkFailed, 0x46058e, g_bDebug, g_strModelName).
* `IPresetDlgView` (ShowControl, SetControlText, GetControlText, SetFocusControl, GetFocusControl,
  MessageBox(text, type) -> IDxx, EndDialog), `IListView`, `IFlexGridView`; each dialog adds what it needs.
* Message maps are static `PresetMsgMap` tables with the original entries (message, code, id, sig, handler
  address); `OnCommand(id, code)` dispatches WM_COMMAND. DoDataExchange returns the DDX bindings (id, member
  offset). OnCtlColor returns a `CtlColorResult` (brush colour, transparent, text colour, or "default").
* PreTranslateMessage returns 1 = handled; 0 = the shell must call CDialog::PreTranslateMessage.

## Per dialog

### CFactPresetDlg (133) — `fact_preset_dlg.h/.cpp`
Logic: timing list, 8 slider fields (chs timing handles chs+0x16), Save (item 0x16 "User Save"), Restore
(item 0x1a, ECS2 also PowerOff/Sleep 1000/PowerOn/Sleep 1000), signal read-back (items 0x2e, 0x2a, 0x2c, 0x32),
SG timing output, keyboard navigation (focus states 0 list / 1 fields / 9 Save / 10 Restore / 11 OK).
`IFactPresetView` adds: SetCourierFont, SetScrollRange/Pos, GetScrollPos, Begin/EndWaitCursor,
FlushKeyMessages (PeekMessage WM_KEYFIRST..WM_KEYLAST loop), DoModalManualSg.

### CFactPresetSimpleDlg (108) — `fact_preset_simple_dlg.cpp`
Same fields without list / signal info (SG = eVilla). Field state 0, Save 8, Restore 9, OK 10. Same view.

### CControlSgDlg (139), CContSgPatternDlg (102), CManualSgDlg (141) — `sg_dlgs.h/.cpp`
* ControlSg: timing list -> ModelSelectTiming + SgLoadTimingFromModel + SgOutput; 12 pattern, 7 colour,
  normal/invert radios. `IControlSgView` = dlg + list + SetCheck.
* ContSg: 30 buttons labelled with chs thunkRegs (chs+0x81c) names; a click writes 1 (flags 1). Plain view.
* ManualSg: fills the MSFlexGrid from the current SG timing / pattern via the global 29x3 CString table
  (`ManualSgTable`, `g_manualSgLabels()`), which persists between dialogs as in the original.
  `IManualSgView` = dlg + grid.

### CDownloadTimingDlg (144), CUmtInitDlg (111), CDcnvPointDlg (153) — `timing_dlgs.h/.cpp`
* DownloadTiming: progress/list set-up, Display Data toggle, Go -> host DownloadPresetTimings.
  `IDownloadTimingDlgView` = dlg + list + SetProgressRange.
* UmtInit: Go writes the model's MPU_MODE block `umtNo` (the umtNo-th std block with rows >= 1) for every PRE
  timing, with the group arg B = preset index; then Restore (ECS2), the block's post register + Sleep 2000,
  handle 1, N_FACT_PRE, NEXT_U_MODE, RunStdSequenceB. `IUmtInitView` = dlg + SetProgressPos.
* DcnvPoint: grid drawing, point marking, Save (debug message box), Click -> `NotifyStepDialog(WM_USER+0x64)`
  (the original SendMessage to the CStepDlg). Grid size / save register / click results are the globals
  shared with CStepDlg: `DcnvShared`. `IDcnvPointView` = dlg + grid + MoveWindow + NotifyStepDialog.

## DEVIATION
* All state the original keeps in globals shared by CFactPresetDlg and CFactPresetSimpleDlg (0x460590..0x4605d4,
  0x45fbc0..0x45fbf4, markers 0x4605d8) and by CControlSgDlg (0x4605d0) is per object.
* CFactPresetDlg mode (this+0x60) defaults to 0; F5 0x446525 leaves it uninitialised.
* SelectTiming with timingIdx -1 or >= 30 (no list selection, or a digit key past 30 entries) stops instead of
  indexing arrays with it. Same guard for OnHScroll / StepValue / ApplyEditValue with sel -1, and
  ControlSg OnDblclkTiming with no selection.
* 16-character timing names are cut at 16 (the original passes non-terminated names to %s / strcmp).
* UmtInit: the last value is 0 (uninitialised in the original) if nothing was written; umtNo / grid indexes are
  range-checked; with no matching std block the post register of descriptor `count` is read only if < 30.
* ManualSg row loop stops at row 29 (cannot happen: row 25 or 26 is always "END").
* CSgModeGuard / CGlobals stack objects are not modelled (empty helpers).

## ORIGINAL BUG (kept)
* ApplyEditValue (both dialogs): a typed "0" without trailing space is not written (atoi == 0 and not "0 ").
* NextField, Shift+Tab from OK: focus goes to the Restore highlight static 0x433, not the button (both dialogs).
* CFactPresetSimpleDlg: letter keys set state 1 (the CFactPresetDlg field state), so Enter / arrows do nothing
  until Tab or a scroll; on a failed link OnInitDialog closes the dialog and still reads the 8 registers.
* CFactPresetSimpleDlg Esc / Enter-on-OK call CDialog::OnOK: no save prompt.
* MoveTimingSelection: upper clamp is `n > nPre` and uses nPre also for the AVPRE list.
* CFactPresetDlg in AVPRE mode still calls CModel::SelectTiming(idx+1) (a PRE timing).
* ManualSg: the sync-type "else" branches write " dummy " into the H polarity row; the sync row keeps an old
  text when no sync flag is set.
* Digit keys select timing 1..10 with no check against the list length.

## UNSURE
* OnCtlColor for buttons returns global brush 0x46057c, created/deleted by CControlSgDlg (dangling after a
  Control SG dialog was closed); modelled as colour 0xdcb4f0.
* CFactPresetDlg mismatch path clears the edits with CString globals 0x45fc00..0x45fc1c; assumed "".
* UmtInit's final WriteReg(1, last value, 1): handle 1 looks like a flush of the deferred block write.
* ControlSg: OnInitDialog checks crosshatch/RGB/normal but does not reset the SG pattern state; OnNormal /
  OnInvert set colorUnchanged = 1.
* CFactPresetSimpleDlg::OnOK does no MdlExitSgMode / MonitorExitService / SgInit (as read in 0x418601).
* WM_SYSKEYUP (0x105, Alt+key) shortcuts in CFactPresetDlg: only 'Q' sets the field state there.

## Proposed common/ changes
* Move the dialog view basics (`IPresetDlgView`/`IDlgView`, list/grid/progress interfaces, CtlColorResult,
  message-map entry struct, MFC constants) into `common/` so dlgpreset, dlgdata and ui share one set
  (dlgdata has an equivalent `dlg_common.h`).
* A shared host interface for the CGlobals helpers (dlgdata `IMonitorOps` and dlgpreset `IPresetHost` overlap).
