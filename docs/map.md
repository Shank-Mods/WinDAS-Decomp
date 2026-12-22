# WinDAS program map (Phase 1)

Source: `original/windas/windas.exe.bak` only. Produced by `tools/rsrc_dump.py` (output in
`docs/dump_rsrc.txt`) and `tools/msgmaps.py` (full output in the appendix), plus reading Ghidra's
`decomp/raw`. Confidence: **sure** = read in code / data structure verified; **likely** = strong
evidence, not every path traced; **guess** = name from context only. Anything marked UNSURE says why.

Regenerate:
```
python -I tools/rsrc_dump.py original/windas/windas.exe.bak > docs/dump_rsrc.txt
python -I tools/msgmaps.py   original/windas/windas.exe.bak decomp
```

## 1. Resources at a glance

- One menu (IDR_MAINFRAME 128), one accelerator table (the AppWizard file/edit keys plus one dead
  Alt+Q; F2/F3/F5/F6 are handled in `CWINDASView::PreTranslateMessage`, see section 3), one toolbar
  (AppWizard default).
- Accelerator table 128 (session 5 correction: `tools/rsrc_dump.py` used to swap FCONTROL 0x08 and FALT
  0x10, so earlier copies of this file and of dump_rsrc.txt said Alt+ for Ctrl+ and the reverse; checked
  against the raw ACCEL bytes of windas.exe.bak, e.g. `0b 00 43 00 22 e1` = VIRTKEY|NOINVERT|CONTROL 'C'):

  | Keys | Command | fVirt |
  |---|---|---|
  | Ctrl+C, Ctrl+INSERT | ID_EDIT_COPY 0xE122 | 0x0b |
  | Ctrl+N | ID_FILE_NEW 0xE100 | 0x0b |
  | Ctrl+O | ID_FILE_OPEN 0xE101 | 0x0b |
  | Ctrl+P | ID_FILE_PRINT 0xE107 | 0x0b |
  | Ctrl+S | ID_FILE_SAVE 0xE103 | 0x0b |
  | Ctrl+V, Shift+INSERT | ID_EDIT_PASTE 0xE125 | 0x0b / 0x07 |
  | Ctrl+X, Shift+DELETE | ID_EDIT_CUT 0xE123 | 0x0b / 0x07 |
  | Ctrl+Z, Alt+BACK | ID_EDIT_UNDO 0xE12B | 0x8b (0x0b + FLAST, last entry) / 0x13 |
  | F6, Shift+F6 | ID_NEXT_PANE 0xE150 / ID_PREV_PANE 0xE151 | 0x03 / 0x07 |
  | **Alt+Q** | 0x8011 (no handler anywhere: dead) | 0x13 |
- 25 dialog templates. All captions are English; dialogs 141, 143, 153 are tagged LANG_JAPANESE and use
  the Japanese "MS P Gothic" font, with "ｷｬﾝｾﾙ" (Cancel) in Shift-JIS-derived half-width katakana.
- Three dialogs host an **MSFlexGrid** ActiveX control (CLSID `{6262D3A0-531B-11CF-91F6-C2863C385E30}`):
  130 Model Sel, 141 Manual SG Parameter, 143 Expert, 153 Dcnv Adjustment Point.
- The string table is AppWizard boilerplate plus control-name strings `IDC_SC1..8`, `ED1..8`, `ST1..8`,
  `ED_BJ1..5` at IDs 137-165. These IDs collide with the dynamic button IDs 129-158 used by the Cont SG
  and Step by Step dialogs, so msgmaps.py prefers dialog controls over string-table hits.

## 2. Class list

All 23 `AFX_MSGMAP` structs in the binary were found (23 entry arrays, none orphaned); each one maps to
exactly one vtable through its `GetMessageMap` virtual (vtable slot 12 in every class). There is no RTTI;
only CMainFrame, CWINDASDoc and CWINDASView have CRuntimeClass names (DECLARE_DYNCREATE). The CDialog
subclasses inherit `CDialog::GetRuntimeClass`, so their names below are proposals.

The source-file column comes from matching/tu_map.md: the 52 user objects are linked in alphabetical file
order, so every boundary is sure, but most file names are proposals (sure only for MainFrm/WINDAS*/EcsFormat;
"(guess)" where the name is only pinned by its alphabetical neighbours).

"ctor" is the function that stores the vtable and calls the MFC base constructor; "dtor" is the other
vtable-store site (the non-deleting destructor). The IDD is the literal passed to `CDialog::CDialog`.

| Proposed class | Base | vtable | msgmap | ctor | dtor | IDD | Caption / evidence | conf | source file (tu_map.md) |
|---|---|---|---|---|---|---|---|---|---|
| `CWINDASApp` | CWinApp | 0x452328 | 0x452258 | 0x443d4a | - | - | `InitInstance` = vtable slot 22 = 0x443daa (registers the doc template) | likely (AppWizard name; no string) | WINDAS.cpp |
| `CMainFrame` | CFrameWnd | 0x451440 | 0x4511f8 | 0x41cb9b | 0x41cd18 | - | CRuntimeClass "CMainFrame" | sure | MainFrm.cpp |
| `CWINDASDoc` | CDocument | 0x452500 | 0x4524c8 | 0x444d08 | 0x4451ad | - | CRuntimeClass "CWINDASDoc" | sure | WINDASDoc.cpp |
| `CWINDASView` | CFormView | 0x452698 | 0x4525d0 | 0x445c2b | 0x445ce3 | 101 | CRuntimeClass "CWINDASView"; form shows Model Name / File Name | sure | WINDASView.cpp |
| `CAboutDlg` | CDialog | 0x4523cc | 0x4522d8 | 0x444009 | 0x4440e2 | 100 | "About WINDAS"; holds hidden Debug/Log switches (section 4.7) | sure | WINDAS.cpp |
| `CContSgPatternDlg` | CDialog | 0x450180 | 0x44fe90 | 0x4087c0 | (slot1 0x409d90) | 102 | "Cont SG", 30 buttons Patn1..Patn30; used when SG = eVilla | likely | ContSgPatternDlg.cpp |
| `CFactPresetSimpleDlg` | CDialog | 0x450e60 | 0x450dc8 | 0x415740 | 0x415cb7 | 108 | "Factory Preset" without the timing list; used when SG = eVilla | likely | FactPresetDlg2.cpp (guess) |
| `CPasswordDlg` | CDialog | 0x451ac0 | (none, CDialog's) | 0x42a4e0 | - | 109 | "Password"; only opened from CAboutDlg | likely | PasswordDlg.cpp |
| `CEtiDlg` | CDialog | 0x4506c8 | (none) | 0x40eb10 | - | 110 | "ETI", "Elapsed Time : [H]" | likely | EtiDlg.cpp |
| `CUmtInitDlg` | CDialog | 0x452050 | 0x452018 | 0x43fec0 | (slot1 0x440450) | 111 | "UMT INIT", Go + progress bar | likely | UmtInitDlg.cpp |
| `CModelSelDlg` | CDialog | 0x451860 | 0x4517a0 | 0x422a55 | 0x422dd3 | 130 | "Model Sel", FlexGrid list of models | sure | ModelSelDlg.cpp |
| `CConfigDlg` | CDialog | 0x44f768 | 0x44f6d0 | 0x405edb | 0x4060f7 | 131 | "Configuration": SG Name / Ecs Port / SG ISA No. / SG Port combos | sure | ConfigDlg.cpp |
| `CFailureDlg` | CDialog | 0x450f88 | 0x450f38 | 0x4186c0 | 0x4188ca | 132 | "Failure", listbox + Refresh | sure | FailureDlg.cpp |
| `CFactPresetDlg` | CDialog | 0x450b30 | 0x450a80 | 0x410b9f | 0x41117e | 133 | "Factory Preset" with Timing list, 8 scrollbars | sure | FactPresetDlg.cpp |
| `CMaintenanceDlg` | CDialog | 0x4516c0 | 0x451640 | 0x420510 | 0x420750 | 134 | "Maintenance": Degauss / Aging / Power, Monitor ID / Factory ID | sure | MenteDlg.cpp (guess) |
| `CStepDlg` | CDialog | 0x451db8 | 0x451cc0 | 0x42d584 | 0x42dd67 | 135 | "Step by Step": the procedure (.prc) runner | sure | ProcStepDlg.cpp (guess) |
| `CSaveDataDlg` | CDialog | 0x451f20 | 0x451eb8 | 0x43abd3 | 0x43ae13 | 136 | "Save": monitor -> file | sure | SaveDataDlg.cpp |
| `CLoadDataDlg` | CDialog | 0x451108 | 0x4510a0 | 0x419970 | 0x419bb0 | 137 | "Load": file -> monitor | sure | LoadDataDlg.cpp |
| `CMpuDlg` | CDialog | 0x4519a8 | 0x451940 | 0x425f70 | 0x42618c | 138 | "Mpu", "MPU All data" | likely | MpuDlg.cpp |
| `CControlSgDlg` | CDialog | 0x44fb58 | 0x44f910 | 0x406f60 | 0x4071a1 | 139 | "Control SG": timing list + pattern/colour/invert radios | sure | ControlSgDlg.cpp |
| `CViewerDlg` | CDialog | 0x452180 | 0x452130 | 0x442060 | 0x44227c | 140 | "Viewer": two listboxes, File Name | likely | ViewerDlg.cpp |
| `CManualSgDlg` | CDialog | 0x451560 | (none) | 0x41e16d | - | 141 | "Manual SG Parameter": "Confirm input signal matches these parameters" | likely | ManualSgDlg.cpp |
| `CProcSelDlg` | CDialog | 0x451be8 | 0x451b98 | 0x42a7ef | 0x42aa01 | 142 | "Procedure Select" | sure | ProcSelDlg.cpp |
| `CExpertDlg` | CDialog | 0x4509a8 | 0x4507a0 | 0x40ec80 | (slot1 0x4109f0) | 143 | "Expert": Viewer / Down timing / Timing Edit / H+- V+- / Read / Write | sure | ExpertDlg.cpp |
| `CDownloadTimingDlg` | CDialog | 0x4504f0 | 0x4504a0 | 0x40ae80 | (slot1 0x40b6f0) | 144 | "Download Timing Data" | likely | DownloadTimingDlg.cpp |
| `CDcnvPointDlg` | CDialog | 0x4502f8 | 0x450260 | 0x40a630 | (slot1 0x40acd0) | 153 | "Dcnv Adjustment Point"; constructed as a member inside `CStepDlg` | likely | DcnvPointDlg.cpp |

Dialog template 101 is the CWINDASView form, not a dialog class.

### CDialog virtual overrides (slot numbers are MFC42 CDialog vtable slots)
Slot 35 `DoDataExchange`, 38 `PreTranslateMessage`, 49 `OnInitDialog`, 51 `OnOK`, 52 `OnCancel`,
17 `GetEventSinkMap` (FlexGrid event sinks). Slot names were taken from MFC thunks sitting in the same
slot in sibling classes (sure). **Every CDialog subclass here has exactly 54 slots (0..53)**, the MFC 4.2
CDialog count (matching/vtables_ordered.md). An earlier version of this file reported a "slot 54" in four
classes (CExpertDlg, CFactPresetSimpleDlg, CProcSelDlg, CViewerDlg). That word is not a virtual: MSVC puts
the next class's `AFX_MSGMAP` {pfnGetBaseMap, lpEntries} right after these vtables, and its first dword is
a .text pointer. The four values are the next TU's `_GetBaseMessageMap`: 0x411b1f
`CFactPresetDlg::_GetBaseMessageMap`, 0x418a9e `CFailureDlg::_GetBaseMessageMap`, 0x42e3cd
`CStepDlg::_GetBaseMessageMap`, 0x443d30 `CWINDASApp::_GetBaseMessageMap` (sure; see also tu_map.md
point 5).

| Class | OnInitDialog | OnOK | OnCancel | PreTranslateMessage | DoDataExchange |
|---|---|---|---|---|---|
| CConfigDlg | 0x406327 (HASP check) | 0x406b22 | 0x406c94 | - | 0x406298 |
| CControlSgDlg | 0x4073ce | 0x408257 | - | 0x4082d3 | 0x407342 |
| CContSgPatternDlg | 0x408d1f | - | - | - | 0x408a29 |
| CDcnvPointDlg | 0x40a763 | - | - | - | 0x40a6d4 |
| CDownloadTimingDlg | 0x40afa7 | 0x40b603 | - | - | 0x40af18 |
| CExpertDlg | 0x40eeca | 0x40f8bb | - | - | 0x40ed96 |
| CFactPresetDlg | 0x411b39 | 0x413e63 | - | 0x4145bc | 0x41169c |
| CFactPresetSimpleDlg | 0x41652d | - | - | 0x417bc2 | 0x416165 |
| CFailureDlg | 0x418ab8 | 0x418ebe | - | 0x418fe5 | 0x418a59 |
| CLoadDataDlg | 0x419e1b | 0x41c9ed | 0x41c903 | - | 0x419d75 |
| CMaintenanceDlg | 0x4209d3 | 0x42141b | - | 0x421526 | 0x420915 |
| CModelSelDlg | 0x423092 | 0x423809 | 0x4237f6 | 0x42460c | 0x423018 |
| CMpuDlg | 0x4263bc | 0x4271cb | - | - | 0x42632d |
| CProcSelDlg | 0x42abbe | 0x42d197 | 0x42d1bc | - | 0x42ab76 |
| CStepDlg | 0x42e3e7 | 0x435134 | 0x435147 | 0x437a15 | 0x42e341 |
| CSaveDataDlg | 0x43b07e | 0x43d71f | - | - | 0x43afd8 |
| CUmtInitDlg | - | - | - | - | 0x43ff31 |
| CViewerDlg | 0x442494 | - | 0x443c5c | - | 0x44241d |
| CAboutDlg | 0x444312 | 0x44445f | - | 0x44459e | 0x4441c4 |

Other virtuals: CMainFrame `PreCreateWindow` 0x41ce7a; CWINDASView `OnInitialUpdate` 0x445e2a,
`PreTranslateMessage` 0x44631e, `DoDataExchange` 0x445d82; CWINDASDoc slot 2 (`Serialize`) 0x4453ed,
slots 24/25/30 = 0x445b50/0x445b70/0x4453cd (UNSURE which CDocument virtuals; not needed yet).

### Non-MFC classes found while tracing (no message maps)

| Class | ctor | vtable | Notes | conf | source file (tu_map.md) |
|---|---|---|---|---|---|
| `CSerialPort` | 0x4052f7 | 0x44f6c4 | already in NAMES.md | likely | Comm.cpp (guess) |
| `CEcsPort` : CSerialPort | 0x40d96f | 0x4506a0 | already in NAMES.md; 64x0x98 command table | sure | EcsFormat.cpp (**sure**: string "shortPacetGet in EcsFormat.cpp") |
| `CEcsBus` : CEcsPort | 0x40bea0 | 0x45069c | allocates item tables (4000x0x24 at +0x448, 100x0x20 at +0x44c, 256x0x10 at +0x450, 256x0x24 at +0x454); owns the raw/direct register methods (WriteRegRaw/ReadRegRaw, ex "ReadItem/WriteItem" layer) | likely (name guess) | EcsDevice.cpp (guess) |
| `CEcsMonitor` : CEcsBus | 0x40b870 | 0x450698 | sets its vtable; created with `new(0x85c)` by the Doc ctor, port number from registry `ECS_PORT`. Session 5: ReadReg 0x40b8d0 / WriteReg 0x40ba83 / ReadRegDirectH 0x40bc39 lie in this class's object (Ecs.cpp), so NAMES.md now names them `CEcsMonitor::` (likely) | likely (name guess) | Ecs.cpp (guess) |
| `CMdlData` | 0x41ea70 | 0x45163c | 0x8c00-byte buffer at +4; load 0x41f4ff | likely | MdlData.cpp |
| `CChsData` | 0x404950 | 0x44f6bc | 0x974-byte buffer; load 0x404e68 | likely | ChsData.cpp |
| `CStdData` | 0x43f9f0 | 0x452010 | 0x404c-byte buffer; load 0x43fc13 | likely | StdData.cpp |
| `CGlobals` (stack helper) | 0x43d912 / dtor 0x43d929 | **0x451ff8** | constructed on the stack all over the code; its static setters fill the globals below. (Session 5 fix: this table said 0x451eb4, which is CReleaseFile's vtable.) | guess | Service.cpp (guess) |
| `CSgCtrl` (stack helper) | 0x43eb40 / dtor 0x43eb57 | 0x451ffc | signal-generator wrapper; `GetSgType` 0x43eb6b returns the SG Name index; all of 0x43eb6b..0x43f626 are `__thiscall` members (SgOpen, SgApply, SgReset ...) | likely | SgCtrl.cpp (guess) |
| `CMdlSelCya` | 0x404330 | 0x44f6b8 | mdlsel.cya reader (name invented) | likely | Chassis.cpp (guess) |
| `CNibbleCodec` | 0x4050c0 | 0x44f6c0 | NibbleSwapEncode/Decode (name invented) | guess | Codec.cpp (guess) |
| `CMdlSelCmm` | 0x405530 | 0x44f6c8 | mdlsel.cmm reader | likely | ComType.cpp (guess) |
| `CMdlSelCus` | 0x40a020 | 0x450258 | mdlsel.cus reader | likely | Customer.cpp (guess) |
| `COleFont` | (inline 0x42a120) | - | ClassWizard MSFlexGrid font wrapper, no callers | likely | font.cpp |
| `CHelpTextFile` | 0x4192f0 | 0x451060 | dashlp.txt / catshlp.txt reader (name invented) | likely | Help.cpp (guess) |
| `CMsgFile` | 0x421774 | 0x451798 | windas_*.msg reader (name invented) | guess | Message.cpp (guess) |
| `CMdlSelMai` | 0x422350 | 0x45179c | mdlsel.mai reader | likely | MiconVer.cpp (guess) |
| `CModelDb` | 0x424730 | 0x451938 | model database mdlsel.sel/.ins | likely | ModelSelDb.cpp (guess) |
| `CModelDisplayTable` | 0x4258a0 | 0x45193c | model display table | likely | ModelSelDisp.cpp (guess) |
| `CMSFlexGrid` : CWnd | CreateObject 0x428250 | 0x4503d0 | ClassWizard wrapper (~165 InvokeHelper methods) | sure | msflexgrid.cpp |
| `CServiceKey` | 0x42a140 | 0x451a98 | srvkey.key search | likely | PassKey.cpp (guess) |
| `CPicture` | - | - | ClassWizard wrapper, 6 accessors, no callers | likely | picture.cpp |
| `CReleaseFile` | 0x439d50 | 0x451eb4 | windas.rls / serv.exp reader (name invented) | guess | Release.cpp (guess) |
| `CSgModeGuard` | 0x43f670 | 0x45200c | MdlEnterSgMode/MdlExitSgMode | guess | SgMode.cpp (guess) |
| (free functions) | - | - | Astro VG driver 0x401000..; Quantum Data driver 0x438930..; VTG driver 0x440480.. | - | AstroSg.cpp / QdSg.cpp / VgVtg.cpp (guess) |

The three data classes have one-slot vtables (scalar deleting destructor) and a single heap buffer:
`GetData()` = `return this->buf` (0x41eabf, 0x40499f, 0x43fa72).

## 3. Every menu command and how it is routed

Command routing in MFC SDI goes view -> doc -> frame -> app, so the "owner" column is the class whose
map has the entry. All IDs from `MENU 128`. Handler addresses are from the message maps (sure); the
"reaches" column is from a call-graph walk over decomp/raw (R = `CEcsBus::ReadItem` 0x40b8d0,
W = `CEcsBus::WriteItem` 0x40ba83, both end in `CEcsPort::Transact` 0x40dab2). Dialogs started with
`DoModal` are followed through their virtual overrides by hand.

| Menu path | ID | Owner | Handler | Does | Reaches Transact |
|---|---|---|---|---|---|
| Set up > Model Sel (F2) | 0x8003 | CMainFrame | 0x41cec8 | `CModelSelDlg` (130) DoModal | no (loads files only) |
| Set up > Config (F3) | 0x8004 | CMainFrame | 0x41cf30 | `CConfigDlg` (131) DoModal | no |
| Set up > Exit | 0xE141 | CWinApp (MFC default) | - | MFC `OnAppExit` | - |
| Adjustment > Fact_preset (F5) | 0x8005 | CMainFrame | 0x41cf98 | first scans a 0x96-byte-record table for a type-0x15 entry named like the current model and shows its text instead (UNSURE: which object owns that table, Ghidra lost `this`); SG = eVilla(9) -> `CFactPresetSimpleDlg` (108), else `CFactPresetDlg` (133) | yes, R+W (OnInitDialog -> 0x43dab2 connect; HScroll/Save/Restore write) |
| Adjustment > Cont_SG (F6) | 0x8006 | CMainFrame | 0x41d13d | SG = MANUAL(8) -> error box; SG = eVilla(9) -> `CContSgPatternDlg` (102); else `CControlSgDlg` (139) | 102: yes, W (each Patn button); 139: W in OnInitDialog/OnOK |
| Adjustment > Maintenance | 0x8007 | CMainFrame | 0x41d2d2 | `CMaintenanceDlg` (134) | yes, R+W (Degauss, Power, Aging buttons) |
| Adjustment > Touch up | 0x8012 | CMainFrame | 0x41d3ab | `g_procMode = 2`, `CProcSelDlg` (142) | yes, via CStepDlg |
| Adjustment > Procedure | 0x8008 | CMainFrame | 0x41d33a | `g_procMode = 1`, `CProcSelDlg` (142) | yes, via CStepDlg |
| Adjustment > DCnv | 0x8013 | CMainFrame | 0x41d67f | `g_procMode = 3`, `CProcSelDlg` (142) | yes, via CStepDlg |
| Adjustment > Failure | 0x8009 | CMainFrame | 0x41d26a | `CFailureDlg` (132) | yes, R+W (OnInitDialog, Refresh) |
| File > Load Data to Set | 0x800B | CMainFrame | 0x41d41c | `CLoadDataDlg` (137) | yes, W (Go -> 0x41b858 -> WriteItem) |
| File > Save Data to File | 0x800C | CMainFrame | 0x41d484 | `CSaveDataDlg` (136) | yes, R (Go -> 0x43c6db -> ReadItem) |
| File > MPU | 0x800E | CMainFrame | 0x41d554 | `CMpuDlg` (138) | yes, R+W (Go -> 0x4264ea) |
| File > UMT Init | 0x8015 | CMainFrame | 0x41d975 | `CUmtInitDlg` (111) | yes, W (Go 0x43ff90) |
| Help > Expert | 0x8010 | CMainFrame | 0x41d5bc | `CExpertDlg` (143) | yes, R (Read, Timing Edit), W (Write) |
| Help > Version | 0xE140 | CWINDASApp | 0x4442b1 | `CAboutDlg` (100) | only via the hidden ETI path |
| (no menu item) | 0x800D | CMainFrame | 0x41d4ec | `CViewerDlg` (140). UNSURE how it is reached: no menu item, accelerator or toolbar button has 0x800D | no |
| (accelerator Alt+Q) | 0x8011 | - | none | no message-map entry for 0x8011 anywhere: dead accelerator (session 5: Alt, not Ctrl; fVirt 0x13) | - |
| ID_FILE_OPEN (Ctrl+O, toolbar) | 0xE101 | CWINDASDoc | 0x445402 | `CFileDialog("Model FILE (*.mdl)")` then `LoadModel` | no |
| ID_FILE_NEW / PRINT_SETUP | 0xE100/0xE106 | CWINDASApp | MFC thunks | `CWinApp::OnFileNew` / `OnFilePrintSetup` | - |
| ID_FILE_PRINT / PREVIEW | 0xE107-9 | CWINDASView | MFC thunks | `CView::OnFilePrint(Preview)` | - |

Update-UI handlers (enable/disable): Expert 0x41d624 (enabled iff `g_bExpert`), DCnv 0x41d6f0 (enabled
iff the model lists a `dcnv.PRC`), Failure 0x41d895 (iff `*chs+0x2b8 != 0`), Fact_preset 0x41d907
(chs byte +0x1c3), Maintenance 0x41d93e (chs byte +0x1c4), UMT Init 0x41d9d8 (mdl word +0x8bfc in 1..30).
So the chassis file decides which menu entries are live. (sure for the tests; field meaning guess)

Function keys: the accelerator table has no F2-F6. `CWINDASView::PreTranslateMessage` 0x44631e maps
F2 -> 0x446455 (Model Sel), F3 -> 0x4464bd (Config), F5 -> 0x446525 (always `CFactPresetDlg`, no
eVilla test, unlike the menu), F6 -> 0x44658d (Cont SG, same SG test as the menu). (sure)
`CWINDASView` WM_KEYDOWN 0x4462d1 just shows two message boxes (one more for F2): looks like leftover
debug code. CMainFrame WM_KEYDOWN 0x41d656 only calls `CWnd::Default`.

## 4. Main flows

### 4.1 Startup
1. `CWINDASApp` ctor 0x443d4a (static object).
2. `InitInstance` 0x443daa: `AfxEnableControlContainer` (needed for MSFlexGrid), `Enable3dControls`,
   `SetRegistryKey("WINDAS")`, `LoadStdProfileSettings(4)`, `CSingleDocTemplate(128, CWINDASDoc,
   CMainFrame, CWINDASView)`, `ProcessShellCommand` (creates the doc, frame, view).
3. `CWINDASDoc` ctor 0x444d08 (runs inside step 2):
   - registry section `WINDAS` (under `HKCU\Software\WINDAS\WINDAS`): if its `INIT_OK` marker is
     not "INIT_OK" (first run; 0x406e00 is a CString `!=` helper) it writes the marker and the defaults
     `ECS_TYPE=1, ECS_PORT=1, SG_NAME=0, SG_PORT=0, SG_ISANO=0`; otherwise it reads them. (likely; the
     value name of the marker is a string at 0x45f5dc not decoded here)
   - `new CEcsMonitor(ECS_PORT)` -> doc+0x54. **This opens the COM port and configures 9600 8N1** (via
     the CEcsPort ctor). (sure)
   - `new CStdData` -> doc+0x60, `new CChsData` -> doc+0x5c, `new CMdlData` -> doc+0x58.
   - `EcsSetType(ECS_TYPE==1 ? 1 : 2)` (0x40eaac). Note: protocol.md lists 0x444d08 as "a second setter
     that picks 1 or 2 from a flag"; that flag is the registry `ECS_TYPE`, and 0x444d08 is the Doc ctor.
   - `CSgCtrl` set-up with SG_NAME / SG_PORT / SG_ISANO (0x43eb7c/0x43eb91/0x43eba6), then 0x43ec1a,
     0x43f198 (SG init, not traced).
   - `LoadModel(doc+0x68)` 0x44559e: reloads the previous model. UNSURE: doc+0x68 is still an empty
     CString here unless something set it first; `PREV_file` is written by 0x43e828 but its read-back
     was not found in this ctor.
   - HASP call `0x44674b(..., HASP_PASS1, HASP_PASS2, ...)`; result feeds `DAT_00460586`, used later by the
     Config dialog check.
4. `CWINDASView::OnInitialUpdate` 0x445e2a: copies the doc's four object pointers into globals through
   `CGlobals` setters (0x43d93d `g_pEcs`=doc+0x54, 0x43d97b std, 0x43d9a0 chs, 0x43da07 mdl), fills
   Model Name / File Name, centres an 800x600 window, warns if the screen is smaller, second HASP call.
5. Back in InitInstance: title "New Window DAS Program Release V" + last line of `windas.rls`
   (0x439fbb counts 0x34-byte records); `g_bExpert` (0x460694) = `serv.exp` check 0x43a682 OR the file
   `C:\Windows\System\srvkey.key` exists.

No monitor traffic happens at startup: the port is opened but nothing is sent. (likely: no R/W/Transact
reachable from InitInstance, the Doc ctor or OnInitialUpdate in the call graph)

### 4.2 Model selection
`OnModelSel` 0x41cec8 -> `CModelSelDlg`:
- `OnInitDialog` 0x423092 -> 0x42312f fills the FlexGrid from `mdlsel.sel` ("DB_MASTER") and
  `mdlsel.ins` ("DB_INSTALL"). UNSURE: there is no `mdlsel.sel` in the supplied folder, only
  `.cmm/.cus/.cya/.ins/.mai`; functions 0x40435b, 0x40555b, 0x40a04b, 0x42237b, 0x42475b handle those
  variants and were not traced.
- Enter on the grid (`PreTranslateMessage` 0x42460c, VK_RETURN when the grid has focus) ->
  `SelectModelRow` 0x4244b8: row record (0x80 bytes at this+0x60) field +0x2c -> `EcsSetType` and
  registry `ECS_TYPE`; model name (0xAA-byte records at `*0x45feec`) -> `g_strModelName` 0x46065c;
  file name + ext -> `g_strMdlFile` 0x460658; `SaveLastModel` 0x43e828 writes `PREV_KV`, `PREV_file`;
  `ReloadModel` 0x43e7f9 -> `CWINDASDoc::LoadModel`.
- The FlexGrid event sink map is at 0x4517d8 (GetEventSinkMap 0x423c45); not decoded yet (probably
  DblClick -> same select).
- `CWINDASDoc::LoadModel(name)` 0x44559e, files from `<exe dir>\data\`:
  `.mdl` -> `CMdlData::Load` 0x41f4ff; its buffer starts with the chassis file name ->
  `.chs` -> `CChsData::Load` 0x404e68; buffer starts with the std file name ->
  `.std` -> `CStdData::Load` 0x43fc13; `buf+0x3fec` = bus file name ->
  `.bus` -> `CEcsBus::LoadBus` 0x40d612 (fills the ECS command/item tables) -> `UpdateAllViews`.
  Each failure shows "No mdl/chs/std/bus Files". (sure)

### 4.3 Opening a procedure
`OnProcedure` 0x41d33a / `OnTouchUp` 0x41d3ab / `OnDcnv` 0x41d67f set `g_procMode` (0x46058c) to 1/2/3
and open `CProcSelDlg` (142).
- `OnInitDialog` 0x42abbe lists the procedures from the model buffer: mode 1 = count at mdl+0x7ed4,
  16-byte names at mdl+0x7ed8; mode 2 = count mdl+0x80b8, names mdl+0x80bc (sure for the offsets).
  It also calls `MonitorEnterService` 0x43dab2 (W).
- SEL / double-click (`OnOK` 0x42d197, LBN_DBLCLK 0x42b8f2) -> `RunSelectedProcedure` 0x42b8f2: builds
  `g_strPrcPath` 0x460654 = prc dir (0x460650) + name + ".prc", opens/reads the 0x80-byte header of each
  listed .prc to show titles, then constructs `CStepDlg` (0x42d584) and `DoModal`.
- `CStepDlg::OnInitDialog` 0x42e3e7 -> `LoadPrc` 0x42f074: reads the 0x80-byte header then records
  into `this+0x8360`, stride 0x82 (0x80 bytes read per record); step count at header+0x188 ->
  `DAT_0046035a`. Then `ExecuteStep` 0x42f85f for step 1.

### 4.4 Running an adjustment (procedure steps)
`CStepDlg::ExecuteStep` 0x42f85f, current step in `DAT_0046035c`, record base `this+0x172+step*0x82`:
- step byte +0x174 -> 0x42f27d (pattern on the signal generator, through TransDll stubs); +0x172 ->
  0x435381 (SG timing; may open `CManualSgDlg` when SG = MANUAL; "SG set is NG" on failure);
  +0x175 -> 0x435867.
- 0x42fde8 (R), 0x433ed5/0x433e4f/0x433dde (UI), 0x434615, then 0x4302e2 (R+W) performs the step's
  monitor reads/writes.
- User adjustment: WM_HSCROLL 0x435b80 -> **WriteItem** directly, and 0x4373b8 -> 0x436cc3 (R+W).
  Dynamic buttons 129..133 (0x434d26..0x434d7a) -> 0x434e11(n) -> 0x434f0b (W).
- `WM_USER+0x64` 0x434c47 jumps to the step whose record type is 0x19 and whose value matches a table
  entry, then `ExecuteStep` again (a "goto step" used by the DCnv point dialog). (likely)
- "Debug Mode : Prodedure END" box when `g_bDebug` is set.
Tracing the record format is Phase 3 (`docs/formats.md`).

### 4.5 Reading or writing the monitor
All monitor access goes through one global, `g_pEcs` (0x460690, a `CEcsMonitor*`), and two wrappers:

```
CEcsBus::ReadItem (0x40b8d0)(itemCode, uint *out, flags)   itemCode = group<<8 | index
CEcsBus::WriteItem(0x40ba83)(itemCode, int value, flags)
  -> item = table[groupBase(group) + index]       (0x40d07e, 0x40cdb5, 0x40ce2e)
  -> if item.type == 6: Configure(9600,8,N,1, 20000 ms) else default 3000 ms
  -> up to 2 tries of ReadItemRaw 0x40c637 / WriteItemRaw 0x40c1c0
       -> CEcsPort::Transact 0x40dab2 (one or two packets; the read side caches the last 256-byte reply)
  -> ECS2 errors shown as "code - 0x1000"
```
Callers: ReadItem has 29 callers, WriteItem 82 (see `decomp/raw`). A third, unreferenced pair
0x40bc39 -> 0x40ca8e also calls Transact (UNSURE: dead code or reached through a vtable not found).

Service-mode helpers used by most dialogs' `OnInitDialog`/`OnOK` (all W):
- `MonitorEnterService` 0x43dab2: runs the chassis's init list (item codes at chs+0x614, values at
  chs+0x628, zero-terminated; an item named "Timer" means sleep value x 100 ms; values below -900 encode
  retry groups). Errors: "ECS syntax Error", "Can't connect the Monitor". Sets `g_bEcsFail` 0x460698.
  **Holds a HASP check**: the sequence only runs if the HASP result difference is 0x8d96. Without
  the key it shows "Check Configuration!" and sets `g_bEcsFail = 1` (the `*0xFF` value is a dead store,
  not a corruption, correcting PROGRESS session 1). A modified exe
  without the key runs the sequence. Rebuild: always run it. (likely)
  Callers: Expert, both Factory Preset, Failure, Load, Maintenance, MPU, ProcSel, Save OnInitDialog, and
  the About ETI path.
- `MonitorExitService` 0x43ded7: same scheme with chs+0x640/0x654. (guess for the name)
- `MonitorPowerOn` 0x43e21d / `MonitorPowerOff` 0x43e299: item chs+300+100 (and +1). (likely)
- 0x43e318 / 0x43e3a2: "KEY_ON_OFF" item chs+300+0x66; 0x43e42c / 0x43e4b6: "UMT_ON_OFF" item
  chs+300+0x68. (guess which is on and which off)
- 0x43e540 / 0x43e69b: run std-file sequences (8-byte entries at std+0 and std+0x50, "Timer" again,
  "Bus is NG!! Check connection"). (likely)

Save Data to File: `CSaveDataDlg` Go 0x43d635 -> 0x43c6db: for each item, `GetItemName` 0x40d792,
`ReadItem`, writes a text line; "Check RS232C line" on failure. Load Data to Set: `CLoadDataDlg` Go
0x41c8f0 -> 0x41b858 -> `WriteItem` (and 0x41b600 -> 0x41a735 reads back). MPU: Go 0x4270e1 -> 0x4264ea
(R+W). Maintenance: Degauss 0x421034 = `WriteItem(chs.degaussItem (chs+300+0x6a), 1)`; Power 0x421067;
Aging 0x421220 (R+W).

### 4.6 Configuration and the license check
`CConfigDlg::OnInitDialog` 0x406327 fills the combos from static CString tables: SG names at 0x45f888 =
VG-819, VG-819S, VG-823, VG-823DAS, VG-516, VG-530, QD-801 ISA, QD-801 232, MANUAL, eVilla, VG-802 PCI
(index = registry `SG_NAME`; this is the value `GetSgType` 0x43eb6b returns, so 8 = MANUAL, 9 = eVilla;
likely). Ecs Port combo CBN_SELCHANGE 0x40690a refuses "Ecs Port is same as SG Port". **HASP check**
is here: after the HASP check fails it calls vtable+0xD0 = slot 52 = `OnCancel`, closing the Config
dialog. The patch skips that call.

### 4.7 Hidden switches in the About box (the built-in byte log)
`CAboutDlg::PreTranslateMessage` 0x44459e, on WM_RBUTTONDOWN:
- right-click on the (hidden) static "SW1" (ID 1080) sets bit 1, on "SW2" (1081) sets bit 2 of
  `DAT_004607a4`. When both are set (== 3) the "Deb" (1082) and "Log" (1083) buttons appear.
- **Log** 0x444538 toggles `EcsOpenLog` 0x40e9f7 / close 0x40ea8d, i.e. `ecs.log` / `ecs2.log`. This is
  the switch PROGRESS session 2 was looking for: Help > Version, right-click where SW1 and SW2 sit (left
  part of the box, below the version text), then click Log. (likely; the label texts look inverted in
  the code, so trust the file, not the label)
- **Deb** 0x444487 toggles `g_bDebug` 0x460696 and `0x43f626(on)` (SG debug).
- right-click on the icon (ID 1107) opens `CPasswordDlg`; on success `CEtiDlg` shows the elapsed-time
  counter read with `ReadItem(chs+300+0x34)` and `(chs+300+0x36)` after `MonitorEnterService`.
  UNSURE: the password test itself was not traced.

## 5. Globals worth naming
| Address | Name | Evidence | conf |
|---|---|---|---|
| 0x460690 | `g_pEcs` (`CEcsMonitor*`) | set by 0x43d93d from doc+0x54; first arg of every ReadItem/WriteItem | sure |
| 0x4607a8 | `g_pDoc` | set in the Doc ctor | sure |
| 0x460684 / 0x460674 | `g_pChs` / `g_chsBuf` | 0x43d9a0; derived 0x460670 = +0x14, 0x46066c = +300 (item-code table), 0x460664 = +0x2b8, 0x460668 = +0x81c | sure (field meanings guess) |
| 0x460680 / 0x46067c | `g_pMdl` / `g_mdlBuf` | 0x43da07; 0x460678 = +0x18 | sure |
| 0x460688 / 0x460660 | `g_pStd` / `g_stdBuf` | 0x43d97b | sure |
| 0x45f930 | `g_ecsType` | already in protocol.md | sure |
| 0x46058c | `g_procMode` (1 Procedure, 2 Touch up, 3 DCnv) | menu handlers | sure |
| 0x46065c | `g_strModelName` | SelectModelRow, view text | likely |
| 0x460658 | `g_strMdlFile` | SelectModelRow, `PREV_file` | likely |
| 0x460654 | `g_strPrcPath` | ProcSel builds it, LoadPrc opens it | sure |
| 0x460650 | `g_strPrcDir` | prefix of every prc path | guess |
| 0x460694 | `g_bExpert` | serv.exp / srvkey.key; enables Help > Expert | likely |
| 0x460696 | `g_bDebug` | About "Deb" button | likely |
| 0x460698 | `g_bEcsFail` | set to 1 on connect failure / no key | likely |
| 0x4607a4 | `g_aboutSwitchBits` | About SW1/SW2 | sure |
| 0x45f888 | `g_sgNames[15]` (CString) | static init 0x405b4f/0x405c47 | sure |

## 6. Open questions
- How command 0x800D (Viewer) is reached; whether Alt+Q (0x8011) was meant to do something.
- CWINDASDoc slots 24/25/30. (The "slot 54" question is settled, see section 2.)
- `mdlsel.sel` is missing from the supplied data; check how CModelSelDlg behaves without it (the
  `.cmm/.cus/.cya/.mai` loaders were not traced).
- 0x40bc39 / 0x40ca8e: a third Transact path with no direct callers.
- FlexGrid event sink maps (0x4517d8 and those of CExpertDlg 0x40f92a, CDcnvPointDlg 0x40ac5a).

## 7. Proposed NAMES table

Historical (session 1-2). NAMES.md supersedes this table; several names below were changed later (for
example `CEcsBus::ReadItem/WriteItem` are now `CEcsMonitor::ReadReg/WriteReg`, `CPrcRunDlg` is `CStepDlg`,
`CModel` is `CMdlData`); see docs/consolidation_session5.md.

Only names not already in NAMES.md. Handlers that only construct and `DoModal` a dialog are sure.

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x443d4a | `CWINDASApp::CWINDASApp` | likely | calls `CWinApp::CWinApp`, vtable 0x452328 |
| 0x443daa | `CWINDASApp::InitInstance` | sure | vtable slot 22; doc template, ProcessShellCommand |
| 0x4442b1 | `CWINDASApp::OnAppAbout` | sure | ID 0xE140 in the app map; DoModal of CAboutDlg |
| 0x41cb9b | `CMainFrame::CMainFrame` | sure | CFrameWnd ctor + vtable 0x451440 |
| 0x41cdb2 | `CMainFrame::OnCreate` | sure | WM_CREATE entry; creates the toolbar |
| 0x41ce7a | `CMainFrame::PreCreateWindow` | likely | vtable slot shared with MFC PreCreateWindow thunks |
| 0x41cec8 | `CMainFrame::OnModelSel` | sure | 0x8003 |
| 0x41cf30 | `CMainFrame::OnConfig` | sure | 0x8004 |
| 0x41cf98 | `CMainFrame::OnFactPreset` | sure | 0x8005 |
| 0x41d13d | `CMainFrame::OnContSg` | sure | 0x8006 |
| 0x41d26a | `CMainFrame::OnFailure` | sure | 0x8009 |
| 0x41d2d2 | `CMainFrame::OnMaintenance` | sure | 0x8007 |
| 0x41d33a | `CMainFrame::OnProcedure` | sure | 0x8008 |
| 0x41d3ab | `CMainFrame::OnTouchUp` | sure | 0x8012 |
| 0x41d41c | `CMainFrame::OnLoadData` | sure | 0x800B |
| 0x41d484 | `CMainFrame::OnSaveData` | sure | 0x800C |
| 0x41d4ec | `CMainFrame::OnViewer` | sure | 0x800D -> CViewerDlg |
| 0x41d554 | `CMainFrame::OnMpu` | sure | 0x800E |
| 0x41d5bc | `CMainFrame::OnExpert` | sure | 0x8010 |
| 0x41d624 | `CMainFrame::OnUpdateExpert` | sure | UPDATE_COMMAND_UI 0x8010 |
| 0x41d656 | `CMainFrame::OnKeyDown` | sure | WM_KEYDOWN, calls Default |
| 0x41d67f | `CMainFrame::OnDcnv` | sure | 0x8013 |
| 0x41d6f0 | `CMainFrame::OnUpdateDcnv` | sure | UPDATE_COMMAND_UI 0x8013 |
| 0x41d895 | `CMainFrame::OnUpdateFailure` | sure | UPDATE_COMMAND_UI 0x8009 |
| 0x41d907 | `CMainFrame::OnUpdateFactPreset` | sure | UPDATE_COMMAND_UI 0x8005 |
| 0x41d93e | `CMainFrame::OnUpdateMaintenance` | sure | UPDATE_COMMAND_UI 0x8007 |
| 0x41d975 | `CMainFrame::OnUmtInit` | sure | 0x8015 |
| 0x41d9d8 | `CMainFrame::OnUpdateUmtInit` | sure | UPDATE_COMMAND_UI 0x8015 |
| 0x444d08 | `CWINDASDoc::CWINDASDoc` | sure | CDocument ctor + vtable 0x452500 (correct protocol.md's description) |
| 0x445402 | `CWINDASDoc::OnFileOpen` | sure | ID_FILE_OPEN in the doc map, "*.mdl" file dialog |
| 0x44559e | `CWINDASDoc::LoadModel(CString)` | sure | mdl -> chs -> std -> bus chain |
| 0x4453ed | `CWINDASDoc::Serialize` | likely | vtable slot 2 |
| 0x445c2b | `CWINDASView::CWINDASView` | sure | `CFormView(0x65)` |
| 0x445e2a | `CWINDASView::OnInitialUpdate` | sure | calls `CFormView::OnInitialUpdate` |
| 0x44631e | `CWINDASView::PreTranslateMessage` | sure | F2/F3/F5/F6 switch |
| 0x446455 | `CWINDASView::OnKeyF2ModelSel` | sure | DoModal CModelSelDlg |
| 0x4464bd | `CWINDASView::OnKeyF3Config` | sure | DoModal CConfigDlg |
| 0x446525 | `CWINDASView::OnKeyF5FactPreset` | sure | DoModal CFactPresetDlg |
| 0x44658d | `CWINDASView::OnKeyF6ContSg` | sure | same SG test as the menu |
| 0x4462d1 | `CWINDASView::OnKeyDown` | sure | WM_KEYDOWN entry |
| 0x44624d | `CWINDASView::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x44664f | `CWINDASView::OnHelpInfo` | sure | WM_HELP entry, AfxSig bHELPINFO |
| 0x444009 | `CAboutDlg::CAboutDlg` | sure | IDD 100 |
| 0x444312 | `CAboutDlg::OnInitDialog` | sure | hides SW1/SW2/Deb/Log |
| 0x44459e | `CAboutDlg::PreTranslateMessage` | sure | right-click hotspots |
| 0x444487 | `CAboutDlg::OnDeb` | sure | button 1082 |
| 0x444538 | `CAboutDlg::OnLog` | sure | button 1083, EcsOpenLog/close |
| 0x405edb | `CConfigDlg::CConfigDlg` | sure | IDD 131 |
| 0x406327 | `CConfigDlg::OnInitDialog` | sure | slot 49; HASP check |
| 0x40690a | `CConfigDlg::OnSelchangeEcsPort` | likely | CBN_SELCHANGE 1000 (combo order vs groupbox order not verified) |
| 0x406f60 | `CControlSgDlg::CControlSgDlg` | sure | IDD 139 |
| 0x4087c0 | `CContSgPatternDlg::CContSgPatternDlg` | sure | IDD 102 |
| 0x40a630 | `CDcnvPointDlg::CDcnvPointDlg` | sure | IDD 153 |
| 0x40ab9a | `CDcnvPointDlg::OnSave` | likely | button 1026, WriteItem |
| 0x40ae80 | `CDownloadTimingDlg::CDownloadTimingDlg` | sure | IDD 144 |
| 0x40b5a6 | `CDownloadTimingDlg::OnGo` | sure | button 1039 |
| 0x40eb10 | `CEtiDlg::CEtiDlg` | sure | IDD 110 |
| 0x40ec80 | `CExpertDlg::CExpertDlg` | sure | IDD 143 |
| 0x40ef59 | `CExpertDlg::OnViewer` | sure | button 1085 -> CViewerDlg |
| 0x40efcc | `CExpertDlg::OnDownTiming` | sure | button 1086 -> CDownloadTimingDlg |
| 0x40f344 | `CExpertDlg::OnTimingEdit` | sure | button 1087 |
| 0x40fad6 | `CExpertDlg::OnRead` | sure | button 1097, ReadItem |
| 0x40fcbc | `CExpertDlg::OnWrite` | sure | button 1098, WriteItem |
| 0x40f03f | `CExpertDlg::OnReleaseVer` | sure | button 1088 |
| 0x410b9f | `CFactPresetDlg::CFactPresetDlg` | sure | IDD 133 |
| 0x41280f | `CFactPresetDlg::OnHScroll` | sure | WM_HSCROLL, WriteItem |
| 0x413c24 | `CFactPresetDlg::OnRestore` | sure | button 1027 |
| 0x413d98 | `CFactPresetDlg::OnSave` | sure | button 1026 |
| 0x412295 | `CFactPresetDlg::OnDblclkTiming` | sure | LBN_DBLCLK 1001 |
| 0x415740 | `CFactPresetSimpleDlg::CFactPresetSimpleDlg` | sure | IDD 108 |
| 0x4171c0 | `CFactPresetSimpleDlg::OnHScroll` | sure | WM_HSCROLL |
| 0x4186c0 | `CFailureDlg::CFailureDlg` | sure | IDD 132 |
| 0x418db1 | `CFailureDlg::OnRefresh` | sure | button 1049 |
| 0x419970 | `CLoadDataDlg::CLoadDataDlg` | sure | IDD 137 |
| 0x41c8f0 | `CLoadDataDlg::OnGo` | sure | button 1039 -> 0x41b858 |
| 0x41b858 | `CLoadDataDlg::LoadToMonitor` | likely | WriteItem loop |
| 0x41e16d | `CManualSgDlg::CManualSgDlg` | sure | IDD 141 |
| 0x420510 | `CMaintenanceDlg::CMaintenanceDlg` | sure | IDD 134 |
| 0x421034 | `CMaintenanceDlg::OnDegauss` | sure | button 1033, WriteItem(chs degauss item, 1) |
| 0x421067 | `CMaintenanceDlg::OnPower` | sure | button 1035 |
| 0x421220 | `CMaintenanceDlg::OnAging` | sure | button 1034 |
| 0x422a55 | `CModelSelDlg::CModelSelDlg` | sure | IDD 130 |
| 0x423092 | `CModelSelDlg::OnInitDialog` | sure | slot 49 |
| 0x42312f | `CModelSelDlg::FillGrid` | likely | mdlsel.sel / mdlsel.ins |
| 0x42460c | `CModelSelDlg::PreTranslateMessage` | sure | Enter -> 0x4244b8 |
| 0x4244b8 | `CModelSelDlg::SelectModelRow` | likely | (already in NAMES.md as model-select handler) |
| 0x425f70 | `CMpuDlg::CMpuDlg` | sure | IDD 138 |
| 0x4270e1 | `CMpuDlg::OnGo` | sure | button 1039 |
| 0x42a4e0 | `CPasswordDlg::CPasswordDlg` | sure | IDD 109 |
| 0x42a7ef | `CProcSelDlg::CProcSelDlg` | sure | IDD 142 |
| 0x42abbe | `CProcSelDlg::OnInitDialog` | sure | slot 49 |
| 0x42b8f2 | `CProcSelDlg::RunSelectedProcedure` | likely | LBN_DBLCLK 1069 and OnOK; DoModal CStepDlg |
| 0x42d584 | `CStepDlg::CStepDlg` | sure | IDD 135 |
| 0x42e3e7 | `CStepDlg::OnInitDialog` | sure | slot 49 |
| 0x42f074 | `CStepDlg::LoadPrc` | likely | opens g_strPrcPath, 0x80-byte reads |
| 0x42f85f | `CStepDlg::ExecuteStep` | likely | per-step dispatcher |
| 0x42f05b | `CStepDlg::OnTimer` | sure | WM_TIMER entry |
| 0x434c47 | `CStepDlg::OnGotoStep` | likely | WM_USER+0x64 (ON_MESSAGE) |
| 0x435b80 | `CStepDlg::OnHScroll` | sure | WM_HSCROLL, WriteItem |
| 0x434e11 | `CStepDlg::OnStepButton(n)` | likely | buttons 129..133 call it with 1..5 |
| 0x43abd3 | `CSaveDataDlg::CSaveDataDlg` | sure | IDD 136 |
| 0x43d635 | `CSaveDataDlg::OnGo` | sure | button 1039 -> 0x43c6db |
| 0x43c6db | `CSaveDataDlg::SaveFromMonitor` | likely | ReadItem loop, "Check RS232C line" |
| 0x43fec0 | `CUmtInitDlg::CUmtInitDlg` | sure | IDD 111 |
| 0x43ff90 | `CUmtInitDlg::OnGo` | sure | button 129 "Go" |
| 0x442060 | `CViewerDlg::CViewerDlg` | sure | IDD 140 |
| 0x40bea0 | `CEcsBus::CEcsBus(port)` | likely | calls CEcsPort ctor, item tables |
| 0x40b870 | `CEcsMonitor::CEcsMonitor(port)` | likely | calls 0x40bea0, vtable 0x450698 |
| 0x40b8d0 | `CEcsBus::ReadItem(code, out, flags)` | likely | 2 retries of 0x40c637 |
| 0x40ba83 | `CEcsBus::WriteItem(code, value, flags)` | likely | 2 retries of 0x40c1c0 |
| 0x40c637 | `CEcsBus::ReadItemRaw` | likely | Transact + reply cache at +0x228/+0x328 |
| 0x40c1c0 | `CEcsBus::WriteItemRaw` | likely | Transact |
| 0x40d612 | `CEcsBus::LoadBus(CString path)` | likely | called from LoadModel for the .bus file |
| 0x40d792 | `CEcsBus::GetItemName(code)` | likely | returns char*, compared with "Timer" |
| 0x40cdb5 | `CEcsBus::GetItem(index)` | guess | copies a 9-dword item record |
| 0x40ce2e | `CEcsBus::GetItemGroup(index)` | guess | copies an 8-dword record |
| 0x40d07e | `CEcsBus::GetGroupBase(group)` | guess | index base for itemCode>>8 |
| 0x40c14d | `CEcsBus::ClearCache` | guess | called before Save loop |
| 0x40b840 | `CProgressCtrl::SetPos` (inline copy) | likely | SendMessage 0x402 = PBM_SETPOS |
| 0x41ea70 | `CMdlData::CMdlData` | likely | vtable 0x45163c, malloc 0x8c00 |
| 0x41f4ff | `CMdlData::Load(path)` | likely | "No mdl Files" on 0 |
| 0x41eabf | `CMdlData::GetData` | sure | returns this+4 |
| 0x404950 | `CChsData::CChsData` | likely | malloc 0x974 |
| 0x404e68 | `CChsData::Load(path)` | likely | "No chs Files" on 0 |
| 0x40499f | `CChsData::GetData` | sure | returns this+4 |
| 0x43f9f0 | `CStdData::CStdData` | likely | malloc 0x404c |
| 0x43fc13 | `CStdData::Load(path)` | likely | "No std Files" on 0 |
| 0x43fa72 | `CStdData::GetData` | likely | used as buffer, +0x3fec = bus name |
| 0x43d912 | `CGlobals::CGlobals` | guess | stack helper, vtable 0x451ff8 (session 5 fix; 0x451eb4 is CReleaseFile's) |
| 0x43d929 | `CGlobals::~CGlobals` | guess | paired with 0x43d912 |
| 0x43d93d | `CGlobals::SetEcs` | likely | writes 0x460690 |
| 0x43d97b | `CGlobals::SetStd` | likely | writes 0x460688/0x460660 |
| 0x43d9a0 | `CGlobals::SetChs` | likely | writes 0x460684.. |
| 0x43da07 | `CGlobals::SetMdl` | likely | writes 0x460680.. |
| 0x43dab2 | `MonitorEnterService` | likely | chs init list; HASP gate |
| 0x43ded7 | `MonitorExitService` | guess | chs+0x640/0x654 list |
| 0x43e21d | `MonitorPowerOn` | likely | "ECS Error POWER ON" |
| 0x43e299 | `MonitorPowerOff` | likely | "ECS Error POWER OFF" |
| 0x43e318 | `MonitorKeyOnOffA` | guess | "KEY_ON_OFF" |
| 0x43e3a2 | `MonitorKeyOnOffB` | guess | "KEY_ON_OFF" |
| 0x43e42c | `MonitorUmtOnOffA` | guess | "UMT_ON_OFF" |
| 0x43e4b6 | `MonitorUmtOnOffB` | guess | "UMT_ON_OFF", no callers |
| 0x43e540 | `RunStdSequenceA` | guess | std+0, "Bus is NG" |
| 0x43e69b | `RunStdSequenceB` | guess | std+0x50 |
| 0x43e828 | `SaveLastModelToRegistry` | sure | PREV_KV, PREV_file |
| 0x43e7f9 | `ReloadCurrentModel` | likely | LoadModel(doc+0x68) |
| 0x43eb40 | `CSgCtrl::CSgCtrl` | guess | stack helper around SG calls |
| 0x43eb57 | `CSgCtrl::~CSgCtrl` | guess | paired |
| 0x43eb6b | `CSgCtrl::GetSgType` | likely | 8 = MANUAL, 9 = eVilla tests |
| 0x43eb7c | `CSgCtrl::SetSgName` | guess | arg = registry SG_NAME |
| 0x43eb91 | `CSgCtrl::SetSgPort` | guess | arg = registry SG_PORT |
| 0x43eba6 | `CSgCtrl::SetSgIsaNo` | guess | arg = registry SG_ISANO |
| 0x43a682 | `CheckExpertFile` | likely | windas.rls + serv.exp |
| 0x439fbb | `GetReleaseCount(kind)` | likely | windas.rls / wincat.rls, length/0x34 - 1 |
| 0x44674b | `HaspCall` | likely | args (svc, seed, lpt, ..., HASP_PASS1, HASP_PASS2, &p1..&p4); results drive both license checks |
| 0x40ea8d | `EcsCloseLog` | sure | counterpart of EcsOpenLog in CAboutDlg::OnLog |
| 0x40e9d2 | `EcsIsLogging` | sure | tested before open/close |

## Appendix: full message-map listing (output of tools/msgmaps.py)

```
# message maps in windas.exe.bak (tools/msgmaps.py)
# 23 entry arrays, 23 AFX_MSGMAP structs

== msgmap 0x44f6d0  entries 0x44f6d8  base CDialog  GetMessageMap 0x406317
   vtable 0x44f768(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x405edb[CDialog(0x83)], 0x4060f7  IDD 0x83 "Configuration"
   WM_COMMAND LBN_SELCHANGE/CBN_SELCHANGE  id 1000         sig vv     -> 0x40690a   COMBOBOX ""
   WM_COMMAND LBN_SELCHANGE/CBN_SELCHANGE  id 1001         sig vv     -> 0x40695a   COMBOBOX ""
   WM_COMMAND LBN_SELCHANGE/CBN_SELCHANGE  id 1002         sig vv     -> 0x406ab4   COMBOBOX ""
   WM_COMMAND LBN_SELCHANGE/CBN_SELCHANGE  id 1003         sig vv     -> 0x406b04   COMBOBOX ""
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x406ccb

== msgmap 0x44f910  entries 0x44f918  base CDialog  GetMessageMap 0x4073be
   vtable 0x44fb58(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x406f60[CDialog(0x8b)], 0x4071a1  IDD 0x8b "Control SG"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x4081a0
   WM_COMMAND LBN_DBLCLK/CBN_DBLCLK        id 1001         sig vv     -> 0x40754d   LISTBOX ""
   WM_COMMAND BN_CLICKED/menu              id 1063         sig vv     -> 0x4076a5   AUTORADIOBUTTON "Crosshatch"
   WM_COMMAND BN_CLICKED/menu              id 1064         sig vv     -> 0x407723   AUTORADIOBUTTON "MEME"
   WM_COMMAND BN_CLICKED/menu              id 1065         sig vv     -> 0x4077a1   AUTORADIOBUTTON "Grayscale"
   WM_COMMAND BN_CLICKED/menu              id 1066         sig vv     -> 0x40781f   AUTORADIOBUTTON "White"
   WM_COMMAND BN_CLICKED/menu              id 1067         sig vv     -> 0x40789d   AUTORADIOBUTTON "User Patt 1"
   WM_COMMAND BN_CLICKED/menu              id 1068         sig vv     -> 0x40791b   AUTORADIOBUTTON "Checker"
   WM_COMMAND BN_CLICKED/menu              id 1069         sig vv     -> 0x407999   AUTORADIOBUTTON "4x3 Hatch"
   WM_COMMAND BN_CLICKED/menu              id 1070         sig vv     -> 0x407a17   AUTORADIOBUTTON "5x4 Hatch"
   WM_COMMAND BN_CLICKED/menu              id 1071         sig vv     -> 0x407a95   AUTORADIOBUTTON "Small Hatch"
   WM_COMMAND BN_CLICKED/menu              id 1072         sig vv     -> 0x407b13   AUTORADIOBUTTON "Gray(30IRE)"
   WM_COMMAND BN_CLICKED/menu              id 1073         sig vv     -> 0x407b91   AUTORADIOBUTTON "Black"
   WM_COMMAND BN_CLICKED/menu              id 1074         sig vv     -> 0x407c0f   AUTORADIOBUTTON "6% White"
   WM_COMMAND BN_CLICKED/menu              id 1075         sig vv     -> 0x407c8d   AUTORADIOBUTTON "RGB"
   WM_COMMAND BN_CLICKED/menu              id 1076         sig vv     -> 0x407d0d   AUTORADIOBUTTON "R"
   WM_COMMAND BN_CLICKED/menu              id 1077         sig vv     -> 0x407d8d   AUTORADIOBUTTON "G"
   WM_COMMAND BN_CLICKED/menu              id 1078         sig vv     -> 0x407e0d   AUTORADIOBUTTON "B"
   WM_COMMAND BN_CLICKED/menu              id 1079         sig vv     -> 0x407e8d   AUTORADIOBUTTON "RB"
   WM_COMMAND BN_CLICKED/menu              id 1080         sig vv     -> 0x407f0d   AUTORADIOBUTTON "RG"
   WM_COMMAND BN_CLICKED/menu              id 1081         sig vv     -> 0x407f8d   AUTORADIOBUTTON "BG"
   WM_COMMAND BN_CLICKED/menu              id 1082         sig vv     -> 0x40800d   AUTORADIOBUTTON "Normal"
   WM_COMMAND BN_CLICKED/menu              id 1083         sig vv     -> 0x40808d   AUTORADIOBUTTON "Invert"

== msgmap 0x44fe90  entries 0x44fe98  base CDialog  GetMessageMap 0x408d0f
   vtable 0x450180(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x4087c0[CDialog(0x66)]  IDD 0x66 "Cont SG"
   WM_COMMAND BN_CLICKED/menu              id 129          sig vv     -> 0x40978b   PUSHBUTTON "Patn1"
   WM_COMMAND BN_CLICKED/menu              id 138          sig vv     -> 0x4097bd   PUSHBUTTON "Patn10"
   WM_COMMAND BN_CLICKED/menu              id 139          sig vv     -> 0x4097f0   PUSHBUTTON "Patn11"
   WM_COMMAND BN_CLICKED/menu              id 140          sig vv     -> 0x409823   PUSHBUTTON "Patn12"
   WM_COMMAND BN_CLICKED/menu              id 141          sig vv     -> 0x409856   PUSHBUTTON "Patn13"
   WM_COMMAND BN_CLICKED/menu              id 142          sig vv     -> 0x409889   PUSHBUTTON "Patn14"
   WM_COMMAND BN_CLICKED/menu              id 143          sig vv     -> 0x4098bc   PUSHBUTTON "Patn15"
   WM_COMMAND BN_CLICKED/menu              id 144          sig vv     -> 0x4098ef   PUSHBUTTON "Patn16"
   WM_COMMAND BN_CLICKED/menu              id 145          sig vv     -> 0x409922   PUSHBUTTON "Patn17"
   WM_COMMAND BN_CLICKED/menu              id 146          sig vv     -> 0x409955   PUSHBUTTON "Patn18"
   WM_COMMAND BN_CLICKED/menu              id 147          sig vv     -> 0x409988   PUSHBUTTON "Patn19"
   WM_COMMAND BN_CLICKED/menu              id 130          sig vv     -> 0x4099bb   PUSHBUTTON "Patn2"
   WM_COMMAND BN_CLICKED/menu              id 148          sig vv     -> 0x4099ee   PUSHBUTTON "Patn20"
   WM_COMMAND BN_CLICKED/menu              id 149          sig vv     -> 0x409a21   PUSHBUTTON "Patn21"
   WM_COMMAND BN_CLICKED/menu              id 150          sig vv     -> 0x409a54   PUSHBUTTON "Patn22"
   WM_COMMAND BN_CLICKED/menu              id 151          sig vv     -> 0x409a87   PUSHBUTTON "Patn23"
   WM_COMMAND BN_CLICKED/menu              id 152          sig vv     -> 0x409aba   PUSHBUTTON "Patn24"
   WM_COMMAND BN_CLICKED/menu              id 153          sig vv     -> 0x409aed   PUSHBUTTON "Patn25"
   WM_COMMAND BN_CLICKED/menu              id 154          sig vv     -> 0x409b20   PUSHBUTTON "Patn26"
   WM_COMMAND BN_CLICKED/menu              id 155          sig vv     -> 0x409b53   PUSHBUTTON "Patn27"
   WM_COMMAND BN_CLICKED/menu              id 156          sig vv     -> 0x409b86   PUSHBUTTON "Patn28"
   WM_COMMAND BN_CLICKED/menu              id 157          sig vv     -> 0x409bb9   PUSHBUTTON "Patn29"
   WM_COMMAND BN_CLICKED/menu              id 131          sig vv     -> 0x409bec   PUSHBUTTON "Patn3"
   WM_COMMAND BN_CLICKED/menu              id 158          sig vv     -> 0x409c1f   PUSHBUTTON "Patn30"
   WM_COMMAND BN_CLICKED/menu              id 132          sig vv     -> 0x409c52   PUSHBUTTON "Patn4"
   WM_COMMAND BN_CLICKED/menu              id 133          sig vv     -> 0x409c85   PUSHBUTTON "Patn5"
   WM_COMMAND BN_CLICKED/menu              id 134          sig vv     -> 0x409cb8   PUSHBUTTON "Patn6"
   WM_COMMAND BN_CLICKED/menu              id 135          sig vv     -> 0x409ceb   PUSHBUTTON "Patn7"
   WM_COMMAND BN_CLICKED/menu              id 136          sig vv     -> 0x409d1e   PUSHBUTTON "Patn8"
   WM_COMMAND BN_CLICKED/menu              id 137          sig vv     -> 0x409d51   PUSHBUTTON "Patn9"

== msgmap 0x450260  entries 0x450268  base CDialog  GetMessageMap 0x40a753
   vtable 0x4502f8(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x40a630[CDialog(0x99)]  IDD 0x99 "Dcnv Adjustment Point"
   WM_COMMAND BN_CLICKED/menu              id 1026         sig vv     -> 0x40ab9a   PUSHBUTTON "Save"

== msgmap 0x4504a0  entries 0x4504a8  base CDialog  GetMessageMap 0x40af97
   vtable 0x4504f0(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x40ae80[CDialog(0x90)]  IDD 0x90 "Download Timing Data"
   WM_COMMAND BN_CLICKED/menu              id 1039         sig vv     -> 0x40b5a6   PUSHBUTTON "Go"
   WM_COMMAND BN_CLICKED/menu              id 1040         sig vv     -> 0x40b5b9   PUSHBUTTON "Display Data"

== msgmap 0x4507a0  entries 0x4507a8  base CDialog  GetMessageMap 0x40eeba
   vtable 0x4509a8(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x40ec80[CDialog(0x8f)]  IDD 0x8f "Expert"
   WM_COMMAND BN_CLICKED/menu              id 1085         sig vv     -> 0x40ef59   PUSHBUTTON "Viewer"
   WM_COMMAND BN_CLICKED/menu              id 1086         sig vv     -> 0x40efcc   PUSHBUTTON "Down timing"
   WM_COMMAND BN_CLICKED/menu              id 1087         sig vv     -> 0x40f344   PUSHBUTTON "Timing Edit"
   WM_COMMAND BN_CLICKED/menu              id 1090         sig vv     -> 0x40fdbb   PUSHBUTTON "H +"
   WM_COMMAND BN_CLICKED/menu              id 1091         sig vv     -> 0x40fea5   PUSHBUTTON "H -"
   WM_COMMAND BN_CLICKED/menu              id 1092         sig vv     -> 0x40ff8f   PUSHBUTTON "V +"
   WM_COMMAND BN_CLICKED/menu              id 1093         sig vv     -> 0x410079   PUSHBUTTON "V -"
   WM_COMMAND BN_CLICKED/menu              id 1094         sig vv     -> 0x410163   PUSHBUTTON "HP"
   WM_COMMAND BN_CLICKED/menu              id 1095         sig vv     -> 0x410260   PUSHBUTTON "VP"
   WM_COMMAND BN_CLICKED/menu              id 1096         sig vv     -> 0x41035d   PUSHBUTTON "SYNC"
   WM_COMMAND BN_CLICKED/menu              id 1097         sig vv     -> 0x40fad6   PUSHBUTTON "Read"
   WM_COMMAND BN_CLICKED/menu              id 1098         sig vv     -> 0x40fcbc   PUSHBUTTON "Write"
   WM_COMMAND BN_CLICKED/menu              id 1088         sig vv     -> 0x40f03f   PUSHBUTTON "Release Ver"

== msgmap 0x450a80  entries 0x450a88  base CDialog  GetMessageMap 0x411b29
   vtable 0x450b30(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x410b9f[CDialog(0x85)], 0x41117e  IDD 0x85 "Factory Preset"
   WM_COMMAND LBN_DBLCLK/CBN_DBLCLK        id 1001         sig vv     -> 0x412295   LISTBOX ""
   WM_HSCROLL                              id 0            sig vwwW   -> 0x41280f
   WM_CHAR                                 id 0            sig vwww   -> 0x413962
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x413983
   WM_COMMAND BN_CLICKED/menu              id 1027         sig vv     -> 0x413c24   PUSHBUTTON "Restore"
   WM_COMMAND BN_CLICKED/menu              id 1026         sig vv     -> 0x413d98   PUSHBUTTON "Save"

== msgmap 0x450dc8  entries 0x450dd0  base CDialog  GetMessageMap 0x41651d
   vtable 0x450e60(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x415740[CDialog(0x6c)], 0x415cb7  IDD 0x6c "Factory Preset"
   WM_HSCROLL                              id 0            sig vwwW   -> 0x4171c0
   WM_COMMAND BN_CLICKED/menu              id 1027         sig vv     -> 0x41815a   PUSHBUTTON "Restore"
   WM_COMMAND BN_CLICKED/menu              id 1026         sig vv     -> 0x4182a1   PUSHBUTTON "Save"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x418351
   WM_COMMAND BN_CLICKED/menu              id 2            sig vv     -> 0x418601   DEFPUSHBUTTON "OK"

== msgmap 0x450f38  entries 0x450f40  base CDialog  GetMessageMap 0x418aa8
   vtable 0x450f88(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x4186c0[CDialog(0x84)], 0x4188ca  IDD 0x84 "Failure"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x418f2e
   WM_COMMAND BN_CLICKED/menu              id 1049         sig vv     -> 0x418db1   PUSHBUTTON "Refresh"

== msgmap 0x4510a0  entries 0x4510a8  base CDialog  GetMessageMap 0x419e0b
   vtable 0x451108(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x419970[CDialog(0x89)], 0x419bb0  IDD 0x89 "Load"
   WM_COMMAND BN_CLICKED/menu              id 1039         sig vv     -> 0x41c8f0   PUSHBUTTON "Go"
   WM_COMMAND BN_CLICKED/menu              id 1040         sig vv     -> 0x41c916   PUSHBUTTON "Display Data"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x41c960

== msgmap 0x4511f8  entries 0x451200  base CFrameWnd  GetMessageMap 0x41cb8b
   vtable 0x451440(slot 12)  rtc CMainFrame  store-sites(ctor/dtor) 0x41cb9b[CFrameWnd(None)], 0x41cd18  IDD None
   WM_CREATE                               id 0            sig is     -> 0x41cdb2
   WM_COMMAND BN_CLICKED/menu              id 32771        sig vv     -> 0x41cec8   menu 128: Set up > Model Sel          F2
   WM_COMMAND BN_CLICKED/menu              id 32772        sig vv     -> 0x41cf30   menu 128: Set up > Config              F3
   WM_COMMAND BN_CLICKED/menu              id 32773        sig vv     -> 0x41cf98   menu 128: Adjustment > Fact_preset          F5
   WM_COMMAND BN_CLICKED/menu              id 32774        sig vv     -> 0x41d13d   menu 128: Adjustment > Cont_SG              F6
   WM_COMMAND BN_CLICKED/menu              id 32777        sig vv     -> 0x41d26a   menu 128: Adjustment > Failure
   WM_COMMAND BN_CLICKED/menu              id 32775        sig vv     -> 0x41d2d2   menu 128: Adjustment > Maintenance
   WM_COMMAND BN_CLICKED/menu              id 32776        sig vv     -> 0x41d33a   menu 128: Adjustment > Procedure
   WM_COMMAND BN_CLICKED/menu              id 32779        sig vv     -> 0x41d41c   menu 128: File > Load Data to Set
   WM_COMMAND BN_CLICKED/menu              id 32780        sig vv     -> 0x41d484   menu 128: File > Save Data to File
   WM_COMMAND BN_CLICKED/menu              id 32781        sig vv     -> 0x41d4ec   (no control or menu item with this ID)
   WM_COMMAND BN_CLICKED/menu              id 32782        sig vv     -> 0x41d554   menu 128: File > MPU
   WM_COMMAND BN_CLICKED/menu              id 32786        sig vv     -> 0x41d3ab   menu 128: Adjustment > Touch up
   WM_COMMAND BN_CLICKED/menu              id 32784        sig vv     -> 0x41d5bc   menu 128: Help > Expert
   WM_COMMAND UPDATE_COMMAND_UI            id 32784        sig cmdui  -> 0x41d624   menu 128: Help > Expert
   WM_KEYDOWN                              id 0            sig vwww   -> 0x41d656
   WM_COMMAND BN_CLICKED/menu              id 32787        sig vv     -> 0x41d67f   menu 128: Adjustment > DCnv
   WM_COMMAND UPDATE_COMMAND_UI            id 32787        sig cmdui  -> 0x41d6f0   menu 128: Adjustment > DCnv
   WM_COMMAND UPDATE_COMMAND_UI            id 32777        sig cmdui  -> 0x41d895   menu 128: Adjustment > Failure
   WM_COMMAND UPDATE_COMMAND_UI            id 32773        sig cmdui  -> 0x41d907   menu 128: Adjustment > Fact_preset          F5
   WM_COMMAND UPDATE_COMMAND_UI            id 32775        sig cmdui  -> 0x41d93e   menu 128: Adjustment > Maintenance
   WM_COMMAND BN_CLICKED/menu              id 32789        sig vv     -> 0x41d975   menu 128: File > UMT Init
   WM_COMMAND UPDATE_COMMAND_UI            id 32789        sig cmdui  -> 0x41d9d8   menu 128: File > UMT Init

== msgmap 0x451640  entries 0x451648  base CDialog  GetMessageMap 0x4209c3
   vtable 0x4516c0(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x420510[CDialog(0x86)], 0x420750  IDD 0x86 "Maintenance"
   WM_COMMAND BN_CLICKED/menu              id 1033         sig vv     -> 0x421034   PUSHBUTTON "Degauss"
   WM_COMMAND BN_CLICKED/menu              id 1035         sig vv     -> 0x421067   PUSHBUTTON "Power"
   WM_COMMAND BN_CLICKED/menu              id 1034         sig vv     -> 0x421220   PUSHBUTTON "Aging"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x42139b

== msgmap 0x4517a0  entries 0x4517a8  base CDialog  GetMessageMap 0x423082
   vtable 0x451860(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x422a55[CDialog(0x82)], 0x422dd3  IDD 0x82 "Model Sel"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x423769

== msgmap 0x451940  entries 0x451948  base CDialog  GetMessageMap 0x4263ac
   vtable 0x4519a8(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x425f70[CDialog(0x8a)], 0x42618c  IDD 0x8a "Mpu"
   WM_COMMAND BN_CLICKED/menu              id 1039         sig vv     -> 0x4270e1   PUSHBUTTON "Go"
   WM_COMMAND BN_CLICKED/menu              id 1040         sig vv     -> 0x4270f4   PUSHBUTTON "Display Data"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x42713e

== msgmap 0x451b98  entries 0x451ba0  base CDialog  GetMessageMap 0x42abae
   vtable 0x451be8(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x42a7ef[CDialog(0x8e)], 0x42aa01  IDD 0x8e "Procedure Select"
   WM_COMMAND LBN_DBLCLK/CBN_DBLCLK        id 1069         sig vv     -> 0x42b8f2   LISTBOX ""
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x42d247

== msgmap 0x451cc0  entries 0x451cc8  base CDialog  GetMessageMap 0x42e3d7
   vtable 0x451db8(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x42d584[CDialog(0x87)], 0x42dd67  IDD 0x87 "Step by Step"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x435152
   WM_HSCROLL                              id 0            sig vwwW   -> 0x435b80
   WM_COMMAND BN_CLICKED/menu              id 129          sig vv     -> 0x434d26   string: '1'
   WM_COMMAND BN_CLICKED/menu              id 130          sig vv     -> 0x434d3b   string: '2'
   WM_COMMAND BN_CLICKED/menu              id 131          sig vv     -> 0x434d50   string: '3'
   WM_COMMAND BN_CLICKED/menu              id 132          sig vv     -> 0x434d65   string: '4'
   WM_COMMAND BN_CLICKED/menu              id 133          sig vv     -> 0x434d7a   string: '5'
   WM_TIMER                                id 0            sig vw     -> 0x42f05b
   WM_USER+0x64                            id 0            sig lwl(ON_MESSAGE) -> 0x434c47

== msgmap 0x451eb8  entries 0x451ec0  base CDialog  GetMessageMap 0x43b06e
   vtable 0x451f20(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x43abd3[CDialog(0x88)], 0x43ae13  IDD 0x88 "Save"
   WM_COMMAND BN_CLICKED/menu              id 1039         sig vv     -> 0x43d635   PUSHBUTTON "Go"
   WM_COMMAND BN_CLICKED/menu              id 1040         sig vv     -> 0x43d648   PUSHBUTTON "Display Data"
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x43d692

== msgmap 0x452018  entries 0x452020  base CDialog  GetMessageMap 0x43ff80
   vtable 0x452050(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x43fec0[CDialog(0x6f)]  IDD 0x6f "UMT INIT"
   WM_COMMAND BN_CLICKED/menu              id 129          sig vv     -> 0x43ff90   PUSHBUTTON "Go"

== msgmap 0x452130  entries 0x452138  base CDialog  GetMessageMap 0x442484
   vtable 0x452180(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x442060[CDialog(0x8c)], 0x44227c  IDD 0x8c "Viewer"
   WM_COMMAND LBN_DBLCLK/CBN_DBLCLK        id 1057         sig vv     -> 0x442784   LISTBOX ""
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x443c6f

== msgmap 0x452258  entries 0x452260  base CWinApp  GetMessageMap 0x443d3a
   vtable 0x452328(slot 12)  rtc (inherits CWinApp::GetRuntimeClass)  store-sites(ctor/dtor) 0x443d4a[CWinApp((char *)]  IDD None
   WM_COMMAND BN_CLICKED/menu              id 57664        sig vv     -> 0x4442b1   menu 128: Help > Version
   WM_COMMAND BN_CLICKED/menu              id 57600        sig vv     -> 0x449a04 [MFC CWinApp::OnFileNew]   string: 'New'
   WM_COMMAND BN_CLICKED/menu              id 57601        sig vv     -> 0x4499fe [MFC CWinApp::OnFileOpen]   string: 'Open'
   WM_COMMAND BN_CLICKED/menu              id 57606        sig vv     -> 0x4499f8 [MFC CWinApp::OnFilePrintSetup]   string: 'Print Setup'

== msgmap 0x4522d8  entries 0x4522e0  base CDialog  GetMessageMap 0x4442a1
   vtable 0x4523cc(slot 12)  rtc (inherits CDialog::GetRuntimeClass)  store-sites(ctor/dtor) 0x444009[CDialog(100)], 0x4440e2  IDD 0x64 "About WINDAS"
   WM_COMMAND BN_CLICKED/menu              id 1082         sig vv     -> 0x444487   PUSHBUTTON "Deb"
   WM_COMMAND BN_CLICKED/menu              id 1083         sig vv     -> 0x444538   PUSHBUTTON "Log"

== msgmap 0x4524c8  entries 0x4524d0  base CDocument  GetMessageMap 0x444cf8
   vtable 0x452500(slot 12)  rtc CWINDASDoc  store-sites(ctor/dtor) 0x444d08[CDocument(None)], 0x4451ad  IDD None
   WM_COMMAND BN_CLICKED/menu              id 57601        sig vv     -> 0x445402   string: 'Open'

== msgmap 0x4525d0  entries 0x4525d8  base CFormView  GetMessageMap 0x445c1b
   vtable 0x452698(slot 12)  rtc CWINDASView  store-sites(ctor/dtor) 0x445c2b[CFormView(0x65)], 0x445ce3  IDD 0x65 ""
   WM_CTLCOLOR                             id 0            sig hDWw   -> 0x44624d
   WM_COMMAND BN_CLICKED/menu              id 129          sig vv     -> 0x4462c6   PUSHBUTTON "Button1"
   WM_KEYDOWN                              id 0            sig vwww   -> 0x4462d1
   WM_HELP                                 id 0            sig bHELPINFO -> 0x44664f
   WM_COMMAND BN_CLICKED/menu              id 57607        sig vv     -> 0x449b78 [MFC CView::OnFilePrint]   string: 'Print'
   WM_COMMAND BN_CLICKED/menu              id 57608        sig vv     -> 0x449b78 [MFC CView::OnFilePrint]   (no control or menu item with this ID)
   WM_COMMAND BN_CLICKED/menu              id 57609        sig vv     -> 0x449b72 [MFC CView::OnFilePrintPreview]   string: 'Print Preview'

== CDialog subclasses without their own message map
   ctor 0x40eb10  IDD 0x6e "ETI"  vtable 0x004506c8
   ctor 0x41e16d  IDD 0x8d "Manual SG Parameter"  vtable 0x00451560
   ctor 0x42a4e0  IDD 0x6d "Password"  vtable 0x00451ac0

```
