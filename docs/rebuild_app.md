# Rebuild notes: app area (src/core/app, tests/app)

Build: `PATH=$HOME/tools/mingw64/bin:$PATH mingw32-make test-app` -> `32 tests, 0 failed checks`.
Layouts: `layouts/app.h`, `layouts/globals.h`.

## Files
| File | Contents |
|---|---|
| app_host.h | IAppHost (AfxMessageBox, Sleep, module dir, current dir, CFile::Open probe) + RecordingAppHost |
| app_globals.h/.cpp | AppGlobals g_app (the 0x45f8f8..0x4607a8 globals), CGlobals, SetChassisGlobals |
| windas_doc.h/.cpp | CWINDASDoc (ctor, dtor, LoadModel, ReopenEcsPort, OnNewDocument, Serialize, OnFileOpen) |
| windas_app.h/.cpp | CWINDASApp (ctor, dtor, InitInstance non-UI part), release-record files, CheckExpertFile |
| monitor_ops.h/.cpp | MonitorEnter/ExitService, Power, Key/UMT on/off, std sequences, registry, SelectTiming, Mdl SG mode, DownloadPresetTimings, preset upload, ETI read |
| cont_sg_pattern.h/.cpp | CContSgPatternDlg logic (OnInitDialog + OnPatn1..30) with IContSgPatternView |
| app_files.h/.cpp | CHelpTextFile, CMdlSel* writers, vtable-only helpers, ModelDb_FreeDisplayTable |

## Rebuilt functions (110 tagged)
- CWINDASApp: 0x443d4a ctor, 0x444c00 dtor, 0x443daa InitInstance (non-UI: title, g_bExpert).
- CWINDASDoc: 0x444d08 ctor, 0x4451ad dtor, 0x44559e LoadModel, 0x445308 ReopenEcsPort, 0x4453cd
  OnNewDocument, 0x4453ed Serialize, 0x445402 OnFileOpen.
- CGlobals 0x43d912, 0x43d929, 0x43d93d, 0x43d95c, 0x43d97b, 0x43da07, 0x43da3b, 0x43da4b, 0x43da5b,
  0x43da6b, 0x43da7b, 0x43da8b, 0x43daa1; SetChassisGlobals 0x43d9a0.
- Monitor: 0x43dab2 MonitorEnterService, 0x43ded7 MonitorExitService, 0x43e21d PowerOn, 0x43e299 PowerOff,
  0x43e318/0x43e3a2 KeyOnOffA/B, 0x43e42c/0x43e4b6 UmtOnOffA/B, 0x43e540/0x43e69b RunStdSequenceA/B,
  0x43e7f9 ReloadCurrentModel, 0x43e828 SaveLastModelToRegistry, 0x43e88a LoadPrevModelFromRegistry,
  0x420190 CModel::SelectTiming, 0x43f69b/0x43f820 MdlEnter/ExitSgMode, 0x43f670/0x43f687 CSgModeGuard,
  0x40b616 GetMpuDataForCurrentStdEntry, 0x40b074 DownloadPresetTimings, 0x40f344 (register part only,
  as UploadPresetTimings + PresetCellText). ETI read of CAboutDlg::PreTranslateMessage 0x44459e is inline
  there: ReadEtiRaw (untagged, not a function of its own).
- CContSgPatternDlg: 0x4087c0 ctor, 0x409dc0 dtor, 0x408d1f OnInitDialog, OnPatn1..30 0x40978b..0x409d51.
- Release files: 0x439d50/0x439d67 CReleaseFile, 0x439fbb GetReleaseCount, 0x439d7b ReadReleaseRecords,
  0x43a1cd WriteReleaseRecords, 0x43a596 GetLastReleaseInfo, 0x43a682 CheckExpertFile.
- CHelpTextFile 0x4192f0, 0x419307, 0x419513 GetCount, 0x41931b Read.
- CMdlSel* Write 0x40479a (cya), 0x40599a (cmm), 0x40a48a (cus), 0x4227ba (mai) + ctors/dtors 0x404330/47,
  0x405530/47, 0x40a020/37, 0x422350/67; CNibbleCodec 0x4050c0/d7, CModelDb 0x424730/47,
  CModelDisplayTable 0x4258a0/b7, CServiceKey 0x42a140/57, ModelDb_FreeDisplayTable 0x4258cb.

## The 30 one-line register writers and 0xCDCD (answer)
They are `CContSgPatternDlg::OnPatn1..OnPatn30` (BN_CLICKED ids 129..158, dialog 102 "Cont SG"). Each does
`WriteReg(g_pEcs, chs+0x81c[N-1], 1, 1)`. The dialog opens only when the SG type is 9 (eVilla), from
CMainFrame::OnContSg 0x41d13d (SG type 8 MANUAL gives an error box, others open CControlSgDlg) and
CWINDASView::OnKeyF6ContSg 0x44658d.

OnInitDialog 0x408d1f hides every button whose register is `< 1` as a signed short, otherwise sets the
caption to the register name. `(short)0xCDCD = -12851`, so for the 18 chassis whose table is all 0xCDCD
(19N3P AiVt D1 D1Q D98 D99 D99O F99 G1 G1W LCD M1_Box N3 N3C N3P N3S ST21 V3) **all 30 buttons are hidden**
(also for the all-zero tables: 19VC CR1 CRV EL1 LCDTV M1 SLM1 VC). The buttons are plain PUSHBUTTONs
(not default, no mnemonic), so **the original never calls OnPatnN for those chassis**. Only nt1 has real
entries (pattern registers 0x0400.., "AllWhite" etc.).

If one were called anyway: WriteReg does not validate the handle. block = 0xCD, REG index =
blockStart[0xCD] + 0xCD. blockStart is the inline array of the CEcsMonitor object (operator new(0x85c), not
zeroed; BuildBlockIndex fills only the blocks the file has). **UNSURE**: in the original the entry is
uninitialised heap, most likely 0 on a fresh heap -> REG[205]. For G1.bus REG[205] is "LCC_RB" (handle
0x02C6, group 8 "REG (0-255)", write cmd 2 "REG write(16)" `01 10 A D[4nib] FF`), so it would send
**`01 10 C6 00 00 00 01 FF`**, i.e. write 1 to LCC_RB, a real deflection register. The rebuild zeroes the
array, so it does exactly that, deterministically (test `cont_sg_pattern_g1_cdcd_call_writes_reg_205`).
REG[205] per 0xCDCD chassis: 19N3P/N3/N3C/N3P/N3S ACT_RATIO_HIGH, AiVt CSC_COEFF, D1 SCAP10, D1Q SCAP3,
D98 PINBAL_TOP, D99/D99O REG198, F99 PINBAL_BTM, G1 LCC_RB, G1W LCC_RT, LCD dummy197, M1_Box CLP_MASK,
ST21 DISTANCE_LEVEL, V3 REG197. For the owner's G1 monitor: nothing is ever sent through this path by the
original UI.

## Behaviour notes (checked by tests)
- Doc ctor: "INIT" != "INIT_OK" -> writes INIT_OK, ECS_TYPE 1, ECS_PORT 1, SG_NAME/SG_PORT/SG_ISANO 0 and
  uses those; else reads ECS_PORT, SG_NAME, SG_PORT, SG_ISANO, ECS_TYPE (default 0). ECS type = 1 if the
  stored value is 1, else 2. Then SG open/init, LoadPrevModelFromRegistry, LoadModel(doc+0x68).
- LoadModel sends nothing; it does not set the ECS type or open the port (ctor / ReopenEcsPort do).
- EnterService packets: CR1 `F1 08 01 F0 01 01 02 EE`, then the masked Key on/off read-modify-write;
  G1 Enter Factory, then 0x0c02 ("!Key on/off") twice (list entry + MonitorKeyOnOffB). The -9xy goto path
  (G1 0b00 = -923: on a malformed reply run entries 1..2, retry entry 0, continue at entry 3) is tested.
- DownloadPresetTimings CR1 3549: full sequence in `download_preset_timings_cr1_3549` (deferred writes of
  the five preset fields merge into one "Fre" block write per preset).
- Expected packets were derived by hand from the command/REG tables; the fake answers from the reply
  templates. They have not been compared with a capture from the original (none exists yet).

## UNSURE
- 0xCDCD block-start value in the original (uninitialised heap), see above.
- AppRegName stops at 16 characters (CString would run on for an unterminated 16-char name; none shipped).
- CWinApp size (theApp) in layouts: 0xC4 is a guess, bounded by 0xC8.
- CWINDASDoc +0x64: unknown, never seen used.

## DEVIATION
- ReopenEcsPort 0x445308: the original does not update g_pEcs (dangling; works because the allocator reuses
  the 0x85c block). Rebuild points g_pEcs at the new monitor.
- MonitorEnterService: HASP gate removed (key-present path always). Doc ctor: HASP query 0x929 removed.
- DownloadPresetTimings: "N_User ?" log prints an uninitialised stack word in the original; rebuild prints 0.
- SelectTiming: uninitialised record for an invalid timing number -> zeros; PRE/ADJ index not range checked
  in the original -> zeros outside the tables.
- MdlEnter/ExitSgMode: selector uninitialised for which > 1 -> do nothing; index guard 0..4.
- GetMpuDataForCurrentStdEntry: page -1 / >= 20 -> 0.
- RunStdSequence: stops after 10 entries (original reads on if all 10 are used).
- ReadReleaseRecords: buffer of count*0x33+1 (the original's last read writes one byte past calloc).
  WriteReleaseRecords: header bytes 0x18..0x33 zeroed (stack garbage in the original).
- InitInstance with windas.rls missing: original crashes (calloc(0x33,-1) = NULL, reads NULL-0x66); rebuild
  keeps the bare title prefix.
- CHelpTextFile::Read and CMdlSel* Write: the throwing CFile constructor becomes a false return.
- Data-message/handle guards where the original would dereference NULL (no model loaded).

## ORIGINAL BUG (reproduced)
- MonitorExitService: a comm failure on a -9xy entry is not reported (list continues at the target).
- DownloadPresetTimings: the "Restore?" log line names the Service Save register (item 0x14).
- GetLastReleaseInfo returns -1 (0xffff) even on success.
- ReadReleaseRecords / HelpText GetCount: "Not Found" messages unreachable (Open without CFileException*):
  always "RELEASE File Err!" / "DAS_HELP File Err!" / "CATS HELP File Err!".
- CheckExpertFile: the serv.exp error message is formatted but never shown.
- CMdlSel* Write encodes the caller's records in place and does not truncate the file.

## Not done / left to others
- MpuWriteDefaults 0x4264ea and MpuWriteBlock/Type2/3/4 0x427230..0x427d6f: bound to CMpuDlg state; a dialog
  area should take them (they use g_nUserModes 0x460550 and the MPU tables of the model).
- CEcsMonitor thin wrappers 0x40bd7a/0x40bd93/0x40bdf1/0x40be5b: no callers; ecs area.
- FindServiceKeyFile2 0x42a2d3: Ghidra split tail of FindServiceKeyFile 0x42a16b (already rebuilt by data);
  not a function of its own, not tagged.
- CWINDASDoc::CreateObject 0x444c70 and the _GetBase*/message-map stubs: MFC boilerplate.
- Remaining FUN_ in 0x4467ee..0x4493b8 are HASP envelope / MD5 code; 0x4297e3.. / 0x429958.. are
  ActiveX InvokeHelper wrappers (MFC layer).
- NAMES.md says CGlobals vtable 0x451eb4; the ctor stores 0x451ff8 (0x451eb4 belongs to CReleaseFile).


## Wave 3 leftovers (2026-12-17)

Rebuilt (app area, 9 tags, `tests/app/test_app_wave3.cpp`, 2 tests):
- **0x4244b8 `ECS_TYPE`** is the Model Sel grid's double-click handler (CModelSelDlg event sink map 0x4517d8).
  I first rebuilt it here as a free function, then found that the dialog agent had rebuilt it in place as
  `CModelSelDlg::SelectModelRow` (src/core/dlgdata/model_sel_dlg.cpp, same behaviour). I removed my copy, so
  there is only one implementation.
- **0x43f983 `_StaticCtor_15Objects`** is not a static initialiser: a `__thiscall` CSgModeGuard member with one
  stack argument (`ret 4`) that only counts a short from 0 to 15. Proposed `CSgModeGuard::EmptyLoop15` (guess).
- **g_regNameStrings** CString[30] at 0x4605d8 ($E1..$E4 0x43d8bc/0x43d8cb/0x43d8e8/0x43d8fa): `RegNameStrings` in
  app_globals. Its only users are CFactPresetDlg (0x411b39, 0x4122cb, 0x4137c0), which store "*" or "" per
  preset timing: proposed name **g_factPresetMarks**. The rebuilt CFactPresetDlg keeps its own copy (m_marks).
- **g_modelDisplayTable** static CModelDisplayTable at 0x45fef0 ($E1..$E4 0x422a16/0x422a25/0x422a34/0x422a46):
  a global object in app_globals.cpp (`ModelDisplayTableObject()`). layouts/globals.h now names 0x45feec (the
  row pointer) g_modelDisplayRows to keep the two apart.
- layouts: globals.h gained g_prcButtonLabels, g_unusedModelNames, g_modelDisplayTable, the .bss "" words;
  app.h notes on CServiceKey/CSgModeGuard methods and the CModelSelDlg fields 0x4244b8 reads.

Not rebuilt on purpose: the single-CString globals' $E1..$E4 (g_strModelName/MdlFile/PrcPath/PrcDir
0x43d7c0..0x43d8ad, g_strDataFile 0x43ab80..0x43abba): their portable counterparts are members of
g_app / dialog state, not standalone definitions. theApp's quartet (0x443d6b..) is MFC plumbing (UI agent).

### Proposed names for the FUN_ cluster 0x428372..0x42a782 (not edited into NAMES.md)

What they are (matching/tu_map.md TUs 34-37): **msflexgrid.cpp**, the ClassWizard wrapper of the MSFlexGrid
ActiveX control (`CMSFlexGrid : CWnd`, one `CWnd::InvokeHelper` call per property access), **PassKey.cpp**
(CServiceKey) and **picture.cpp** (`CPicture : COleDispatchDriver`). Dispids were read from each function's
pushes before the InvokeHelper / GetProperty / SetProperty call and matched against the type library
extracted from `original/windas/activex/MSFLXGRD.OCX` (LoadTypeLibEx on the TYPELIB resource, interface
IMSFlexGrid). The wrapper order is the type library's member order, which also confirms each name. The
wrapper has no FontName..FontUnderline (0x5b-0x60) and no AboutBox: it was generated from an older (5.0)
MSFlexGrid type library. The UI agent's `src/ui/msflexgrid.cpp` (written in parallel) agrees with every
name below except SetRefDataSource (see the row).

Other addresses in the range:

| Address | Proposed name | Confidence | Evidence |
|---|---|---|---|
| 0x42a120 | `COleFont::COleFont(LPDISPATCH)` (identical-code helper also used for CPicture returns) | likely | `COleDispatchDriver(p, TRUE)`; called by GetFont/GetMouseIcon/GetPicture/GetCellPicture/GetDataSource |
| 0x42a2d3 | part of `FindServiceKeyFile` 0x42a16b (not a function) | sure | see rebuild_data.md wave 3 |
| 0x42a4b0 | `CServiceKey::scalar deleting destructor` | sure | calls 0x42a157, then operator delete if (flags & 1) |
| 0x42a690 | `CPasswordDlg::scalar deleting destructor` | sure | calls ~CPasswordDlg 0x42a53f, then 0x406d40 |
| 0x42a6c0 | `operator==(LPCTSTR, const CString&)` | sure | `s2.Compare(s1) == 0` (COMDAT, PasswordDlg.cpp) |
| 0x42a6e0 / 0x42a700 / 0x42a720 | `CPicture::GetHandle / GethPal / SethPal` | sure | Get/SetProperty dispid 0 / 2 / 2, VT_I4 |
| 0x42a741 / 0x42a762 / 0x42a782 | `CPicture::GetType / GetWidth / GetHeight` | sure | dispid 3 (VT_I2) / 4 / 5 (VT_I4) |
| 0x4190e8..0x4192c2 | `COleFont::SetName, Get/SetSize, Get/SetBold, Get/SetItalic, Get/SetUnderline, Get/SetStrikethrough, Get/SetWeight, Get/SetCharset` (in address order) | sure | font.cpp, Get/SetProperty dispids 0, 2..8 (VT_BSTR, VT_CY, VT_BOOL x4, VT_I2 x2) |

The 151 msflexgrid.cpp wrappers:

| Address | Proposed name | Confidence | Evidence |
|---|---|---|---|
| 0x428372 | `CMSFlexGrid::GetFixedRows` | sure | InvokeHelper(dispid 0x6, PROPERTYGET) |
| 0x42839a | `CMSFlexGrid::SetFixedRows` | sure | InvokeHelper(dispid 0x6, PROPERTYPUT) |
| 0x4283c4 | `CMSFlexGrid::GetFixedCols` | sure | InvokeHelper(dispid 0x7, PROPERTYGET) |
| 0x4283ec | `CMSFlexGrid::SetFixedCols` | sure | InvokeHelper(dispid 0x7, PROPERTYPUT) |
| 0x428416 | `CMSFlexGrid::GetVersion` | sure | InvokeHelper(dispid 0x1, PROPERTYGET) |
| 0x42843f | `CMSFlexGrid::GetFormatString` | sure | InvokeHelper(dispid 0x2, PROPERTYGET) |
| 0x4284be | `CMSFlexGrid::SetFormatString` | sure | InvokeHelper(dispid 0x2, PROPERTYPUT) |
| 0x4284e8 | `CMSFlexGrid::GetTopRow` | sure | InvokeHelper(dispid 0x8, PROPERTYGET) |
| 0x428510 | `CMSFlexGrid::SetTopRow` | sure | InvokeHelper(dispid 0x8, PROPERTYPUT) |
| 0x42853a | `CMSFlexGrid::GetLeftCol` | sure | InvokeHelper(dispid 0x9, PROPERTYGET) |
| 0x428562 | `CMSFlexGrid::SetLeftCol` | sure | InvokeHelper(dispid 0x9, PROPERTYPUT) |
| 0x428682 | `CMSFlexGrid::GetColSel` | sure | InvokeHelper(dispid 0xd, PROPERTYGET) |
| 0x4286aa | `CMSFlexGrid::SetColSel` | sure | InvokeHelper(dispid 0xd, PROPERTYPUT) |
| 0x42877d | `CMSFlexGrid::GetBackColor` | sure | InvokeHelper(dispid 0xfffffe0b, PROPERTYGET) |
| 0x4287a8 | `CMSFlexGrid::SetBackColor` | sure | InvokeHelper(dispid 0xfffffe0b, PROPERTYPUT) |
| 0x4287d5 | `CMSFlexGrid::GetForeColor` | sure | InvokeHelper(dispid 0xfffffdff, PROPERTYGET) |
| 0x428800 | `CMSFlexGrid::SetForeColor` | sure | InvokeHelper(dispid 0xfffffdff, PROPERTYPUT) |
| 0x42882d | `CMSFlexGrid::GetBackColorFixed` | sure | InvokeHelper(dispid 0xe, PROPERTYGET) |
| 0x428855 | `CMSFlexGrid::SetBackColorFixed` | sure | InvokeHelper(dispid 0xe, PROPERTYPUT) |
| 0x42887f | `CMSFlexGrid::GetForeColorFixed` | sure | InvokeHelper(dispid 0xf, PROPERTYGET) |
| 0x4288a7 | `CMSFlexGrid::SetForeColorFixed` | sure | InvokeHelper(dispid 0xf, PROPERTYPUT) |
| 0x4288d1 | `CMSFlexGrid::GetBackColorSel` | sure | InvokeHelper(dispid 0x10, PROPERTYGET) |
| 0x4288f9 | `CMSFlexGrid::SetBackColorSel` | sure | InvokeHelper(dispid 0x10, PROPERTYPUT) |
| 0x428923 | `CMSFlexGrid::GetForeColorSel` | sure | InvokeHelper(dispid 0x11, PROPERTYGET) |
| 0x42894b | `CMSFlexGrid::SetForeColorSel` | sure | InvokeHelper(dispid 0x11, PROPERTYPUT) |
| 0x428975 | `CMSFlexGrid::GetBackColorBkg` | sure | InvokeHelper(dispid 0x12, PROPERTYGET) |
| 0x42899d | `CMSFlexGrid::SetBackColorBkg` | sure | InvokeHelper(dispid 0x12, PROPERTYPUT) |
| 0x4289c7 | `CMSFlexGrid::GetWordWrap` | sure | InvokeHelper(dispid 0x13, PROPERTYGET) |
| 0x4289ef | `CMSFlexGrid::SetWordWrap` | sure | InvokeHelper(dispid 0x13, PROPERTYPUT) |
| 0x428a19 | `CMSFlexGrid::GetFont` | sure | InvokeHelper(dispid 0xfffffe00, PROPERTYGET) |
| 0x428a61 | `CMSFlexGrid::SetRefFont` | sure | InvokeHelper(dispid 0xfffffe00, PROPERTYPUTREF) |
| 0x428a8e | `CMSFlexGrid::GetFontWidth` | sure | InvokeHelper(dispid 0x54, PROPERTYGET) |
| 0x428ab6 | `CMSFlexGrid::SetFontWidth` | sure | InvokeHelper(dispid 0x54, PROPERTYPUT) |
| 0x428ae5 | `CMSFlexGrid::GetCellFontName` | sure | InvokeHelper(dispid 0x4d, PROPERTYGET) |
| 0x428b64 | `CMSFlexGrid::SetCellFontName` | sure | InvokeHelper(dispid 0x4d, PROPERTYPUT) |
| 0x428b8e | `CMSFlexGrid::GetCellFontSize` | sure | InvokeHelper(dispid 0x4e, PROPERTYGET) |
| 0x428bb6 | `CMSFlexGrid::SetCellFontSize` | sure | InvokeHelper(dispid 0x4e, PROPERTYPUT) |
| 0x428be5 | `CMSFlexGrid::GetCellFontBold` | sure | InvokeHelper(dispid 0x4f, PROPERTYGET) |
| 0x428c0d | `CMSFlexGrid::SetCellFontBold` | sure | InvokeHelper(dispid 0x4f, PROPERTYPUT) |
| 0x428c37 | `CMSFlexGrid::GetCellFontItalic` | sure | InvokeHelper(dispid 0x50, PROPERTYGET) |
| 0x428c5f | `CMSFlexGrid::SetCellFontItalic` | sure | InvokeHelper(dispid 0x50, PROPERTYPUT) |
| 0x428c89 | `CMSFlexGrid::GetCellFontUnderline` | sure | InvokeHelper(dispid 0x51, PROPERTYGET) |
| 0x428cb1 | `CMSFlexGrid::SetCellFontUnderline` | sure | InvokeHelper(dispid 0x51, PROPERTYPUT) |
| 0x428cdb | `CMSFlexGrid::GetCellFontStrikeThrough` | sure | InvokeHelper(dispid 0x52, PROPERTYGET) |
| 0x428d03 | `CMSFlexGrid::SetCellFontStrikeThrough` | sure | InvokeHelper(dispid 0x52, PROPERTYPUT) |
| 0x428d2d | `CMSFlexGrid::GetCellFontWidth` | sure | InvokeHelper(dispid 0x53, PROPERTYGET) |
| 0x428d55 | `CMSFlexGrid::SetCellFontWidth` | sure | InvokeHelper(dispid 0x53, PROPERTYPUT) |
| 0x428d84 | `CMSFlexGrid::GetTextStyle` | sure | InvokeHelper(dispid 0x14, PROPERTYGET) |
| 0x428dac | `CMSFlexGrid::SetTextStyle` | sure | InvokeHelper(dispid 0x14, PROPERTYPUT) |
| 0x428dd6 | `CMSFlexGrid::GetTextStyleFixed` | sure | InvokeHelper(dispid 0x15, PROPERTYGET) |
| 0x428dfe | `CMSFlexGrid::SetTextStyleFixed` | sure | InvokeHelper(dispid 0x15, PROPERTYPUT) |
| 0x428e28 | `CMSFlexGrid::GetScrollTrack` | sure | InvokeHelper(dispid 0x16, PROPERTYGET) |
| 0x428e50 | `CMSFlexGrid::SetScrollTrack` | sure | InvokeHelper(dispid 0x16, PROPERTYPUT) |
| 0x428e7a | `CMSFlexGrid::GetFocusRect` | sure | InvokeHelper(dispid 0x17, PROPERTYGET) |
| 0x428ea2 | `CMSFlexGrid::SetFocusRect` | sure | InvokeHelper(dispid 0x17, PROPERTYPUT) |
| 0x428ecc | `CMSFlexGrid::GetHighLight` | sure | InvokeHelper(dispid 0x18, PROPERTYGET) |
| 0x428ef4 | `CMSFlexGrid::SetHighLight` | sure | InvokeHelper(dispid 0x18, PROPERTYPUT) |
| 0x428f1e | `CMSFlexGrid::GetRedraw` | sure | InvokeHelper(dispid 0x19, PROPERTYGET) |
| 0x428f70 | `CMSFlexGrid::GetScrollBars` | sure | InvokeHelper(dispid 0x1a, PROPERTYGET) |
| 0x428f98 | `CMSFlexGrid::SetScrollBars` | sure | InvokeHelper(dispid 0x1a, PROPERTYPUT) |
| 0x428fc2 | `CMSFlexGrid::GetMouseRow` | sure | InvokeHelper(dispid 0x1b, PROPERTYGET) |
| 0x428fea | `CMSFlexGrid::GetMouseCol` | sure | InvokeHelper(dispid 0x1c, PROPERTYGET) |
| 0x429012 | `CMSFlexGrid::GetCellLeft` | sure | InvokeHelper(dispid 0x1d, PROPERTYGET) |
| 0x42903a | `CMSFlexGrid::GetCellTop` | sure | InvokeHelper(dispid 0x1e, PROPERTYGET) |
| 0x429062 | `CMSFlexGrid::GetCellWidth` | sure | InvokeHelper(dispid 0x1f, PROPERTYGET) |
| 0x42908a | `CMSFlexGrid::GetCellHeight` | sure | InvokeHelper(dispid 0x20, PROPERTYGET) |
| 0x4290b2 | `CMSFlexGrid::GetRowHeightMin` | sure | InvokeHelper(dispid 0x21, PROPERTYGET) |
| 0x4290da | `CMSFlexGrid::SetRowHeightMin` | sure | InvokeHelper(dispid 0x21, PROPERTYPUT) |
| 0x429104 | `CMSFlexGrid::GetFillStyle` | sure | InvokeHelper(dispid 0xfffffe01, PROPERTYGET) |
| 0x42912f | `CMSFlexGrid::SetFillStyle` | sure | InvokeHelper(dispid 0xfffffe01, PROPERTYPUT) |
| 0x42915c | `CMSFlexGrid::GetGridLines` | sure | InvokeHelper(dispid 0x22, PROPERTYGET) |
| 0x429184 | `CMSFlexGrid::SetGridLines` | sure | InvokeHelper(dispid 0x22, PROPERTYPUT) |
| 0x4291ae | `CMSFlexGrid::GetGridLinesFixed` | sure | InvokeHelper(dispid 0x23, PROPERTYGET) |
| 0x4291d6 | `CMSFlexGrid::SetGridLinesFixed` | sure | InvokeHelper(dispid 0x23, PROPERTYPUT) |
| 0x429200 | `CMSFlexGrid::GetGridColor` | sure | InvokeHelper(dispid 0x24, PROPERTYGET) |
| 0x429228 | `CMSFlexGrid::SetGridColor` | sure | InvokeHelper(dispid 0x24, PROPERTYPUT) |
| 0x429252 | `CMSFlexGrid::GetGridColorFixed` | sure | InvokeHelper(dispid 0x25, PROPERTYGET) |
| 0x42927a | `CMSFlexGrid::SetGridColorFixed` | sure | InvokeHelper(dispid 0x25, PROPERTYPUT) |
| 0x4292a4 | `CMSFlexGrid::GetCellBackColor` | sure | InvokeHelper(dispid 0x26, PROPERTYGET) |
| 0x4292cc | `CMSFlexGrid::SetCellBackColor` | sure | InvokeHelper(dispid 0x26, PROPERTYPUT) |
| 0x4292f6 | `CMSFlexGrid::GetCellForeColor` | sure | InvokeHelper(dispid 0x27, PROPERTYGET) |
| 0x42931e | `CMSFlexGrid::SetCellForeColor` | sure | InvokeHelper(dispid 0x27, PROPERTYPUT) |
| 0x429348 | `CMSFlexGrid::GetCellAlignment` | sure | InvokeHelper(dispid 0x28, PROPERTYGET) |
| 0x42939c | `CMSFlexGrid::GetCellTextStyle` | sure | InvokeHelper(dispid 0x29, PROPERTYGET) |
| 0x4293c4 | `CMSFlexGrid::SetCellTextStyle` | sure | InvokeHelper(dispid 0x29, PROPERTYPUT) |
| 0x4293ee | `CMSFlexGrid::GetCellPictureAlignment` | sure | InvokeHelper(dispid 0x2b, PROPERTYGET) |
| 0x429417 | `CMSFlexGrid::SetCellPictureAlignment` | sure | InvokeHelper(dispid 0x2b, PROPERTYPUT) |
| 0x429442 | `CMSFlexGrid::GetClip` | sure | InvokeHelper(dispid 0x2d, PROPERTYGET) |
| 0x4294c1 | `CMSFlexGrid::SetClip` | sure | InvokeHelper(dispid 0x2d, PROPERTYPUT) |
| 0x4294eb | `CMSFlexGrid::SetSort` | sure | InvokeHelper(dispid 0x2e, PROPERTYPUT) |
| 0x429516 | `CMSFlexGrid::GetSelectionMode` | sure | InvokeHelper(dispid 0x2f, PROPERTYGET) |
| 0x42953e | `CMSFlexGrid::SetSelectionMode` | sure | InvokeHelper(dispid 0x2f, PROPERTYPUT) |
| 0x429568 | `CMSFlexGrid::GetMergeCells` | sure | InvokeHelper(dispid 0x30, PROPERTYGET) |
| 0x429590 | `CMSFlexGrid::SetMergeCells` | sure | InvokeHelper(dispid 0x30, PROPERTYPUT) |
| 0x4295ba | `CMSFlexGrid::GetAllowBigSelection` | sure | InvokeHelper(dispid 0x33, PROPERTYGET) |
| 0x4295e2 | `CMSFlexGrid::SetAllowBigSelection` | sure | InvokeHelper(dispid 0x33, PROPERTYPUT) |
| 0x42960c | `CMSFlexGrid::GetAllowUserResizing` | sure | InvokeHelper(dispid 0x34, PROPERTYGET) |
| 0x429634 | `CMSFlexGrid::SetAllowUserResizing` | sure | InvokeHelper(dispid 0x34, PROPERTYPUT) |
| 0x42965e | `CMSFlexGrid::GetBorderStyle` | sure | InvokeHelper(dispid 0xfffffe08, PROPERTYGET) |
| 0x429689 | `CMSFlexGrid::SetBorderStyle` | sure | InvokeHelper(dispid 0xfffffe08, PROPERTYPUT) |
| 0x4296b6 | `CMSFlexGrid::GetHWnd` | sure | InvokeHelper(dispid 0xfffffdfd, PROPERTYGET) |
| 0x4296e1 | `CMSFlexGrid::GetEnabled` | sure | InvokeHelper(dispid 0xfffffdfe, PROPERTYGET) |
| 0x42970c | `CMSFlexGrid::SetEnabled` | sure | InvokeHelper(dispid 0xfffffdfe, PROPERTYPUT) |
| 0x429739 | `CMSFlexGrid::GetAppearance` | sure | InvokeHelper(dispid 0xfffffdf8, PROPERTYGET) |
| 0x429764 | `CMSFlexGrid::SetAppearance` | sure | InvokeHelper(dispid 0xfffffdf8, PROPERTYPUT) |
| 0x429791 | `CMSFlexGrid::GetMousePointer` | sure | InvokeHelper(dispid 0x35, PROPERTYGET) |
| 0x4297b9 | `CMSFlexGrid::SetMousePointer` | sure | InvokeHelper(dispid 0x35, PROPERTYPUT) |
| 0x4297e3 | `CMSFlexGrid::GetMouseIcon` | sure | InvokeHelper(dispid 0x36, PROPERTYGET) |
| 0x429828 | `CMSFlexGrid::SetRefMouseIcon` | sure | InvokeHelper(dispid 0x36, PROPERTYPUTREF) |
| 0x429852 | `CMSFlexGrid::GetPictureType` | sure | InvokeHelper(dispid 0x32, PROPERTYGET) |
| 0x42987a | `CMSFlexGrid::SetPictureType` | sure | InvokeHelper(dispid 0x32, PROPERTYPUT) |
| 0x4298a4 | `CMSFlexGrid::GetPicture` | sure | InvokeHelper(dispid 0x31, PROPERTYGET) |
| 0x4298e9 | `CMSFlexGrid::GetCellPicture` | sure | InvokeHelper(dispid 0x2a, PROPERTYGET) |
| 0x42992e | `CMSFlexGrid::SetRefCellPicture` | sure | InvokeHelper(dispid 0x2a, PROPERTYPUTREF) |
| 0x429958 | `CMSFlexGrid::GetTextArray` | sure | InvokeHelper(dispid 0x37, PROPERTYGET) |
| 0x4299df | `CMSFlexGrid::SetTextArray` | sure | InvokeHelper(dispid 0x37, PROPERTYPUT) |
| 0x429a0d | `CMSFlexGrid::GetColAlignment` | sure | InvokeHelper(dispid 0x38, PROPERTYGET) |
| 0x429a3f | `CMSFlexGrid::SetColAlignment` | sure | InvokeHelper(dispid 0x38, PROPERTYPUT) |
| 0x429a6e | `CMSFlexGrid::GetColWidth` | sure | InvokeHelper(dispid 0x39, PROPERTYGET) |
| 0x429acd | `CMSFlexGrid::GetRowHeight` | sure | InvokeHelper(dispid 0x3a, PROPERTYGET) |
| 0x429b2c | `CMSFlexGrid::GetMergeRow` | sure | InvokeHelper(dispid 0x3b, PROPERTYGET) |
| 0x429b5d | `CMSFlexGrid::SetMergeRow` | sure | InvokeHelper(dispid 0x3b, PROPERTYPUT) |
| 0x429b8b | `CMSFlexGrid::GetMergeCol` | sure | InvokeHelper(dispid 0x3c, PROPERTYGET) |
| 0x429bbc | `CMSFlexGrid::SetMergeCol` | sure | InvokeHelper(dispid 0x3c, PROPERTYPUT) |
| 0x429bea | `CMSFlexGrid::SetRowPosition` | sure | InvokeHelper(dispid 0x3d, PROPERTYPUT) |
| 0x429c18 | `CMSFlexGrid::SetColPosition` | sure | InvokeHelper(dispid 0x3e, PROPERTYPUT) |
| 0x429c46 | `CMSFlexGrid::GetRowData` | sure | InvokeHelper(dispid 0x3f, PROPERTYGET) |
| 0x429c77 | `CMSFlexGrid::SetRowData` | sure | InvokeHelper(dispid 0x3f, PROPERTYPUT) |
| 0x429ca5 | `CMSFlexGrid::GetColData` | sure | InvokeHelper(dispid 0x40, PROPERTYGET) |
| 0x429cd6 | `CMSFlexGrid::SetColData` | sure | InvokeHelper(dispid 0x40, PROPERTYPUT) |
| 0x429d04 | `CMSFlexGrid::GetTextMatrix` | sure | InvokeHelper(dispid 0x41, PROPERTYGET) |
| 0x429d8f | `CMSFlexGrid::SetTextMatrix` | sure | InvokeHelper(dispid 0x41, PROPERTYPUT) |
| 0x429dc1 | `CMSFlexGrid::AddItem` | sure | InvokeHelper(dispid 0x42, METHOD) |
| 0x429def | `CMSFlexGrid::RemoveItem` | sure | InvokeHelper(dispid 0x43, METHOD) |
| 0x429e19 | `CMSFlexGrid::Clear` | sure | InvokeHelper(dispid 0x44, METHOD) |
| 0x429e3a | `CMSFlexGrid::Refresh` | sure | InvokeHelper(dispid 0xfffffdda, METHOD) |
| 0x429e5e | `CMSFlexGrid::GetDataSource` | sure | InvokeHelper(dispid 0x4c, PROPERTYGET) |
| 0x429ea3 | `CMSFlexGrid::SetDataSource` | likely | InvokeHelper(dispid 0x4c, PROPERTYPUT); UI agent's msflexgrid.cpp says SetRefDataSource (the code uses PROPERTYPUT) |
| 0x429ecd | `CMSFlexGrid::GetRowIsVisible` | sure | InvokeHelper(dispid 0x55, PROPERTYGET) |
| 0x429efe | `CMSFlexGrid::GetColIsVisible` | sure | InvokeHelper(dispid 0x56, PROPERTYGET) |
| 0x429f2f | `CMSFlexGrid::GetRowPos` | sure | InvokeHelper(dispid 0x57, PROPERTYGET) |
| 0x429f60 | `CMSFlexGrid::GetColPos` | sure | InvokeHelper(dispid 0x58, PROPERTYGET) |
| 0x429f91 | `CMSFlexGrid::GetGridLineWidth` | sure | InvokeHelper(dispid 0x59, PROPERTYGET) |
| 0x429fba | `CMSFlexGrid::SetGridLineWidth` | sure | InvokeHelper(dispid 0x59, PROPERTYPUT) |
| 0x429fe5 | `CMSFlexGrid::GetFixedAlignment` | sure | InvokeHelper(dispid 0x5a, PROPERTYGET) |
| 0x42a017 | `CMSFlexGrid::SetFixedAlignment` | sure | InvokeHelper(dispid 0x5a, PROPERTYPUT) |
| 0x42a046 | `CMSFlexGrid::GetRightToLeft` | sure | InvokeHelper(dispid 0xfffffd9d, PROPERTYGET) |
| 0x42a071 | `CMSFlexGrid::SetRightToLeft` | sure | InvokeHelper(dispid 0xfffffd9d, PROPERTYPUT) |
| 0x42a09e | `CMSFlexGrid::GetOLEDropMode` | sure | InvokeHelper(dispid 0x60f, PROPERTYGET) |
| 0x42a0c9 | `CMSFlexGrid::SetOLEDropMode` | sure | InvokeHelper(dispid 0x60f, PROPERTYPUT) |
| 0x42a0f6 | `CMSFlexGrid::OLEDrag` | sure | InvokeHelper(dispid 0x610, METHOD) |

## Final sweep (2026-12-17)

Before: `python -I tools/coverage.py --remaining` listed 206 functions, 6690 bytes (rebuilt 97.6% of bytes).
After: 39 functions, 947 bytes (rebuilt 962 of 1001 target functions, 99.7% of bytes). The target shrank
from 1112 to 1001 functions because 111 addresses moved to the new `EXCLUDED` dict in `tools/coverage.py`
(`--excluded` prints it with reasons). Every scalar deleting destructor below was byte-checked: `call ~X;
and eax,1; je; call operator delete; ret 4`. Non-MFC classes (vtable slot 0) call ::operator delete
0x44952a. CObject classes (slot 1) call CObject::operator delete 0x406d40. Tests: `mingw32-make test` passes
(data 23, sg 25, dlgpreset 21 tests; the new ones are `data_sweep_destructors_free_block_and_move_keeps_it`,
`sg_ctrl_ctor_dtor_share_global_state` and `fact_preset_simple_sign_extend8_copy`).

### (a) Rebuilt (real code with a counterpart)
| Address | Function | Where |
|---|---|---|
| 0x40497b | CChsData::~CChsData (vtable reset, free(block)) | data/chs_data.h/.cpp (explicit dtor; moves defaulted) |
| 0x41ea9b | CMdlData::~CMdlData | data/mdl_data.h/.cpp |
| 0x43fa1b | CStdData::~CStdData | data/std_data.h/.cpp |
| 0x43eb40 / 0x43eb57 | CSgCtrl::CSgCtrl / ~CSgCtrl (vtable store only in the original) | sg/sg_ctrl.h |
| 0x416e60 | SignExtend8, FactPresetSimpleDlg.cpp's own copy | dlgpreset `fact_preset_simple::SignExtend8`, used by ReadAllValues |

### (b) Compiler-generated, tagged on the existing class or global
| Address | What | Tagged on |
|---|---|---|
| 0x404910, 0x405b10, 0x40a600, 0x422930 | scalar deleting dtors CMdlSelCya / Cmm / Cus / Mai | app/app_files.cpp dtors |
| 0x4052b0, 0x4197e0, 0x425870, 0x425f40, 0x42a4b0 | CNibbleCodec, CHelpTextFile, CModelDb, CModelDisplayTable, CServiceKey | app/app_files.cpp dtors |
| 0x43aab0 / 0x444bd0 | CReleaseFile / CWINDASApp | app/windas_app.cpp |
| 0x43eb10 | CGlobals | app/app_globals.cpp |
| 0x43f9c0 | CSgModeGuard | app/monitor_ops.cpp |
| 0x445b00 | CWINDASDoc | app/windas_doc.cpp |
| 0x405090, 0x4204e0, 0x43fe90 | CChsData, CMdlData, CStdData | data/*.cpp dtors |
| 0x43f640 | CSgCtrl | sg/sg_ctrl.h |
| 0x408560, 0x409d90, 0x41ea40 | CControlSgDlg, CContSgPatternDlg, CManualSgDlg (calls 0x415370) | dlgpreset/sg_dlgs.cpp |
| 0x40acd0, 0x40b6f0, 0x440450 | CDcnvPointDlg, CDownloadTimingDlg, CUmtInitDlg (calls 0x41da60) | dlgpreset/timing_dlgs.cpp |
| 0x415340, 0x418690 | CFactPresetDlg, CFactPresetSimpleDlg | dlgpreset/fact_preset_dlg.cpp, fact_preset_simple_dlg.cpp |
| 0x41ca60, 0x43d790 | CLoadDataDlg, CSaveDataDlg (dtor lines only, no save/load bodies touched) | dlgdata/data_dlgs.cpp |
| 0x4387a0 | CStepDlg (calls 0x42dd67) | prc/ProcedureRunner.cpp |
| 0x438820 / 0x438840 | JobMath's local struct {CString; short; short}: implicit ctor / dtor (were ConstructElement / DestructElement), passed to the eh vector iterators for the two 30 x 8-byte arrays | prc/JobMath.cpp `struct Token` |
| 0x41dbc0, 0x41e0ed, 0x41e0ff | $E1/$E3/$E4 of g_manualSgLabels ($E2 0x41dbcf was already tagged) | dlgpreset/sg_dlgs.cpp `g_manualSgLabels()` |
| 0x41e117, 0x41e126, 0x41e143, 0x41e155 | $E1..$E4 of g_manualSgText5 (CString[5] 0x45fc28, the rebuild keeps element 0 `infoText`) | same definition |
| 0x43d7c0, 0x43d7cf, 0x43d7de, 0x43d7f0 | $E1..$E4 of g_strModelName | app/app_globals.h `AppGlobals::strModelName` |
| 0x43d7ff, 0x43d80e, 0x43d81d, 0x43d82f | $E1..$E4 of g_strMdlFile | app/app_globals.h `AppGlobals::strMdlFile` |
| 0x43ab80, 0x43ab8f, 0x43aba8, 0x43abba | $E1..$E4 of g_strDataFile (0x460560 + 0x46055c) | dlgdata/dlg_common.h `DlgGlobals::dataFilePath/dataFileName` |

### (c) MFC/CRT inline or library code: `EXCLUDED` in tools/coverage.py
The whole rebuild_ui.md wave 3 list was merged in, plus the items below. Each entry in the dict gives its reason.
- Corrections to rebuild_ui.md: 0x41dac0 is `CRect::CRect(int,int,int,int)` (four stores, ret 0x10), not
  `CRect()`. The default `CRect::CRect()` is 0x4387d0 (`return this`, used twice in CStepDlg::OnInitDialog).
- 0x438860 CWnd::MoveWindow(LPCRECT, BOOL); 0x408760 CListBox::InsertString (LB_INSERTSTRING, was LogList_Add);
  0x41dba0 CToolBar::LoadToolBar(UINT); 0x406e20 AfxGetApp; 0x41db80 CWnd::OnKeyDown (Default(), ret 0xc);
  0x4153e0 CGdiObject ctor; 0x445b50 / 0x445b70 CDocument::IsModified / SetModifiedFlag.
- afx.inl / tchar.h: 0x404940 CString::operator LPCTSTR, 0x406de0 _tcscmp, 0x406da0 / 0x42a6c0 operator==, 0x406e00 /
  0x438800 operator!=, 0x406d40 / 0x406d60 CObject::operator delete / new, 0x422340 AFX_EXCEPTION_LINK dtor
  (AfxTryCleanup at the end of TRY blocks).
- Implicit dtors of MFC classes: 0x41cae0 CCommonDialog, 0x4466a0 CFormView (plus 0x41ca90 CFileDialog, 0x419890 /
  0x419910 CException / CFileException from the ui list).
- Scalar deleting dtors of MFC classes: 0x406ea0 CComboBox, 0x408600 CStatic, 0x408650 CButton, 0x4086d0 CListBox,
  0x40b7d0 CProgressCtrl, 0x415430 CObject, 0x415480 CGdiObject, 0x415510 CFont, 0x415640 CEdit, 0x415690
  CScrollBar, 0x4198b0 CException, 0x4198e0 CFileException.
- "CViewChildCtrl" (0x446700 ctor, 0x446720 deleting dtor) is MFC's CAnimateCtrl: its vtable 0x4527a8 has the
  MFC42 import CAnimateCtrl::GetRuntimeClass in slot 0, no app override, and the dtor is the ~CAnimateCtrl import.
- ClassWizard COleDispatchDriver wrappers with no callers: COleFont 0x419070 (GetName), 0x419109..0x4192a1;
  CPicture 0x42a700..0x42a762. names_session5.md already lists these ranges as library code, but coverage.py read
  only their end points.

### Left: counterparts in src/ui or src/core/ecs (not tagged here: other agents own those files)
| Address | What | Counterpart |
|---|---|---|
| 0x406d00 | CConfigDlg scalar deleting dtor (calls 0x4060f7) | src/ui/DataDlgs.cpp ~CConfigDlg |
| 0x4109f0 | CExpertDlg scalar deleting dtor (0x410a20) | src/ui/DataDlgs.cpp ~CExpertDlg |
| 0x444c20 | CAboutDlg scalar deleting dtor (0x4440e2) | src/ui/DataDlgs.cpp ~CAboutDlg |
| 0x41da30 | CMainFrame scalar deleting dtor (0x41cd18) | src/ui/MainFrm.cpp |
| 0x42d2e0 | CProcSelDlg scalar deleting dtor (0x42aa01) | src/ui/ProcSelDlg.cpp |
| 0x446670 | CWINDASView scalar deleting dtor (0x445ce3) | src/ui/WINDASView.cpp |
| 0x40ae20 | CMSFlexGrid scalar deleting dtor (0x40ae00) | src/ui/msflexgrid.h |
| 0x446141, 0x4462b9 | CWINDASView::GetField1C0 (return this+0x1c0, no callers), empty vtable slot 62 override | src/ui/WINDASView.* |
| 0x410b60/6f/7e/90 | $E1..$E4 g_fontFactPreset (CFont 0x45fbb8) | src/ui/apphost.h font |
| 0x42a7b0/bf/ce/e0 | $E1..$E4 g_fontProcSel (0x460040) | src/ui/ProcSelDlg.cpp g_procSelFont |
| 0x42d310/1f/56/68 | $E1..$E4 g_stepFonts (5 CFonts 0x4602b0) | src/ui/StepDlg.cpp |
| 0x42d39f/ae/bd/cf | $E1..$E4 g_fontStepBig (0x4602a8) | src/ui/StepDlg.cpp g_fRbName |
| 0x43d83e/4d/5c/6e | $E1..$E4 g_strPrcPath | src/ui/procsel_logic.h |
| 0x43d87d/8c/9b/ad | $E1..$E4 g_strPrcDir | src/ui/procsel_logic.h |
| 0x443d6b/7a/89/9b | $E1..$E4 theApp | src/ui/WINDAS.cpp theApp definition |
| 0x405500 | CSerialPort scalar deleting dtor (calls 0x405388) | src/core/ecs/serial_port.cpp |
| 0x40eae0 | CEcsPort scalar deleting dtor (0x40da48) | src/core/ecs/ecs_port.cpp |
