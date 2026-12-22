# Address -> name table

Confidence: **sure** (verified against the code), **likely** (strong evidence, not fully traced), **guess**.

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x4052f7 | `CSerialPort::CSerialPort(CString portName)` | likely | Sets vtable `0x44f6c4`, formats a port name, `CreateFileA(GENERIC_READ\|WRITE, OPEN_EXISTING)`, stores handle at `this+4`. Ghidra's output mixes up `this` with a stack slot here. |
| 0x405388 | `CSerialPort::Close` | likely | Only caller of `CloseHandle`. |
| 0x4053a9 | `CSerialPort::Configure(baud, byteSize, parity, stopBits, timeoutMs)` | sure | `GetCommState` -> sets DCB fields -> `SetCommState`; `SetCommTimeouts` with multipliers `2*(10000/baud)+2`. |
| 0x405458 | `CSerialPort::ReadByte` | likely | Only caller of `ReadFile`. |
| 0x405499 | `CSerialPort::WriteByte(BYTE)` | sure | `WriteFile` of exactly 1 byte; fails if fewer were written. |
| 0x4054da | `CSerialPort::Purge` | likely | Only caller of `PurgeComm`. |
| 0x4063c8 call site | security-key failure message (`AfxMessageBox` with string `0x4596b4`) | sure | Dongle message. |
| 0x43db37 | key-value check `== 0x8d96` | likely | Dongle check. |
| 0x40d96f | `CEcsPort::CEcsPort(CString port)` | sure | Calls the serial constructor, vtable `0x4506a0`, allocates 64x0x98 command table at `this+8`, configures 9600 8N1, 3000 ms. |
| 0x40dab2 | `CEcsPort::Transact(cmdId, argA, argB, sendData, replyData)` | sure | Builds packet from template, sends, receives, checks reply. Both ECS types. |
| 0x40e080 | `EcsCheckReply1(tmpl, reply, out)` | sure | Type 1 reply check, nibble rebuild. |
| 0x40e1d0 | `EcsCheckReply2(tmpl, reply, out)` | sure | Type 2 reply check, `0x60` NAK, 8-bit sum. |
| 0x40e3c5 | `CEcsPort::SendPacket` | sure | Wrapper around 0x40e52d. |
| 0x40e3ea | `CEcsPort::RecvPacket(buf, max)` | sure | Reads until 0xFF (type 1) or the length in byte[1] (type 2); logs. |
| 0x40e52d | `CEcsPort::SendPacketRaw(buf, max)` | sure | Purge, then writes bytes until 0xFF (type 1) or length (type 2); logs. |
| 0x40e673 | `CEcsPort::ShortPacketGet` | sure | Unused debug path; the string says "shortPacetGet in EcsFormat.cpp". |
| 0x40e721 | `CEcsPort::ReportError(code, cmd)` | guess | Called on every failure in Transact. |
| 0x40e976 | `CEcsPort::GetCommand(out, id)` | sure | Copies the 0x98-byte entry `id` from the table. |
| 0x40e9e2 | `EcsSetLogging(on)` | likely | Sets 0x45f918. |
| 0x40e9f7 | `EcsOpenLog()` | sure | Opens `ecs.log` or `ecs2.log` by type, sets logging on. |
| 0x40eaac | `EcsSetType(type)` | sure | Sets the format flag 0x45f930. |
| 0x4244b8 | `CModelSelDlg::OnDblClickGrid` | sure | Session 5 consolidation: was "model-select handler (sets ECS type, saves ECS_TYPE to the registry)", and names.tsv/decomp carried `ECS_TYPE` (picked from that text). Event sink entry 0x4517e8: control 1102 (FlexGrid) DISPID_DBLCLICK -601; also called by CModelSelDlg::PreTranslateMessage 0x42460c on Enter. Sets ECS type from record +0x2c, saves `WINDAS\ECS_TYPE`, loads the model [notes_models; map.md called it SelectModelRow] |


## Session 3 merge (from docs/notes_*.md and docs/map.md)

Merged by script. Rows marked CONFLICT need a decision. Details and evidence are in the source note named in [brackets].

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x404950 | `CChsData::CChsData` | likely |  [map] |
| 0x40499f | `CChsData::GetData` | sure |  [map] |
| 0x404e68 | `CChsData::Load` | likely | Resolved session 4 from:  `CChsFile::LoadFile(CString)` (likely) [cmdtable]; `CChsData::Load(path)` (likely) [map] |
| 0x4050eb | `NibbleSwapEncode(char*, n)` | sure | same body. Used before writing mdlsel records [models] |
| 0x4051cc | `NibbleSwapDecode(char*, n)` | sure | b>>4` over n bytes, NUL at n, strcpy back [models] |
| 0x405edb | `CConfigDlg::CConfigDlg` | sure |  [map] |
| 0x406327 | `CConfigDlg::OnInitDialog` | sure | Resolved session 4 from:  `C<Startup>ConfigDlg::OnInitDialog` (sure) [license]; `CConfigDlg::OnInitDialog` (sure) [map] |
| 0x40690a | `CConfigDlg::OnSelchangeEcsPort` | likely | CBN_SELCHANGE 1000 (combo order vs groupbox order not verified) [map] |
| 0x406f60 | `CControlSgDlg::CControlSgDlg` | sure |  [map] |
| 0x4087c0 | `CContSgPatternDlg::CContSgPatternDlg` | sure |  [map] |
| 0x40a630 | `CDcnvPointDlg::CDcnvPointDlg` | sure |  [map] |
| 0x40ab9a | `CDcnvPointDlg::OnSave` | likely |  [map] |
| 0x40ae80 | `CDownloadTimingDlg::CDownloadTimingDlg` | sure |  [map] |
| 0x40b074 | `DownloadPresetTimings` | guess | Resolved session 4 from:  **Preset-timing download** with progress bar: WriteReg Erase_UMT=0; per preset, sets group arg B to the preset index and writes 5 values (handles at chs+0xe8); then N_FACT_PRE = count, Restore (type 2 only), NEXT_U_MODE = count, Service Save (`S_save ... 15s`). (?) [cmdtable]; `DownloadPresetTimings` (guess) [cmdtable] |
| 0x40b5a6 | `CDownloadTimingDlg::OnGo` | sure |  [map] |
| 0x40b840 | `CProgressCtrl::SetPos` (inline copy) | likely |  [map] |
| 0x40b870 | `CEcsMonitor::CEcsMonitor(port)` | likely |  [map] |
| 0x40b895 | `CEcsMonitor::CEcsMonitor()` | likely | Session 5 consolidation: was `ctor of a class derived from CEcsDevice (vtable 0x450698)`. [cmdtable] |
| 0x40b8d0 | `CEcsMonitor::ReadReg` | likely | Session 5 consolidation: was `CEcsBus::ReadReg`. Resolved session 4 from:  `CEcsDevice::ReadReg(handle, &value, flags)` (?) [cmdtable]; `CEcsPort::RegRead(regId, &val, flag)` (likely) [prc]; `CEcsBus::ReadItem(code, out, flags)` (likely) [map] |
| 0x40ba83 | `CEcsMonitor::WriteReg` | likely | Session 5 consolidation: was `CEcsBus::WriteReg`. Resolved session 4 from:  `CEcsDevice::WriteReg(handle, value, flags)` (?) [cmdtable]; `CEcsPort::RegWrite(regId, val, flag)` (likely) [prc]; `CEcsBus::WriteItem(code, value, flags)` (likely) [map] |
| 0x40bc39 | `CEcsMonitor::ReadRegDirectH(handle, &value, flags)` | likely | Session 5 consolidation: was `CEcsDevice::ReadRegDirectH(handle, &value, flags)`. [cmdtable] |
| 0x40bdf1 | `CEcsMonitor::LoadFile` thunk | likely | Session 5 consolidation: was `CEcsDevice::LoadFile`. Forwards to 0x40d612; no callers [cmdtable] |
| 0x40bea0 | `CEcsBus::CEcsBus(port)` | likely | calls CEcsPort ctor, item tables [map] |
| 0x40bfae | `CEcsBus::CEcsBus()` | likely | Session 5 consolidation: was `CEcsDevice::CEcsDevice()`. Calls 0x40da06, vtable 0x45069c, callocs GRP/R_B/REG/(4000x0x24) tables. Class name is a guess [cmdtable] |
| 0x40c14d | `CEcsBus::ClearCache` | guess | called before Save loop [map] |
| 0x40c1c0 | `CEcsBus::WriteRegRaw` | likely | Resolved session 4 from:  `CEcsDevice::WriteRegRaw(regIdx, argB, value, flags)` (?) [cmdtable]; `CEcsDevice::WriteRegRaw` (likely) [cmdtable]; `CEcsPort::RegWriteRaw` (guess) [prc]; `CEcsBus::WriteItemRaw` (likely) [map] |
| 0x40c637 | `CEcsBus::ReadRegRaw` | likely | Resolved session 4 from:  `CEcsDevice::ReadRegRaw(regIdx, argB, &value, flags)` (?) [cmdtable]; `CEcsDevice::ReadRegRaw` (likely) [cmdtable]; `CEcsPort::RegReadRaw` (guess) [prc]; `CEcsBus::ReadItemRaw` (likely) [map] |
| 0x40ca8e | `CEcsBus::ReadRegDirect` | likely | Resolved session 4 from:  `CEcsDevice::ReadRegDirect(regIdx, argB, &value, flags)` (?) [cmdtable]; `CEcsDevice::ReadRegDirect` (likely) [cmdtable] |
| 0x40cd89 | `CEcsBus::SetReg(idx, rec by value)` | sure | Session 5 consolidation: was `CEcsDevice::SetReg(idx, rec by value)`. [cmdtable] |
| 0x40cdb5 | `CEcsBus::GetReg` | sure | Resolved session 4 from:  `CEcsDevice::GetReg(out, idx)` (sure) [cmdtable]; `CEcsBus::GetItem(index)` (guess) [map] |
| 0x40ce02 | `CEcsBus::SetGroup(idx, rec by value)` | sure | Session 5 consolidation: was `CEcsDevice::SetGroup(idx, rec by value)`. [cmdtable] |
| 0x40ce2e | `CEcsBus::GetGroup` | sure | Resolved session 4 from:  `CEcsDevice::GetGroup(out, idx)` (sure) [cmdtable]; `CEcsBus::GetItemGroup(index)` (guess) [map] |
| 0x40cecc | `CEcsBus::GetBlock(idx)` | sure | Session 5 consolidation: was `CEcsDevice::GetBlock(idx)`. [cmdtable] |
| 0x40cfa9 | `CEcsBus::GetGroupCount()` | sure | Session 5 consolidation: was `CEcsDevice::GetGroupCount()`. [cmdtable] |
| 0x40cfd6 | `CEcsBus::GetBlockCount()` | sure | Session 5 consolidation: was `CEcsDevice::GetBlockCount()`. [cmdtable] |
| 0x40d017 | `CEcsBus::BuildBlockIndex()` | sure | Session 5 consolidation: was `CEcsDevice::BuildBlockIndex()`. Prefix sums of R_B counts into +0x458 [cmdtable] |
| 0x40d07e | `CEcsBus::GetBlockStart` | sure | Resolved session 4 from:  `CEcsDevice::GetBlockStart(block)` (sure) [cmdtable]; `CEcsBus::GetGroupBase(group)` (guess) [map] |
| 0x40d098 | `CEcsBus::LoadTables(CFile*)` | sure | Session 5 consolidation: was `CEcsDevice::LoadTables(CFile*)`. [cmdtable] |
| 0x40d29c | `CEcsBus::SaveTables(CFile*)` | sure | Session 5 consolidation: was `CEcsDevice::SaveTables(CFile*)`. [cmdtable] |
| 0x40d4f9 | `CEcsBus::SaveFile(CString)` | likely | Session 5 consolidation: was `CEcsDevice::SaveFile(CString)`. CFile::Open 0x1021 + SaveTables; path from this+0x858; no callers [cmdtable] |
| 0x40d612 | `CEcsBus::LoadFile` | sure | Resolved session 4 from:  `CEcsDevice::LoadFile(CString path)` (sure) [cmdtable]; `CEcsBus::LoadBus(CString path)` (likely) [map] |
| 0x40d792 | `CEcsBus::GetRegName` | likely | Resolved session 4 from:  `CEcsDevice::<something>ByHandle(handle)` (guess) [cmdtable]; `CEcsPort::RegName(regId)` (likely) [prc]; `CEcsBus::GetItemName(code)` (likely) [map] |
| 0x40da06 | `CEcsPort::CEcsPort()` (default ctor) | likely | Same as 0x40d96f without opening the port [cmdtable] |
| 0x40e740 | `CEcsPort::LoadCommands(CFile*)` | sure | Reads header, count -> +0x214, count x 0x98 into `*(this+8)` [cmdtable] |
| 0x40e833 | `CEcsPort::SaveCommands(CFile*)` | sure | Mirror of the above, writes `====FOR=` tags [cmdtable] |
| 0x40e94a | `CEcsPort::SetCommand(id, entry by value)` | sure | Copies 0x26 dwords into slot id; no callers found [cmdtable] |
| 0x40e9a5 | `CEcsPort::SetCommandCount(n)` | sure |  [cmdtable] |
| 0x40e9be | `CEcsPort::GetCommandCount()` | sure |  [cmdtable] |
| 0x40e9d2 | `EcsIsLogging` | sure | `return DAT_0045f918`. [license] |
| 0x40ea8d | `EcsCloseLog` | likely | Paired with `EcsOpenLog` in the toggle (0x444538); closes the log file. [license] |
| 0x40eac1 | `EcsGetType()` | sure | returns 0x45f930 [models] |
| 0x40eb10 | `CEtiDlg::CEtiDlg` | sure |  [map] |
| 0x40ec80 | `CExpertDlg::CExpertDlg` | sure |  [map] |
| 0x40ef59 | `CExpertDlg::OnViewer` | sure | button 1085 -> CViewerDlg [map] |
| 0x40efcc | `CExpertDlg::OnDownTiming` | sure | button 1086 -> CDownloadTimingDlg [map] |
| 0x40f03f | `CExpertDlg::OnReleaseVer` | sure |  [map] |
| 0x40f344 | `CExpertDlg::OnTimingEdit` | sure | Resolved session 4 from:  Reads NEXT_U_MODE into 0x460550, then reads the chs+0xe8 registers per preset (preset-timing upload). (?) [cmdtable]; `CExpertDlg::OnTimingEdit` (sure) [map] |
| 0x40fad6 | `CExpertDlg::OnRead` | sure | button 1097, ReadItem [map] |
| 0x40fcbc | `CExpertDlg::OnWrite` | sure | button 1098, WriteItem [map] |
| 0x410b9f | `CFactPresetDlg::CFactPresetDlg` | sure |  [map] |
| 0x412295 | `CFactPresetDlg::OnDblclkTiming` | sure |  [map] |
| 0x41280f | `CFactPresetDlg::OnHScroll` | sure |  [map] |
| 0x413c24 | `CFactPresetDlg::OnRestore` | sure |  [map] |
| 0x413d98 | `CFactPresetDlg::OnSave` | sure |  [map] |
| 0x415740 | `CFactPresetSimpleDlg::CFactPresetSimpleDlg` | sure |  [map] |
| 0x4171c0 | `CFactPresetSimpleDlg::OnHScroll` | sure |  [map] |
| 0x4186c0 | `CFailureDlg::CFailureDlg` | sure |  [map] |
| 0x418db1 | `CFailureDlg::OnRefresh` | sure |  [map] |
| 0x419970 | `CLoadDataDlg::CLoadDataDlg` | sure |  [map] |
| 0x41b858 | `CLoadDataDlg::LoadToMonitor` | likely |  [map] |
| 0x41c8f0 | `CLoadDataDlg::OnGo` | sure | button 1039 -> 0x41b858 [map] |
| 0x41cb9b | `CMainFrame::CMainFrame` | likely | `CFrameWnd::CFrameWnd`, builds CStatusBar/CToolBar, vtable `0x451440`; HASP `0x4e23` -> `DAT_00460588`. [license] |
| 0x41cdb2 | `CMainFrame::OnCreate` | sure | WM_CREATE entry; creates the toolbar [map] |
| 0x41ce7a | `CMainFrame::PreCreateWindow` | likely | vtable slot shared with MFC PreCreateWindow thunks [map] |
| 0x41cec8 | `CMainFrame::OnModelSel` | sure | Resolved session 4 from:  `OnModelSel` (command 32771, F2) (likely) [models]; `CMainFrame::OnModelSel` (sure) [map] |
| 0x41cf30 | `CMainFrame::OnConfig` | sure |  [map] |
| 0x41cf98 | `CMainFrame::OnFactPreset` | sure |  [map] |
| 0x41d13d | `CMainFrame::OnContSg` | sure |  [map] |
| 0x41d26a | `CMainFrame::OnFailure` | sure |  [map] |
| 0x41d2d2 | `CMainFrame::OnMaintenance` | sure |  [map] |
| 0x41d33a | `CMainFrame::OnProcedure` | sure | Resolved session 4 from:  `OnMenuAdjustProcedures` (prc list mode 1) (likely) [prc]; `CMainFrame::OnProcedure` (sure) [map] |
| 0x41d3ab | `CMainFrame::OnTouchUp` | sure | Resolved session 4 from:  `OnMenuTouchUp` (mode 2) (likely) [prc]; `CMainFrame::OnTouchUp` (sure) [map] |
| 0x41d41c | `CMainFrame::OnLoadData` | sure |  [map] |
| 0x41d484 | `CMainFrame::OnSaveData` | sure |  [map] |
| 0x41d4ec | `CMainFrame::OnViewer` | sure |  [map] |
| 0x41d554 | `CMainFrame::OnMpu` | sure |  [map] |
| 0x41d5bc | `CMainFrame::OnExpert` | sure |  [map] |
| 0x41d624 | `CMainFrame::OnUpdateExpert` | sure |  [map] |
| 0x41d656 | `CMainFrame::OnKeyDown` | sure | WM_KEYDOWN, calls Default [map] |
| 0x41d67f | `CMainFrame::OnDcnv` | sure | Resolved session 4 from:  `OnMenuDcnv` (mode 3) (likely) [prc]; `CMainFrame::OnDcnv` (sure) [map] |
| 0x41d6f0 | `CMainFrame::OnUpdateDcnv` | sure |  [map] |
| 0x41d895 | `CMainFrame::OnUpdateFailure` | sure |  [map] |
| 0x41d907 | `CMainFrame::OnUpdateFactPreset` | sure |  [map] |
| 0x41d93e | `CMainFrame::OnUpdateMaintenance` | sure |  [map] |
| 0x41d975 | `CMainFrame::OnUmtInit` | sure |  [map] |
| 0x41d9d8 | `CMainFrame::OnUpdateUmtInit` | sure |  [map] |
| 0x41e16d | `CManualSgDlg::CManualSgDlg` | sure |  [map] |
| 0x41ea70 | `CMdlData::CMdlData` | likely | Resolved session 4 from:  `CModel::CModel` (likely) [models]; `CMdlData::CMdlData` (likely) [map] |
| 0x41eabf | `CMdlData::GetData` | sure | Resolved session 4 from:  `CModel::GetData` (returns +4, whose first 16 bytes are the chs name) (sure) [models]; `CMdlData::GetData` (sure) [map] |
| 0x41ead0 | `CMdlData::Clear` | sure | Session 5 consolidation: was `CModel::Clear`. sets all counts to 0, default records [models] |
| 0x41f4ff | `CMdlData::Load` | sure | Resolved session 4 from:  `CModel::LoadFile(CString path)` (sure) [models]; `CMdlData::Load(path)` (likely) [map] |
| 0x41f5ae | `CMdlData::Read(CFile*)` | sure | Session 5 consolidation: was `CModel::Load(CFile*)`. .mdl reader, "*.mdl data is wrong." [models] |
| 0x41fbb8 | `CMdlData::Write` | sure | Session 5 consolidation: was `CMdlData::Save`. Resolved session 4 from:  `CModel::Save(CFile*)` (sure) [models]; `SerializePrcList` (part of chassis/model loader) (guess) [prc] |
| 0x420190 | `CMdlData::SelectTiming(id)` | likely | Session 5 consolidation: was `CModel::SelectTiming(id)`. id 1..99 PRE, 101..199 ADJ, 201 = default PRE. Fills current timing at +0xfb8 [models] |
| 0x420510 | `CMaintenanceDlg::CMaintenanceDlg` | sure |  [map] |
| 0x421034 | `CMaintenanceDlg::OnDegauss` | sure | button 1033, WriteItem(chs degauss item, 1) [map] |
| 0x421067 | `CMaintenanceDlg::OnPower` | sure |  [map] |
| 0x421220 | `CMaintenanceDlg::OnAging` | sure |  [map] |
| 0x422a55 | `CModelSelDlg::CModelSelDlg` | sure | Resolved session 4 from:  `CModelSelDlg::CModelSelDlg(CWnd*)` (sure) [models]; `CModelSelDlg::CModelSelDlg` (sure) [map] |
| 0x422dd3 | `CModelSelDlg::~CModelSelDlg` | sure | frees dlg+0x60.. and the display table, destroys controls [models] |
| 0x423092 | `CModelSelDlg::OnInitDialog` | sure |  [map] |
| 0x42312f | `CModelSelDlg::FillGrid` | likely | Resolved session 4 from:  `CModelSelDlg::FillGrid(bool resort, count)` (likely) [models]; `CModelSelDlg::FillGrid` (likely) [map] |
| 0x42381c | `CModelSelDlg::LoadLookups(which)` | likely | loads cya/cus/cmm/mai into dlg+0x6c/0x74/0x7c/0x84 [models] |
| 0x423c55 | `CModelSelDlg::SortByName` | likely | strcmp on row+0x00, swaps both arrays [models] |
| 0x423ecb | `CModelSelDlg::SortByChassis` | likely |  [models] |
| 0x424144 | `CModelSelDlg::SortByCustomer` | likely |  [models] |
| 0x4243bd | `CModelSelDlg::OnClickGrid` | likely | event sink DISPID_CLICK, sorts on header click [models] |
| 0x42460c | `CModelSelDlg::PreTranslateMessage` | sure |  [map] |
| 0x42475b | `ModelDb_GetCount()` | sure | opens mdlsel.sel/.ins, returns length>>7 [models] |
| 0x424a68 | `ModelDb_Read(recs, count)` | sure |  [models] |
| 0x424da8 | `ModelDb_Write(recs, count, master)` | sure |  [models] |
| 0x4258cb | `ModelDb_FreeDisplayTable(p)` | sure | `if(p) free(p)` on DAT_0045feec [models] |
| 0x4258eb | `ModelDb_BuildDisplayTable(char** out)` | sure |  [models] |
| 0x425f70 | `CMpuDlg::CMpuDlg` | sure |  [map] |
| 0x4264ea | `MpuWriteDefaults` (writes MPU_DATA/MPU_MODE values to monitor) | guess |  [models] |
| 0x4270e1 | `CMpuDlg::OnGo` | sure |  [map] |
| 0x42a16b | `FindServiceKeyFile(out5)` | sure | scans fixed drives for `\windows\system\srvkey.key`, reads 5 bytes. 1 = found (selects mdlsel.sel) [models] |
| 0x42a4e0 | `CPasswordDlg::CPasswordDlg` | sure |  [map] |
| 0x42a7ef | `CProcSelDlg::CProcSelDlg` | sure |  [map] |
| 0x42abbe | `CProcSelDlg::OnInitDialog` | sure | Resolved session 4 from:  `CPrcSelectDlg::OnInitDialog` (likely) [prc]; `CProcSelDlg::OnInitDialog` (sure) [map] |
| 0x42b8f2 | `CProcSelDlg::RunSelectedProcedure` | likely | Resolved session 4 from:  `CPrcSelectDlg::RunSelected` (likely) [prc]; `CProcSelDlg::RunSelectedProcedure` (likely) [map] |
| 0x42d197 | `CProcSelDlg::OnOK` (or list double-click) | sure | Session 5 consolidation: was `CPrcSelectDlg::OnOK`. [prc] |
| 0x42d3ed | `InitPrcButtonLabels` (static init) | sure |  [prc] |
| 0x42d584 | `CStepDlg::CStepDlg` | sure | Resolved session 4 from:  `CPrcRunDlg::CPrcRunDlg` (likely) [prc]; `CStepDlg::CStepDlg` (sure) [map] |
| 0x42dd67 | `CStepDlg::~CStepDlg` | likely | Session 5 consolidation: was `CPrcRunDlg::~CPrcRunDlg`. paired with the ctor on every exit path [prc] |
| 0x42e3e7 | `CStepDlg::OnInitDialog` | sure | Resolved session 4 from:  `CPrcRunDlg::OnInitDialog` (sure) [prc]; `CStepDlg::OnInitDialog` (sure) [map] |
| 0x42f05b | `CStepDlg::OnTimer` | sure |  [map] |
| 0x42f074 | `CStepDlg::LoadPrc` | sure | Resolved session 4 from:  `CPrcRunDlg::LoadPrc` (sure) [prc]; `CStepDlg::LoadPrc` (likely) [map] |
| 0x42f27d | `CStepDlg::SetInternalColor(rgb)` | guess | Session 5 consolidation: was `CPrcRunDlg::SetInternalColor(rgb)`. toggles 3 registers by state for rgb 0/3 [prc] |
| 0x42f85f | `CStepDlg::RunSteps` | sure | Resolved session 4 from:  `CPrcRunDlg::RunSteps` (sure) [prc]; `CStepDlg::ExecuteStep` (likely) [map] |
| 0x42fde8 | `CStepDlg::ShowSignalStatus` | likely | Session 5 consolidation: was `CPrcRunDlg::ShowSignalStatus`. Sync/HFre/VFre/Mode strings from model registers [prc] |
| 0x4302e2 | `CStepDlg::ExecStep` | sure | Session 5 consolidation: was `CPrcRunDlg::ExecStep`. switch on byte 0x19, JOB_xxx strings [prc] |
| 0x433b56 | `CStepDlg::ShowMessages` | likely | Session 5 consolidation: was `CPrcRunDlg::ShowMessages`. message id → 0x421da8 text → log pane [prc] |
| 0x433f40 | `CStepDlg::ShowButtons` | likely | Session 5 consolidation: was `CPrcRunDlg::ShowButtons`. sets F-key button labels and jumps [prc] |
| 0x4342e8 | `CStepDlg::ShowReadback` | likely | Session 5 consolidation: was `CPrcRunDlg::ShowReadback`. reads 0x460314 regs, trigger write for 0x1D [prc] |
| 0x43456f | `CStepDlg::ShowProductInfo` | likely | Session 5 consolidation: was `CPrcRunDlg::ShowProductInfo`. [prc] |
| 0x434615 | `CStepDlg::HideProductInfo` | likely | Session 5 consolidation: was `CPrcRunDlg::HideProductInfo`. hides the YEAR/WEEK/SERIAL edits [prc] |
| 0x434682 | `CStepDlg::SetupSliders(wideSpacing)` | likely | Session 5 consolidation: was `CPrcRunDlg::SetupSliders(wideSpacing)`. reads regs, sets scroll range and position [prc] |
| 0x434c47 | `CStepDlg::OnGotoStep` | likely | Resolved session 4 from:  `CPrcRunDlg::DcnvJumpFromTable` (guess) [prc]; `CStepDlg::OnGotoStep` (likely) [map] |
| 0x434d8f | `FixupButtonJumps` | likely | OK/0 → cur+1, CANCEL → 0 [prc] |
| 0x434e11 | `CStepDlg::OnStepButton` | sure | Resolved session 4 from:  `CPrcRunDlg::OnStepButton(slot)` (sure) [prc]; `CStepDlg::OnStepButton(n)` (likely) [map] |
| 0x434f0b | `CStepDlg::WriteProductInfo` | likely | Session 5 consolidation: was `CPrcRunDlg::WriteProductInfo`. "Product Year/Week Err!", 4 serial bytes [prc] |
| 0x435381 | `SgSetSignalPatternRgb(sig,pat,rgb)` | likely | "SIGNAL/PATTERN/RGB No. is not allowed" [prc] |
| 0x435867 | `PrcWait(code)` | sure | Sleep table 10 ms..30 s [prc] |
| 0x435b80 | `CStepDlg::OnHScroll` | sure |  [map] |
| 0x435ddf | `CStepDlg::JobMath(expr)` | sure | Session 5 consolidation: was `CPrcRunDlg::JobMath(expr)`. tokenizer, RPN, `V%-3d:Value = %-6d` [prc] |
| 0x436cc3 | `CStepDlg::ApplySliderStep` | likely | Session 5 consolidation: was `CPrcRunDlg::ApplySliderStep`. step sizes ±1/±20/±32000, RegWrite of the adjust reg [prc] |
| 0x437a15 | `CStepDlg::PreTranslateMessage` | sure | Session 5 consolidation: was `CPrcRunDlg::PreTranslateMessage`. [prc] |
| 0x437ea5 | `CStepDlg::JobPolaritySweep` | guess | Session 5 consolidation: was `CPrcRunDlg::JobPolaritySweep`. model table 0x460660 loop, writes inverted value [prc] |
| 0x4383da | `CStepDlg::JobPolarityShow` | guess | Session 5 consolidation: was `CPrcRunDlg::JobPolarityShow`. [prc] |
| 0x439fbb | `GetReleaseCount(kind)` | likely | windas.rls / wincat.rls, length/0x34 - 1 [map] |
| 0x43a682 | `CheckExpertFile` | likely | windas.rls + serv.exp [map] |
| 0x43abd3 | `CSaveDataDlg::CSaveDataDlg` | sure |  [map] |
| 0x43c6db | `CSaveDataDlg::SaveFromMonitor` | likely | ReadItem loop, "Check RS232C line" [map] |
| 0x43d635 | `CSaveDataDlg::OnGo` | sure | button 1039 -> 0x43c6db [map] |
| 0x43d912 | `CGlobals::CGlobals` | guess | stack helper, vtable 0x451ff8 (S5 fix: 0x451eb4 is CReleaseFile::vftable) [map] |
| 0x43d929 | `CGlobals::~CGlobals` | guess |  [map] |
| 0x43d93d | `CGlobals::SetEcs` | likely |  [map] |
| 0x43d97b | `CGlobals::SetStd` | likely | writes 0x460688/0x460660 [map] |
| 0x43d9a0 | `SetChassisGlobals` | likely | Resolved session 4 from:  `SetChassisDataGlobals(chs)` (likely) [cmdtable]; `CGlobals::SetChs` (likely) [map] |
| 0x43da07 | `CGlobals::SetMdl` | likely |  [map] |
| 0x43dab2 | `MonitorEnterService` | likely | Resolved session 4 from:  `CEcs::RunProcedure` (ECS adjustment-step runner) (likely) [license]; `MonitorEnterService` (likely) [map] |
| 0x43ded7 | `MonitorExitService` | guess |  [map] |
| 0x43e21d | `MonitorPowerOn` | likely | "ECS Error POWER ON" [map] |
| 0x43e299 | `MonitorPowerOff` | likely | "ECS Error POWER OFF" [map] |
| 0x43e318 | `MonitorKeyOnOffA` | guess |  [map] |
| 0x43e3a2 | `MonitorKeyOnOffB` | guess |  [map] |
| 0x43e42c | `MonitorUmtOnOffA` | guess |  [map] |
| 0x43e4b6 | `MonitorUmtOnOffB` | guess | "UMT_ON_OFF", no callers [map] |
| 0x43e540 | `RunStdSequenceA` | guess | std+0, "Bus is NG" [map] |
| 0x43e69b | `RunStdSequenceB` | guess |  [map] |
| 0x43e7f9 | `ReloadCurrentModel` | likely | calls LoadModel(doc+0x68) [models] |
| 0x43e828 | `SaveLastModelToRegistry` | sure | Resolved session 4 from:  `SaveCurrentModelToRegistry` (sure) [models]; `SaveLastModelToRegistry` (sure) [map] |
| 0x43e88a | `LoadPrevModelFromRegistry` | sure |  [models] |
| 0x43eb40 | `CSgCtrl::CSgCtrl` | guess | stack helper around SG calls [map] |
| 0x43eb57 | `CSgCtrl::~CSgCtrl` | guess |  [map] |
| 0x43eb6b | `CSgCtrl::GetSgType` | likely | Resolved session 4 from:  `GetSgType()` (sure) [prc]; `CSgCtrl::GetSgType` (likely) [map] |
| 0x43eb7c | `CSgCtrl::SetSgName` | guess | arg = registry SG_NAME [map] |
| 0x43eb91 | `CSgCtrl::SetSgPort` | guess | arg = registry SG_PORT [map] |
| 0x43eba6 | `CSgCtrl::SetSgIsaNo` | guess | arg = registry SG_ISANO [map] |
| 0x43f9f0 | `CStdData::CStdData` | likely |  [map] |
| 0x43fa72 | `CStdData::GetData` | likely | used as buffer, +0x3fec = bus name [map] |
| 0x43fc13 | `CStdData::Load` | likely | Resolved session 4 from:  `CStdFile::LoadFile(CString)` (likely) [cmdtable]; `CStdData::Load(path)` (likely) [map] |
| 0x43fec0 | `CUmtInitDlg::CUmtInitDlg` | sure |  [map] |
| 0x43ff90 | `CUmtInitDlg::OnGo` | sure |  [map] |
| 0x442060 | `CViewerDlg::CViewerDlg` | sure |  [map] |
| 0x443d4a | `CWINDASApp::CWINDASApp` | likely | calls `CWinApp::CWinApp`, vtable 0x452328 [map] |
| 0x443daa | `CWINDASApp::InitInstance` | sure | vtable slot 22; doc template, ProcessShellCommand [map] |
| 0x444009 | `CAboutDlg::CAboutDlg` | sure |  [map] |
| 0x4442b1 | `CWINDASApp::OnAppAbout` | sure | ID 0xE140 in the app map; DoModal of CAboutDlg [map] |
| 0x444312 | `CAboutDlg::OnInitDialog` | sure |  [map] |
| 0x44445f | `CAboutDlg::OnOK` | sure | Session 5: class is CAboutDlg (vtable slot 51), consistent with 0x44459e. Was C<MainForm>::OnOK.; Resets `DAT_004607a4` to 0 (unless 3), then `CDialog::OnOK`. [license] |
| 0x444487 | `CAboutDlg::OnDeb` | sure | Resolved session 4 from:  `OnDebugToggleButton` (Debug ON/OFF handler) (sure) [license]; `CAboutDlg::OnDeb` (sure) [map] |
| 0x444538 | `CAboutDlg::OnLog` | sure | Resolved session 4 from:  `OnLogToggleButton` (Log open/close handler) (sure) [license]; `CAboutDlg::OnLog` (sure) [map] |
| 0x44459e | `CAboutDlg::PreTranslateMessage` | sure | Resolved session 4 from:  Reads ETI upper 16 / lower 16 (elapsed-time indicator, i.e. hours counter). (?) [cmdtable]; `C<MainForm>::PreTranslateMessage` (service-mode unlock) (sure) [license]; `CAboutDlg::PreTranslateMessage` (sure) [map] |
| 0x444d08 | `CWINDASDoc::CWINDASDoc` | likely | Resolved session 4 from:  `CWINDASDoc::CWINDASDoc` (document ctor) (likely) [license]; `CWINDASDoc::CWINDASDoc` (likely) [models] |
| 0x4453ed | `CWINDASDoc::Serialize` | likely |  [map] |
| 0x445402 | `CWINDASDoc::OnFileOpen` | sure | ID_FILE_OPEN in the doc map, "*.mdl" file dialog [map] |
| 0x44559e | `CWINDASDoc::LoadModel` | sure | Resolved session 4 from:  `CWINDASDoc::LoadModelFiles(CString mdl)` (likely) [cmdtable]; `CWINDASDoc::LoadModel(CString mdlName)` (likely) [models]; `CWINDASDoc::LoadModel(CString)` (sure) [map] |
| 0x445c2b | `CWINDASView::CWINDASView` | sure |  [map] |
| 0x445e2a | `CWINDASView::OnInitialUpdate` | likely | `CFormView::OnInitialUpdate`, resizes/centres, resolution check; HASP `0x3039` -> `DAT_0046058a`. [license] |
| 0x44624d | `CWINDASView::OnCtlColor` | sure |  [map] |
| 0x4462d1 | `CWINDASView::OnKeyDown` | sure |  [map] |
| 0x44631e | `CWINDASView::PreTranslateMessage` | sure |  [map] |
| 0x446455 | `CWINDASView::OnKeyF2ModelSel` | sure | Resolved session 4 from:  `OnModelSel` (second class) (guess) [models]; `CWINDASView::OnKeyF2ModelSel` (sure) [map] |
| 0x4464bd | `CWINDASView::OnKeyF3Config` | sure |  [map] |
| 0x446525 | `CWINDASView::OnKeyF5FactPreset` | sure |  [map] |
| 0x44658d | `CWINDASView::OnKeyF6ContSg` | sure |  [map] |
| 0x44664f | `CWINDASView::OnHelpInfo` | sure | WM_HELP entry, AfxSig bHELPINFO [map] |
| 0x44674b | `HaspSeed` | likely | Resolved session 4 from:  `HaspSeed(a,b,svc,query,0,seed1,seed2,&p1,&p2,&p3,&p4)` (HASP seedcode wrapper) (likely) [license]; `HaspCall` (likely) [map] |
| 0x44775f | `HaspResolveImports` | sure | `GetProcAddress` of ~45 Win32 APIs (incl. DeviceIoControl, VirtualLock, RegQueryValueExA) into `_TEXT_HA` pointer table. [license] |
| 0x448b99 | `HaspDispatch` (HASP lazy-init + service dispatch) | sure | Loads HASPUT16.DLL via UTRegister, resolves envelope entry, calls `FUN_004492a7`; all pointers in `_TEXT_HA`. [license] |
| 0x4492a7 | `HaspServiceCall` (hasp() seedcode dispatcher) | likely | Branches into `_TEXT_HA` envelope via indirect calls; stores to `DAT_004610xx`. [license] |
| 0x45f888 | `g_sgNames[15]` (CString) | sure | static init 0x405b4f/0x405c47 [map] |
| 0x45f918 | `gEcsLoggingOn` | sure | Set by `EcsSetLogging`/`EcsOpenLog`, read by `EcsIsLogging`. [license] |
| 0x45f930 | `g_ecsType` | sure | Resolved session 4 from:  `g_EcsType` (sure) [cmdtable]; `g_ecsType` (sure) [map] |
| 0x460584 | `gKeyCheckResult` (must==2) | sure | Computed in `FUN_00406327` from the three stored HASP values. [license] |
| 0x46058c | `g_procMode` (1 Procedure, 2 Touch up, 3 DCnv) | sure |  [map] |
| 0x46058e | `g_bProcOpen` (NOT key-derived) | sure | Session 5 consolidation: was `gUnrelatedStateFlag`. Init 0 in doc ctor; set/cleared by `FUN_0042d584`/`FUN_0042dd67`; distinct from the key family (S5: it is the procedure-open flag: CStepDlg ctor 0x42d584 sets 1, dtor 0x42dd67 sets 0; CFactPresetDlg::OnInitDialog 0x411b39 skips MonitorEnterService and CFactPresetDlg::OnOK 0x413e63 / CFailureDlg::OnOK 0x418ebe skip MonitorExitService while it is set [rebuild_prc]) [license] |
| 0x460650 | `g_strPrcDir` | guess | prefix of every prc path [map] |
| 0x460654 | `g_strPrcPath` | sure | ProcSel builds it, LoadPrc opens it [map] |
| 0x460658 | `g_strMdlFile` | likely | SelectModelRow, `PREV_file` [map] |
| 0x46065c | `g_strModelName` | likely | SelectModelRow, view text [map] |
| 0x460690 | `g_pEcs` | sure | Resolved session 4 from:  `g_pEcsDevice` (likely) [cmdtable]; `g_pEcs` (`CEcsMonitor*`) (sure) [map] |
| 0x460694 | `g_bExpert` | likely | serv.exp / srvkey.key; enables Help > Expert [map] |
| 0x460696 | `g_bDebug` | likely | Resolved session 4 from:  `gDebugDisplayOn` (likely) [license]; `g_bDebug` (likely) [map] |
| 0x460698 | `g_bEcsLinkFailed` | sure | Resolved session 4 from:  `DAT_00460698` = `gEcsLinkFailed` (set on comm fail AND no-key) (sure) [license]; `g_bEcsFail` (likely) [map] |
| 0x4607a4 | `g_aboutSwitchBits` | sure | Resolved session 4 from:  `gServiceModeBits` (bit0 (sure) [license]; `g_aboutSwitchBits` (sure) [map] |
| 0x4607a8 | `g_pDoc` | sure | set in the Doc ctor [map] |

## Session 5 names (from docs/names_session5.md, naming agent)

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x401000 | `AstroSg_SetTimingAndPattern(timing)` | likely | Called only by SgApply (0x43efa8) for SG types 0-3 (Sony VG); calls 0x401156 then switches on g_sgPattern.pattern (0x45e5e8) to 14 VG pattern routines; "ASTRO SG TIMING SETUP ERROR" |
| 0x401156 | `AstroSg_SetTiming(timing)` | likely | VG_Open/VG_SelectDevice/VG2_SetProgram/VG2_SetExeProgram with ftol'd timing fields; "ASTRO SG COMMUNICATION ERROR" |
| 0x4019d1 | `AstroSg_PtnCrosshatch` | likely | Pattern case 0 in 0x401000 (= ControlSg radio "Crosshatch" value 0); VG_SetPtnCrossHatch |
| 0x401c5a | `AstroSg_PtnWhite` | likely | Pattern case 3 ("White" radio = 3); VG_SetPtnCharacter |
| 0x401ee3 | `AstroSg_PtnGrayscale` | likely | Pattern case 2 ("Grayscale"); VG_SetPtnGrayScale |
| 0x4021c3 | `AstroSg_PtnBlack` | likely | Pattern case 10 ("Black"); only VG_SetPtnSignOn (signal off) |
| 0x4023cf | `AstroSg_PtnGray30Ire` | likely | Pattern case 9 ("Gray(30IRE)"); VG_SetPtnWindow |
| 0x40267e | `AstroSg_PtnWindow13` | guess | Pattern case 13 (JOB_IRE_SET uses pattern 13 per notes_prc); VG_SetPtnWindow |
| 0x402978 | `AstroSg_Ptn6PctWhite` | likely | Pattern case 11 ("6% White"); VG_SetPtnWindow |
| 0x402c27 | `AstroSg_PtnChecker` | likely | Pattern case 5 ("Checker"); VG_SetPtnCharacter |
| 0x402eb0 | `AstroSg_Ptn4x3Hatch` | likely | Pattern case 6 ("4x3 Hatch"); VG_SetPtnCrossHatch |
| 0x403139 | `AstroSg_Ptn5x4Hatch` | likely | Pattern case 7 ("5x4 Hatch"); VG_SetPtnCrossHatch |
| 0x4033c2 | `AstroSg_PtnSmallHatch` | likely | Pattern case 8 ("Small Hatch"); VG_SetPtnCrossHatch |
| 0x40364b | `AstroSg_PtnUser1` | likely | Pattern case 4 ("User Patt 1"); VG_SetPtnDot |
| 0x4038c2 | `AstroSg_PtnColorBar` | guess | Pattern case 12 (no radio button); VG_SetPtnColorBar |
| 0x403b7f | `AstroSg_SelectProgram` | guess | VG_SetPtnSelect x2 + VG_ExeBufRAM; no callers |
| 0x403cc1 | `AstroSg_PtnMeme` | likely | Pattern case 1 ("MEME"); VG_SetUserCharacter + VG_SetPtnCharacter |
| 0x404330 | `CMdlSelCya::CMdlSelCya` | likely | Sets vtable 0x44f6b8; constructed around the mdlsel.cya Read/Write calls in LoadLookups/SaveLookups |
| 0x404347 | `CMdlSelCya::~CMdlSelCya` | likely | Restores vtable 0x44f6b8; paired with 0x404330 |
| 0x40435b | `CMdlSelCya::GetCount` | sure | Opens <exe>\mdlsel.cya, returns length/0xC (notes_models CyaDb_GetCount) |
| 0x40453d | `CMdlSelCya::Read(recs,count)` | sure | Reads 0xC-byte records and NibbleSwapDecode's the 9-char names (notes_models) |
| 0x40479a | `CMdlSelCya::Write(recs,count)` | sure | NibbleSwapEncode + CFile::Write of mdlsel.cya; called from SaveLookups 0x423acc |
| 0x40497b | `CChsData::~CChsData` | sure | Restores vtable 0x44f6bc and free(this->buf) |
| 0x4049b0 | `CChsData::Clear` | likely | Session 5 consolidation: was `CChsData::SetDefaults`. Fills a big local default record (0x201.. ids, zero arrays) and strcpy's it; only caller is CChsData::Load (0x404e68) — probably the reset before reading |
| 0x404f1f | `CChsData::Read(CFile*)` | sure | file->Read(this->buf, 0x974) via CFile vtable +0x3c; called by Load |
| 0x404f4b | `CChsData::Save(CString path)` | likely | CFile::Open(path, 0x1021 = create\|write\|share) then 0x404ffd; mirror of Load; no callers |
| 0x404ffd | `CChsData::Write(CFile*)` | sure | file->Write(this->buf, 0x974) via CFile vtable +0x40 |
| 0x405026 | `CChsData::WaitSgSettle` | likely | Sleeps chs+0x678 x 100 ms (if 0..255); called after SG setup in SgSetSignalPatternRgb and CFactPresetDlg::SelectTiming |
| 0x4050c0 | `CNibbleCodec::CNibbleCodec` | guess | Sets vtable 0x44f6c0, which sits between CChsData's and CSerialPort's; constructed around NibbleSwapEncode/Decode (0x4050eb/0x4051cc, which follow it); class name invented |
| 0x4050d7 | `CNibbleCodec::~CNibbleCodec` | guess | Restores vtable 0x44f6c0; paired with 0x4050c0 |
| 0x4052e0 | `CSerialPort::CSerialPort()` | likely | Only sets vtable 0x44f6c4 (default ctor); called by CEcsPort::CEcsPort() 0x40da06 |
| 0x405530 | `CMdlSelCmm::CMdlSelCmm` | likely | Sets vtable 0x44f6c8; used around mdlsel.cmm Read/Write |
| 0x405547 | `CMdlSelCmm::~CMdlSelCmm` | likely | Restores vtable 0x44f6c8 |
| 0x40555b | `CMdlSelCmm::GetCount` | sure | mdlsel.cmm length/0xC (notes_models CmmDb_GetCount) |
| 0x40573d | `CMdlSelCmm::Read(recs,count)` | sure | mdlsel.cmm reader, COM type names (ECS/ECS2/IIC) |
| 0x40599a | `CMdlSelCmm::Write(recs,count)` | sure | mdlsel.cmm writer (SaveLookups) |
| 0x405b40 | `_StaticInit_g_sgNames` | sure | Compiler static-init pair: calls 0x405b4f (construct) and 0x405c35 (atexit) |
| 0x405b4f | `_StaticCtor_g_sgNames` | sure | Constructs the 15 CStrings at 0x45f888: VG-819 .. VG-802 PCI |
| 0x405c35 | `_StaticAtexit_g_sgNames` | sure | Registers 0x405c47 with _onexit (0x449ca0) |
| 0x405c47 | `_StaticDtor_g_sgNames` | sure | Destroys 15 CStrings at 0x45f888 via eh-vector-destructor 0x449cb2 |
| 0x405c5f | `_StaticInit_g_sgPortNames` | sure | Init pair for 10 CStrings at 0x45f860 (NON, COM1..COM5; Config SG Port combo +0xa0) |
| 0x405c6e | `_StaticCtor_g_sgPortNames` | sure | Constructs 10 CStrings at 0x45f860 (NON, COM1..COM5) |
| 0x405d09 | `_StaticAtexit_g_sgPortNames` | sure | _onexit(0x405d1b) |
| 0x405d1b | `_StaticDtor_g_sgPortNames` | sure | Destroys 10 CStrings at 0x45f860 |
| 0x405d33 | `_StaticInit_g_sgIsaNames` | sure | Init pair for 10 CStrings at 0x45f838 (NON, ISA1, Default, ISA3..; Config SG ISA No. combo +0xe0) |
| 0x405d42 | `_StaticCtor_g_sgIsaNames` | sure | Constructs 10 CStrings at 0x45f838 (NON, ISA1, Default, ISA3, ...) |
| 0x405ddd | `_StaticAtexit_g_sgIsaNames` | sure | _onexit(0x405def) |
| 0x405def | `_StaticDtor_g_sgIsaNames` | sure | Destroys 10 CStrings at 0x45f838 |
| 0x405e07 | `_StaticInit_g_ecsPortNames` | sure | Init pair for 10 CStrings at 0x45f810 (NON, COM1..; Config Ecs Port combo +0x120) |
| 0x405e16 | `_StaticCtor_g_ecsPortNames` | sure | Constructs 10 CStrings at 0x45f810 |
| 0x405eb1 | `_StaticAtexit_g_ecsPortNames` | sure | _onexit(0x405ec3) |
| 0x405ec3 | `_StaticDtor_g_ecsPortNames` | sure | Destroys 10 CStrings at 0x45f810 |
| 0x4060f7 | `CConfigDlg::~CConfigDlg` | sure | map.md dtor store site; destroys the 4 CComboBox members then CDialog |
| 0x406298 | `CConfigDlg::DoDataExchange` | sure | vtable slot 35; DDX_Control 1001/1002/1003/1000 -> +0x60/+0xa0/+0xe0/+0x120 |
| 0x40630d | `CConfigDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap (BEGIN_MESSAGE_MAP boilerplate) |
| 0x406317 | `CConfigDlg::GetMessageMap` | sure | Returns &messageMap 0x44f6d0; vtable slot 12 |
| 0x40695a | `CConfigDlg::OnSelchangeSgName` | sure | CBN_SELCHANGE 1001 (combo +0x60) -> 0x45f7f8 = SG name index; enables/disables the SG Port/ISA combos by SG type |
| 0x406ab4 | `CConfigDlg::OnSelchangeSgPort` | sure | CBN_SELCHANGE 1002 (+0xa0) -> 0x45f7f4; "SG Port is same as Ecs Port" |
| 0x406b04 | `CConfigDlg::OnSelchangeSgIsaNo` | likely | CBN_SELCHANGE 1003 (+0xe0) -> 0x45f7f0; only remaining combo is SG ISA No. |
| 0x406b22 | `CConfigDlg::OnOK` | sure | vtable slot 51; writes ECS_PORT/SG_NAME/SG_PORT/SG_ISANO to registry, SgClose/SgOpen/SgReset, CWINDASDoc::ReopenEcsPort |
| 0x406c94 | `CConfigDlg::OnCancel` | sure | vtable slot 52; **hidden expert unlock**: if EcsPort idx 0, SG Name idx 7 (QD-801 232) and SG Port idx 0, sets g_bExpert=1; then CDialog::OnCancel |
| 0x406ccb | `CConfigDlg::OnCtlColor` | sure | WM_CTLCOLOR entry; just calls CDialog::OnCtlColor |
| 0x406d30 | `CObject::Serialize (inline, empty)` | sure | vtable slot 2 in every CDialog subclass and CWINDASView; empty body (afx.inl) |
| 0x406d80 | `CObject::AssertValid (inline, empty)` | likely | vtable slot 3 in all CObject classes; empty in release |
| 0x406d90 | `CObject::Dump (inline, empty)` | likely | vtable slot 4 in all CObject classes; empty in release |
| 0x406dc0 | `CString::Compare(LPCTSTR)` | sure | _mbscmp(m_pchData, s) via 0x406de0; afx.inl inline |
| 0x406de0 | `_tcscmp (_mbscmp thunk)` | sure | Wraps _mbscmp |
| 0x406e20 | `AfxGetApp` | sure | AfxGetModuleState()->m_pCurrentWinApp (+4); used before WriteProfileInt etc. |
| 0x406e30 | `CWnd::DoDataExchange (inline, empty)` | likely | Called first in every DoDataExchange (base-class call); empty body |
| 0x406e40 | `CWnd::BeginModalState (inline)` | likely | vtable slot 36 in every CWnd class; ::EnableWindow(m_hWnd, FALSE) |
| 0x406e60 | `CWnd::EndModalState (inline)` | likely | vtable slot 37; ::EnableWindow(m_hWnd, TRUE) |
| 0x406e80 | `CComboBox::CComboBox` | sure | CWnd::CWnd + vtable 0x44f840 (inline ctor) |
| 0x406ed0 | `CComboBox::GetCurSel` | sure | SendMessage CB_GETCURSEL (0x147) |
| 0x406f00 | `CComboBox::InsertString(index, str)` | sure | SendMessage CB_INSERTSTRING (0x14a) |
| 0x406f30 | `CComboBox::ResetContent` | sure | SendMessage CB_RESETCONTENT (0x14b) |
| 0x4071a1 | `CControlSgDlg::~CControlSgDlg` | sure | map.md dtor store site (vtable 0x44fb58); member dtors then CDialog::~CDialog |
| 0x407342 | `CControlSgDlg::DoDataExchange` | sure | vtable slot 35; DDX_Control ids 1, 0x41b, 0x405, 0x3e9... |
| 0x4073b4 | `CControlSgDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x4073be | `CControlSgDlg::GetMessageMap` | sure | Returns 0x44f910; vtable slot 12 |
| 0x4073ce | `CControlSgDlg::OnInitDialog` | sure | vtable slot 49; model name, SG-mode enter list (0x43f69b(1)), fills timing list with 1..mdl+0x10 entries, checks default radios 0x427/0x433/0x43a |
| 0x40754d | `CControlSgDlg::OnDblclkTiming` | sure | LBN_DBLCLK 1001: CModel::SelectTiming(sel+1), SgLoadTimingFromModel, SgApply; also called by PreTranslateMessage on Enter/arrow keys |
| 0x4076a5 | `CControlSgDlg::OnPatternCrosshatch` | sure | BN_CLICKED 1063 "Crosshatch": g_sgPattern.pattern=0, SgApply |
| 0x407723 | `CControlSgDlg::OnPatternMeme` | sure | BN_CLICKED 1064 "MEME": pattern=1 |
| 0x4077a1 | `CControlSgDlg::OnPatternGrayscale` | sure | BN_CLICKED 1065 "Grayscale": pattern=2 |
| 0x40781f | `CControlSgDlg::OnPatternWhite` | sure | BN_CLICKED 1066 "White": pattern=3 |
| 0x40789d | `CControlSgDlg::OnPatternUser1` | sure | BN_CLICKED 1067 "User Patt 1": pattern=4 |
| 0x40791b | `CControlSgDlg::OnPatternChecker` | sure | BN_CLICKED 1068 "Checker": pattern=5 |
| 0x407999 | `CControlSgDlg::OnPattern4x3Hatch` | sure | BN_CLICKED 1069 "4x3 Hatch": pattern=6 |
| 0x407a17 | `CControlSgDlg::OnPattern5x4Hatch` | sure | BN_CLICKED 1070 "5x4 Hatch": pattern=7 |
| 0x407a95 | `CControlSgDlg::OnPatternSmallHatch` | sure | BN_CLICKED 1071 "Small Hatch": pattern=8 |
| 0x407b13 | `CControlSgDlg::OnPatternGray30Ire` | sure | BN_CLICKED 1072 "Gray(30IRE)": pattern=9 |
| 0x407b91 | `CControlSgDlg::OnPatternBlack` | sure | BN_CLICKED 1073 "Black": pattern=10 |
| 0x407c0f | `CControlSgDlg::OnPattern6PctWhite` | sure | BN_CLICKED 1074 "6% White": pattern=11 |
| 0x407c8d | `CControlSgDlg::OnColorRgb` | sure | BN_CLICKED 1075 "RGB": g_sgPattern.color=3 |
| 0x407d0d | `CControlSgDlg::OnColorR` | sure | BN_CLICKED 1076 "R": color=0 |
| 0x407d8d | `CControlSgDlg::OnColorG` | sure | BN_CLICKED 1077 "G": color=1 |
| 0x407e0d | `CControlSgDlg::OnColorB` | sure | BN_CLICKED 1078 "B": color=2 |
| 0x407e8d | `CControlSgDlg::OnColorRB` | sure | BN_CLICKED 1079 "RB": color=4 |
| 0x407f0d | `CControlSgDlg::OnColorRG` | sure | BN_CLICKED 1080 "RG": color=5 |
| 0x407f8d | `CControlSgDlg::OnColorBG` | sure | BN_CLICKED 1081 "BG": color=6 |
| 0x40800d | `CControlSgDlg::OnNormal` | sure | BN_CLICKED 1082 "Normal": g_sgPattern.invert=0 |
| 0x40808d | `CControlSgDlg::OnInvert` | sure | BN_CLICKED 1083 "Invert": invert=1 |
| 0x40810d | `CControlSgDlg::ShowTimingName` | guess | Formats a string and SetWindowText on control +0xe0; only caller OnDblclkTiming |
| 0x4081a0 | `CControlSgDlg::OnCtlColor` | sure | WM_CTLCOLOR entry; transparent bk + global brushes (0x460580/0x460574) |
| 0x408257 | `CControlSgDlg::OnOK` | sure | vtable slot 51; SG-mode exit list 0x43f820(1), SgReset, CDialog::OnOK |
| 0x4082d3 | `CControlSgDlg::PreTranslateMessage` | sure | vtable slot 38; arrow/Enter keys move the timing list selection and call OnDblclkTiming |
| 0x408590 | `CGdiObject::GetSafeHandle` | sure | `this ? m_hObject(+4) : NULL`; every OnCtlColor returns brush.GetSafeHandle() |
| 0x4085c0 | `CWnd::GetFocus (static)` | sure | CWnd::FromHandle(::GetFocus()) |
| 0x4085e0 | `CStatic::CStatic` | sure | CWnd::CWnd + vtable 0x44fc30 (inline ctor) |
| 0x408630 | `CButton::CButton` | sure | CWnd::CWnd + vtable 0x44fcf0 |
| 0x408680 | `CButton::SetCheck(n)` | sure | SendMessage BM_SETCHECK (0xf1) |
| 0x4086b0 | `CListBox::CListBox` | sure | CWnd::CWnd + vtable 0x44fdb4 |
| 0x408700 | `CListBox::GetCurSel` | sure | SendMessage LB_GETCURSEL (0x188) |
| 0x408730 | `CListBox::SetCurSel(n)` | sure | SendMessage LB_SETCURSEL (0x186) |
| 0x408790 | `CListBox::ResetContent` | sure | SendMessage LB_RESETCONTENT (0x184) |
| 0x408a29 | `CContSgPatternDlg::DoDataExchange` | sure | vtable slot 35; 30 DDX_Control (Patn buttons) |
| 0x408d05 | `CContSgPatternDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x408d0f | `CContSgPatternDlg::GetMessageMap` | sure | Returns 0x44fe90 |
| 0x408d1f | `CContSgPatternDlg::OnInitDialog` | sure | vtable slot 49; for each of 30 buttons: GetRegName(chs+0x81c[i]) as caption, hide unused |
| 0x40978b | `CContSgPatternDlg::OnPatn1` | sure | BN_CLICKED id 129 "Patn1": WriteReg(g_pEcs, chs+0x81c[0], 1) |
| 0x4097bd | `CContSgPatternDlg::OnPatn10` | sure | BN_CLICKED id 138 "Patn10": WriteReg(g_pEcs, chs+0x81c[9], 1) |
| 0x4097f0 | `CContSgPatternDlg::OnPatn11` | sure | BN_CLICKED id 139 "Patn11": WriteReg(g_pEcs, chs+0x81c[10], 1) |
| 0x409823 | `CContSgPatternDlg::OnPatn12` | sure | BN_CLICKED id 140 "Patn12": WriteReg(g_pEcs, chs+0x81c[11], 1) |
| 0x409856 | `CContSgPatternDlg::OnPatn13` | sure | BN_CLICKED id 141 "Patn13": WriteReg(g_pEcs, chs+0x81c[12], 1) |
| 0x409889 | `CContSgPatternDlg::OnPatn14` | sure | BN_CLICKED id 142 "Patn14": WriteReg(g_pEcs, chs+0x81c[13], 1) |
| 0x4098bc | `CContSgPatternDlg::OnPatn15` | sure | BN_CLICKED id 143 "Patn15": WriteReg(g_pEcs, chs+0x81c[14], 1) |
| 0x4098ef | `CContSgPatternDlg::OnPatn16` | sure | BN_CLICKED id 144 "Patn16": WriteReg(g_pEcs, chs+0x81c[15], 1) |
| 0x409922 | `CContSgPatternDlg::OnPatn17` | sure | BN_CLICKED id 145 "Patn17": WriteReg(g_pEcs, chs+0x81c[16], 1) |
| 0x409955 | `CContSgPatternDlg::OnPatn18` | sure | BN_CLICKED id 146 "Patn18": WriteReg(g_pEcs, chs+0x81c[17], 1) |
| 0x409988 | `CContSgPatternDlg::OnPatn19` | sure | BN_CLICKED id 147 "Patn19": WriteReg(g_pEcs, chs+0x81c[18], 1) |
| 0x4099bb | `CContSgPatternDlg::OnPatn2` | sure | BN_CLICKED id 130 "Patn2": WriteReg(g_pEcs, chs+0x81c[1], 1) |
| 0x4099ee | `CContSgPatternDlg::OnPatn20` | sure | BN_CLICKED id 148 "Patn20": WriteReg(g_pEcs, chs+0x81c[19], 1) |
| 0x409a21 | `CContSgPatternDlg::OnPatn21` | sure | BN_CLICKED id 149 "Patn21": WriteReg(g_pEcs, chs+0x81c[20], 1) |
| 0x409a54 | `CContSgPatternDlg::OnPatn22` | sure | BN_CLICKED id 150 "Patn22": WriteReg(g_pEcs, chs+0x81c[21], 1) |
| 0x409a87 | `CContSgPatternDlg::OnPatn23` | sure | BN_CLICKED id 151 "Patn23": WriteReg(g_pEcs, chs+0x81c[22], 1) |
| 0x409aba | `CContSgPatternDlg::OnPatn24` | sure | BN_CLICKED id 152 "Patn24": WriteReg(g_pEcs, chs+0x81c[23], 1) |
| 0x409aed | `CContSgPatternDlg::OnPatn25` | sure | BN_CLICKED id 153 "Patn25": WriteReg(g_pEcs, chs+0x81c[24], 1) |
| 0x409b20 | `CContSgPatternDlg::OnPatn26` | sure | BN_CLICKED id 154 "Patn26": WriteReg(g_pEcs, chs+0x81c[25], 1) |
| 0x409b53 | `CContSgPatternDlg::OnPatn27` | sure | BN_CLICKED id 155 "Patn27": WriteReg(g_pEcs, chs+0x81c[26], 1) |
| 0x409b86 | `CContSgPatternDlg::OnPatn28` | sure | BN_CLICKED id 156 "Patn28": WriteReg(g_pEcs, chs+0x81c[27], 1) |
| 0x409bb9 | `CContSgPatternDlg::OnPatn29` | sure | BN_CLICKED id 157 "Patn29": WriteReg(g_pEcs, chs+0x81c[28], 1) |
| 0x409bec | `CContSgPatternDlg::OnPatn3` | sure | BN_CLICKED id 131 "Patn3": WriteReg(g_pEcs, chs+0x81c[2], 1) |
| 0x409c1f | `CContSgPatternDlg::OnPatn30` | sure | BN_CLICKED id 158 "Patn30": WriteReg(g_pEcs, chs+0x81c[29], 1) |
| 0x409c52 | `CContSgPatternDlg::OnPatn4` | sure | BN_CLICKED id 132 "Patn4": WriteReg(g_pEcs, chs+0x81c[3], 1) |
| 0x409c85 | `CContSgPatternDlg::OnPatn5` | sure | BN_CLICKED id 133 "Patn5": WriteReg(g_pEcs, chs+0x81c[4], 1) |
| 0x409cb8 | `CContSgPatternDlg::OnPatn6` | sure | BN_CLICKED id 134 "Patn6": WriteReg(g_pEcs, chs+0x81c[5], 1) |
| 0x409ceb | `CContSgPatternDlg::OnPatn7` | sure | BN_CLICKED id 135 "Patn7": WriteReg(g_pEcs, chs+0x81c[6], 1) |
| 0x409d1e | `CContSgPatternDlg::OnPatn8` | sure | BN_CLICKED id 136 "Patn8": WriteReg(g_pEcs, chs+0x81c[7], 1) |
| 0x409d51 | `CContSgPatternDlg::OnPatn9` | sure | BN_CLICKED id 137 "Patn9": WriteReg(g_pEcs, chs+0x81c[8], 1) |
| 0x409d90 | `CContSgPatternDlg::`scalar deleting destructor'` | sure | vtable slot 1; calls 0x409dc0 |
| 0x409dc0 | `CContSgPatternDlg::~CContSgPatternDlg` | sure | 30 x CButton::~CButton then CDialog::~CDialog |
| 0x40a020 | `CMdlSelCus::CMdlSelCus` | likely | vtable 0x450258; used around mdlsel.cus Read/Write |
| 0x40a037 | `CMdlSelCus::~CMdlSelCus` | likely | Restores vtable 0x450258 |
| 0x40a04b | `CMdlSelCus::GetCount` | sure | mdlsel.cus length/0x16 (notes_models CusDb_GetCount) |
| 0x40a22d | `CMdlSelCus::Read(recs,count)` | sure | mdlsel.cus reader (customer names) |
| 0x40a48a | `CMdlSelCus::Write(recs,count)` | sure | mdlsel.cus writer |
| 0x40a6d4 | `CDcnvPointDlg::DoDataExchange` | sure | vtable slot 35; buttons 0x404/0x403/0x402, grid 0x44e at +0x124 |
| 0x40a749 | `CDcnvPointDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x40a753 | `CDcnvPointDlg::GetMessageMap` | sure | Returns 0x450260 |
| 0x40a763 | `CDcnvPointDlg::OnInitDialog` | sure | vtable slot 49; clears cursor, hides 3 buttons, DrawGrid |
| 0x40a7c8 | `CDcnvPointDlg::DrawGrid` | likely | Sizes FlexGrid to (cols+1)x(rows+1) from 0x45bab4/0x45bab6 and labels headers; also called from ExecStep for JOB_DCNV_COND (notes_prc) |
| 0x40aa6e | `CDcnvPointDlg::MarkPoint(x,y)` | likely | Clears the old cell text, stores x,y at +0x168/+0x16a and writes a marker into the new cell; called from ExecStep |
| 0x40ac50 | `CDcnvPointDlg::_GetBaseEventSinkMap` | sure | Returns CDialog::eventsinkMap |
| 0x40ac5a | `CDcnvPointDlg::GetEventSinkMap` | sure | Returns 0x450298; vtable slot 17 |
| 0x40ac6a | `CDcnvPointDlg::OnClickGrid` | sure | Event sink 0x450298: DISPID_CLICK(-600) on control 1102; stores Row/Col then SendMessage(0x464 = WM_USER+0x64) to the step dialog -> CStepDlg::OnGotoStep |
| 0x40ad00 | `CMSFlexGrid::CMSFlexGrid` | sure | CWnd::CWnd + vtable 0x4503d0 (ClassWizard OCX wrapper); used by the 4 grid dialogs |
| 0x40ad20 | `CMSFlexGrid::Create` | sure | CWnd::CreateControl(GetClsid(), ...) (msflexgrid.h inline) |
| 0x40ad60 | `CMSFlexGrid::GetClsid` | sure | Returns &CLSID 0x450490 (MSFlexGrid) |
| 0x40ad70 | `CDcnvPointDlg::~CDcnvPointDlg` | sure | ~CMSFlexGrid(+0x124), 3 x ~CButton, ~CDialog |
| 0x40ae00 | `CMSFlexGrid::~CMSFlexGrid` | sure | Just CWnd::~CWnd; destroys grid members in 4 dialogs |
| 0x40ae50 | `CWnd::SendMessage(msg,w,l)` | sure | ::SendMessageA(m_hWnd, ...) inline |
| 0x40af18 | `CDownloadTimingDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x40af8d | `CDownloadTimingDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x40af97 | `CDownloadTimingDlg::GetMessageMap` | sure | Returns 0x4504a0 |
| 0x40afa7 | `CDownloadTimingDlg::OnInitDialog` | sure | vtable slot 49; progress range, fills list |
| 0x40b5b9 | `CDownloadTimingDlg::OnDisplayData` | sure | BN_CLICKED 1040 "Display Data": toggles visibility of the list (+0xa0) via 0x460548 |
| 0x40b603 | `CDownloadTimingDlg::OnOK` | sure | vtable slot 51; CDialog::OnOK only |
| 0x40b616 | `GetMpuDataForCurrentStdEntry` | guess | Finds std entry (0x21c records at std+0xa4) whose id byte matches chs+0x138 high byte, returns MPU_DATA[block][chs+0x138 low byte] (mdl+0x1034); no callers |
| 0x40b720 | `CDownloadTimingDlg::~CDownloadTimingDlg` | sure | Destroys 2 buttons, list, progress, then CDialog |
| 0x40b7b0 | `CProgressCtrl::CProgressCtrl` | sure | CWnd::CWnd + vtable 0x4505d8 |
| 0x40b800 | `CProgressCtrl::SetRange(lo,hi)` | sure | SendMessage PBM_SETRANGE (0x401) |
| 0x40b8b4 | `CEcsMonitor::~CEcsMonitor` | likely | Restores vtable 0x450698 then CEcsBus::~CEcsBus 0x40c0aa |
| 0x40bd7a | `CEcsMonitor::GetRegPtr(idx) (thunk)` | guess | Forwards to CEcsBus::GetRegPtr 0x40cde4; no callers; lives in the CEcsMonitor file range 0x40b870..0x40be9f |
| 0x40bd93 | `CEcsMonitor::SetFileName(CString) (thunk)` | guess | Forwards to CEcsBus::SetFileName 0x40d4a5; no callers |
| 0x40be5b | `CEcsMonitor::GetRegCount (thunk)` | guess | Forwards to CEcsBus::GetRegCount 0x40cf7c; no callers |
| 0x40be70 | `CEcsMonitor::`scalar deleting destructor'` | likely | 0x40b8b4 + delete (the Doc deletes g_pEcs through vtable slot 0) |
| 0x40c0aa | `CEcsBus::~CEcsBus` | likely | vtable 0x45069c; frees the 4 tables at +0x448..+0x454, ~CString(+0x858), then CEcsPort::~CEcsPort |
| 0x40cde4 | `CEcsBus::GetRegPtr(idx)` | sure | Returns +0x448 + idx*0x24 (REG table entry pointer) |
| 0x40ce5d | `CEcsBus::SetBlock(idx, rec)` | sure | Writes 4 dwords into +0x450 + idx*0x10 (R_B table); counterpart of GetBlock |
| 0x40ce92 | `CEcsBus::GetBlockRec(out, idx)` | sure | Copies the 0x10-byte R_B entry idx into out |
| 0x40ceea | `CEcsBus::SetAux(idx, rec)` | guess | Writes 0x24 bytes into +0x454 + idx*0x24 (the 256x0x24 table not loaded from .bus); table meaning unknown |
| 0x40cf16 | `CEcsBus::GetAux(out, idx)` | guess | Copies 0x24 bytes from +0x454 table |
| 0x40cf45 | `CEcsBus::GetAuxPtr(idx)` | guess | Returns +0x454 + idx*0x24 |
| 0x40cf63 | `CEcsBus::SetRegCount(n)` | sure | Writes +0x218 (REG count; LoadTables reads it before the REG records) |
| 0x40cf7c | `CEcsBus::GetRegCount` | sure | Returns +0x218 |
| 0x40cf90 | `CEcsBus::SetGroupCount(n)` | sure | Writes +0x21c (GetGroupCount reads it) |
| 0x40cfbd | `CEcsBus::SetBlockCount(n)` | sure | Writes +0x220 (GetBlockCount reads it) |
| 0x40cfea | `CEcsBus::SetAuxCount(n)` | guess | Writes +0x224 (count for the +0x454 table) |
| 0x40d003 | `CEcsBus::GetAuxCount` | guess | Returns +0x224 |
| 0x40d4a5 | `CEcsBus::SetFileName(CString)` | likely | +0x858 = path (SaveFile reads +0x858) |
| 0x40d6cd | `CEcsBus::ClampToRange(regIdx, int* val)` | sure | Clamps to the register's group max (+0x18) / min (+0x1c); returns 2 = was above, 0 = was below, 1 = ok; no callers |
| 0x40d7db | `CEcsBus::GetRegPtrByCode(group, index)` | sure | GetBlockStart(group) + (index&0xff) -> GetRegPtr |
| 0x40d816 | `CEcsBus::GetRegMax(code)` | sure | code -> REG -> group record field +0x18 (max); feeds SetScrollRange in SetupSliders and both FactPreset dialogs |
| 0x40d884 | `CEcsBus::GetRegMin(code)` | sure | Same path, group field +0x1c (min) |
| 0x40d900 | `CEcsBus::`scalar deleting destructor'` | likely | CEcsBus::~CEcsBus + delete |
| 0x40d930 | `_StaticInit_g_ecsLogFile` | sure | Init pair for the static CFile at 0x45f920 (ecs.log) |
| 0x40d93f | `_StaticCtor_g_ecsLogFile` | sure | CFile::CFile(&0x45f920) |
| 0x40d94e | `_StaticAtexit_g_ecsLogFile` | sure | _onexit(0x40d960) |
| 0x40d960 | `_StaticDtor_g_ecsLogFile` | sure | CFile::~CFile(&0x45f920) |
| 0x40da48 | `CEcsPort::~CEcsPort` | likely | Restores vtable 0x4506a0, closes ecs.log if logging, frees the command table (+8), CSerialPort::Close |
| 0x40e928 | `EcsFormat_EmptyStub` | guess | Empty function in the CEcsPort file (0x40d96f..0x40eac1); no callers |
| 0x40eb6f | `CEtiDlg::DoDataExchange` | sure | vtable slot 35; DDX_Control 0x455 -> +0x64 |
| 0x40eb9d | `CEtiDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x40eba7 | `CEtiDlg::GetMessageMap` | sure | Returns 0x4506a8 (an empty map) |
| 0x40ebb7 | `CEtiDlg::OnInitDialog` | sure | vtable slot 49; sprintf("%-10.1f", float at +0x60) into the static |
| 0x40ec00 | `CEtiDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x40ec30 | `CEtiDlg::~CEtiDlg` | sure | ~CStatic(+0x64), ~CDialog |
| 0x40ed96 | `CExpertDlg::DoDataExchange` | sure | vtable slot 35; 11 DDX_Control |
| 0x40eeb0 | `CExpertDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x40eeba | `CExpertDlg::GetMessageMap` | sure | Returns 0x4507a0 |
| 0x40eeca | `CExpertDlg::OnInitDialog` | sure | vtable slot 49; hides the timing-edit controls, MonitorEnterService, closes via OnOK if g_bEcsLinkFailed |
| 0x40f8bb | `CExpertDlg::OnOK` | sure | vtable slot 51; MonitorExitService then CDialog::OnOK |
| 0x40f920 | `CExpertDlg::_GetBaseEventSinkMap` | sure | Returns CDialog::eventsinkMap |
| 0x40f92a | `CExpertDlg::GetEventSinkMap` | sure | Returns 0x4508f8; vtable slot 17 |
| 0x40f93a | `CExpertDlg::OnClickGrid` | sure | Event sink 0x4508f8: DISPID_CLICK on grid 1089; "Select Mode" handling, Get/SetGroup |
| 0x40fdbb | `CExpertDlg::OnHPlus` | sure | BN_CLICKED 1090 "H +" |
| 0x40fea5 | `CExpertDlg::OnHMinus` | sure | BN_CLICKED 1091 "H -" |
| 0x40ff8f | `CExpertDlg::OnVPlus` | sure | BN_CLICKED 1092 "V +" |
| 0x410079 | `CExpertDlg::OnVMinus` | sure | BN_CLICKED 1093 "V -" |
| 0x410163 | `CExpertDlg::OnHPolarity` | sure | BN_CLICKED 1094 "HP" |
| 0x410260 | `CExpertDlg::OnVPolarity` | sure | BN_CLICKED 1095 "VP" |
| 0x41035d | `CExpertDlg::OnSync` | sure | BN_CLICKED 1096 "SYNC" |
| 0x4104f0 | `CExpertDlg::HideTimingEdit` | likely | ShowWindow(SW_HIDE) on 8 controls (+0x2e0 grid ... ); called at init and before every other mode |
| 0x4105a8 | `CExpertDlg::ShowTimingEdit` | likely | Same controls with SW_SHOW; only caller OnTimingEdit |
| 0x410660 | `CExpertDlg::ShowGrid` | likely | ShowWindow(grid +0x2e0, SW_SHOW); caller OnReleaseVer |
| 0x41067b | `CExpertDlg::OnKeyDownGrid(short* key, short shift)` | sure | Event sink: DISPID_KEYDOWN(-602) on grid 1089; edits cell text (col 4..5) |
| 0x410816 | `CExpertDlg::OnKeyPressGrid(short* ascii)` | sure | Event sink: DISPID_KEYPRESS(-603) on grid 1089; atoi of cell text |
| 0x4109f0 | `CExpertDlg::`scalar deleting destructor'` | sure | vtable slot 1; calls 0x410a20 |
| 0x410a20 | `CExpertDlg::~CExpertDlg` | sure | 9 x ~CButton, ~CMSFlexGrid, ~CStatic, ~CDialog |
| 0x410b20 | `CString::GetLength` | sure | GetData()->nDataLength |
| 0x410b40 | `CString::GetData` | sure | m_pchData - sizeof(CStringData) (0xc) |
| 0x410b60 | `_StaticInit_g_fontFactPreset` | likely | Init pair for the static CFont at 0x45fbb8 ("Courier", created in the CFactPresetDlg ctor) |
| 0x410b6f | `_StaticCtor_g_fontFactPreset` | likely | CFont::CFont(&0x45fbb8) |
| 0x410b7e | `_StaticAtexit_g_fontFactPreset` | likely | _onexit(0x410b90) |
| 0x410b90 | `_StaticDtor_g_fontFactPreset` | likely | CFont::~CFont(&0x45fbb8) |
| 0x41117e | `CFactPresetDlg::~CFactPresetDlg` | sure | map.md dtor store site; 28 statics, 8 edits, 8 scrollbars, 3 buttons, list, DeleteObject(g_fontFactPreset), ~CDialog |
| 0x41169c | `CFactPresetDlg::DoDataExchange` | sure | vtable slot 35; 48 DDX_Control |
| 0x411b1f | `CFactPresetDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x411b29 | `CFactPresetDlg::GetMessageMap` | sure | Returns 0x450a80 |
| 0x411b39 | `CFactPresetDlg::OnInitDialog` | sure | vtable slot 49; SetFont(g_fontFactPreset), MonitorEnterService, SG-mode enter list 0x43f69b, scroll ranges from GetRegMin/GetRegMax for the 8 chs+0x14 registers, ShowSignalInfo |
| 0x4122cb | `CFactPresetDlg::SelectTiming` | likely | Called by OnDblclkTiming and PreTranslateMessage: asks "Do you save previous mode?" (-> OnSave), CModel::SelectTiming, SG setup (CManualSgDlg when SG = MANUAL), WaitSgSettle, re-reads values |
| 0x41277f | `CFactPresetDlg::MoveTimingSelection(dir)` | likely | Timing list (+0xc24) GetCurSel +-1 clamped to mdl+0x10 count, SetCurSel; caller PreTranslateMessage |
| 0x412a87 | `CFactPresetDlg::StepValue` | likely | Applies the step in 0x4605c4 (+-1, +-20, +-32000 = to min/max) to item 0x4605c8, clamps to 0x4605a4 (min) / 0x4605b4 (max), WriteReg, RefreshValues, moves the scrollbar |
| 0x412d57 | `CFactPresetDlg::ApplyEditValue` | likely | GetWindowText of the edit for the current item, atoi, WriteReg, RefreshValues |
| 0x41308b | `CFactPresetDlg::ReadAllValues` | likely | ReadReg of the 8 chs+0x14 registers into 0x45fbc4[], sign-extending 8-bit ones (0x413939) when min (0x4605a4) is nonzero; then RefreshValues |
| 0x413113 | `CFactPresetDlg::RefreshValues` | likely | Formats the 8 values (0x45fbc4[]) into the edits and sets the 8 scroll positions; 7 callers |
| 0x4133da | `CFactPresetDlg::ShowSignalInfo` | likely | 4 ReadReg + GetRegName, "Sync G" text; sync/frequency status lines |
| 0x4137c0 | `CFactPresetDlg::ShowTimingName(idx)` | likely | Formats mdl timing record idx (+0x54 + idx*0x50) name into static +0x6e4 |
| 0x413939 | `SignExtend8` | sure | `if (v & 0x80) v = (v & 0x7f) - 0x80`; same body as 0x416e60 and 0x43510b |
| 0x413962 | `CFactPresetDlg::OnChar` | sure | WM_CHAR entry; forwards to CWnd::Default |
| 0x413983 | `CFactPresetDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x413e63 | `CFactPresetDlg::OnOK` | sure | vtable slot 51; "Do you save previous mode?", SG-mode exit list 0x43f820, MonitorExitService, SgReset |
| 0x413f47 | `CFactPresetDlg::NextField` | likely | Moves keyboard focus between the 8 edits/scrollbars by state 0x460592/0x4605c8; called from PreTranslateMessage (Tab) |
| 0x4145bc | `CFactPresetDlg::PreTranslateMessage` | sure | vtable slot 38; key dispatch to SelectTiming/StepValue/ApplyEditValue/NextField/OnSave/OnRestore |
| 0x415370 | `CManualSgDlg::~CManualSgDlg` | likely | ~CMSFlexGrid(+0x60) + ~CDialog; called after the stack CManualSgDlg in 6 places (vtable 0x451560 deleting dtor 0x41ea40 calls it) |
| 0x4153c0 | `CFont::CFont` | sure | CGdiObject::CGdiObject + vtable 0x450c0c; constructed on objects later passed to CreateFontA (0x415560) |
| 0x415410 | `CObject::CObject` | sure | Only sets vtable 0x450c34 (CObject); called by CGdiObject ctor |
| 0x415460 | `CObject::~CObject` | sure | Restores vtable 0x450c34 |
| 0x4154b0 | `CGdiObject::~CGdiObject` | sure | vtable 0x450c20, DeleteObject(), ~CObject |
| 0x415540 | `CFont::~CFont` | sure | vtable 0x450c0c then ~CGdiObject; destroys every static font |
| 0x415560 | `CFont::CreateFont(...)` | sure | CreateFontA(14 args) + CGdiObject::Attach |
| 0x4155f0 | `CWnd::SetFont(CFont*, bRedraw)` | sure | SendMessage WM_SETFONT (0x30) with font.GetSafeHandle() |
| 0x415620 | `CEdit::CEdit` | sure | CWnd::CWnd + vtable 0x450c48 |
| 0x415670 | `CScrollBar::CScrollBar` | sure | CWnd::CWnd + vtable 0x450d08 |
| 0x4156c0 | `CScrollBar::GetScrollPos` | sure | ::GetScrollPos(m_hWnd, SB_CTL) |
| 0x4156e0 | `CScrollBar::SetScrollPos(pos, redraw)` | sure | ::SetScrollPos(m_hWnd, SB_CTL, ...) |
| 0x415710 | `CScrollBar::SetScrollRange(min, max, redraw)` | sure | ::SetScrollRange(m_hWnd, SB_CTL, ...) |
| 0x415cb7 | `CFactPresetSimpleDlg::~CFactPresetSimpleDlg` | sure | map.md dtor store site; ~CFont(+0xa40) and controls |
| 0x416165 | `CFactPresetSimpleDlg::DoDataExchange` | sure | vtable slot 35; 39 DDX_Control |
| 0x416513 | `CFactPresetSimpleDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x41651d | `CFactPresetSimpleDlg::GetMessageMap` | sure | Returns 0x450dc8 |
| 0x41652d | `CFactPresetSimpleDlg::OnInitDialog` | sure | vtable slot 49; MonitorEnterService, SG-mode enter list, scroll ranges from GetRegMin/Max, ReadAllValues |
| 0x416aeb | `CFactPresetSimpleDlg::ReadAllValues` | likely | Same as 0x41308b but stores into this+0xa48[] |
| 0x416b79 | `CFactPresetSimpleDlg::RefreshValues` | likely | Same as 0x413113 for this dialog |
| 0x416e60 | `SignExtend8 (copy 2)` | sure | Identical body to 0x413939 |
| 0x416e89 | `CFactPresetSimpleDlg::ApplyEditValue` | likely | Same as 0x412d57 |
| 0x41741c | `CFactPresetSimpleDlg::StepValue` | likely | Same as 0x412a87 |
| 0x4176fb | `CFactPresetSimpleDlg::NextField` | likely | Same as 0x413f47 |
| 0x417bc2 | `CFactPresetSimpleDlg::PreTranslateMessage` | sure | vtable slot 38 |
| 0x41815a | `CFactPresetSimpleDlg::OnRestore` | sure | BN_CLICKED 1027 "Restore"; WriteReg, MonitorPowerOff/On, ReadAllValues |
| 0x4182a1 | `CFactPresetSimpleDlg::OnSave` | sure | BN_CLICKED 1026 "Save"; WriteReg(chs+300+0x16 = Service Save) |
| 0x418351 | `CFactPresetSimpleDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x418601 | `CFactPresetSimpleDlg::OnOK` | sure | BN_CLICKED 2 (IDOK) in the map; "Do you save previous mode?" -> OnSave |
| 0x4188ca | `CFailureDlg::~CFailureDlg` | sure | map.md dtor store site |
| 0x418a59 | `CFailureDlg::DoDataExchange` | sure | vtable slot 35; 0x431 -> +0x60, list 0x40b -> +0xa0 |
| 0x418a9e | `CFailureDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x418aa8 | `CFailureDlg::GetMessageMap` | sure | Returns 0x450f38 |
| 0x418ab8 | `CFailureDlg::OnInitDialog` | sure | vtable slot 49; SG setup for the current timing, MonitorEnterService, ReadFailures |
| 0x418c0d | `CFailureDlg::ReadFailures` | likely | For each register in chs+0x2b8 (zero-terminated, 0x10-byte entries): ReadReg, list its name and the text of each set bit (8 bit labels per entry) |
| 0x418e56 | `CFailureDlg::ClearFailures` | guess | Empties the list and writes 0 to 5 registers; caller OnRefresh |
| 0x418ebe | `CFailureDlg::OnOK` | sure | vtable slot 51; MonitorExitService unless gUnrelatedStateFlag |
| 0x418f2e | `CFailureDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x418fe5 | `CFailureDlg::PreTranslateMessage` | sure | vtable slot 38; Esc -> OnOK (vtable +0xcc) |
| 0x419040 | `CFailureDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x4192f0 | `CHelpTextFile::CHelpTextFile` | likely | vtable 0x451060; constructed at CMainFrame+0xc4 in the CMainFrame ctor; owns the dashlp.txt/catshlp.txt readers below (class name invented) |
| 0x419307 | `CHelpTextFile::~CHelpTextFile` | likely | Restores vtable 0x451060; called from CMainFrame::~CMainFrame |
| 0x41931b | `CHelpTextFile::Read(buf, count, kind)` | likely | Reads count 0x96-byte records from <exe>\dashlp.txt (kind 1) or catshlp.txt into buf; CMainFrame ctor stores them at frame+0xc0 (the 0x96-record table OnFactPreset scans, map.md UNSURE resolved) |
| 0x419513 | `CHelpTextFile::GetCount(kind)` | likely | Opens dashlp.txt / catshlp.txt, returns length/0x96; "DAS HELP File Not Found!" |
| 0x419810 | `CFileException::CFileException(cause, osErr, fileName)` | likely | CException ctor, vtable 0x451064, +8 cause, +0xc lOsError, CString +0x10 (afx.inl inline); built for CFile::Open's exception arg in 9 functions |
| 0x419890 | `CException::~CException` | likely | vtable 0x451080 then ~CObject |
| 0x419910 | `CFileException::~CFileException` | likely | vtable 0x451064, ~CString(+0x10), ~CException |
| 0x419bb0 | `CLoadDataDlg::~CLoadDataDlg` | sure | map.md dtor store site |
| 0x419d75 | `CLoadDataDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x419e01 | `CLoadDataDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x419e0b | `CLoadDataDlg::GetMessageMap` | sure | Returns 0x4510a0 |
| 0x419e1b | `CLoadDataDlg::OnInitDialog` | sure | vtable slot 49; MonitorEnterService, "Load File" CFileDialog (*.dat, SAVE_PATH in registry) -> g_strDataFileName 0x460560 / g_strDataFilePath 0x46055c |
| 0x41a1db | `CLoadDataDlg::LoadBlockType4(idx)` | likely | Case 4 of LoadBlock 0x41b600 (type digit at the end of the std block name, std+0xa4+idx*0x21c); WriteReg loop, "Label data different", "Check RS232C line" |
| 0x41a735 | `CLoadDataDlg::LoadBlockType3(idx)` | likely | Case 3 of LoadBlock; same structure |
| 0x41acfc | `CLoadDataDlg::LoadBlockType2(idx)` | likely | Case 2 of LoadBlock; adds MonitorPowerOff/On |
| 0x41b224 | `CLoadDataDlg::LoadBlockType1(idx)` | likely | Case 1 of LoadBlock; then optional trigger register std+0xbc written 0 + 2 s wait |
| 0x41b600 | `CLoadDataDlg::LoadBlock(idx)` | likely | Reads the type digit from the std block name and dispatches to LoadBlockType1..4; only caller LoadToMonitor |
| 0x41c903 | `CLoadDataDlg::OnCancel` | sure | vtable slot 52; CDialog::OnCancel |
| 0x41c916 | `CLoadDataDlg::OnDisplayData` | sure | BN_CLICKED 1040 "Display Data": toggles the list (+0x160) |
| 0x41c960 | `CLoadDataDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x41c9ed | `CLoadDataDlg::OnOK` | sure | vtable slot 51; MonitorExitService, CDialog::OnOK |
| 0x41ca90 | `CFileDialog::~CFileDialog` | likely | Ghidra FID mislabel "CMiniDockFrameWnd::~CMiniDockFrameWnd": body is ~CString(+0xb0) + CCommonDialog dtor, called after every stack CFileDialog (Load/Save/Viewer OnInitDialog, OnFileOpen) |
| 0x41cae0 | `CCommonDialog::~CCommonDialog` | likely | Just CDialog::~CDialog; called by 0x41ca90 |
| 0x41cb00 | `CMainFrame::CreateObject` | likely | Ghidra FID gave only "CreateObject": DECLARE_DYNCREATE factory, new(0x...)+CMainFrame ctor |
| 0x41cb67 | `CMainFrame::_GetBaseClass` | sure | Returns CFrameWnd::classCFrameWnd |
| 0x41cb71 | `CMainFrame::GetRuntimeClass` | sure | Returns &classCMainFrame 0x4511e0 ("CMainFrame") |
| 0x41cb81 | `CMainFrame::_GetBaseMessageMap` | sure | Returns CFrameWnd::messageMap |
| 0x41cb8b | `CMainFrame::GetMessageMap` | sure | Returns 0x4511f8 |
| 0x41cd18 | `CMainFrame::~CMainFrame` | sure | map.md dtor store site; free(help table +0xc0), ~CToolBar, ~CStatusBar, ~CHelpTextFile |
| 0x41da60 | `CUmtInitDlg::~CUmtInitDlg` | sure | Ghidra FID mislabel "CRichEditView::~CRichEditView": destroys progress +0xa0 (DDX 0x457) and button +0x60 (DDX 0x81 "Go"), then CDialog; called by the CUmtInitDlg deleting dtor 0x440450 |
| 0x41db00 | `CMenu::GetSubMenu(pos)` | sure | CMenu::FromHandle(::GetSubMenu(m_hMenu, pos)) |
| 0x41db30 | `CMenu::RemoveMenu(id, flags)` | sure | ::RemoveMenu(m_hMenu, ...) |
| 0x41db60 | `CWnd::GetMenu` | sure | CMenu::FromHandle(::GetMenu(m_hWnd)) |
| 0x41dba0 | `CToolBar::LoadToolBar(UINT)` | sure | LoadToolBar(MAKEINTRESOURCE(id)) |
| 0x41dbc0 | `_StaticInit_g_manualSgLabels` | likely | Init pair for 87 CStrings at 0x45fc40 |
| 0x41dbcf | `_StaticCtor_g_manualSgLabels` | likely | Constructs 87 CStrings at 0x45fc40: "Timing Name", "Resolution", "Dot Clock", "H Frequency", ... "Pattern", "Color" (CManualSgDlg grid labels) |
| 0x41e0ed | `_StaticAtexit_g_manualSgLabels` | likely | _onexit(0x41e0ff) |
| 0x41e0ff | `_StaticDtor_g_manualSgLabels` | likely | Destroys 87 CStrings at 0x45fc40 |
| 0x41e117 | `_StaticInit_g_manualSgText5` | guess | Init pair for 5 empty CStrings at 0x45fc28 (used by CManualSgDlg::OnInitDialog and ExecStep) |
| 0x41e126 | `_StaticCtor_g_manualSgText5` | guess | eh-vector-ctor of 5 CStrings at 0x45fc28 |
| 0x41e143 | `_StaticAtexit_g_manualSgText5` | guess | _onexit(0x41e155) |
| 0x41e155 | `_StaticDtor_g_manualSgText5` | guess | Destroys 5 CStrings at 0x45fc28 |
| 0x41e1cf | `CManualSgDlg::DoDataExchange` | sure | vtable slot 35; grid 0x44e -> +0x60 |
| 0x41e1fd | `CManualSgDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x41e207 | `CManualSgDlg::GetMessageMap` | sure | Returns 0x451540 (empty map) |
| 0x41e217 | `CManualSgDlg::OnInitDialog` | sure | vtable slot 49; fills the FlexGrid with the current SG timing (g_sgTiming 0x45e4f8) and pattern names (CROSSHATCH, GRAYSCALE, ... GUN_R ...) |
| 0x41ea9b | `CMdlData::~CMdlData` | sure | Restores vtable 0x45163c, free(buf) |
| 0x41fb06 | `CMdlData::Save(CString path)` | likely | Session 5 consolidation: was `CMdlData::SaveFile(CString path)`. CFile::Open(path, 0x1021) then CMdlData::Save(CFile*); no callers |
| 0x420750 | `CMaintenanceDlg::~CMaintenanceDlg` | sure | map.md dtor store site |
| 0x420915 | `CMaintenanceDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x4209b9 | `CMaintenanceDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x4209c3 | `CMaintenanceDlg::GetMessageMap` | sure | Returns 0x451640 |
| 0x4209d3 | `CMaintenanceDlg::OnInitDialog` | sure | vtable slot 49; SG setup, MonitorEnterService, reads Monitor/Factory ID, POWER/Aging state |
| 0x42139b | `CMaintenanceDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x42141b | `CMaintenanceDlg::OnOK` | sure | vtable slot 51; turns Aging off if on (WriteReg/ReadReg), MonitorExitService |
| 0x421526 | `CMaintenanceDlg::PreTranslateMessage` | sure | vtable slot 38; Esc -> OnOK |
| 0x421580 | `CMaintenanceDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x4215b0 | `_StaticInit_g_msgFileNames` | sure | Init pair for 26 CStrings at 0x45fe80 |
| 0x4215bf | `_StaticCtor_g_msgFileNames` | sure | Constructs "windas_a.msg".."windas_z.msg" at 0x45fe80 |
| 0x42174a | `_StaticAtexit_g_msgFileNames` | sure | _onexit(0x42175c) |
| 0x42175c | `_StaticDtor_g_msgFileNames` | sure | Destroys 26 CStrings at 0x45fe80 |
| 0x421774 | `CMsgFile::CMsgFile` | guess | vtable 0x451798; constructed on the stack in ShowMessages around 0x421da8 (class name invented) |
| 0x42178b | `CMsgFile::~CMsgFile` | guess | Restores vtable 0x451798 |
| 0x42179f | `CMsgFile::ReadAllLines(CString* out)` | guess | CStdioFile on (current dir + fixed name), ReadString into consecutive CStrings until EOF; no callers |
| 0x4219cf | `CMsgFile::FindLine(?, key)` | guess | CStdioFile on (current dir + name), ReadString loop comparing each line with key; no callers |
| 0x421da8 | `CMsgFile::GetMessage(?, id, CString* out)` | likely | notes_prc: message id high byte 'A'..'R' picks windas_<x>.msg (exe dir), low byte the line; CStdioFile ReadString + sscanf; caller ShowMessages |
| 0x422310 | `CMsgFile::`scalar deleting destructor'` | guess | 0x42178b + delete |
| 0x422350 | `CMdlSelMai::CMdlSelMai` | likely | vtable 0x45179c; used around mdlsel.mai Read/Write |
| 0x422367 | `CMdlSelMai::~CMdlSelMai` | likely | Restores vtable 0x45179c |
| 0x42237b | `CMdlSelMai::GetCount` | sure | mdlsel.mai length/0xC (notes_models MaiDb_GetCount) |
| 0x42255d | `CMdlSelMai::Read(recs,count)` | sure | mdlsel.mai reader (version strings) |
| 0x4227ba | `CMdlSelMai::Write(recs,count)` | sure | mdlsel.mai writer |
| 0x422960 | `_StaticInit_g_unusedModelNames` | likely | Init pair for 8 CStrings at 0x45fef4 |
| 0x42296f | `_StaticCtor_g_unusedModelNames` | likely | "CPD-G200 U/C (D99 Ver1.0) SONY", "CPD-G500 (G1 Ver1.0) SONY", ...; no reader of 0x45fef4 found (dead table) |
| 0x4229ec | `_StaticAtexit_g_unusedModelNames` | likely | _onexit(0x4229fe) |
| 0x4229fe | `_StaticDtor_g_unusedModelNames` | likely | Destroys 8 CStrings at 0x45fef4 |
| 0x422a16 | `_StaticInit_g_modelDisplayTable` | guess | Init pair for the static object 0x45fef0 (vtable 0x45193c) |
| 0x422a25 | `_StaticCtor_g_modelDisplayTable` | guess | 0x4258a0(&0x45fef0) |
| 0x422a34 | `_StaticAtexit_g_modelDisplayTable` | guess | _onexit(0x422a46) |
| 0x422a46 | `_StaticDtor_g_modelDisplayTable` | guess | 0x4258b7(&0x45fef0) |
| 0x423078 | `CModelSelDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x423082 | `CModelSelDlg::GetMessageMap` | sure | Returns 0x4517a0 |
| 0x423769 | `CModelSelDlg::OnCtlColor` | sure | WM_CTLCOLOR entry (the only map entry) |
| 0x4237f6 | `CModelSelDlg::OnCancel` | sure | vtable slot 52; CDialog::OnCancel |
| 0x423809 | `CModelSelDlg::OnOK` | sure | vtable slot 51; CDialog::OnOK |
| 0x423acc | `CModelSelDlg::SaveLookups(which)` | likely | Mirror of LoadLookups: writes cya/cus/cmm/mai (dlg+0x6c/0x74/0x7c/0x84) with their Write functions; which 0 = all, 1..4 = one; no callers |
| 0x423c3b | `CModelSelDlg::_GetBaseEventSinkMap` | sure | Returns CDialog::eventsinkMap |
| 0x423c45 | `CModelSelDlg::GetEventSinkMap` | sure | Returns 0x4517d8; slot 17 (Click -> OnClickGrid, DblClick -> SelectModelRow) |
| 0x424700 | `CModelSelDlg::`scalar deleting destructor'` | sure | vtable slot 1; calls ~CModelSelDlg |
| 0x424730 | `CModelDb::CModelDb` | guess | vtable 0x451938, right before ModelDb_GetCount; stack object in CModelSelDlg ctor and ModelDb_BuildDisplayTable |
| 0x424747 | `CModelDb::~CModelDb` | guess | Restores vtable 0x451938 |
| 0x4258a0 | `CModelDisplayTable::CModelDisplayTable` | guess | vtable 0x45193c; only instance is the static 0x45fef0 next to the display-table pointer 0x45feec |
| 0x4258b7 | `CModelDisplayTable::~CModelDisplayTable` | guess | Restores vtable 0x45193c |
| 0x42618c | `CMpuDlg::~CMpuDlg` | sure | map.md dtor store site |
| 0x42632d | `CMpuDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x4263a2 | `CMpuDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x4263ac | `CMpuDlg::GetMessageMap` | sure | Returns 0x451940 |
| 0x4263bc | `CMpuDlg::OnInitDialog` | sure | vtable slot 49; MonitorEnterService, progress range, list |
| 0x4270f4 | `CMpuDlg::OnDisplayData` | sure | BN_CLICKED 1040 "Display Data": toggles list (+0x120) |
| 0x42713e | `CMpuDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x4271cb | `CMpuDlg::OnOK` | sure | vtable slot 51; MonitorExitService |
| 0x427230 | `MpuWriteBlock(idx, data, mode)` | likely | Type digit of std block idx: 2 -> 0x4273c7(data), 3 -> 0x427843(mode), 4 -> 0x427d6f(mode); caller MpuWriteDefaults |
| 0x4273c7 | `MpuWriteBlockType2` | likely | Case 2 of 0x427230; WriteReg loop with MonitorPowerOff/On, "Check RS232C line" |
| 0x427843 | `MpuWriteBlockType3` | likely | Case 3 of 0x427230 (MPU_MODE grid writes per notes_models) |
| 0x427d6f | `MpuWriteBlockType4` | likely | Case 4 of 0x427230 |
| 0x428220 | `CMpuDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x428250 | `CMSFlexGrid::CreateObject` | likely | Ghidra FID gave only "CreateObject": new(0x40) + CMSFlexGrid ctor (DECLARE_DYNCREATE) |
| 0x4282b4 | `CMSFlexGrid::_GetBaseClass` | sure | Returns CWnd::classCWnd |
| 0x4282be | `CMSFlexGrid::GetRuntimeClass` | sure | Returns &classCMSFlexGrid ("CMSFlexGrid" 0x451a80) |
| 0x4282ce | `CMSFlexGrid::GetRows` | sure | InvokeHelper(0x4, PROPERTYGET, VT_I4) |
| 0x4282f6 | `CMSFlexGrid::SetRows` | sure | InvokeHelper(0x4, PROPERTYPUT); dispid table of the VC6 msflexgrid wrapper |
| 0x428320 | `CMSFlexGrid::GetCols` | sure | InvokeHelper(0x5, PROPERTYGET, VT_I4) |
| 0x428348 | `CMSFlexGrid::SetCols` | sure | InvokeHelper(0x5, PROPERTYPUT) |
| 0x42858c | `CMSFlexGrid::GetRow` | sure | InvokeHelper(0xa, PROPERTYGET) |
| 0x4285b4 | `CMSFlexGrid::SetRow` | sure | InvokeHelper(0xa, PROPERTYPUT) |
| 0x4285de | `CMSFlexGrid::GetCol` | sure | InvokeHelper(0xb, PROPERTYGET) |
| 0x428606 | `CMSFlexGrid::SetCol` | sure | InvokeHelper(0xb, PROPERTYPUT) |
| 0x428630 | `CMSFlexGrid::GetRowSel` | sure | InvokeHelper(0xc, PROPERTYGET) |
| 0x428658 | `CMSFlexGrid::SetRowSel` | sure | InvokeHelper(0xc, PROPERTYPUT) |
| 0x4286d4 | `CMSFlexGrid::GetText` | sure | InvokeHelper(0x0, PROPERTYGET, VT_BSTR) -> CString |
| 0x428753 | `CMSFlexGrid::SetText(LPCTSTR)` | sure | InvokeHelper(0x0, PROPERTYPUT) |
| 0x428f46 | `CMSFlexGrid::SetRedraw(BOOL)` | likely | InvokeHelper(0x19, PROPERTYPUT); 0x19 = Redraw in the msflexgrid dispid order |
| 0x429371 | `CMSFlexGrid::SetCellAlignment(short)` | likely | InvokeHelper(0x28, PROPERTYPUT); getter 0x429348 returns VT_I2 as CellAlignment does |
| 0x429a9f | `CMSFlexGrid::SetColWidth(index, width)` | likely | InvokeHelper(0x39, PROPERTYPUT) with index param |
| 0x429afe | `CMSFlexGrid::SetRowHeight(index, height)` | likely | InvokeHelper(0x3a, PROPERTYPUT) with index param |
| 0x42a140 | `CServiceKey::CServiceKey` | guess | vtable 0x451a98, sits just before FindServiceKeyFile 0x42a16b; stack object in ModelDb_GetCount/Read/Write (which pick mdlsel.sel by the key) |
| 0x42a157 | `CServiceKey::~CServiceKey` | guess | Restores vtable 0x451a98 |
| 0x42a2d3 | `FindServiceKeyFile2` | guess | Second copy of the srvkey.key drive scan (GetDriveType + CFileFind "\windows\system\srvkey.key", NibbleSwapDecode); no callers |
| 0x42a53f | `CPasswordDlg::~CPasswordDlg` | sure | map.md dtor store site |
| 0x42a593 | `CPasswordDlg::DoDataExchange` | sure | vtable slot 35; DDX_Text 0x41a -> CString +0x5c |
| 0x42a5c1 | `CPasswordDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x42a5cb | `CPasswordDlg::GetMessageMap` | sure | Returns 0x451aa0 |
| 0x42a5db | `CPasswordDlg::OnOK` | sure | vtable slot 51; UpdateData, compares the text with "GET ETI" -> +0x60 = 1, EndDialog |
| 0x42a669 | `CPasswordDlg::OnCancel` | sure | vtable slot 52; CDialog::OnCancel |
| 0x42a690 | `CPasswordDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x42a7b0 | `_StaticInit_g_fontProcSel` | likely | Init pair for static CFont 0x460040 (used by CProcSelDlg ctor/dtor) |
| 0x42a7bf | `_StaticCtor_g_fontProcSel` | likely | CFont::CFont(&0x460040) |
| 0x42a7ce | `_StaticAtexit_g_fontProcSel` | likely | _onexit(0x42a7e0) |
| 0x42a7e0 | `_StaticDtor_g_fontProcSel` | likely | CFont::~CFont(&0x460040) |
| 0x42aa01 | `CProcSelDlg::~CProcSelDlg` | sure | map.md dtor store site; DeleteObject(g_fontProcSel) |
| 0x42ab76 | `CProcSelDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x42aba4 | `CProcSelDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x42abae | `CProcSelDlg::GetMessageMap` | sure | Returns 0x451ab8 |
| 0x42d1bc | `CProcSelDlg::OnCancel` | sure | vtable slot 52 / IDCANCEL; CDialog::OnCancel |
| 0x42d247 | `CProcSelDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x42d310 | `_StaticInit_g_stepFonts` | likely | Init pair for 5 static CFonts 0x4602b0..0x4602d0 (step dialog fonts: Century 18/15/15/15, Courier 15), created in the CStepDlg ctor |
| 0x42d31f | `_StaticCtor_g_stepFonts` | likely | eh-vector-ctor of 5 CFonts at 0x4602b0 |
| 0x42d356 | `_StaticAtexit_g_stepFonts` | likely | _onexit(0x42d368) |
| 0x42d368 | `_StaticDtor_g_stepFonts` | likely | Destroys the 5 CFonts |
| 0x42d39f | `_StaticInit_g_fontStepBig` | guess | Init pair for static CFont 0x4602a8 (used by CStepDlg ctor/OnInitDialog/dtor) |
| 0x42d3ae | `_StaticCtor_g_fontStepBig` | guess | CFont::CFont(&0x4602a8) |
| 0x42d3bd | `_StaticAtexit_g_fontStepBig` | guess | _onexit(0x42d3cf) |
| 0x42d3cf | `_StaticDtor_g_fontStepBig` | guess | CFont::~CFont(&0x4602a8) |
| 0x42d3de | `_StaticInit_g_prcButtonLabels` | likely | Init pair for 24 CStrings 0x46009c (filled by InitPrcButtonLabels 0x42d3ed, read by ShowButtons) |
| 0x42d55a | `_StaticAtexit_g_prcButtonLabels` | likely | _onexit(0x42d56c) |
| 0x42d56c | `_StaticDtor_g_prcButtonLabels` | likely | Destroys the 24 CStrings at 0x46009c |
| 0x42e341 | `CStepDlg::DoDataExchange` | sure | vtable slot 35 of CStepDlg (NAMES.md CPrcRunDlg) |
| 0x42e3cd | `CStepDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x42e3d7 | `CStepDlg::GetMessageMap` | sure | Returns the CStepDlg message map |
| 0x433dde | `CStepDlg::HideReadbackRows(fromRow)` | sure | Session 5 consolidation: was `CStepDlg::HideMessageRows(fromRow)`. ShowWindow(SW_HIDE) on the read-back name/value statics (+0xe8/+0x108, rows fromRow..4) that ShowReadback 0x4342e8 fills (S5 fix: not message rows); neighbour of ShowButtons |
| 0x433e4f | `CStepDlg::HideSliderRows(fromRow)` | likely | Hides slider/label/edit rows from fromRow; neighbour of SetupSliders |
| 0x433ed5 | `CStepDlg::HideButtons(fromIdx)` | likely | Hides the step buttons from fromIdx; caller ShowButtons |
| 0x434d26 | `CStepDlg::OnButton1` | sure | BN_CLICKED step button 1 -> OnStepButton(1) |
| 0x434d3b | `CStepDlg::OnButton2` | sure | BN_CLICKED -> OnStepButton(2) |
| 0x434d50 | `CStepDlg::OnButton3` | sure | BN_CLICKED -> OnStepButton(3) |
| 0x434d65 | `CStepDlg::OnButton4` | sure | BN_CLICKED -> OnStepButton(4) |
| 0x434d7a | `CStepDlg::OnButton5` | sure | BN_CLICKED -> OnStepButton(5) |
| 0x43510b | `SignExtend8 (copy 3)` | sure | Identical body to 0x413939 |
| 0x435134 | `CStepDlg::OnOK` | sure | vtable slot 51; CDialog::OnOK |
| 0x435147 | `CStepDlg::OnCancel` | sure | vtable slot 52; empty body, so Esc does not close the procedure dialog |
| 0x435152 | `CStepDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x435348 | `CStepDlg::ResetSgCache` | likely | Session 5 consolidation: was `CStepDlg::ResetJobRegs`. Sets 0x460360..0x460366 = 0xffff and 0x4606d0 = 0 (S5 fix: these are the last SG signal/pattern/RGB values that SgSetSignalPatternRgb 0x435381 compares against, so the next SG set is always sent; rebuild_prc ResetSgCache, rebuild_sg SgResetLastValues); only caller CStepDlg::OnInitDialog |
| 0x437243 | `CStepDlg::ApplySliderEdit` | likely | Reads the edit for slider 0x4605c8, atoi (or 0 for a "0x" prefix), stores 0x460594[idx], ApplySliderStep |
| 0x4373b8 | `CStepDlg::HandleTabKey` | likely | Focus state machine on 0x460592 (button/slider/edit) like the FactPreset NextField; called from PreTranslateMessage |
| 0x4387e0 | `CString::GetAt(i)` | sure | Returns m_pchData[i] |
| 0x4388a0 | `CWnd::GetWindowRect(LPRECT)` | sure | ::GetWindowRect(m_hWnd, r) |
| 0x4388c0 | `CWnd::GetClientRect(LPRECT)` | sure | ::GetClientRect(m_hWnd, r) |
| 0x4388e0 | `CWnd::OnTimer (inline base call)` | sure | Body is CWnd::Default(); only caller CStepDlg::OnTimer (base-class call at the end) |
| 0x438900 | `CDialog::Create(UINT nID, CWnd* parent)` | sure | CDialog::Create(MAKEINTRESOURCE(nID), parent) (afxwin.inl inline); modeless dialogs (CDcnvPointDlg, CManualSgDlg) |
| 0x438930 | `QdSg_TestImageStub` | guess | Unused QD-801 test-image routine (no callers) |
| 0x438972 | `QdSg_SetTimingAndPattern` | likely | SG type 6/7/10 (QD-801/VG-802) branch of SgApply: QdSg_SetTiming then QdSg_SetPattern |
| 0x438ba0 | `QdSg_SetTiming` | likely | Builds the QD command text (HTOTAL/HSYNC/VTOTAL...) from g_sgTiming 0x45e4f8 and sends it to the generator port |
| 0x439265 | `QdSg_SetPattern` | likely | Maps g_sgPattern.pattern to QD image names (cross-hatch, gray, ...) and colour mask |
| 0x439460 | `QdSg_SetInvert` | likely | Sends "IVER" according to g_sgPattern.invert |
| 0x4394d9 | `QdSg_TimingToPixels` | guess | Converts a time value (us) to dot counts using the dot clock; called from QdSg_SetTiming |
| 0x43955f | `RoundHalfUp(double)` | likely | `(int)(x + 0.5)` style rounding helper used by QdSg_TimingToPixels |
| 0x4395a4 | `QdSg_FreeIre` | guess | Builds a free-IRE gray image command; called from QdSg_SetPattern for 30 IRE |
| 0x43978e | `QdSg_TestImage2` | guess | Unused QD image builder (no callers) |
| 0x439808 | `QdSg_Image4x3Linearity` | guess | Unused: draws a 4x3 linearity hatch; no callers |
| 0x439954 | `QdSg_Image5x4Linearity` | guess | Unused: 5x4 hatch variant; no callers |
| 0x439ad8 | `QdSg_Image6PctWhite` | guess | Unused: 6% white window; no callers |
| 0x439b4f | `QdSg_Image24x24` | guess | Unused: 24x24 grid; no callers |
| 0x439d50 | `CReleaseFile::CReleaseFile` | guess | vtable 0x451eb4; stack object around ReadReleaseRecords (class name invented) |
| 0x439d67 | `CReleaseFile::~CReleaseFile` | guess | Restores vtable 0x451eb4 |
| 0x439d7b | `ReadReleaseRecords(buf, kind, count)` | likely | Reads count 0x33-byte records from windas.rls (kind 1) / wincat.rls; count from GetReleaseCount |
| 0x43a1cd | `WriteReleaseRecords(buf, kind, count)` | likely | Writes header {count+1} and records to the .rls file; kind 1 also mirrors to serv.exp |
| 0x43a596 | `GetLastReleaseInfo(out, kind)` | likely | Reads all release records and copies the three strings (+0,+0xf,+0x1f) of the last one into out |
| 0x43aae0 | `CTime::GetYear` | sure | GetLocalTm()->tm_year + 1900 (afx.inl inline) |
| 0x43ab00 | `CTime::GetMonth` | sure | tm_mon + 1 |
| 0x43ab20 | `CTime::GetDay` | sure | tm_mday |
| 0x43ab40 | `CTime::GetHour` | sure | tm_hour |
| 0x43ab60 | `CTime::GetMinute` | sure | tm_min |
| 0x43ab80 | `_StaticInit_g_strDataFile` | likely | Init pair for the static CStrings 0x460560 (data file name) / 0x46055c (path), set from the Load/Save/Viewer CFileDialog |
| 0x43ab8f | `_StaticCtor_g_strDataFile` | sure | CString::CString(0x460560), CString::CString(0x46055c) |
| 0x43aba8 | `_StaticAtexit_g_strDataFile` | sure | _onexit(0x43abba) |
| 0x43abba | `_StaticDtor_g_strDataFile` | sure | ~CString(0x46055c), ~CString(0x460560) |
| 0x43ae13 | `CSaveDataDlg::~CSaveDataDlg` | sure | map.md dtor store site |
| 0x43afd8 | `CSaveDataDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x43b064 | `CSaveDataDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x43b06e | `CSaveDataDlg::GetMessageMap` | sure | Returns the CSaveDataDlg msgmap |
| 0x43b07e | `CSaveDataDlg::OnInitDialog` | sure | vtable slot 49; "Save File" CFileDialog -> g_strDataFileName/Path, MonitorEnterService |
| 0x43b43b | `CSaveDataDlg::SaveBlockType4(idx)` | likely | Case 4 of SaveBlock 0x43c544 |
| 0x43b8b5 | `CSaveDataDlg::SaveBlockType3(idx)` | likely | Case 3 of SaveBlock |
| 0x43bd2f | `CSaveDataDlg::SaveBlockType2(idx)` | likely | Case 2 of SaveBlock |
| 0x43c18d | `CSaveDataDlg::SaveBlockType1(idx)` | likely | Case 1 of SaveBlock |
| 0x43c544 | `CSaveDataDlg::SaveBlock(idx)` | likely | Type digit at the end of the std block name -> SaveBlockType1..4; caller SaveFromMonitor |
| 0x43d648 | `CSaveDataDlg::OnDisplayData` | sure | BN_CLICKED 1040 "Display Data" |
| 0x43d692 | `CSaveDataDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x43d71f | `CSaveDataDlg::OnOK` | sure | vtable slot 51; MonitorExitService |
| 0x43d7c0 | `_StaticInit_g_strModelName` | sure | Calls ctor 0x43d7cf + atexit 0x43d7de for g_strModelName |
| 0x43d7cf | `_StaticCtor_g_strModelName` | sure | CString::CString(&g_strModelName) |
| 0x43d7de | `_StaticAtexit_g_strModelName` | sure | _onexit(0x43d7f0) |
| 0x43d7f0 | `_StaticDtor_g_strModelName` | sure | ~CString(&g_strModelName) |
| 0x43d7ff | `_StaticInit_g_strMdlFile` | sure | ctor 0x43d80e + atexit 0x43d81d |
| 0x43d80e | `_StaticCtor_g_strMdlFile` | sure | CString::CString(&g_strMdlFile) |
| 0x43d81d | `_StaticAtexit_g_strMdlFile` | sure | _onexit(0x43d82f) |
| 0x43d82f | `_StaticDtor_g_strMdlFile` | sure | ~CString(&g_strMdlFile) |
| 0x43d83e | `_StaticInit_g_strPrcPath` | sure | ctor 0x43d84d + atexit 0x43d85c |
| 0x43d84d | `_StaticCtor_g_strPrcPath` | sure | CString::CString(&g_strPrcPath) |
| 0x43d85c | `_StaticAtexit_g_strPrcPath` | sure | _onexit(0x43d86e) |
| 0x43d86e | `_StaticDtor_g_strPrcPath` | sure | ~CString(&g_strPrcPath) |
| 0x43d87d | `_StaticInit_g_strPrcDir` | sure | ctor 0x43d88c + atexit 0x43d89b |
| 0x43d88c | `_StaticCtor_g_strPrcDir` | sure | CString::CString(&g_strPrcDir) |
| 0x43d89b | `_StaticAtexit_g_strPrcDir` | sure | _onexit(0x43d8ad) |
| 0x43d8ad | `_StaticDtor_g_strPrcDir` | sure | ~CString(&g_strPrcDir) |
| 0x43d8bc | `_StaticInit_g_regNameStrings` | guess | Init pair for 30 CStrings at 0x4605d8 (FactPreset item labels) |
| 0x43d8cb | `_StaticCtor_g_regNameStrings` | guess | eh-vector-ctor of 30 CStrings at 0x4605d8; read by CFactPresetDlg OnInitDialog/SelectTiming/ShowTimingName |
| 0x43d8e8 | `_StaticAtexit_g_regNameStrings` | sure | _onexit(0x43d8fa) |
| 0x43d8fa | `_StaticDtor_g_regNameStrings` | guess | Destroys the 30 CStrings at 0x4605d8 |
| 0x43d95c | `CGlobals::SetChsIndex` | guess | Stores 0x46068c (read back by 0x43da4b); sibling of SetStd/SetEcs |
| 0x43da3b | `CGlobals::GetEcs` | likely | Returns g_pEcs (SetEcs writes it) |
| 0x43da4b | `CGlobals::GetChsIndex` | guess | Returns 0x46068c |
| 0x43da5b | `CGlobals::GetStd` | likely | Returns 0x460688 (SetStd writes it) |
| 0x43da6b | `CGlobals::GetChs` | likely | Returns the chs pointer global |
| 0x43da7b | `CGlobals::GetMdl` | likely | Returns g_pMdl |
| 0x43da8b | `CGlobals::SetState(n)` | guess | this+4 = n; called by SetEcs(…,0) |
| 0x43daa1 | `CGlobals::GetState` | guess | Returns this+4 |
| 0x43e95b | `SgLoadTimingFromModel` | likely | Copies the current timing record g_pModelData+0xfb8 (name, 16-byte string, 9 dwords, 15 shorts widened) into SgGetTiming(); callers ControlSg OnDblclkTiming, FactPreset SelectTiming, Failure/Maintenance OnInitDialog |
| 0x43ebbb | `CSgCtrl::SetSgInvert(n)` | likely | Session 5 consolidation: was `SgSetInvert(n)`. g_sgPattern.invert (0x45e5f0) = n |
| 0x43ebd0 | `CSgCtrl::SetSgColor(n)` | likely | Session 5 consolidation: was `SgSetColor(n)`. g_sgPattern.color (0x45e5ec) = n |
| 0x43ebe5 | `CSgCtrl::SetSgPattern(n)` | likely | Session 5 consolidation: was `SgSetPattern(n)`. g_sgPattern.pattern (0x45e5e8) = n |
| 0x43ebfa | `CSgCtrl::GetSgTiming` | likely | Session 5 consolidation: was `SgGetTiming`. Returns &g_sgTiming 0x45e4f8 ("VGA_Graphics" default) |
| 0x43ec0a | `CSgCtrl::GetSgPatternState` | likely | Session 5 consolidation: was `SgGetPatternState`. Returns &g_sgPattern 0x45e5e8 |
| 0x43ec1a | `CSgCtrl::SgOpen` | likely | Session 5 consolidation: was `SgOpen`. Per SG type (0x4606b8): loads TransDll / opens COM port for QD / VTG init; called by Doc init |
| 0x43ef24 | `CSgCtrl::SgClose` | likely | Session 5 consolidation: was `SgClose`. Per SG type: closes port / frees DLL; called from ~CWINDASDoc |
| 0x43efa8 | `CSgCtrl::SgApply` | likely | Session 5 consolidation: was `SgApply`. Dispatches timing+pattern to the active generator by SG type (Astro / VTG / QD / Manual dialog / eVilla); called by every ControlSg radio handler |
| 0x43f198 | `CSgCtrl::SgReset` | likely | Session 5 consolidation: was `SgReset`. Restores default timing/pattern and SgApply; called by dialog OnOK handlers |
| 0x43f224 | `CSgCtrl::SgSetDefaultTiming` | likely | Session 5 consolidation: was `SgSetDefaultTiming`. Fills g_sgTiming with VGA 640x480 values |
| 0x43f343 | `CSgCtrl::SgCheckTimingLimits` | likely | Session 5 consolidation: was `SgCheckTimingLimits`. Checks dot clock / H freq against the selected generator's limits; warning text |
| 0x43f626 | `CSgCtrl::SetSgLimitMsg(n)` | likely | Session 5 consolidation: was `SgSetDebug(n)`. 0x4606c0 = n |
| 0x43f670 | `CSgModeGuard::CSgModeGuard` | guess | vtable 0x45200c; tiny stack class next to MdlEnterSgMode (name invented) |
| 0x43f687 | `CSgModeGuard::~CSgModeGuard` | guess | Restores vtable 0x45200c |
| 0x43f69b | `MdlEnterSgMode(mode)` | likely | Runs the mdl+0x8234 register list for dialog mode (WriteReg sequence); "Can not use" when the mode flag (mdl+0x8182/+0x8184) is 7 |
| 0x43f820 | `MdlExitSgMode(mode)` | likely | Runs the mdl+0x8298 register list (exit counterpart) |
| 0x43f983 | `_StaticCtor_15Objects` | guess | Static-init loop constructing 15 objects |
| 0x43fa1b | `CStdData::~CStdData` | sure | Restores vtable, frees data |
| 0x43fa3f | `CStdData::SetBlockCount(n)` | likely | +0xa0 = n |
| 0x43fa5b | `CStdData::GetBlockCount` | likely | Returns +0xa0 |
| 0x43fa83 | `CStdData::GetBusName` | likely | Returns +0x3fec |
| 0x43fa99 | `CStdData::SetBusName(s)` | likely | strcpy to +0x3fec |
| 0x43fabf | `CStdData::Save(path)` | likely | Session 5 consolidation: was `CStdData::SaveFile(path)`. CFile open-for-write + Write(CFile*); no callers |
| 0x43fb7d | `CStdData::Write(CFile*)` | likely | Mirror of Read |
| 0x43fcce | `CStdData::Read(CFile*)` | likely | CFile::Read of the std record |
| 0x43fd3e | `CStdData::Clear` | likely | Session 5 consolidation: was `CStdData::SetDefaults`. Initialises with "TEST1" |
| 0x43ff31 | `CUmtInitDlg::DoDataExchange` | sure | vtable slot 35; 0x81 -> +0x60 button, 0x457 -> +0xa0 progress |
| 0x43ff76 | `CUmtInitDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x43ff80 | `CUmtInitDlg::GetMessageMap` | sure | Returns the CUmtInitDlg msgmap |
| 0x440480 | `VtgSg_SetPattern` | likely | VTG card branch of SgApply: picks SG\DAS_P1..P13.vtp by g_sgPattern.pattern and SG\DAS_[I][R][G][B].vtc by colour/invert, calls VTGFile_pic/VTGFile_col/VTGFile_tim; box/IRE files via 0x44102a/0x4413b9 |
| 0x44102a | `VtgSg_WriteBoxFile` | guess | Writes a box-pattern file for the VTG card |
| 0x4413b9 | `VtgSg_WriteIreFile` | guess | Writes a gray-IRE pattern file |
| 0x44174a | `VtgSg_WriteTimingFile` | likely | Writes SG\DAS_VTG.vtt ("VTG Ver 5.0" HTIM/VLIN header, fprintf x34) from SgGetTiming(); called by SgApply |
| 0x44227c | `CViewerDlg::~CViewerDlg` | sure | map.md dtor store site |
| 0x44241d | `CViewerDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x44247a | `CViewerDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x442484 | `CViewerDlg::GetMessageMap` | sure | Returns the CViewerDlg msgmap |
| 0x442494 | `CViewerDlg::OnInitDialog` | sure | vtable slot 49; CFileDialog "Open" for .dat -> g_strDataFileName/Path |
| 0x442784 | `CViewerDlg::OnDblclkList` | sure | LBN_DBLCLK 1057 in the msgmap |
| 0x44281e | `CViewerDlg::ViewBlockType3(idx)` | likely | ViewBlock dispatches here when the block type byte is 3 |
| 0x442b92 | `CViewerDlg::ViewBlockType1(idx)` | likely | ViewBlock dispatches here when type byte is 1 |
| 0x442f04 | `CViewerDlg::ViewBlock(idx)` | likely | sscanf of block header, lists it, then type 1 -> 0x442b92, 3 -> 0x44281e |
| 0x4430bc | `CViewerDlg::ViewFile` | likely | Opens g_strDataFilePath, iterates blocks (ViewBlock), "err" placeholders |
| 0x443c5c | `CViewerDlg::OnCancel` | sure | vtable slot 52 |
| 0x443c6f | `CViewerDlg::OnCtlColor` | sure | WM_CTLCOLOR entry |
| 0x443d00 | `CViewerDlg::`scalar deleting destructor'` | sure | vtable slot 1 |
| 0x443d30 | `CWINDASApp::_GetBaseMessageMap` | sure | Returns CWinApp::messageMap |
| 0x443d3a | `CWINDASApp::GetMessageMap` | sure | Returns the app msgmap |
| 0x443d6b | `_StaticInit_theApp` | sure | Init pair for theApp 0x4606e0 |
| 0x443d7a | `_StaticCtor_theApp` | sure | CWINDASApp::CWINDASApp(&theApp) |
| 0x443d89 | `_StaticAtexit_theApp` | sure | _onexit(0x443d9b) |
| 0x443d9b | `_StaticDtor_theApp` | sure | CWINDASApp::~CWINDASApp(&theApp) |
| 0x4440e2 | `CAboutDlg::~CAboutDlg` | sure | map.md dtor store site |
| 0x4441c4 | `CAboutDlg::DoDataExchange` | sure | vtable slot 35 |
| 0x444297 | `CAboutDlg::_GetBaseMessageMap` | sure | Returns CDialog::messageMap |
| 0x4442a1 | `CAboutDlg::GetMessageMap` | sure | Returns the CAboutDlg msgmap |
| 0x444c00 | `CWINDASApp::~CWINDASApp` | sure | Restores vtable, CWinApp::~CWinApp |
| 0x444c50 | `CWnd::UpdateWindow` | sure | ::UpdateWindow(m_hWnd) |
| 0x444c70 | `CWINDASDoc::CreateObject` | likely | DECLARE_DYNCREATE factory (FID gave only "CreateObject") |
| 0x444cd4 | `CWINDASDoc::_GetBaseClass` | sure | Returns CDocument::classCDocument |
| 0x444cde | `CWINDASDoc::GetRuntimeClass` | sure | Returns &classCWINDASDoc |
| 0x444cee | `CWINDASDoc::_GetBaseMessageMap` | sure | Returns CDocument::messageMap |
| 0x444cf8 | `CWINDASDoc::GetMessageMap` | sure | Returns the doc msgmap |
| 0x4451ad | `CWINDASDoc::~CWINDASDoc` | sure | SgClose, deletes ECS/model objects, CDocument::~CDocument |
| 0x445308 | `CWINDASDoc::ReopenEcsPort(CString port)` | likely | Closes and reopens the ECS COM port with the given name |
| 0x4453cd | `CWINDASDoc::OnNewDocument` | likely | vtable slot 30; FID mislabel (COleServerDocEx); CDocument::OnNewDocument then app init |
| 0x445b30 | `CArchive::IsStoring` | sure | !(m_nMode & load) inline |
| 0x445b90 | `CWINDASView::CreateObject` | likely | DECLARE_DYNCREATE factory |
| 0x445bf7 | `CWINDASView::_GetBaseClass` | sure | Returns the base view class |
| 0x445c01 | `CWINDASView::GetRuntimeClass` | sure | Returns &classCWINDASView |
| 0x445c11 | `CWINDASView::_GetBaseMessageMap` | sure | Returns base messageMap |
| 0x445c1b | `CWINDASView::GetMessageMap` | sure | Returns the view msgmap |
| 0x445ce3 | `CWINDASView::~CWINDASView` | sure | Restores vtable, base dtor |
| 0x445d82 | `CWINDASView::DoDataExchange` | sure | vtable slot 35 (CFormView) |
| 0x445e11 | `CWINDASView::PreCreateWindow` | sure | Only CView::PreCreateWindow(cs) (AppWizard default) |
| 0x446101 | `CWINDASView::OnPreparePrinting` | likely | DoPreparePrinting wrapper |
| 0x44611a | `CWINDASView::OnBeginPrinting` | guess | Empty print stub |
| 0x446127 | `CWINDASView::OnEndPrinting` | guess | Empty print stub |
| 0x446134 | `CWINDASView::OnPrint` | guess | Empty print stub |
| 0x446141 | `CWINDASView::GetField1C0` | guess | Returns this+0x1c0; no callers |
| 0x446155 | `CWINDASView::LoadModel(CString)` | likely | GetDocument() then CWINDASDoc::LoadModel(name); no direct callers (msg/command path) |
| 0x4461c8 | `CWINDASView::OnUpdate` | likely | vtable slot 61; sets the model-name text control |
| 0x4462b9 | `CWINDASView::EmptyVirtual62` | guess | Empty slot-62 override |
| 0x4462c6 | `CWINDASView::OnButton1` | guess | Msgmap id 129, empty body |
| 0x4466a0 | `CFormView::~CFormView (inline)` | likely | Just CScrollView::~CScrollView; called from ~CWINDASView 0x445ce3 and its unwind funclets |
| 0x4466c0 | `CWINDASView::GetDocument` | sure | Returns m_pDocument (+0x40) inline |
| 0x4466e0 | `CWnd::GetParent` | sure | CWnd::FromHandle(::GetParent(m_hWnd)) |

## Session 5 consolidation (missing names collected from docs/rebuild_*.md, matching/, src tags)

Added by the consolidation pass; decisions where sources disagree are in tools/resolve_names.py (RESOLVE) and
docs/consolidation_session5.md. Rows marked "Code label" or "Data inside .text" are not function starts:
ApplyNames.java creates a plain label for them.

| Address | Name | Confidence | Evidence |
|---|---|---|---|
| 0x4303eb | `CStepDlg::ExecStep_ExecAdjust` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x01 ADJUST; rebuild `ExecAdjust` [rebuild_prc] |
| 0x430af5 | `CStepDlg::ExecStep_ExecMessage` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x02 MESSAGE; rebuild `ExecMessage` [rebuild_prc] |
| 0x430bfc | `CStepDlg::ExecStep_JobServiceSave` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x03; rebuild `JobServiceSave` [rebuild_prc] |
| 0x430c87 | `CStepDlg::ExecStep_JobUserSave` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x04; rebuild `JobUserSave` [rebuild_prc] |
| 0x430d12 | `CStepDlg::ExecStep_JobColorSave` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x05; rebuild `JobColorSave` [rebuild_prc] |
| 0x430d9b | `CStepDlg::ExecStep_JobAudioSave` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x06; rebuild `JobAudioSave` [rebuild_prc] |
| 0x430e26 | `CStepDlg::ExecStep_JobRead` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x07; rebuild `JobRead` [rebuild_prc] |
| 0x431158 | `CStepDlg::ExecStep_JobWrite` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x08; rebuild `JobWrite` [rebuild_prc] |
| 0x431575 | `CStepDlg::ExecStep_JobRegWrite` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x09; rebuild `JobRegWrite` [rebuild_prc] |
| 0x431771 | `CStepDlg::ExecStep_JobFactory` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0A; rebuild `JobFactory` [rebuild_prc] |
| 0x4317c2 | `CStepDlg::ExecStep_JobFailInfo` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0B; rebuild `JobFailInfo` [rebuild_prc] |
| 0x4317ea | `CStepDlg::ExecStep_JobMathStep` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0C; rebuild `JobMathStep` [rebuild_prc] |
| 0x43182d | `CStepDlg::ExecStep_JobAbl` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0E; rebuild `JobAbl` [rebuild_prc] |
| 0x431a18 | `CStepDlg::ExecStep_JobRsvSet` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0F; rebuild `JobRsvSet` [rebuild_prc] |
| 0x431b02 | `CStepDlg::ExecStep_JobRsvRead` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x10; rebuild `JobRsvRead` [rebuild_prc] |
| 0x431cbf | `CStepDlg::ExecStep_JobRsvWrite` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x11; rebuild `JobRsvWrite` [rebuild_prc] |
| 0x4323e2 | `CStepDlg::ExecStep_JobRgbMinJmp` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x12; rebuild `JobRgbMinJmp` [rebuild_prc] |
| 0x432959 | `CStepDlg::ExecStep_JobRgbMaxJmp` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x13; rebuild `JobRgbMaxJmp` [rebuild_prc] |
| 0x432ed2 | `CStepDlg::ExecStep_JobIreSet` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x14; rebuild `JobIreSet` [rebuild_prc] |
| 0x431e6b | `CStepDlg::ExecStep_JobMaxMin` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x15; rebuild `JobMaxMin` [rebuild_prc] |
| 0x4330d8 | `CStepDlg::ExecStep_JobSgSet` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x16; rebuild `JobSgSet` [rebuild_prc] |
| 0x43324b | `CStepDlg::ExecStep_JobDcnvCond` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x17; rebuild `JobDcnvCond` [rebuild_prc] |
| 0x43339f | `CStepDlg::ExecStep_JobDcnvRst` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x18; rebuild `JobDcnvRst` [rebuild_prc] |
| 0x4335a8 | `CStepDlg::ExecStep_ExecDcnvAdjust` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x19; rebuild `ExecDcnvAdjust` [rebuild_prc] |
| 0x430919 | `CStepDlg::ExecStep_ExecAdjustMonitor` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x1B; rebuild `ExecAdjustMonitor` [rebuild_prc] |
| 0x4307a6 | `CStepDlg::ExecStep_ExecProductInfo` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x1C; rebuild `ExecProductInfo` [rebuild_prc] |
| 0x43056f | `CStepDlg::ExecStep_ExecAdjustResult` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x1D; rebuild `ExecAdjustResult` [rebuild_prc] |
| 0x433853 | `CStepDlg::ExecStep_ExecPolaritySweep` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x1E; rebuild `ExecPolaritySweep` [rebuild_prc] |
| 0x43395c | `CStepDlg::ExecStep_ExecPolarityShow` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x1F; rebuild `ExecPolarityShow` [rebuild_prc] |
| 0x433a60 | `CStepDlg::ExecStep_NoOp` | sure | Code label (not a function) inside CStepDlg::ExecStep 0x4302e2: step code 0x0D SKIP, 0x1A DCNV table and unknown codes; rebuild `NoOp` [rebuild_prc] |
| 0x433ada | `CStepDlg::ExecStep_JumpTable` | sure | Data inside .text: ExecStep's switch jump table on step byte 0x19 [rebuild_prc] |
| 0x437db7 | `CStepDlg::PreTranslateMessage_KeyJumpTable` | likely | Data inside .text: key jump table of PreTranslateMessage 0x437a15 [rebuild_prc] |
| 0x437e1f | `CStepDlg::PreTranslateMessage_KeyIndex` | likely | Data inside .text: index bytes for the key jump table [rebuild_prc] |
| 0x4604f8 | `g_pStepDlg` | likely | CStepDlg ctor 0x42d584 stores `this`; read by ExecStep/ShowButtons; the dtor leaves it dangling (rebuild `PrcGlobals::activeRunner`) [rebuild_prc] |
| 0x428372 | `CMSFlexGrid::GetFixedRows` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42839a | `CMSFlexGrid::SetFixedRows` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4283c4 | `CMSFlexGrid::GetFixedCols` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4283ec | `CMSFlexGrid::SetFixedCols` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428416 | `CMSFlexGrid::GetVersion` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42843f | `CMSFlexGrid::GetFormatString` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4284be | `CMSFlexGrid::SetFormatString` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4284e8 | `CMSFlexGrid::GetTopRow` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428510 | `CMSFlexGrid::SetTopRow` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42853a | `CMSFlexGrid::GetLeftCol` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428562 | `CMSFlexGrid::SetLeftCol` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428682 | `CMSFlexGrid::GetColSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4286aa | `CMSFlexGrid::SetColSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42877d | `CMSFlexGrid::GetBackColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4287a8 | `CMSFlexGrid::SetBackColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4287d5 | `CMSFlexGrid::GetForeColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428800 | `CMSFlexGrid::SetForeColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42882d | `CMSFlexGrid::GetBackColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428855 | `CMSFlexGrid::SetBackColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42887f | `CMSFlexGrid::GetForeColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4288a7 | `CMSFlexGrid::SetForeColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4288d1 | `CMSFlexGrid::GetBackColorSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4288f9 | `CMSFlexGrid::SetBackColorSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428923 | `CMSFlexGrid::GetForeColorSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42894b | `CMSFlexGrid::SetForeColorSel` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428975 | `CMSFlexGrid::GetBackColorBkg` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42899d | `CMSFlexGrid::SetBackColorBkg` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4289c7 | `CMSFlexGrid::GetWordWrap` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4289ef | `CMSFlexGrid::SetWordWrap` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428a19 | `CMSFlexGrid::GetFont` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428a61 | `CMSFlexGrid::SetRefFont` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428a8e | `CMSFlexGrid::GetFontWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428ab6 | `CMSFlexGrid::SetFontWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428ae5 | `CMSFlexGrid::GetCellFontName` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428b64 | `CMSFlexGrid::SetCellFontName` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428b8e | `CMSFlexGrid::GetCellFontSize` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428bb6 | `CMSFlexGrid::SetCellFontSize` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428be5 | `CMSFlexGrid::GetCellFontBold` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428c0d | `CMSFlexGrid::SetCellFontBold` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428c37 | `CMSFlexGrid::GetCellFontItalic` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428c5f | `CMSFlexGrid::SetCellFontItalic` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428c89 | `CMSFlexGrid::GetCellFontUnderline` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428cb1 | `CMSFlexGrid::SetCellFontUnderline` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428cdb | `CMSFlexGrid::GetCellFontStrikeThrough` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428d03 | `CMSFlexGrid::SetCellFontStrikeThrough` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428d2d | `CMSFlexGrid::GetCellFontWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428d55 | `CMSFlexGrid::SetCellFontWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428d84 | `CMSFlexGrid::GetTextStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428dac | `CMSFlexGrid::SetTextStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428dd6 | `CMSFlexGrid::GetTextStyleFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428dfe | `CMSFlexGrid::SetTextStyleFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428e28 | `CMSFlexGrid::GetScrollTrack` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428e50 | `CMSFlexGrid::SetScrollTrack` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428e7a | `CMSFlexGrid::GetFocusRect` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428ea2 | `CMSFlexGrid::SetFocusRect` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428ecc | `CMSFlexGrid::GetHighLight` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428ef4 | `CMSFlexGrid::SetHighLight` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428f1e | `CMSFlexGrid::GetRedraw` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428f70 | `CMSFlexGrid::GetScrollBars` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428f98 | `CMSFlexGrid::SetScrollBars` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428fc2 | `CMSFlexGrid::GetMouseRow` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x428fea | `CMSFlexGrid::GetMouseCol` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429012 | `CMSFlexGrid::GetCellLeft` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42903a | `CMSFlexGrid::GetCellTop` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429062 | `CMSFlexGrid::GetCellWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42908a | `CMSFlexGrid::GetCellHeight` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4290b2 | `CMSFlexGrid::GetRowHeightMin` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4290da | `CMSFlexGrid::SetRowHeightMin` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429104 | `CMSFlexGrid::GetFillStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42912f | `CMSFlexGrid::SetFillStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42915c | `CMSFlexGrid::GetGridLines` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429184 | `CMSFlexGrid::SetGridLines` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4291ae | `CMSFlexGrid::GetGridLinesFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4291d6 | `CMSFlexGrid::SetGridLinesFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429200 | `CMSFlexGrid::GetGridColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429228 | `CMSFlexGrid::SetGridColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429252 | `CMSFlexGrid::GetGridColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42927a | `CMSFlexGrid::SetGridColorFixed` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4292a4 | `CMSFlexGrid::GetCellBackColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4292cc | `CMSFlexGrid::SetCellBackColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4292f6 | `CMSFlexGrid::GetCellForeColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42931e | `CMSFlexGrid::SetCellForeColor` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429348 | `CMSFlexGrid::GetCellAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42939c | `CMSFlexGrid::GetCellTextStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4293c4 | `CMSFlexGrid::SetCellTextStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4293ee | `CMSFlexGrid::GetCellPictureAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429417 | `CMSFlexGrid::SetCellPictureAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429442 | `CMSFlexGrid::GetClip` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4294c1 | `CMSFlexGrid::SetClip` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4294eb | `CMSFlexGrid::SetSort` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429516 | `CMSFlexGrid::GetSelectionMode` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42953e | `CMSFlexGrid::SetSelectionMode` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429568 | `CMSFlexGrid::GetMergeCells` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429590 | `CMSFlexGrid::SetMergeCells` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4295ba | `CMSFlexGrid::GetAllowBigSelection` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4295e2 | `CMSFlexGrid::SetAllowBigSelection` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42960c | `CMSFlexGrid::GetAllowUserResizing` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429634 | `CMSFlexGrid::SetAllowUserResizing` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42965e | `CMSFlexGrid::GetBorderStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429689 | `CMSFlexGrid::SetBorderStyle` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4296b6 | `CMSFlexGrid::GetHWnd` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4296e1 | `CMSFlexGrid::GetEnabled` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42970c | `CMSFlexGrid::SetEnabled` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429739 | `CMSFlexGrid::GetAppearance` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429764 | `CMSFlexGrid::SetAppearance` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429791 | `CMSFlexGrid::GetMousePointer` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4297b9 | `CMSFlexGrid::SetMousePointer` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4297e3 | `CMSFlexGrid::GetMouseIcon` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429828 | `CMSFlexGrid::SetRefMouseIcon` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429852 | `CMSFlexGrid::GetPictureType` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42987a | `CMSFlexGrid::SetPictureType` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4298a4 | `CMSFlexGrid::GetPicture` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4298e9 | `CMSFlexGrid::GetCellPicture` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42992e | `CMSFlexGrid::SetRefCellPicture` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429958 | `CMSFlexGrid::GetTextArray` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x4299df | `CMSFlexGrid::SetTextArray` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429a0d | `CMSFlexGrid::GetColAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429a3f | `CMSFlexGrid::SetColAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429a6e | `CMSFlexGrid::GetColWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429acd | `CMSFlexGrid::GetRowHeight` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429b2c | `CMSFlexGrid::GetMergeRow` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429b5d | `CMSFlexGrid::SetMergeRow` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429b8b | `CMSFlexGrid::GetMergeCol` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429bbc | `CMSFlexGrid::SetMergeCol` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429bea | `CMSFlexGrid::SetRowPosition` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429c18 | `CMSFlexGrid::SetColPosition` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429c46 | `CMSFlexGrid::GetRowData` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429c77 | `CMSFlexGrid::SetRowData` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429ca5 | `CMSFlexGrid::GetColData` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429cd6 | `CMSFlexGrid::SetColData` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429d04 | `CMSFlexGrid::GetTextMatrix` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429d8f | `CMSFlexGrid::SetTextMatrix` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429dc1 | `CMSFlexGrid::AddItem` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429def | `CMSFlexGrid::RemoveItem` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429e19 | `CMSFlexGrid::Clear` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429e3a | `CMSFlexGrid::Refresh` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429e5e | `CMSFlexGrid::GetDataSource` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429ea3 | `CMSFlexGrid::SetDataSource` | sure | wFlags 4 (DISPATCH_PROPERTYPUT) + VTS_DISPATCH in the disassembly, not PUTREF; `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429ecd | `CMSFlexGrid::GetRowIsVisible` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429efe | `CMSFlexGrid::GetColIsVisible` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429f2f | `CMSFlexGrid::GetRowPos` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429f60 | `CMSFlexGrid::GetColPos` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429f91 | `CMSFlexGrid::GetGridLineWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429fba | `CMSFlexGrid::SetGridLineWidth` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x429fe5 | `CMSFlexGrid::GetFixedAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a017 | `CMSFlexGrid::SetFixedAlignment` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a046 | `CMSFlexGrid::GetRightToLeft` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a071 | `CMSFlexGrid::SetRightToLeft` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a09e | `CMSFlexGrid::GetOLEDropMode` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a0c9 | `CMSFlexGrid::SetOLEDropMode` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a0f6 | `CMSFlexGrid::OLEDrag` | likely | `// Original:` tag in src/ui/msflexgrid.cpp; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x42a120 | `COleFont::COleFont` | likely | `// Original:` tag in src/ui/msflexgrid.h; VC6 ClassWizard MSFlexGrid wrapper, dispid order as in msflexgrid.h [src/ui] |
| 0x423018 | `CModelSelDlg::DoDataExchange` | sure | vtable slot 35 of CModelSelDlg (map.md table); Ghidra FID gave only `DoDataExchange`; class from prototypes.csv |
| 0x4153e0 | `CGdiObject::CGdiObject` | sure | Ghidra FID single match `CGdiObject::CGdiObject(void)`; inline COMDAT in FactPresetDlg.cpp (vtable 0x450c20) [prototypes.csv] |
| 0x438860 | `CWnd::MoveWindow(LPCRECT, BOOL)` | sure | Ghidra FID single match; afxwin.inl inline in ProcStepDlg.cpp [prototypes.csv] |
| 0x44f6b8 | `CMdlSelCya::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f6bc | `CChsData::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f6c0 | `CNibbleCodec::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f6c4 | `CSerialPort::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f6c8 | `CMdlSelCmm::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f6d0 | `CConfigDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00406317 [data_map] |
| 0x44f768 | `CConfigDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44f910 | `CControlSgDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 004073be [data_map] |
| 0x44fb58 | `CControlSgDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x44fe90 | `CContSgPatternDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00408d0f [data_map] |
| 0x450180 | `CContSgPatternDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450258 | `CMdlSelCus::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450260 | `CDcnvPointDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0040a753 [data_map] |
| 0x4502f8 | `CDcnvPointDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4503d0 | `CMSFlexGrid::vftable` | sure | vtable, class from GetRuntimeClass [data_map] |
| 0x4504a0 | `CDownloadTimingDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0040af97 [data_map] |
| 0x4504f0 | `CDownloadTimingDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450698 | `CEcsMonitor::vftable` | sure | vtable, class from layouts [data_map] |
| 0x45069c | `CEcsBus::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4506a0 | `CEcsPort::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4506a8 | `CEtiDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0040eba7 [data_map] |
| 0x4507a0 | `CExpertDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0040eeba [data_map] |
| 0x4509a8 | `CExpertDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450a80 | `CFactPresetDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00411b29 [data_map] |
| 0x450b30 | `CFactPresetDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450dc8 | `CFactPresetSimpleDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0041651d [data_map] |
| 0x450e60 | `CFactPresetSimpleDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x450f38 | `CFailureDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00418aa8 [data_map] |
| 0x450f88 | `CFailureDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451060 | `CHelpTextFile::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4510a0 | `CLoadDataDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00419e0b [data_map] |
| 0x451108 | `CLoadDataDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4511e0 | `CMainFrame::classCMainFrame` | sure | CRuntimeClass; GetRuntimeClass 0041cb71 [data_map] |
| 0x4511f8 | `CMainFrame::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0041cb8b [data_map] |
| 0x451440 | `CMainFrame::vftable` | sure | vtable, class from GetRuntimeClass [data_map] |
| 0x451540 | `CManualSgDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0041e207 [data_map] |
| 0x451560 | `CManualSgDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x45163c | `CMdlData::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451640 | `CMaintenanceDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 004209c3 [data_map] |
| 0x4516c0 | `CMaintenanceDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x45179c | `CMdlSelMai::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4517a0 | `CModelSelDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00423082 [data_map] |
| 0x451860 | `CModelSelDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451938 | `CModelDb::vftable` | sure | vtable, class from layouts [data_map] |
| 0x45193c | `CModelDisplayTable::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451940 | `CMpuDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 004263ac [data_map] |
| 0x4519a8 | `CMpuDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451a80 | `CMSFlexGrid::classCMSFlexGrid` | sure | CRuntimeClass; GetRuntimeClass 004282be [data_map] |
| 0x451a98 | `CServiceKey::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451aa0 | `CPasswordDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0042a5cb [data_map] |
| 0x451ac0 | `CPasswordDlg::vftable` | likely | vtable, class from method names (guess) [data_map] |
| 0x451b98 | `CProcSelDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0042abae [data_map] |
| 0x451be8 | `CProcSelDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451cc0 | `CStepDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0042e3d7 [data_map] |
| 0x451db8 | `CStepDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451eb4 | `CReleaseFile::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451eb8 | `CSaveDataDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0043b06e [data_map] |
| 0x451f20 | `CSaveDataDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x451ff8 | `CGlobals::vftable` | sure | vtable, class from layouts [data_map] |
| 0x45200c | `CSgModeGuard::vftable` | sure | vtable, class from layouts [data_map] |
| 0x452010 | `CStdData::vftable` | sure | vtable, class from layouts [data_map] |
| 0x452018 | `CUmtInitDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 0043ff80 [data_map] |
| 0x452050 | `CUmtInitDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x452130 | `CViewerDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00442484 [data_map] |
| 0x452180 | `CViewerDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x452258 | `CWINDASApp::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00443d3a [data_map] |
| 0x4522d8 | `CAboutDlg::messageMap` | sure | AFX_MSGMAP; GetMessageMap 004442a1 [data_map] |
| 0x452328 | `CWINDASApp::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4523cc | `CAboutDlg::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4524b0 | `CWINDASDoc::classCWINDASDoc` | sure | CRuntimeClass; GetRuntimeClass 00444cde [data_map] |
| 0x4524c8 | `CWINDASDoc::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00444cf8 [data_map] |
| 0x452500 | `CWINDASDoc::vftable` | sure | vtable, class from layouts [data_map] |
| 0x4525b8 | `CWINDASView::classCWINDASView` | sure | CRuntimeClass; GetRuntimeClass 00445c01 [data_map] |
| 0x4525d0 | `CWINDASView::messageMap` | sure | AFX_MSGMAP; GetMessageMap 00445c1b [data_map] |
| 0x452698 | `CWINDASView::vftable` | sure | vtable, class from GetRuntimeClass [data_map] |
| 0x45a514 | `g_haspPasswords` | likely | int[2]; HASP_PASS1, HASP_PASS2: the HASP passwords that CMainFrame::CMainFrame 0x41cb9b, CConfigDlg::OnInitDialog 0x406327 and MonitorEnterService 0x43dab2 pass to HaspSeed as immediates; this copy has no code reference (guess: an unused/const global in the MainFrm TU, just before its indicators[]) [data_map] |
| 0x45a51c | `indicators` | likely | UINT[4]; MFC AppWizard status-bar table {ID_SEPARATOR, ID_INDICATOR_CAPS 0xE701, _NUM 0xE702, _SCRL 0xE703} of MainFrm.cpp; no code reference left (likely: OnCreate's SetIndicators call was removed) [data_map] |
| 0x45e4f0 | `g_vtgCard` | sure | int; layouts/globals.h [data_map] |
| 0x45e5e8 | `g_sgPatternState` | sure | int[3]; layouts/globals.h [data_map] |
| 0x45f810 | `g_ecsPortNames` | sure | CString[10]; layouts/globals.h [data_map] |
| 0x45f838 | `g_sgIsaNames` | sure | CString[10]; layouts/globals.h [data_map] |
| 0x45f860 | `g_sgPortNames` | sure | CString[10]; layouts/globals.h [data_map] |
| 0x45f8f8 | `g_savedTimingName` | likely | char[16] (<=0x18); layouts/globals.h [data_map] |
| 0x45f920 | `g_ecsLogFile` | sure | CFile; layouts/globals.h [data_map] |
| 0x45f940 | `g_presetValues` | sure | int[5][30]; layouts/globals.h [data_map] |
| 0x45fbb8 | `g_fontFactPreset` | guess | array/struct (<= 8 bytes); named after its static constructor [data_map] |
| 0x45fbc4 | `g_factPresetValues` | likely | int[8]; layouts/globals.h [data_map] |
| 0x45fc40 | `g_manualSgLabels` | likely | object array (<= 348 bytes, 87 refs); static array constructed element by element in _StaticCtor_g_manualSgLabels [data_map] |
| 0x45fe80 | `g_msgFileNames` | likely | object array (<= 104 bytes, 26 refs); static array constructed element by element in _StaticCtor_g_msgFileNames [data_map] |
| 0x45feec | `g_modelDisplayTable` | likely | ModelDisplayRow*; layouts/globals.h [data_map] |
| 0x45fef0 | `g_modelDisplayTableObj` | guess | object of 4 bytes that _StaticCtor constructs next to the pointer g_modelDisplayTable 0x45feec (data_map gave both the same name; renamed here to keep names unique). UNSURE what it is [data_map] |
| 0x45fef4 | `g_unusedModelNames` | likely | object array (<= 40 bytes, 8 refs); static array constructed element by element in _StaticCtor_g_unusedModelNames [data_map] |
| 0x460040 | `g_fontProcSel` | guess | array/struct (<= 8 bytes); named after its static constructor [data_map] |
| 0x4602a8 | `g_fontStepBig` | guess | array/struct (<= 8 bytes); named after its static constructor [data_map] |
| 0x4602b0 | `g_stepFonts` | likely | object array (<= 40 bytes, 5 refs); static array constructed element by element in _StaticCtor_g_stepFonts [data_map] |
| 0x460548 | `g_downloadListShown` | likely | short; layouts/globals.h [data_map] |
| 0x46054c | `g_groupCount` | sure | int; layouts/globals.h [data_map] |
| 0x460550 | `g_nUserModes` | sure | int; layouts/globals.h [data_map] |
| 0x46055c | `g_strDataFilePath` | sure | CString; layouts/globals.h [data_map] |
| 0x460560 | `g_strDataFileName` | sure | CString; layouts/globals.h [data_map] |
| 0x460574 | `g_brush2` | guess | HBRUSH; layouts/globals.h [data_map] |
| 0x460580 | `g_brush1` | guess | HBRUSH; layouts/globals.h [data_map] |
| 0x460586 | `gHaspDocValue` | likely | short; layouts/globals.h [data_map] |
| 0x460592 | `g_focusState` | likely | short; layouts/globals.h [data_map] |
| 0x4605c8 | `g_curItem` | likely | short; layouts/globals.h [data_map] |
| 0x4605d8 | `g_regNameStrings` | guess | CString[30]; layouts/globals.h [data_map] |
| 0x460660 | `g_stdBlock` | sure | StdBlock*; layouts/globals.h [data_map] |
| 0x460664 | `g_chsFailure` | sure | ChsFailure*; layouts/globals.h [data_map] |
| 0x460668 | `g_chsThunkRegs` | sure | short*; layouts/globals.h [data_map] |
| 0x46066c | `g_chsItems` | sure | short*; layouts/globals.h [data_map] |
| 0x460670 | `g_chsTiming` | sure | ChsTimingTable*; layouts/globals.h [data_map] |
| 0x460674 | `g_chsBlock` | sure | ChsBlock*; layouts/globals.h [data_map] |
| 0x460678 | `g_mdlTimings` | sure | MdlTiming*; layouts/globals.h [data_map] |
| 0x46067c | `g_mdlBlock` | sure | MdlBlock*; layouts/globals.h [data_map] |
| 0x460680 | `g_pMdl` | sure | CMdlData*; layouts/globals.h [data_map] |
| 0x460684 | `g_pChs` | sure | CChsData*; layouts/globals.h [data_map] |
| 0x460688 | `g_pStd` | sure | CStdData*; layouts/globals.h [data_map] |
| 0x46068c | `g_chsIndex` | guess | int; layouts/globals.h [data_map] |
| 0x4606b4 | `g_sgPort` | sure | int; layouts/globals.h [data_map] |
| 0x4606b8 | `g_sgType` | sure | int; layouts/globals.h [data_map] |
| 0x4606bc | `g_sgIsaNo` | sure | int; layouts/globals.h [data_map] |
| 0x4606c0 | `g_sgLimitMsg` | likely | int; only reader is CSgCtrl::SgCheckTimingLimits 0x43f343, where it gates the two "SG can't set this Timing ... Convert" boxes; only writer CSgCtrl::SetSgLimitMsg 0x43f626 (called from the About box Deb button). data_map/layouts call it g_sgDebug (guess); rebuild_sg `limitMsg` [consolidation] |
| 0x4606d0 | `g_jobState` | guess | int; layouts/globals.h [data_map] |
| 0x4606e0 | `theApp` | sure | CWINDASApp (<=0xc8); layouts/globals.h [data_map] |
| 0x451ffc | `CSgCtrl::vftable` | sure | vtable stored by CSgCtrl::CSgCtrl 0x43eb40 / ~CSgCtrl 0x43eb57 (vtables_ordered.md); SgCtrl.cpp per tu_map.md; data_map left it unnamed [consolidation] |
| 0x451798 | `CMsgFile::vftable` | guess | vtable stored by CMsgFile::CMsgFile 0x421774 (class name invented); Message.cpp per tu_map.md [consolidation] |
| 0x45e4f8 | `g_sgTiming` | sure | SgTiming block (initial "VGA Graphics"); returned by CSgCtrl::GetSgTiming 0x43ebfa [rebuild_sg, layouts/globals.h] |
| 0x45e578 | `g_sgLimits` | likely | short[12][5]: per SG type (index g_sgType*10 bytes) limits read by SgCheckTimingLimits; first row 300, 130, 200, 0x800, 0x1000 (raw bytes checked) [rebuild_sg] |
| 0x404910 | `CMdlSelCya::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x404347; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x405090 | `CChsData::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x40497b; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x4052b0 | `CNibbleCodec::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x4050d7; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x405500 | `CSerialPort::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x405388; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x405b10 | `CMdlSelCmm::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x405547; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x40a600 | `CMdlSelCus::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x40a037; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x40eae0 | `CEcsPort::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x40da48; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x4197e0 | `CHelpTextFile::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x419307; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x4204e0 | `CMdlData::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x41ea9b; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x422930 | `CMdlSelMai::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x422367; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x425870 | `CModelDb::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x424747; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x425f40 | `CModelDisplayTable::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x4258b7; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x42a4b0 | `CServiceKey::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x42a157; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x43aab0 | `CReleaseFile::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x439d67; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x43eb10 | `CGlobals::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x43d929; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x43f640 | `CSgCtrl::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x43eb57; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x43f9c0 | `CSgModeGuard::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x43f687; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x43fe90 | `CStdData::`scalar deleting destructor'` | sure | vtable slot 0 (vtables_ordered.md); bytes: call 0x43fa1b; and eax,1; call operator delete 0x44952a; ret 4 [final sweep] |
| 0x406d00 | `CConfigDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x4060f7; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x406ea0 | `CComboBox::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x449686 import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x408560 | `CControlSgDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x4071a1; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x408600 | `CStatic::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x408650 | `CButton::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x4086d0 | `CListBox::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x40acd0 | `CDcnvPointDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x40ad70; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x40ae20 | `CMSFlexGrid::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x40ae00; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x40b6f0 | `CDownloadTimingDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x40b720; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x40b7d0 | `CProgressCtrl::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415340 | `CFactPresetDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x41117e; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415430 | `CObject::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x415460; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415480 | `CGdiObject::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x4154b0; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415510 | `CFont::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x415540; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415640 | `CEdit::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x415690 | `CScrollBar::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call import; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x418690 | `CFactPresetSimpleDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x415cb7; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x4198b0 | `CException::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x419890; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x4198e0 | `CFileException::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x419910; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x41ca60 | `CLoadDataDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x419bb0; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x41da30 | `CMainFrame::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x41cd18; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x41ea40 | `CManualSgDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x415370; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x42d2e0 | `CProcSelDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x42aa01; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x4387a0 | `CStepDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x42dd67; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x43d790 | `CSaveDataDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x43ae13; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x440450 | `CUmtInitDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x41da60; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x444bd0 | `CWINDASApp::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x444c00; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x444c20 | `CAboutDlg::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x4440e2; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x445b00 | `CWINDASDoc::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x4451ad; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x446670 | `CWINDASView::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call 0x445ce3; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x446720 | `CAnimateCtrl::`scalar deleting destructor'` | sure | vtable slot 1; bytes: call ~CAnimateCtrl import 0x449bf0; and eax,1; call CObject::operator delete 0x406d40; ret 4 [final sweep] |
| 0x438820 | `Token::Token` (compiler-generated, JobMath local struct) | likely | Was ConstructElement. CString::CString(this); passed to the eh vector ctor iterator for JobMath's two 30 x 8-byte {CString, short type, short prio} arrays [final sweep] |
| 0x438840 | `Token::~Token` (compiler-generated) | likely | Was DestructElement. ~CString(this); eh vector dtor iterator in JobMath and its unwind funclets [final sweep] |
| 0x4387d0 | `CRect::CRect()` | likely | return this; 2 calls on stack RECTs in CStepDlg::OnInitDialog before GetClientRect/GetWindowRect (afxwin1.inl) [final sweep] |
| 0x41dac0 | `CRect::CRect(int, int, int, int)` | sure | Correction of rebuild_ui.md's CRect(): four stores of the args, ret 0x10 [final sweep] |
| 0x41db80 | `CWnd::OnKeyDown` (afxwin2.inl inline) | likely | thiscall, ret 0xc, body Default(); called by CMainFrame::OnKeyDown 0x41d656 [final sweep] |
| 0x422340 | `AFX_EXCEPTION_LINK::~AFX_EXCEPTION_LINK` | likely | AfxTryCleanup() with this unused; runs at the end of TRY blocks in CMsgFile readers (MFC TRY macro local) [final sweep] |
| 0x408760 | `CListBox::InsertString` | sure | Was LogList_Add (guess). SendMessageA(m_hWnd, LB_INSERTSTRING 0x181, nIndex, lpsz) (afxwin2.inl) [final sweep] |
| 0x446700 | `CAnimateCtrl::CAnimateCtrl` | likely | Was CViewChildCtrl::CViewChildCtrl. CWnd::CWnd + vtable 0x4527a8, whose slot 0 is the MFC42 import CAnimateCtrl::GetRuntimeClass and whose dtor is the ~CAnimateCtrl import (afxcmn.inl) [final sweep] |
| 0x406da0 | `operator==(const CString&, LPCTSTR)` | sure | Compare(s) == 0 (afx.inl) [final sweep] |
| 0x42a6c0 | `operator==(LPCTSTR, const CString&)` | sure | s2.Compare(s1) == 0 (afx.inl) [final sweep] |
| 0x406e00 | `operator!=(const CString&, LPCTSTR)` | sure | Compare(s) != 0 (afx.inl) [final sweep] |
| 0x438800 | `operator!=(LPCTSTR, const CString&)` | sure | s2.Compare(s1) != 0 (afx.inl) [final sweep] |
| 0x404940 | `CString::operator LPCTSTR` | sure | return m_pchData (afx.inl) [final sweep] |
| 0x406d40 | `CObject::operator delete` | sure | ::operator delete(p); every slot-1 deleting dtor of a CObject class calls it [final sweep] |
| 0x406d60 | `CObject::operator new` | likely | ::operator new(n) (afx.inl) [final sweep] |
| 0x445b50 | `CDocument::IsModified` | sure | return m_bModified (+0x48); CWINDASDoc vtable slot 24 [final sweep] |
| 0x445b70 | `CDocument::SetModifiedFlag` | sure | m_bModified = b; CWINDASDoc vtable slot 25 [final sweep] |
| 0x419070 | `COleFont::GetName` | sure | GetProperty(DISPID 0, VT_BSTR); font.cpp ClassWizard wrapper, no callers [final sweep] |
| 0x419109 | `COleFont::GetSize` | sure | GetProperty(2, VT_CY); no callers [final sweep] |
| 0x419139 | `COleFont::SetSize` | sure | SetProperty(2, VT_CY) [final sweep] |
| 0x41915a | `COleFont::GetBold` | sure | GetProperty(3, VT_BOOL) [final sweep] |
| 0x41917a | `COleFont::SetBold` | sure | SetProperty(3) [final sweep] |
| 0x41919b | `COleFont::GetItalic` | sure | GetProperty(4, VT_BOOL) [final sweep] |
| 0x4191bb | `COleFont::SetItalic` | sure | SetProperty(4) [final sweep] |
| 0x4191dc | `COleFont::GetUnderline` | sure | GetProperty(5, VT_BOOL) [final sweep] |
| 0x4191fc | `COleFont::SetUnderline` | sure | SetProperty(5) [final sweep] |
| 0x41921d | `COleFont::GetStrikethrough` | sure | GetProperty(6, VT_BOOL) [final sweep] |
| 0x41923d | `COleFont::SetStrikethrough` | sure | SetProperty(6) [final sweep] |
| 0x41925e | `COleFont::GetWeight` | sure | GetProperty(7, VT_I2) [final sweep] |
| 0x41927f | `COleFont::SetWeight` | sure | SetProperty(7) [final sweep] |
| 0x4192a1 | `COleFont::GetCharset` | sure | GetProperty(8, VT_I2) [final sweep] |
| 0x42a700 | `CPicture::GetHPal` | sure | GetProperty(2, VT_I4); picture.cpp ClassWizard wrapper, no callers [final sweep] |
| 0x42a720 | `CPicture::SetHPal` | sure | SetProperty(2) [final sweep] |
| 0x42a741 | `CPicture::GetType` | sure | GetProperty(3, VT_I2) [final sweep] |
| 0x42a762 | `CPicture::GetWidth` | sure | GetProperty(4, VT_I4) [final sweep] |
