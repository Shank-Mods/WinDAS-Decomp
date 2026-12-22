"""Resolve CONFLICT rows in NAMES.md (session 4 naming decisions) and emit ghidra/names.tsv.

Usage: python -I tools/resolve_names.py
Scheme: class names follow docs/map.md's hierarchy (CSerialPort -> CEcsPort -> CEcsBus -> CEcsMonitor; CMdlData,
CChsData, CStdData; dialog names from map.md). Method names come from the agent that studied that area most deeply.

Session 5 consolidation: RESOLVE now also overrides rows that are not marked CONFLICT (decisions where the
rebuild notes, matching/ files or src `// Original:` tags disagree with NAMES.md). The overridden row keeps
its evidence, gains "Session 5 consolidation: was `old`." and its confidence is replaced. Every session 5
decision and its evidence is listed in docs/consolidation_session5.md. Running the script twice changes
nothing the second time.
"""
import re

RESOLVE = {
    0x404e68: ("CChsData::Load", "likely"),
    0x406327: ("CConfigDlg::OnInitDialog", "sure"),
    0x40b074: ("DownloadPresetTimings", "guess"),
    0x40b8d0: ("CEcsMonitor::ReadReg", "likely"),  # S5: body is in Ecs.cpp (CEcsMonitor TU 13), tu_map.md
    0x40ba83: ("CEcsMonitor::WriteReg", "likely"),  # S5: same TU evidence
    0x40c1c0: ("CEcsBus::WriteRegRaw", "likely"),
    0x40c637: ("CEcsBus::ReadRegRaw", "likely"),
    0x40ca8e: ("CEcsBus::ReadRegDirect", "likely"),
    0x40cdb5: ("CEcsBus::GetReg", "sure"),
    0x40ce2e: ("CEcsBus::GetGroup", "sure"),
    0x40d07e: ("CEcsBus::GetBlockStart", "sure"),
    0x40d612: ("CEcsBus::LoadFile", "sure"),
    0x40d792: ("CEcsBus::GetRegName", "likely"),
    0x40f344: ("CExpertDlg::OnTimingEdit", "sure"),
    0x41cec8: ("CMainFrame::OnModelSel", "sure"),
    0x41d33a: ("CMainFrame::OnProcedure", "sure"),
    0x41d3ab: ("CMainFrame::OnTouchUp", "sure"),
    0x41d67f: ("CMainFrame::OnDcnv", "sure"),
    0x41ea70: ("CMdlData::CMdlData", "likely"),
    0x41eabf: ("CMdlData::GetData", "sure"),
    0x41f4ff: ("CMdlData::Load", "sure"),
    0x41fbb8: ("CMdlData::Write", "sure"),  # S5: CFile* writer; data-class scheme Load/Save(path), Read/Write(CFile*)
    0x422a55: ("CModelSelDlg::CModelSelDlg", "sure"),
    0x42312f: ("CModelSelDlg::FillGrid", "likely"),
    0x42abbe: ("CProcSelDlg::OnInitDialog", "sure"),
    0x42b8f2: ("CProcSelDlg::RunSelectedProcedure", "likely"),
    0x42d584: ("CStepDlg::CStepDlg", "sure"),
    0x42e3e7: ("CStepDlg::OnInitDialog", "sure"),
    0x42f074: ("CStepDlg::LoadPrc", "sure"),
    0x42f85f: ("CStepDlg::RunSteps", "sure"),
    0x434c47: ("CStepDlg::OnGotoStep", "likely"),
    0x434e11: ("CStepDlg::OnStepButton", "sure"),
    0x43d9a0: ("SetChassisGlobals", "likely"),
    0x43dab2: ("MonitorEnterService", "likely"),
    0x43e828: ("SaveLastModelToRegistry", "sure"),
    0x43eb6b: ("CSgCtrl::GetSgType", "likely"),
    0x43fc13: ("CStdData::Load", "likely"),
    0x444487: ("CAboutDlg::OnDeb", "sure"),
    0x444538: ("CAboutDlg::OnLog", "sure"),
    0x44459e: ("CAboutDlg::PreTranslateMessage", "sure"),
    0x444d08: ("CWINDASDoc::CWINDASDoc", "likely"),
    0x44559e: ("CWINDASDoc::LoadModel", "sure"),
    0x446455: ("CWINDASView::OnKeyF2ModelSel", "sure"),
    0x44674b: ("HaspSeed", "likely"),
    0x45f930: ("g_ecsType", "sure"),
    0x460690: ("g_pEcs", "sure"),
    0x460696: ("g_bDebug", "likely"),
    0x460698: ("g_bEcsLinkFailed", "sure"),
    0x4607a4: ("g_aboutSwitchBits", "sure"),
    # ---- Session 5 consolidation (docs/consolidation_session5.md has the evidence for each) ----
    # ECS: EcsDevice.cpp (TU 14, vtable 0x45069c) is CEcsBus; Ecs.cpp (TU 13, vtable 0x450698) is CEcsMonitor
    0x40b895: ("CEcsMonitor::CEcsMonitor()", "likely"),
    0x40bc39: ("CEcsMonitor::ReadRegDirectH", "likely"),
    0x40bdf1: ("CEcsMonitor::LoadFile", "likely"),
    0x40bfae: ("CEcsBus::CEcsBus()", "likely"),
    0x40cd89: ("CEcsBus::SetReg", "sure"),
    0x40ce02: ("CEcsBus::SetGroup", "sure"),
    0x40cecc: ("CEcsBus::GetBlock", "sure"),
    0x40cfa9: ("CEcsBus::GetGroupCount", "sure"),
    0x40cfd6: ("CEcsBus::GetBlockCount", "sure"),
    0x40d017: ("CEcsBus::BuildBlockIndex", "sure"),
    0x40d098: ("CEcsBus::LoadTables", "sure"),
    0x40d29c: ("CEcsBus::SaveTables", "sure"),
    0x40d4f9: ("CEcsBus::SaveFile", "likely"),
    # Data classes: one scheme for CMdlData/CChsData/CStdData: Load/Save(path), Read/Write(CFile*), Clear
    0x41ead0: ("CMdlData::Clear", "sure"),
    0x41f5ae: ("CMdlData::Read", "sure"),
    0x41fb06: ("CMdlData::Save", "likely"),
    0x420190: ("CMdlData::SelectTiming", "likely"),
    0x4049b0: ("CChsData::Clear", "likely"),
    0x43fabf: ("CStdData::Save", "likely"),
    0x43fd3e: ("CStdData::Clear", "likely"),
    # SG: SgCtrl.cpp (TU 44, vtable 0x451ffc) functions are __thiscall -> CSgCtrl members
    0x43ebbb: ("CSgCtrl::SetSgInvert", "likely"),
    0x43ebd0: ("CSgCtrl::SetSgColor", "likely"),
    0x43ebe5: ("CSgCtrl::SetSgPattern", "likely"),
    0x43ebfa: ("CSgCtrl::GetSgTiming", "likely"),
    0x43ec0a: ("CSgCtrl::GetSgPatternState", "likely"),
    0x43ec1a: ("CSgCtrl::SgOpen", "likely"),
    0x43ef24: ("CSgCtrl::SgClose", "likely"),
    0x43efa8: ("CSgCtrl::SgApply", "likely"),
    0x43f198: ("CSgCtrl::SgReset", "likely"),
    0x43f224: ("CSgCtrl::SgSetDefaultTiming", "likely"),
    0x43f343: ("CSgCtrl::SgCheckTimingLimits", "likely"),
    0x43f626: ("CSgCtrl::SetSgLimitMsg", "likely"),
    # Procedure dialog: the class is CStepDlg (vtable 0x451db8); CPrcRunDlg was a working name
    0x42dd67: ("CStepDlg::~CStepDlg", "likely"),
    0x42f27d: ("CStepDlg::SetInternalColor", "guess"),
    0x42fde8: ("CStepDlg::ShowSignalStatus", "likely"),
    0x4302e2: ("CStepDlg::ExecStep", "sure"),
    0x433b56: ("CStepDlg::ShowMessages", "likely"),
    0x433dde: ("CStepDlg::HideReadbackRows", "sure"),
    0x433f40: ("CStepDlg::ShowButtons", "likely"),
    0x4342e8: ("CStepDlg::ShowReadback", "likely"),
    0x43456f: ("CStepDlg::ShowProductInfo", "likely"),
    0x434615: ("CStepDlg::HideProductInfo", "likely"),
    0x434682: ("CStepDlg::SetupSliders", "likely"),
    0x434f0b: ("CStepDlg::WriteProductInfo", "likely"),
    0x435348: ("CStepDlg::ResetSgCache", "likely"),
    0x435ddf: ("CStepDlg::JobMath", "sure"),
    0x436cc3: ("CStepDlg::ApplySliderStep", "likely"),
    0x437a15: ("CStepDlg::PreTranslateMessage", "sure"),
    0x437ea5: ("CStepDlg::JobPolaritySweep", "guess"),
    0x4383da: ("CStepDlg::JobPolarityShow", "guess"),
    0x42d197: ("CProcSelDlg::OnOK", "sure"),
    # Other corrections
    0x4244b8: ("CModelSelDlg::OnDblClickGrid", "sure"),  # event sink 0x4517e8: ctrl 1102 DISPID_DBLCLICK (-601)
    0x44445f: ("CAboutDlg::OnOK", "sure"),
    0x46058e: ("g_bProcOpen", "sure"),
}
# Evidence text corrections (address -> (old substring, new substring))
EVIDENCE_FIX = {
    0x43d912: ("stack helper, vtable 0x451eb4", "stack helper, vtable 0x451ff8 (S5 fix: 0x451eb4 is CReleaseFile::vftable)"),
    0x46058e: ("distinct from the key family.",
               "distinct from the key family (S5: it is the procedure-open flag: CStepDlg ctor 0x42d584 sets 1, dtor "
               "0x42dd67 sets 0; CFactPresetDlg::OnInitDialog 0x411b39 skips MonitorEnterService and CFactPresetDlg::OnOK "
               "0x413e63 / CFailureDlg::OnOK 0x418ebe skip MonitorExitService while it is set [rebuild_prc])"),
    0x433dde: ("on the message statics from fromRow to the end",
               "on the read-back name/value statics (+0xe8/+0x108, rows fromRow..4) that ShowReadback 0x4342e8 fills "
               "(S5 fix: not message rows)"),
    0x435348: ("(job scratch registers)",
               "(S5 fix: these are the last SG signal/pattern/RGB values that SgSetSignalPatternRgb 0x435381 compares "
               "against, so the next SG set is always sent; rebuild_prc ResetSgCache, rebuild_sg SgResetLastValues)"),
}
# Session 1-2 names renamed to match the scheme (CEcsPort stays; register layer is CEcsBus)
RENAME_OLD = {}

CELL = re.compile(r"(?<!\\)\|")


def override(l, a):
    """Apply RESOLVE[a] to a row that is not a CONFLICT row; return (row, changed)."""
    name, conf = RESOLVE[a]
    cells = [c.strip() for c in CELL.split(l.strip())[1:-1]]
    old_cell, old_conf = cells[1], cells[2]
    ev = "; ".join(c for c in cells[3:] if c)
    bt = re.search(r"`([^`]+)`", old_cell)
    old_full = bt.group(1) if bt else old_cell
    old_name = old_full.split("(")[0].strip()
    new_full = name
    if "(" not in name and "(" in old_full:
        new_full = name + old_full[old_full.index("("):]  # keep the documented parameter list
    if bt:
        new_cell = old_cell.replace(f"`{old_full}`", f"`{new_full}`")
    else:
        new_cell = f"`{new_full}`"
    fix = a in EVIDENCE_FIX and EVIDENCE_FIX[a][0] in ev
    if new_full == old_full and conf == old_conf and not fix:
        return l, False  # already applied: leave the row byte for byte
    if fix:
        ev = ev.replace(*EVIDENCE_FIX[a])
    if old_name != name.split("(")[0].strip():
        ev = f"Session 5 consolidation: was `{old_full}`. {ev}".strip()
    row = f"| {a:#x} | {new_cell} | {conf} | {ev} |"
    return row, row != l


lines = open("NAMES.md", encoding="utf-8").read().split("\n")
out, tsv, n_res, n_ovr = [], [], 0, 0
seen = set()
for l in lines:
    m = re.match(r"^\| (0x[0-9a-fA-F]+) \|", l)
    if m and "| CONFLICT |" in l:
        a = int(m.group(1), 16)
        name, conf = RESOLVE[a]
        alts = l.split("Agents disagree:")[1].rstrip(" |")
        l = f"| {a:#x} | `{name}` | {conf} | Resolved session 4 from: {alts} |"
        n_res += 1
    elif m and int(m.group(1), 16) in RESOLVE:
        l, ch = override(l, int(m.group(1), 16))
        n_ovr += ch
    elif m and int(m.group(1), 16) in EVIDENCE_FIX:
        a = int(m.group(1), 16)
        if EVIDENCE_FIX[a][0] in l:
            l = l.replace(*EVIDENCE_FIX[a])
            n_ovr += 1
    out.append(l)
    m = re.match(r"^\| (0x[0-9a-fA-F]+) \| (.*?) \| (\w+|\?) \|", l)
    if m:
        a = int(m.group(1), 16)
        if a in seen:
            print(f"CONFLICT: address {a:#x} has more than one row in NAMES.md")
        seen.add(a)
        bt = re.search(r"`([^`]+)`", m.group(2))
        if not bt:
            continue
        nm = bt.group(1).split("(")[0].strip()
        nm = re.sub(r"\s*=.*$", "", nm)
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*(::~?[A-Za-z_][A-Za-z0-9_]*)*", nm):
            continue
        tsv.append(f"{a:08x}\t{nm}\t{m.group(3)}")
left = sum(1 for l in out if "| CONFLICT |" in l)
open("NAMES.md", "w", encoding="utf-8", newline="").write("\n".join(out))
open("ghidra/names.tsv", "w", encoding="utf-8", newline="").write("\n".join(tsv) + "\n")
print(f"resolved {n_res} conflicts; {n_ovr} rows overridden/fixed; {left} CONFLICT rows left; "
      f"{len(tsv)} names written to ghidra/names.tsv")
