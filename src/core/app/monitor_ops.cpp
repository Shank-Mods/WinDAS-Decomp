#include "app/monitor_ops.h"
#include "app/windas_doc.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace windas {

namespace {

const char kTimer[] = "Timer";
const char kMsgCheckConfig[] = "Check Configuration.";   // 0x45e24c (no-key path only; not reachable)
const char kMsgSyntaxNG[] = " ECS syntax Error   NG! NG! NG! ";
const char kMsgSyntax[] = " ECS syntax Error ";
const char kMsgCantConnect[] = " Can't connect the Monitor ! \n Check Bus line and condition! ";
const char kMsgBusNG[] = " Bus is NG ! \n Check connection . ";

int WriteReg(int handle, int value, int flags) {
    if (!g_app.pEcs) return 0;
    return g_app.pEcs->WriteReg(static_cast<WORD>(handle), value, flags);
}

int ReadReg(int handle, int& value, int flags) {
    if (!g_app.pEcs) return 0;
    return g_app.pEcs->ReadReg(static_cast<WORD>(handle), value, flags);
}

// A register handle / value pair of a service list: regs at listOff + 4 + 2i, values at listOff + 0x18 + 2i
// (enter list chs+0x610: 0x614 / 0x628; exit list chs+0x63c: 0x640 / 0x654).
struct ServiceList {
    std::size_t regOff, valOff;
    short Reg(int i) const { return g_app.ChsShortAt(regOff + 2 * static_cast<std::size_t>(i)); }
    short Val(int i) const { return g_app.ChsShortAt(valOff + 2 * static_cast<std::size_t>(i)); }
};

void SleepTimer(int count) {
    for (int t = 0; t < count; ++t) AppSleep(100);
}

std::string Fmt(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    return buf;
}

// Sets arg B (+0x16) of every register group whose +0x10 is nonzero (the R_W groups of the UMT block)
// to the preset index, as 0x40b074 and 0x40f344 do before touching the per-preset registers.
void SetPresetArgB(int preset) {
    g_app.groupCount = g_app.pEcs->GetGroupCount();
    for (int g = 0; g < g_app.groupCount; ++g) {
        EcsGroup grp = g_app.pEcs->GetGroup(g);
        if (grp.ArgBSource() != 0) {
            grp.raw[0x16] = static_cast<BYTE>(preset);
            g_app.pEcs->SetGroup(g, grp);
        }
    }
}

} // namespace

// Original: 0x43dab2 MonitorEnterService
void MonitorEnterService() {
    // The original starts with the HASP call (query 0xff) and `if (key == 0x8d96)`. Without the key it
    // shows kMsgCheckConfig, sets g_bEcsLinkFailed = 1 and returns. Removed: always the key path.
    (void)kMsgCheckConfig;
    const ServiceList list{0x614, 0x628};
    int i = 0;
    g_app.bEcsLinkFailed = 0;
    while (list.Reg(i) != 0) {
        std::string name = AppRegName(static_cast<WORD>(list.Reg(i)));
        if (name == kTimer) SleepTimer(list.Val(i));
        // Not an else: a "Timer" register is also written (it is a group-0 no-op in the shipped tables).
        if (list.Val(i) < -900) {
            // Value -9xy = "write; if the reply is malformed, run the next y/10... entries and retry".
            // count = (v + 900) / -10, target = -(v + 900 + count * 10): continue at entry `target`.
            const int first = i;
            const int v = list.Val(i);
            int count = (v + 900) / -10;
            const int target = -(v + 900 + count * 10);
            int r = WriteReg(list.Reg(i), list.Val(i), 1);
            if (r == ECS_ERR_FORMAT) {
                i = first;
                do {
                    ++i;
                    name = AppRegName(static_cast<WORD>(list.Reg(i)));
                    if (name == kTimer) SleepTimer(list.Val(i));
                    else WriteReg(list.Reg(i), list.Val(i), 1);
                    --count;
                } while (count > 0);
                r = WriteReg(list.Reg(first), list.Val(first), 1);
                if (r == ECS_ERR_FORMAT) AppMessageBox(kMsgSyntaxNG);
            }
            if (r == ECS_ERR_COMM) {
                AppMessageBox(kMsgCantConnect);
                g_app.bEcsLinkFailed = 1;
                return;
            }
            g_app.bEcsLinkFailed = 0;
            i = target;
        } else {
            int r = WriteReg(list.Reg(i), list.Val(i), 1);
            if (r == ECS_ERR_FORMAT) AppMessageBox(kMsgSyntax);
            if (r == ECS_ERR_COMM) {
                AppMessageBox(kMsgCantConnect);
                g_app.bEcsLinkFailed = 1;
                return;
            }
            ++i;
        }
    }
    MonitorKeyOnOffB();
}

// Original: 0x43ded7 MonitorExitService
void MonitorExitService() {
    const ServiceList list{0x640, 0x654};
    int i = 0;
    MonitorKeyOnOffA();
    MonitorUmtOnOffA();
    for (;;) {
        const int cur = i;
        if (list.Reg(i) == 0) return;
        std::string name = AppRegName(static_cast<WORD>(list.Reg(i)));
        if (name == kTimer) SleepTimer(list.Val(i));
        if (list.Val(i) <= -0x385) {   // < -900
            const int v = list.Val(i);
            int count = (v + 900) / -10;
            const int target = -(v + 900 + count * 10);
            int r = WriteReg(list.Reg(i), list.Val(i), 1);
            if (r == ECS_ERR_FORMAT) {
                do {
                    ++i;
                    name = AppRegName(static_cast<WORD>(list.Reg(i)));
                    if (name == kTimer) SleepTimer(list.Val(i));
                    else WriteReg(list.Reg(i), list.Val(i), 1);
                    --count;
                } while (count > 0);
                r = WriteReg(list.Reg(cur), list.Val(cur), 1);
                if (r == ECS_ERR_FORMAT) AppMessageBox(kMsgSyntaxNG);
            }
            // ORIGINAL BUG (kept): unlike MonitorEnterService, a comm failure (0x20000001) on a -9xy entry
            // is not reported here; the list just continues at `target`.
            i = target;
            continue;
        }
        int r = WriteReg(list.Reg(i), list.Val(i), 1);
        if (r == ECS_ERR_FORMAT) AppMessageBox(kMsgSyntax);
        if (r == ECS_ERR_COMM) break;
        ++i;
    }
    AppMessageBox(kMsgBusNG);
}

// Original: 0x43e21d MonitorPowerOn
int MonitorPowerOn() {
    const short h = g_app.Item(CHS_ITEM_POWER);
    std::string name = AppRegName(static_cast<WORD>(h));
    int r;
    if (!name.empty() && name[0] == '#') r = WriteReg(h, 0, 1);
    else r = WriteReg(h, 1, 1);
    if (r == 0) AppMessageBox(" ECS Error(POWER ON) ");
    return r;
}

// Original: 0x43e299 MonitorPowerOff
int MonitorPowerOff() {
    const short h = g_app.Item(CHS_ITEM_POWER);
    std::string name = AppRegName(static_cast<WORD>(h));
    int r;
    // A '#' power register is the "power on" command register; the next handle is "power off".
    if (!name.empty() && name[0] == '#') r = WriteReg(h + 1, 0, 1);
    else r = WriteReg(h, 0, 1);
    if (r == 0) AppMessageBox(" ECS Error(POWER OFF) ");
    return r;
}

namespace {
// Shared body of 0x43e318 / 0x43e3a2 / 0x43e42c / 0x43e4b6: a '!' name means the register is inverted.
void BangRegWrite(int itemOff, int valueIfBang, int valueOtherwise, const char* err) {
    const short h = g_app.Item(itemOff);
    if (h == 0) return;
    std::string name = AppRegName(static_cast<WORD>(h));
    int r;
    if (!name.empty() && name[0] == '!') r = WriteReg(h, valueIfBang, 1);
    else r = WriteReg(h, valueOtherwise, 1);
    if (r == 0) AppMessageBox(err);
}
} // namespace

// Original: 0x43e318 MonitorKeyOnOffA
void MonitorKeyOnOffA() { BangRegWrite(CHS_ITEM_KEY_ON_OFF, 0, 1, " ECS Error(KEY ON/OFF) "); }
// Original: 0x43e3a2 MonitorKeyOnOffB
void MonitorKeyOnOffB() { BangRegWrite(CHS_ITEM_KEY_ON_OFF, 1, 0, " ECS Error(KEY ON/OFF) "); }
// Original: 0x43e42c MonitorUmtOnOffA
void MonitorUmtOnOffA() { BangRegWrite(CHS_ITEM_UMT_ON_OFF, 0, 1, " ECS Error(UMT ON/OFF) "); }
// Original: 0x43e4b6 MonitorUmtOnOffB
void MonitorUmtOnOffB() { BangRegWrite(CHS_ITEM_UMT_ON_OFF, 1, 0, " ECS Error(UMT ON/OFF) "); }

namespace {
void RunStdSequence(const StdSeqEntry* seq) {
    // DEVIATION: stops after the 10 entries of the table (the original reads on into the next table if
    // all 10 are nonzero; no shipped .std fills all 10).
    for (int i = 0; i < 10 && seq[i].reg != 0; ++i) {
        std::string name = AppRegName(static_cast<WORD>(seq[i].reg));
        if (name == kTimer) {
            SleepTimer(seq[i].value);
        } else {
            int r = WriteReg(seq[i].reg, seq[i].value, 1);
            if (r == ECS_ERR_FORMAT) AppMessageBox(kMsgSyntax);
            if (r == ECS_ERR_COMM) {
                AppMessageBox(kMsgBusNG);
                return;
            }
        }
    }
}
} // namespace

// Original: 0x43e540 RunStdSequenceA
void RunStdSequenceA() {
    if (g_app.stdBlock) RunStdSequence(g_app.stdBlock->seqA);
}

// Original: 0x43e69b RunStdSequenceB
void RunStdSequenceB() {
    if (g_app.stdBlock) RunStdSequence(g_app.stdBlock->seqB);
}

// Original: 0x43e7f9 ReloadCurrentModel
void ReloadCurrentModel() {
    if (g_app.pDoc) g_app.pDoc->LoadModel(g_app.pDoc->m_mdlFile);
}

// Original: 0x43e828 SaveLastModelToRegistry
void SaveLastModelToRegistry() {
    if (g_app.pDoc) g_app.pDoc->m_mdlFile = g_app.strMdlFile;
    if (!g_app.settings) return;
    g_app.settings->WriteString("WINDAS", "PREV_KV", g_app.strModelName);
    g_app.settings->WriteString("WINDAS", "PREV_file", g_app.strMdlFile);
}

// Original: 0x43e88a LoadPrevModelFromRegistry
void LoadPrevModelFromRegistry() {
    if (g_app.settings) {
        // GetProfileString(..., NULL): "" when the value is missing.
        g_app.strModelName = g_app.settings->GetString("WINDAS", "PREV_KV", "");
        g_app.strMdlFile = g_app.settings->GetString("WINDAS", "PREV_file", "");
    }
    if (g_app.pDoc) g_app.pDoc->m_mdlFile = g_app.strMdlFile;
}

// Original: 0x420190 CModel::SelectTiming
int ModelSelectTiming(CMdlData& mdl, short timingNo) {
    MdlBlock* b = mdl.GetData();
    // DEVIATION: the original leaves the stack record uninitialised when timingNo is in none of the
    // ranges (0, 100, 200, > 201); we use zeros.
    MdlTiming t{};
    // DEVIATION: indexes are not range-checked in the original (PRE 1..99 / ADJ 101..199 read past the
    // 30 / 20 records); out-of-range records read as zeros here.
    auto pick = [&](const MdlTiming* arr, int cap, int idx) {
        if (idx >= 0 && idx < cap) t = arr[idx];
    };
    if (timingNo > 0 && timingNo < 100) pick(b->pre, 30, timingNo - 1);
    if (timingNo > 100 && timingNo < 200) pick(b->adj, 20, timingNo - 101);
    if (timingNo == 0xc9) {
        pick(b->pre, 30, b->defaultPre - 1);
        timingNo = b->defaultPre;
    }

    SgModelTiming cur;
    static_assert(sizeof(SgModelTiming) <= sizeof(b->curTiming), "curTiming holds an SgModelTiming");
    std::memcpy(&cur, b->curTiming, sizeof cur);   // the sync words keep their old values (see below)

    // Microseconds per pixel: (1000 / fH[kHz]) / Htotal. The original keeps it in a DOUBLE local
    // (fstp qword [ebp-0x58] at 0x420253) and multiplies each H count by that double before storing the
    // float (fild h; fmul qword [ebp-0x58]; fstp dword). An earlier rebuild rounded it to float first and
    // multiplied in float, which changes the last bit of the H times (fp_audit, docs/fp_audit.md).
    const double usPerPixel = (1000.0 / t.fhKHz) / static_cast<double>(t.h[0]);
    cur.modeNo = timingNo;
    std::memset(cur.signalName, 0, sizeof cur.signalName);
    std::memcpy(cur.signalName, t.name, sizeof t.name - 1);   // strcpy of the 16-byte name
    // ORIGINAL BUG (potential): strcpy of a 16-character name with no NUL runs into the next field; the
    // shipped .mdl names are shorter. We copy at most 15 characters.
    std::snprintf(cur.resolution, sizeof cur.resolution, "%4d x %-4d", (int)t.h[5], (int)t.v[5]);
    cur.f[0] = t.dotClockMHz;
    cur.f[1] = static_cast<float>(t.fhKHz * 1000.0);
    for (int k = 0; k < 6; ++k) cur.f[2 + k] = static_cast<float>(static_cast<double>(t.h[k]) * usPerPixel);
    cur.f[8] = t.fvHz;
    for (int k = 0; k < 6; ++k) cur.v[k] = t.v[k];
    cur.v[9] = static_cast<signed char>(t.flag39);
    cur.v[10] = static_cast<signed char>(t.flag3a);
    cur.v[11] = static_cast<signed char>(t.flag3b);
    // Sync type: 0 = separate (v[7]), 2 = composite (v[8]), 3 = sync on green (v[6]). Any other value
    // leaves the three words as they were.
    if (t.syncType == 0) { cur.v[6] = 0; cur.v[7] = 1; cur.v[8] = 0; }
    if (t.syncType == 2) { cur.v[6] = 0; cur.v[7] = 0; cur.v[8] = 1; }
    if (t.syncType == 3) { cur.v[6] = 1; cur.v[7] = 0; cur.v[8] = 0; }
    std::memcpy(b->curTiming, &cur, sizeof cur);
    return 1;
}

namespace {
const char kCanNotUse[] = "Can not use";

// mdl SPECIAL selector word for MdlEnter/ExitSgMode: spA[0][1] (mdl+0x8182) or spA[0][2] (+0x8184).
// DEVIATION: the original leaves it uninitialised for which other than 0/1; we return -1 (do nothing).
short SgModeSelector(const MdlBlock* b, short which) {
    if (which == 0) return b->spA[0][1];
    if (which == 1) return b->spA[0][2];
    return -1;
}

void WriteSgModeList(const short* row, const char* msgNG, const char* msgConn) {
    // row = 5 handles then 5 values (mdl+0x8234 / +0x8298 + which*0x14)
    if (row[0] == 0) return;
    for (int c = 0; c < 5 && row[c] != 0; ++c) {
        int r = WriteReg(row[c], row[5 + c], 1);
        if (r == ECS_ERR_FORMAT) AppMessageBox(msgNG);
        if (r == ECS_ERR_COMM) AppMessageBox(msgConn);
    }
}
} // namespace

// Original: 0x43f69b FUN_0043f69b
void MdlEnterSgMode(short which) {
    MdlBlock* b = g_app.mdlBlock;
    if (!b || which < 0 || which > 4) return;   // DEVIATION: guard (the original indexes freely)
    const short sel = SgModeSelector(b, which);
    if (sel == 0) {
        WriteSgModeList(b->spB[which], kMsgSyntaxNG, kMsgCantConnect);
    } else if (sel == 7) {
        // PRE timing 7 (mdl+0x1f8) is renamed while the SG mode is active.
        std::memset(g_app.savedTimingName, 0, sizeof g_app.savedTimingName);
        std::memcpy(g_app.savedTimingName, b->pre[6].name, sizeof b->pre[6].name);
        std::memset(b->pre[6].name, 0, sizeof b->pre[6].name);
        std::memcpy(b->pre[6].name, kCanNotUse, sizeof kCanNotUse);
    }
}

// Original: 0x43f820 FUN_0043f820
void MdlExitSgMode(short which) {
    MdlBlock* b = g_app.mdlBlock;
    if (!b || which < 0 || which > 4) return;   // DEVIATION: guard
    const short sel = SgModeSelector(b, which);
    if (sel == 0) {
        WriteSgModeList(b->spC[which], kMsgSyntaxNG, kMsgCantConnect);
    } else if (sel == 7) {
        std::memset(b->pre[6].name, 0, sizeof b->pre[6].name);
        std::memcpy(b->pre[6].name, g_app.savedTimingName, sizeof b->pre[6].name - 1);
    }
}

// Original: 0x43f670 CSgModeGuard::CSgModeGuard
CSgModeGuard::CSgModeGuard() {}
// Original: 0x43f687 CSgModeGuard::~CSgModeGuard
// Original: 0x43f9c0 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CSgModeGuard; if (flags & 1) operator delete)
CSgModeGuard::~CSgModeGuard() {}
// Original: 0x43f983 _StaticCtor_15Objects (proposed CSgModeGuard::EmptyLoop15)
void CSgModeGuard::EmptyLoop15(int unused) {
    (void)unused;
    for (short i = 0; i < 15; i = (short)(i + 1)) {
        // empty in the original (only the counter is kept, at ebp-4)
    }
}

// Original: 0x40b616 FUN_0040b616
short GetMpuDataForCurrentStdEntry() {
    const StdBlock* s = g_app.stdBlock;
    const MdlBlock* m = g_app.mdlBlock;
    if (!s || !m) return 0;
    const unsigned short h = static_cast<unsigned short>(g_app.Item(CHS_ITEM_NEXT_U_MODE));   // chs+0x138
    short page = -1;
    for (short i = 0; i < s->count && i < 30; ++i) {
        if (s->blocks[i].rows != 0) continue;
        ++page;
        if ((h >> 8) == s->blocks[i].block) break;
    }
    // DEVIATION: the original indexes MPU_DATA with page -1 (no rows==0 block) or past the 20 pages.
    if (page < 0 || page >= 20) return 0;
    return m->mpuData[page][h & 0xff];
}

// Original: 0x40b074 DownloadPresetTimings
int DownloadPresetTimings(IDownloadTimingView& view) {
    CEcsMonitor* ecs = g_app.pEcs;
    const MdlBlock* m = g_app.mdlBlock;
    const ChsBlock* chs = g_app.chsBlock;
    if (!ecs || !m || !chs) return 0;   // (the original has no checks; the dialog needs a loaded model)

    int pos = 0;
    view.SetProgress(pos);
    view.ShowControl(IDC_DLT_LIST, false);
    view.ShowControl(IDC_DLT_PROGRESS, true);

    const short eraseUmt = g_app.Item(CHS_ITEM_ERASE_UMT);
    WriteReg(eraseUmt, 0, 1);
    view.AddLog(Fmt("E_umt?:%-15s", AppRegName(eraseUmt).c_str()));

    for (int i = 0; i < m->nPre; ++i) {
        pos += 5;
        view.SetProgress(pos);
        view.AddLog(Fmt("Mode = %-5d", i));
        // DEVIATION: the original reads past the 30 PRE records if nPre > 30 (no shipped file has that).
        const MdlTiming& t = m->pre[i < 30 ? i : 29];
        short vals[5];
        vals[0] = static_cast<signed char>(t.syncType);   // movsx
        vals[1] = static_cast<signed char>(t.flag39);
        vals[2] = static_cast<signed char>(t.flag3a);
        // fH in units of 100 Hz and fV in units of 0.01 Hz, rounded by +0.0005 then truncated (_ftol).
        vals[3] = static_cast<short>(static_cast<int>((t.fhKHz + 0.0005) * 10.0));
        vals[4] = static_cast<short>(static_cast<int>((t.fvHz + 0.0005) * 100.0));
        SetPresetArgB(i);
        for (int k = 0; k < 5; ++k) {
            const short reg = chs->timing.presetRegs[k];
            // flags 0: staged only; the five fields of one preset go out as one block write, sent by the
            // next access to a different block (the next preset, or N_FACT_PRE below).
            WriteReg(reg, vals[k], 0);
            view.AddLog(Fmt("%-15s:%-5d :%4xH", AppRegName(reg).c_str(), (int)vals[k], (int)vals[k]));
        }
    }

    view.SetProgress(0x5a);
    view.AddLog("");   // 0x45f910 (empty string)

    const short nFactPre = g_app.Item(CHS_ITEM_N_FACT_PRE);
    WriteReg(nFactPre, m->nPre, 1);
    view.AddLog(Fmt("N_Fact?:%-15s:%-5d", AppRegName(nFactPre).c_str(), (int)m->nPre));

    if (EcsGetType() == 2) {
        WriteReg(g_app.Item(CHS_ITEM_RESTORE), 0, 1);
        // ORIGINAL BUG (log text only): the line names the Service Save register (item 0x14), not Restore.
        view.AddLog(Fmt("Restore?:%-15s", AppRegName(g_app.Item(CHS_ITEM_SERVICE_SAVE)).c_str()));
    }

    const short nextUMode = g_app.Item(CHS_ITEM_NEXT_U_MODE);
    WriteReg(nextUMode, m->nPre, 1);
    // ORIGINAL BUG (log text only): the number printed is an uninitialised stack word ([ebp-0x20]),
    // not the value written. DEVIATION: we print 0.
    view.AddLog(Fmt("N_User ?:%-15s:%-5d", AppRegName(nextUMode).c_str(), 0));

    const short serviceSave = g_app.Item(CHS_ITEM_SERVICE_SAVE);
    WriteReg(serviceSave, 0, 1);
    view.AddLog(Fmt("S_save ?:%-15s", AppRegName(serviceSave).c_str()));

    AppSleep(200);
    view.SetProgress(100);
    AppSleep(500);
    view.ShowControl(IDC_DLT_PROGRESS, false);
    view.ShowControl(IDC_DLT_GO, false);
    view.ShowControl(IDC_DLT_DISPLAY, g_app.bDebug != 0);
    return 1;
}

// Original: 0x40f344 CExpertDlg::OnTimingEdit (register part; the MSFlexGrid filling stays in the dialog)
int UploadPresetTimings() {
    CEcsMonitor* ecs = g_app.pEcs;
    const ChsBlock* chs = g_app.chsBlock;
    if (!ecs || !chs) return 0;
    ReadReg(g_app.Item(CHS_ITEM_NEXT_U_MODE), g_app.nUserModes, 1);
    if (g_app.nUserModes < 1) g_app.nUserModes = 0;
    if (g_app.nUserModes > 0x1e) g_app.nUserModes = 0x1e;
    for (int i = 0; i < g_app.nUserModes; ++i) {
        SetPresetArgB(i);
        for (int k = 0; k < 5; ++k)
            ReadReg(chs->timing.presetRegs[k], g_app.presetValues[k][i], 1);
    }
    return g_app.nUserModes;
}

std::string PresetCellText(int k, int v) {
    std::string s = Fmt("%5d", v);
    if (k == 0) {
        if (v == 0) s = "EXT";
        if (v == 2) s = "COMP";
        if (v == 3) s = "SonG";
    }
    if (k == 1 || k == 2) s = (v == 0) ? "  +" : "  -";
    return s;
}

int ReadEtiRaw() {
    int upper = 0, lower = 0;
    if (EcsGetType() == 2) {
        ReadReg(g_app.Item(CHS_ITEM_ETI_UPPER), upper, 1);
        ReadReg(g_app.Item(CHS_ITEM_ETI_LOWER), lower, 1);
        return static_cast<int>((static_cast<unsigned>(upper) << 16) | static_cast<unsigned>(lower));
    }
    CGlobals g;
    MonitorEnterService();
    ReadReg(g_app.Item(CHS_ITEM_ETI_UPPER), upper, 1);
    ReadReg(g_app.Item(CHS_ITEM_ETI_LOWER), lower, 1);
    MonitorExitService();
    return static_cast<int>((static_cast<unsigned>(upper) << 8) | static_cast<unsigned>(lower));
}

} // namespace windas
