# ui area: MFC shell (src/ui)

The Windows program around the portable core: MFC classes with the original's names, resources, message
maps and IDs. Layouts of the original objects are in `layouts/ui.h`.

## Build

```
powershell -ExecutionPolicy Bypass -File src\ui\build.ps1          # incremental
powershell -ExecutionPolicy Bypass -File src\ui\build.ps1 -Clean   # everything
powershell -ExecutionPolicy Bypass -File src\ui\build.ps1 -Rc      # regenerate windas.rc/resource.h first
```

- MSVC 14.44, x86 (32-bit), through `tools\msvc\msvc_x86.bat`. Output `build\ui\windas_rebuild.exe`,
  objects in `build\ui\obj`.
- Compiles `src/core/{common,ecs,data,sg,prc,app}` and `src/ui/*.cpp` with
  `/std:c++17 /EHsc /W3 /MD /O2 /permissive-`. A warning from src\ui fails the build.
  `app` is included because it holds CWINDASDoc/CWINDASApp logic, MonitorEnterService and the rest.
  `dlgdata`, `dlgpreset` and `integ` are **not** built yet (see "Shells").
- Every core file compiles under MSVC without errors. The only warnings were C4996 (strcpy, fopen, ...),
  silenced with `/D_CRT_SECURE_NO_WARNINGS`. No compat header and no core edits were needed.
- Status at hand-off: 0 warnings, 0 errors; `make_rc.py --verify` against the built exe reports
  0 differences.

### MBCS, not Unicode
`/D_MBCS /D_AFXDLL` (mfc140.dll, the MBCS MFC; `NO_WARN_MBCS_MFC_DEPRECATION`). The original is an ANSI
MFC 4.2 program: its resources, .PRC/.msg texts and the Shift-JIS debug strings are byte strings, and the
core passes `std::string` bytes. With MBCS they go to `SetWindowTextA`/`AfxMessageBox` unchanged, the
same way the original does it.

## Resources
`tools/make_rc.py` (pefile, run with `python -I`) reads `original/windas/windas.exe.bak` and writes
`src/ui/windas.rc` (UTF-16), `src/ui/resource.h` and `src/ui/res/*` (4 icons, 2 bitmaps). It reproduces
every dialog (same IDs, captions, control IDs, classes, styles, positions, fonts, DLGINIT), menus,
accelerators, toolbar, string tables and VERSIONINFO. Names in resource.h come from the tables in the
script (dialogs, commands, known controls); other controls are named `IDC_<caption>` or
`IDC_<CLASS>_<id>`.
`python -I tools\make_rc.py --verify original\windas\windas.exe.bak build\ui\windas_rebuild.exe` compares
the resources of the two files item by item.

The MSFlexGrid controls (dialogs 130 Model Sel, 141 Manual SG, 143 Expert, 153 DCnv point) are kept as in
the original (class `{6262D3A0-531B-11CF-91F6-C2863C385E30}` with its DLGINIT data). If MSFLXGRD.OCX is not
registered, `DoModal` returns -1. The rebuild then shows a message saying so (`DoModalChecked`,
DEVIATION; the original shows nothing). The modeless DCnv dialog's failed `Create` is only traced.

**Correction to tools/rsrc_dump.py and docs/map.md:** rsrc_dump swaps the accelerator flags (0x08 is
FCONTROL and 0x10 is FALT). The "Ctrl+Q" dead accelerator 0x8011 is really **Alt+Q**, and the "Alt+C/N/O/P/S/V/X/Z"
entries are the usual **Ctrl+** ones. make_rc.py uses the correct values.

## Classes and handlers

| Class | File | Original | What it does here |
|---|---|---|---|
| CWINDASApp | WINDAS.cpp | ctor 0x443d4a, InitInstance 0x443daa, OnAppAbout 0x4442b1 | complete. Core part: windas::CWINDASApp (title, expert flag) |
| CAboutDlg | dialogs.cpp | 0x444009.. (OnInitDialog 0x444312, OnOK 0x44445f, OnDeb 0x444487, OnLog 0x444538, PreTranslateMessage 0x44459e) | complete. CPasswordDlg/CEtiDlg are shells, so the ETI read never happens |
| CMainFrame | MainFrm.cpp | ctor 0x41cb9b, dtor 0x41cd18, OnCreate 0x41cdb2, PreCreateWindow 0x41ce7a, all 23 map entries 0x41cec8..0x41d9d8 | complete: menu handlers open the dialogs; update-UI handlers as in the original |
| CWINDASDoc | WINDASDoc.cpp | 0x444d08, 0x4451ad, 0x4453cd, 0x4453ed, 0x445402 | MFC wrapper around windas::CWINDASDoc (app area) |
| CWINDASView | WINDASView.cpp | ctor 0x445c2b, DDX 0x445d82, OnInitialUpdate 0x445e2a, OnUpdate 0x4461c8, PreTranslateMessage 0x44631e, F-keys 0x446455..0x44658d, OnCtlColor 0x44624d, OnKeyDown 0x4462d1, printing 0x446101.. | complete |
| CProcSelDlg | ProcSelDlg.cpp + procsel_logic.cpp | ctor 0x42a7ef, OnInitDialog 0x42abbe, RunSelectedProcedure 0x42b8f2, OnOK 0x42d197, OnCancel 0x42d1bc, OnCtlColor 0x42d247 | complete. List logic is portable (CProcSelLogic / IProcSelView) |
| CStepDlg | StepDlg.cpp | ctor 0x42d584, dtor 0x42dd67, DDX 0x42e341, OnInitDialog 0x42e3e7 (control creation), OnCtlColor 0x435152, OnHScroll 0x435b80, buttons 0x434d26.., OnGotoStep 0x434c47, PreTranslateMessage 0x437a15 | complete. Implements prc::IProcedureUI; the interpreter is prc::CProcedureRunner |
| CPrcHostImpl | StepDlg.cpp | glue | prc::IPrcHost over g_app: reg names/limits, ClearCache, SetGroupModeIndex (group loop of 0x437ea5: arg B byte +0x16 = mode, written back with SetGroup), std sequences, SG calls |

### Environment glue (winhost.cpp, no original counterpart)
- **ISettingsStore** = `CRegistrySettings`: `CWinApp::GetProfileInt/String`, `WriteProfile*`. The app calls
  `SetRegistryKey("WINDAS")` and its name is "WINDAS" (string 0xE000), so values go to
  `HKCU\Software\WINDAS\WINDAS\WINDAS\{INIT, ECS_TYPE, ECS_PORT, SG_NAME, SG_PORT, SG_ISANO, PREV_KV, PREV_file}`,
  the same place as the original.
- **ITransport** = `windas::Win32SerialTransport(ECS_PORT)` (ecs area), created by the document's
  TransportFactory.
- **IPatternGenerator** = `LoggingPatternGenerator` (per CStepDlg). The SG back end is `RecordingSgDriver`,
  which only records calls. Nothing goes to a generator.
- IAppHost/ISgHost: AfxMessageBox, Sleep, program folder, current folder. ECS and data-layer message
  boxes are routed to AfxMessageBox.
- `core_inc.h` suspends the `MessageBox` macro while the core headers are read (IAppHost/ISgHost have a
  virtual named MessageBox).

### COM port and safety
The original opens the COM port at startup: the CWINDASDoc ctor calls `new CEcsMonitor(ECS_PORT)`, which is
CreateFileA. It sends nothing until a dialog talks to the monitor. The rebuild does the same by default.
Every write to the monitor starts from a user action (a menu item, a double-click on a procedure, a button).
The shells below send nothing.

Rebuild-only command-line switches (DEVIATION, documented here):
- `/noport`: the document gets `CNullTransport` (every call fails) and no COM port is opened.
- `/root:<dir>`: program folder (data\, WINDAS\, windas.rls, dashlp.txt) when the exe is not in it. It is also
  made the current folder.

Smoke test done: `windas_rebuild.exe /noport /root:original\windas` was started, showed the main window
(title "  New Window DAS Program ... Release Ver 1.690.126", model GDM-FW900 from the existing registry
values), and was closed by process id after 5 s. No actions were taken in it. It was never run with a port.

## Shells awaiting core logic
These have the right template, the original's message map (handler addresses in comments) and TODO stubs that
do nothing. The portable logic now exists in `src/core/dlgdata` and `src/core/dlgpreset`, but it was not
wired in during this pass:
CContSgPatternDlg (102), CFactPresetSimpleDlg (108), CPasswordDlg (109), CEtiDlg (110), CUmtInitDlg (111),
CModelSelDlg (130), CConfigDlg (131), CFailureDlg (132), CFactPresetDlg (133), CMaintenanceDlg (134),
CSaveDataDlg (136), CLoadDataDlg (137), CMpuDlg (138), CControlSgDlg (139), CViewerDlg (140),
CManualSgDlg (141), CExpertDlg (143; Viewer and Download Timing buttons work), CDownloadTimingDlg (144),
CDcnvPointDlg (153).

## Deviations
- CProcSelDlg prc folder: the original uses `Left(exePath, len-10) + "WINDAS\\" + chassis`, which assumes the
  exe is named windas.exe. The rebuild uses the exe folder + `\WINDAS\` + chassis.
- GDI objects (fonts and brushes in CProcSelDlg/CStepDlg ctors, CWINDASView::OnCtlColor brushes) are
  created once. The original creates new ones on every construction or WM_CTLCOLOR and leaks them.
- Range caps on model tables (nPrc ≤ 30, nTup ≤ 5, sliderCount ≤ 50, std count ≤ 30), and the CProcSelDlg row
  tables are bounded at 35 entries. The original does not check them.
- CAboutDlg frees its release buffer. CWINDASView releases the screen DC. CStepDlg's dtor deletes all 8
  read-back statics (the original deletes 4).
- CWINDASApp::InitInstance: `Enable3dControls` is not called (it does not exist in MFC 14). The HASP dongle seed
  calls are dropped.

## UNSURE
- CStepDlg slider name/value fonts: the Ghidra output for the SetFont arguments is garbled.
- CStepDlg::SetFocus(PRC_FOCUS_BUTTON, 0): the original reads this+0x5c, inside CDialog. Ignored here.
- CStepDlg when the .PRC cannot be read: the dialog stays open and empty.
- CProcSelDlg list-box WM_CTLCOLOR: the CDC vtable +0x38 call with 0 is read as SetTextColor(0).
- Touch-up numbering in the "Adjusted" part of the re-listed procedure list.
- CWINDASView vtable slot 62 (empty `ret 4`): which CView virtual it is.
- CFactPresetDlg +0x60 word that the callers set to 0: its meaning.

## Wave 3: logic wired into the MFC shells

### Design
- **One host, `CWinDasHost`** (`src/ui/apphost.h/.cpp`). Every app-level host interface is implemented over `src/core/app`, with no logic copied: `IPresetHost` (dlgpreset), and `IMonitorOps`, `IReleaseInfo`, `IConfigOps` (dlgdata). Each call forwards to `windas::MonitorEnterService`, `ModelSelectTiming`, `ReadReleaseRecords`, `g_app.pDoc->ReopenEcsPort`, the SG globals in `theApp`, and so on. It also owns the shared helpers `UiBrush(COLORREF)` (a cache of brushes) and `UiCourierFont()`, which is the `CreateFont(15,3,0,0,400,...,0x30,"Courier")` call in the FactPreset ctors.
- **One translation unit per area.** The `dlgpreset/preset_dlg_common.h` and `dlgdata/dlg_common.h` headers both define `windas::kIDOK...` and `windas::CtlColorResult`, so no single file can include both. `PresetDlgs.cpp` holds the dlgpreset shells and `CPresetHostAdapter`. `DataDlgs.cpp` holds the dlgdata shells and the `IMonitorOps`/`IReleaseInfo`/`IConfigOps` adapters. Both adapter sets forward to `UiHost()`. The rest of the UI reaches the shells only through `dlg_run.h` (`RunFactPresetDlg`, `RunSaveDataDlg`, `CreateDcnvPointDlg`, and so on), which includes no core headers.
- **The two `CtlColorResult` types.** They are different structs with the same name. Their implicit inline ctors would be COMDATs with one decorated name, and the linker would keep a single body for both layouts. `build.ps1` therefore compiles `src/core/dlgpreset/*` and `PresetDlgs.cpp` with `/DCtlColorResult=PresetCtlColorResult`. dumpbin confirms the symbols now differ. This is proposed as a common/ or core change (rename one of the two types); the build flag is a stopgap.
- `src/core/app/cont_sg_pattern.cpp` is excluded from the build. It defines `windas::CContSgPatternDlg` a second time, and the dlgpreset/sg_dlgs.cpp version is the one in use. Another proposed core change: delete one of the two.
- **Include order.** `resource.h` has to come after the core headers, because it `#define`s names that the logic classes use as enumerators (`IDC_GO`, `IDC_MODE`, `IDC_SW1`, `IDC_SW2`, `IDC_AGING`, `IDC_REFRESH`, ...). `winuser.h`'s `IDC_ICON` and the `MessageBox` macro are push/undef'd around the core includes for the same reason.
- **Event sinks.** The CMSFlexGrid events are wired as in the original. CExpertDlg sink 0x4508f8 has grid 1089 Click(-600), KeyDown(-602, VTS_PI2 VTS_I2) and KeyPress(-603, VTS_PI2). CDcnvPointDlg sink 0x450298 has grid 1102 Click.
- **Dialogs wired:** CFactPresetDlg, CFactPresetSimpleDlg, CDownloadTimingDlg, CUmtInitDlg, CDcnvPointDlg (modeless, owned by CStepDlg), CContSgPatternDlg, CControlSgDlg, CManualSgDlg, CSaveDataDlg, CLoadDataDlg, CAboutDlg, CConfigDlg, and the CExpertDlg core. The Expert handlers that are not yet in the logic class are TRACE stubs. The dlgdata dialogs added later (Viewer, ModelSel, Maintenance, Failure, Mpu, Password, Eti) are still the shells in `dialogs.cpp`.

### CMSFlexGrid wrapper (`src/ui/msflexgrid.h/.cpp`)
The wrapper is in VC6 ClassWizard style. Each property and method is an `InvokeHelper` call (MFC ordinal 4034) with the original dispid and VTS string, read from the disassembly; under MBCS, `VTS_BSTR` is 0x0E. Flag 8 is DISPATCH_PROPERTYPUTREF, used by `putref_Font`/`Picture`. (`DataSource` at 0x429ea3 uses flag 4, DISPATCH_PROPERTYPUT: `SetDataSource`.) The 167 wrappers from 0x4282ce to 0x42a0f6 are each tagged.

| Address | Function |
|---|---|
| 0x40ad00 / 0x40ae00 | ctor / dtor |
| 0x40ad20 | Create |
| 0x40ad60 | GetClsid |
| 0x428250 / 0x4282be / 0x4282b4 | CreateObject / GetRuntimeClass / _GetBaseClass |
| 0x42a120 | `COleDispatchDriver(LPDISPATCH, TRUE)`: one ctor shared by COleFont, CPicture and CRowCursor |

The layouts are in `layouts/ui.h` (`L_CMSFlexGrid`, `L_COleDispatchDriver`).

### Tags added in wave 3
- **About:** GetMessageMap/_GetBase 0x4442a1/0x444297; dtor 0x4440e2.
- **Config:** GetMessageMap/_GetBase 0x406317/0x40630d; dtor 0x4060f7; OnCtlColor 0x406ccb.
- **Save / Load:** GetMessageMap/_GetBase 0x43b06e/0x43b064 and 0x419e0b/0x419e01.
- **Expert:** GetMessageMap/_GetBase 0x40eeba/0x40eeb0; event sink 0x40f92a/0x40f920; dtor 0x410a20.
- **MainFrame:** CreateObject/GetRuntimeClass/_GetBaseClass 0x41cb00/0x41cb71/0x41cb67; GetMessageMap/_GetBase 0x41cb8b/0x41cb81.
- **Doc:** CreateObject/GetRuntimeClass/_GetBaseClass 0x444c70/0x444cde/0x444cd4; GetMessageMap/_GetBase 0x444cf8/0x444cee.
- **View:** CreateObject/GetRuntimeClass/_GetBaseClass 0x445b90/0x445c01/0x445bf7; GetMessageMap/_GetBase 0x445c1b/0x445c11; GetDocument 0x4466c0; LoadModel 0x446155.
- **App:** GetMessageMap/_GetBase 0x443d3a/0x443d30.
- **ProcSel:** GetMessageMap/_GetBase 0x42abae/0x42aba4.
- **StepDlg:** GetMessageMap/_GetBase 0x42e3d7/0x42e3cd.

The handlers themselves carry their tags in the core logic classes, so the shells do not repeat them.

### Deviations (wave 3)
- **DEVIATION:** the Run* entry points refuse to open the model-dependent dialogs (Save, Load, Expert, the preset dialogs) when no model is loaded. They show `UiNoModelMessage()` instead of dereferencing null tables as the original would.
- **DEVIATION:** WM_CTLCOLOR brushes are cached per colour. The original creates a new brush on every message and leaks it.
- **DEVIATION:** View F5 calls `RunFactPresetDlg(this, 0)` (mode 0). UNSURE whether the original passes another mode there.
- **DEVIATION:** CFileDialog is constructed with `bVistaStyle = FALSE`, to keep the old-style dialog that `m_ofn.lpstrInitialDir` and `lpstrTitle` expect.
- **DEVIATION:** the release-record buffer behind `IReleaseInfo` is freed. The original leaks it.
- `g_app.unrelatedStateFlag` is cleared in the CStepDlg dtor. The original never clears it, which looks like an ORIGINAL BUG; it is UNSURE whether it is reset elsewhere.
- CDcnvPointDlg notifies the CStepDlg it was created for (`CreateDcnvPointDlg(parent, notifyTarget)`), where the original uses the global CStepDlg pointer. The behaviour is the same.

### Resources: icon order
`tools/make_rc.py` now emits the ICON statements ordered by their first RT_ICON id (149, 151, 128, 129), so rc.exe numbers the icons the way the original does. Results: `python -I matching/tools/res_roundtrip.py compare build/ui/obj/windas.res` reports 60 of 60 resources identical (previously 48), and `make_rc.py --verify` reports 0 differences.

### MFC library inlines (no source needed)
The original was built with VC6 / MFC 4.2 as a DLL, not `_DEBUG`, so every `_AFXWIN_INLINE`, `_AFX_INLINE` and `_AFXDLGS_INLINE` from afxwin1/2.inl, afx.inl, afxdlgs.inl, afxcoll.inl and afxdisp.inl was compiled into windas.exe as an out-of-line static copy. For each function below, `decomp/raw` shows a body that is one wrapper call around a Win32 API or a single member. That matches the MFC 4.2 inline definition, so none of them gets a source file or a tag. The modern MFC headers in `src/ui` produce the same inlines.

| Address | Inline | Body evidence (decomp/raw) |
|---|---|---|
| 0x415560 | CFont::CreateFont | `Attach(::CreateFontA(14 args))` |
| 0x4153c0 / 0x415540 | CFont ctor / dtor | CGdiObject::CGdiObject / ~ (0x4154b0 → DeleteObject) |
| 0x4154b0 / 0x408590 | CGdiObject dtor / GetSafeHandle | `DeleteObject()` / `this ? m_hObject : NULL` |
| 0x4155f0 | CWnd::SetFont | `SendMessageA(m_hWnd, WM_SETFONT, GetSafeHandle(), bRedraw)` |
| 0x40ae50 | CWnd::SendMessage | `SendMessageA(m_hWnd, msg, w, l)` |
| 0x4388a0 / 0x4388c0 | CWnd::GetWindowRect / GetClientRect | `::GetWindowRect` / `::GetClientRect(m_hWnd, r)` |
| 0x4466e0 / 0x4085c0 / 0x41db60 | CWnd::GetParent / GetFocus / GetMenu | `CWnd::FromHandle(::GetParent(m_hWnd))`, `FromHandle(::GetFocus())`, `CMenu::FromHandle(::GetMenu(m_hWnd))` |
| 0x444c50 | CWnd::UpdateWindow | `::UpdateWindow(m_hWnd)` |
| 0x406e40 / 0x406e60 | CWnd::BeginModalState / EndModalState | `::EnableWindow(m_hWnd, FALSE/TRUE)` |
| 0x4388e0 / 0x406e30 | CWnd::OnTimer / DoDataExchange | `Default()` / empty |
| 0x41db00 / 0x41db30 | CMenu::GetSubMenu / RemoveMenu | `FromHandle(::GetSubMenu(m_hMenu, n))` / `::RemoveMenu(m_hMenu, ...)` |
| 0x438900 | CDialog::Create(UINT, CWnd*) | `Create(MAKEINTRESOURCE(id), parent)` |
| 0x406e80, 0x4085e0, 0x408630, 0x4086b0, 0x40b7b0, 0x415620, 0x415670 | CComboBox / CStatic / CButton / CListBox / CProgressCtrl / CEdit / CScrollBar ctors | each is `CWnd::CWnd(this)` |
| 0x406ed0 / 0x406f00 / 0x406f30 | CComboBox::GetCurSel / InsertString / ResetContent | SendMessageA CB_GETCURSEL 0x147 / CB_INSERTSTRING 0x14a / CB_RESETCONTENT 0x14b |
| 0x408700 / 0x408730 / 0x408790 | CListBox::GetCurSel / SetCurSel / ResetContent | LB_GETCURSEL 0x188 / LB_SETCURSEL 0x186 / LB_RESETCONTENT 0x184 |
| 0x408680 | CButton::SetCheck | BM_SETCHECK 0xf1 |
| 0x40b800 / 0x40b840 | CProgressCtrl::SetRange / SetPos | PBM_SETRANGE 0x401 `MAKELPARAM(lo,hi)` / PBM_SETPOS 0x402 |
| 0x415710 / 0x4156e0 / 0x4156c0 | CScrollBar::SetScrollRange / SetScrollPos / GetScrollPos | `::SetScrollRange/SetScrollPos/GetScrollPos(m_hWnd, SB_CTL=2, ...)` |
| 0x41dac0 | CRect::CRect() | `return this` (uninitialised) |
| 0x406dc0 / 0x4387e0 / 0x410b20 / 0x410b40 | CString::Compare / GetAt / GetLength / GetData | `_mbscmp(m_pchData, s)` (0x406de0) / `m_pchData[i]` / `GetData()->nDataLength` / `m_pchData - 12` |
| 0x43aae0..0x43ab60 | CTime::GetYear / GetMonth / GetDay / GetHour / GetMinute | `GetLocalTm(NULL)->tm_year + 1900`, `tm_mon + 1`, `tm_mday`, `tm_hour`, `tm_min` |
| 0x445b30 | CArchive::IsStoring | `(m_nMode & CArchive::load) == 0` |
| 0x415410 / 0x415460 / 0x406d30 / 0x406d90 / 0x406d80 | CObject ctor / dtor / Serialize / Dump / AssertValid | set vtable 0x450c34 / set vtable / empty / empty / empty (release build) |
| 0x419810 / 0x419910 / 0x419890 | CFileException ctor / dtor, CException dtor | `CException(); m_strFileName = name` / `~CString(+0x10); ~CException` |
| 0x41ca90 | CFileDialog::~CFileDialog | `~CString(m_strFilter +0xb0); ~CCommonDialog` (implicit dtor, afxdlgs.h) |
| 0x406d60 | operator new | the CRT/MFC thunk that every `new` in the exe calls |

UNSURE: 0x419890 (`CException::~CException`) and 0x41ca90 are compiler-generated destructors rather than written inlines. They need no source either way.

### Smoke test (wave 3)
`build/ui/windas_rebuild.exe /noport /root:<original>/windas` was started three times. Each time WM_COMMAND was posted for About (0xE140), Config (0x8004) or UMT Init (0x8015), and the process was closed by PID. Every dialog opened ("About WINDAS", "Configuration", "UMT INIT"). Nothing was clicked, no port was opened, and no dialog whose OnInitDialog talks to the monitor was opened (Save, Load, FactPreset, Expert and Control SG all do).

## Wave 4: the remaining dlgdata dialogs, Expert handlers, cross-area cleanups

### Dialogs wired
All seven shells that were TODO stubs in `dialogs.cpp` now live in `DataDlgs.h/.cpp` and forward to the
dlgdata logic (maint_dlgs, mpu_viewer_dlgs, model_sel_dlg), exactly like the wave 3 shells: CPasswordDlg (109),
CEtiDlg (110), CModelSelDlg (130), CFailureDlg (132), CMaintenanceDlg (134), CMpuDlg (138), CViewerDlg (140).
`dialogs.h/.cpp` now holds only `DoModalChecked`. The rest of the UI opens them through `dlg_run.h`
(`RunModelSelDlg`, `RunFailureDlg`, `RunMaintenanceDlg`, `RunMpuDlg`, `RunViewerDlg`). CMainFrame, CWINDASView
(F2) and CStepDlg (`RunFailureDialog`) call those. `RunModelSelDlg` moved from MainFrm.cpp/.h.
- Message maps and event sinks come from the logic's `GetMessageMap` / `GetEventSinkMap` tables. Failure, Maintenance,
  Mpu, Viewer and ModelSel gained the `ON_WM_CTLCOLOR` entries the stubs lacked. ModelSel's sink 0x4517d8 has grid
  1102 Click (-600) -> OnClickGrid and DblClick (-601) -> SelectModelRow. Password and Eti have empty maps
  (0x451aa0 / 0x4506a8).
- PreTranslateMessage (Failure, Maintenance, ModelSel) passes `(message, wParam)` to the logic. 1 = eaten.
- New globals in DataDlgs.cpp: `MaintGlobals` (0x45fe64/60) and `ViewerGlobals` (0x4606d8/dc).
  `DlgGlobals::stateFlag46058e` is filled from `g_app.unrelatedStateFlag`.
- CExpertDlg: the 10 TRACE stubs (H/V +/-, polarity, Sync, ReleaseVer, grid KeyDown/KeyPress) now forward to the
  logic. The view gained GridSetCellAlignment / GridGetCol / GridGetText / GridSetRowSel. The ctor passes
  `&g_releaseInfo` (IReleaseInfo*).
- CAboutDlg::RunPasswordDlg returns `CPasswordDlg::ok() == 1` ("GET_ETI"). RunEtiDlg sets `m_logic.hours`.

### Host (apphost)
- **IServiceSgOps** = `CServiceSgOps` (DataDlgs.h), one per Failure/Maintenance dialog, so that CManualSgDlg opens over that
  dialog. It forwards to `CWinDasHost::SgGetType / ModelSelectTiming / SgLoadTimingFromModel` (the mdl+0xfb8
  current timing, as CPrcHostImpl does) `/ SgSetTimingModeNo` (SgTiming::modeNo +0x20) `/ SgOutput`.
- **IModelSelOps** = `CModelSelOpsAdapter`. EcsSetType goes to `windas::EcsSetType`. SaveLastModelToRegistry first copies the
  dialog's `DlgGlobals::modelName / mdlFile` into `g_app.strModelName / strMdlFile`. ReloadCurrentModel goes to
  `windas::ReloadCurrentModel` and then refreshes the DlgGlobals copy. The ModelDbContext is `UiModuleDir()` (so
  `/root:` applies) with the real service-key environment.
- **IReleaseInfo::ReadRecords** = `CWinDasHost::ReleaseRecords()`: GetReleaseCount(1) + ReadReleaseRecords, fields at
  +0/+0xf/+0x1f of each 0x33-byte slot. DEVIATION: each field read stops at the slot end as well as at the NUL.
  The original passes the raw pointer to SetText.
- DEVIATION (as in wave 3): Failure, Maintenance, Mpu and Viewer refuse to open with no model loaded
  (`UiNoModelMessage`). ModelSel needs no model.

### Tags
The ctor, dtor, scalar dtor, DDX, GetMessageMap/_GetBase, GetEventSinkMap and OnCtlColor of the seven dialogs are
already tagged in the dlgdata logic classes (dlgdata wave 3), so the shells do not repeat them. The coordinator's final
sweep (docs/rebuild_app.md "Final sweep", "Left: counterparts in src/ui") is done. Each function was byte-checked
with capstone against windas.exe.bak:
- scalar deleting destructors (`call ~X; and eax,1; je; push; call 0x406d40; ret 4`): CConfigDlg 0x406d00,
  CExpertDlg 0x4109f0, CAboutDlg 0x444c20 (DataDlgs.cpp), CMainFrame 0x41da30, CProcSelDlg 0x42d2e0, CWINDASView 0x446670,
  CMSFlexGrid 0x40ae20 (msflexgrid.h). Each is tagged on its class's destructor.
- CWINDASView 0x446141 `GetField1C0` (`mov eax,[ecx+0x1c0]; ret`, added as a const accessor of m_self) and 0x4462b9
  `EmptyVirtual62` (empty, `ret 4`).
- $E1..$E4 quartets, tagged on the global definitions: g_fontFactPreset 0x410b60.. (apphost.cpp UiCourierFont),
  g_fontProcSel 0x42a7b0.. (ProcSelDlg.cpp), g_stepFonts 0x42d310.. (5 CFonts 0x4602d0..0x4602b0, StepDlg.cpp g_fLog..),
  g_fontStepBig 0x42d39f.. (g_fRbName), g_strPrcPath 0x43d83e.. and g_strPrcDir 0x43d87d.. (procsel_logic.cpp), theApp
  0x443d6b.. (WINDAS.cpp).
`python -I tools/coverage.py --remaining` now lists nothing (1001 of 1001, 100.0% of bytes).

### Cross-area cleanups
- **CtlColorResult**: one definition, in the new `src/core/dlgdata/ctl_color.h` (fields `custom, transparent,
  setTextColor, textColor, brushColor`, helper `MakeCtlColor(transparent, textColor or -1, brush)`), included by both
  `dlgdata/dlg_common.h` and `dlgpreset/preset_dlg_common.h`. It is a separate header because the two common headers
  still both define kIDOK.. and so cannot be included together. The dlgpreset OnCtlColor handlers (fact_preset_dlg,
  fact_preset_simple_dlg, sg_dlgs), their tests and PresetDlgs.cpp use the dlgdata field names. Same values as before.
  The `/DCtlColorResult=PresetCtlColorResult` flag is gone from build.ps1.
- **CContSgPatternDlg**: the dlgpreset copy (sg_dlgs) is the complete one (it also has GetMessageMap, _GetBase and
  DDX, uses PresetDlgEnv, and is the one wired into the UI). The app copy had no tags of its own. `src/core/app/cont_sg_pattern.h/.cpp`
  were deleted, along with the build.ps1 exclusion. The Makefile picks files up by wildcard, so it needed no change. The
  app tests that used the app copy were reworked: the G1 0xCDCD "hidden" test and the CR1 zero-table test moved to
  tests/dlgpreset (`cont_sg_pattern_g1_table_is_cdcd_all_hidden`, `..._g1_cdcd_call_writes_handle_cdcd`,
  `..._cr1_zero_table_hidden`). The wire-level facts stay in tests/app as plain `g_pEcs->WriteReg` tests
  (`cont_sg_pattern_g1_cdcd_call_writes_reg_205` keeps its name for the rebuild_app.md reference, and
  `cont_sg_pattern_cr1_zero_table_noop`). docs/rebuild_app.md and layouts/app.h still mention the app files. They
  belong to the app area and were left unchanged.

### Build / checks
`build.ps1 -Clean -Rc`: 0 warnings, 0 errors. `make_rc.py --verify`: 0 differences. `res_roundtrip.py compare`:
60/60 identical.

### Smoke test (wave 4)
Each run was `windas_rebuild.exe /noport /root:original\windas`, with WM_COMMAND posted to the main window and the
process closed by PID afterwards (scripts in the session scratchpad). The registry SG type is 8 (MANUAL) and the
model is GDM-FW900.
- Model Sel (0x8003): the grid is filled from mdlsel.ins (CPD-G200 ... with the CH/CUSTOMER/VER columns) and has the
  dialog colours. No selection was made.
- Failure (0x8009) and Maintenance (0x8007): CManualSgDlg opens first, as the original does for MANUAL SG. It showed
  "Prime Mode", GTF_107KHz 1920 x 1200, so modeNo 0xC9 and the model's default timing are applied. OK on it (CDialog::OnOK
  only) is followed by MonitorEnterService on the null transport, the "Can't connect the Monitor" box, and the dialog
  closes via OnOK.
- Mpu (0x800E): the same "Can't connect" box (EnterService on the null transport). No write was attempted.
- Viewer (0x800D): the Open dialog appeared. A copy of the owner's Fw900.dat was opened (read only). The block list
  showed REG, SCAP(limit), ... and a double-click on block 1 listed "LABEL = REG", "1:G2 :149", ...
- Expert (0x8010) also stops at "Can't connect" with /noport, so Release Ver could not be clicked in the UI.
- Password / Eti: a synthetic WM_RBUTTONDOWN posted over the About icon did not reach the hidden handler (MSG.pt
  timing), so neither dialog was opened in the UI. ETI also needs a register read. Both are covered only by the
  dlgdata logic tests.
Nothing was sent: no COM port was opened in any run.
