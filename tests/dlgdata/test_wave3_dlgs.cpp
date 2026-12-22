// Wave 3: Failure / Maintenance / Password / Eti, MPU write (MpuWriteDefaults), Viewer, Model select (real
// mdlsel.ins) and the rest of the Expert dialog. Register traffic goes through FakeBus over the real tables.
#include "fakes.h"
#include "dlgdata/data_dlgs.h"
#include "dlgdata/maint_dlgs.h"
#include "dlgdata/model_sel_dlg.h"
#include "dlgdata/mpu_viewer_dlgs.h"
#include "dlgdata/service_dlgs.h"
#include <algorithm>
#include <cstring>

using namespace windas;
using namespace dlgtest;

namespace {

template <class Iface>
class LogViewT : public FakeViewT<Iface> {
public:
    std::vector<std::string> listCalls;
    void LogAdd(int id, const std::string& s) override
    {
        this->log.push_back(s);
        listCalls.push_back("Add " + std::to_string(id) + " " + s);
    }
    void LogReset(int id) override
    {
        this->log.clear();
        listCalls.push_back("Reset " + std::to_string(id));
    }
};

class FailureView : public LogViewT<IFailureView> {
public:
    void BeginWaitCursor() override { calls.push_back("Wait+"); }
    void EndWaitCursor() override { calls.push_back("Wait-"); }
};

class MaintView : public FakeViewT<IMaintenanceView> {
public:
    void BeginWaitCursor() override { calls.push_back("Wait+"); }
    void EndWaitCursor() override { calls.push_back("Wait-"); }
    void FlushKeyMessages() override { calls.push_back("Flush"); }
};

class MpuView : public LogViewT<IMpuView> {
public:
    std::vector<int> progress;
    void SetProgressRange(int id, int lo, int hi) override
    {
        calls.push_back(StrFormat("Range %d %d %d", id, lo, hi));
    }
    void SetProgressPos(int, int p) override { progress.push_back(p); }
};

class ViewerView : public LogViewT<IViewerView> {
public:
    int curSel = 0;
    FileDialogResult RunFileDialog(const FileDialogRequest& r) override { lastFileReq = r; return fileResult; }
    int ListGetCurSel(int) override { return curSel; }
};

struct FakeSg : IServiceSgOps {
    short type = 0;
    std::vector<std::string> calls;
    short GetSgType() override { return type; }
    void ModelSelectTiming(short n) override { calls.push_back(StrFormat("Select %d", n)); }
    void SgLoadTimingFromModel() override { calls.push_back("LoadTiming"); }
    void SgSetTimingModeNo(int m) override { calls.push_back(StrFormat("ModeNo %d", m)); }
    void SgOutput() override { calls.push_back("Output"); }
    void RunManualSgDlg() override { calls.push_back("ManualSg"); }
};

std::string OpStr(const RegOp& o) { return StrFormat("%c %04x %d f%d", o.kind, o.handle, o.value, o.flags); }

std::vector<std::string> OpStrs(const std::vector<RegOp>& ops)
{
    std::vector<std::string> v;
    for (const RegOp& o : ops) v.push_back(OpStr(o));
    return v;
}

WORD Item(Chassis& c, int byteOff) { return (WORD)c.chs.GetData()->items[byteOff / 2]; }

// ============================================================================================
// CFailureDlg
// ============================================================================================
TEST(failure_read_and_clear_sequences_cr1)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    CHECK(c.ok);
    const ChsFailure* f = c.chs.GetData()->failure;
    std::vector<WORD> regs;
    for (int i = 0; i < 5 && f[i].reg != 0; ++i) regs.push_back((WORD)f[i].reg);
    CHECK(!regs.empty());
    if (regs.empty()) return;
    // Bit 0 of the first register set: its first bit name reads "Error".
    c.bus->mem[FakeBus::Key(regs[0], c.bus->RowOf(regs[0]))] = 1;
    FailureView v;
    FakeSg sg;
    CFailureDlg dlg(c.g, v, sg);
    dlg.OnInitDialog();
    CHECK(sg.calls.empty());   // SG type not MANUAL
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService"}));
    std::vector<std::string> expectOps;
    for (WORD r : regs) expectOps.push_back(StrFormat("R %04x %d f1", r, r == regs[0] ? 1 : 0));
    CHECK(OpStrs(c.bus->ops) == expectOps);
    // Log: per register "== name ==" + one line per named bit.
    std::vector<std::string> expLog;
    for (std::size_t i = 0; i < regs.size(); ++i) {
        expLog.push_back(StrFormat("== %-6s ==", c.bus->GetRegName(regs[i])));
        for (int k = 0; k < 8; ++k) {
            if (!f[i].bitNames[k][0]) continue;
            std::string n(f[i].bitNames[k], strnlen(f[i].bitNames[k], 16));
            bool err = i == 0 && k == 0;
            expLog.push_back(StrFormat(err ? "%-15s  : Error " : "%-15s  : Normal", n.c_str()));
        }
    }
    CHECK(v.log == expLog);
    CHECK_STR(v.listCalls.front(), "Reset 1035");
    // Refresh: clear (W 0 each), power cycle, read again.
    c.bus->ops.clear();
    c.monitor.calls.clear();
    c.sleeps.clear();
    v.calls.clear();
    dlg.OnRefresh();
    std::vector<std::string> expRefresh;
    for (WORD r : regs) expRefresh.push_back(StrFormat("W %04x 0 f1", r));
    for (WORD r : regs) expRefresh.push_back(StrFormat("R %04x 0 f1", r));
    CHECK(OpStrs(c.bus->ops) == expRefresh);
    CHECK(c.monitor.calls == std::vector<std::string>({"PowerOff", "PowerOn"}));
    CHECK(c.sleeps == std::vector<int>({1000, 2000}));
    CHECK(v.calls == std::vector<std::string>({"Wait+", "Wait-"}));
    CHECK_STR(v.log.back(), "=== Refresh done ===");
    // Esc leaves through OnOK: ExitService + EndDialog.
    c.monitor.calls.clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_ESCAPE), 1);
    CHECK(c.monitor.calls == std::vector<std::string>({"ExitService"}));
    CHECK_EQ(v.endResult, kIDOK);
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN), 0);
    // Colours / map.
    CHECK_EQ(dlg.OnCtlColor(kCTLCOLOR_EDIT).brushColor, CFailureDlg::kBrushEdit);
    CHECK(dlg.OnCtlColor(kCTLCOLOR_LISTBOX).setTextColor);
    CHECK_EQ(CFailureDlg::GetMessageMap()->entries[1].id, (unsigned)CFailureDlg::IDC_REFRESH);
}

TEST(failure_manual_sg_and_link_failed)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    CMdlData mdl;
    CHECK(mdl.Load(DataPath("3549.mdl")) != 0);
    c.g.mdl = &mdl;
    c.g.bEcsLinkFailed = 1;
    c.g.stateFlag46058e = 1;
    FailureView v;
    FakeSg sg;
    sg.type = 8;
    CFailureDlg dlg(c.g, v, sg);
    dlg.OnInitDialog();
    CHECK(sg.calls == std::vector<std::string>({StrFormat("Select %d", mdl.GetData()->defaultPre), "LoadTiming",
                                                "ModeNo 201", "Output", "ManualSg"}));
    CHECK(c.monitor.calls.empty());   // flag set: no Enter/Exit service
    CHECK(c.bus->ops.empty());
    CHECK_EQ(v.endResult, kIDOK);
}

// ============================================================================================
// CMaintenanceDlg
// ============================================================================================
TEST(maintenance_init_aging_power_g1)
{
    if (!HaveOriginal()) return;
    Chassis c("G1.std", "G1.chs", "G1.bus");
    CHECK(c.ok);
    WORD mon = Item(c, 0x50), fid = Item(c, 0x52), pwr = Item(c, 0x64), aging = Item(c, 0x6c),
         deg = Item(c, 0x6a);
    auto set = [&](WORD h, int v) { c.bus->mem[FakeBus::Key(h, c.bus->RowOf(h))] = v; };
    set(mon, 0x1234);
    if (fid) {
        set(fid, ('A' << 8) | 'B');
        set((WORD)(fid + 1), ('C' << 8) | 'D');
        set((WORD)(fid + 2), (1 << 8) | 2);
        set((WORD)(fid + 3), (3 << 8) | 'E');
    }
    MaintGlobals mg;
    MaintView v;
    FakeSg sg;
    CMaintenanceDlg dlg(c.g, mg, v, sg);
    dlg.OnInitDialog();
    std::vector<std::string> exp;
    exp.push_back(StrFormat("R %04x %d f1", mon, 0x1234));
    if (fid) {
        exp.push_back(StrFormat("R %04x %d f1", fid, ('A' << 8) | 'B'));
        exp.push_back(StrFormat("R %04x %d f1", fid + 1, ('C' << 8) | 'D'));
        exp.push_back(StrFormat("R %04x %d f1", fid + 2, 0x102));
        exp.push_back(StrFormat("R %04x %d f1", fid + 3, 0x300 | 'E'));
    }
    if (pwr) exp.push_back(StrFormat("R %04x 0 f1", pwr));
    if (aging) exp.push_back(StrFormat("R %04x 0 f1", aging));
    CHECK(OpStrs(c.bus->ops) == exp);
    CHECK_STR(v.texts[CMaintenanceDlg::IDC_MONITOR_ID], "Monitor ID : 1234");
    if (fid) CHECK_STR(v.texts[CMaintenanceDlg::IDC_FACTORY_ID], "Factory ID : ABCDE123");
    else CHECK_EQ(v.shown[CMaintenanceDlg::IDC_FACTORY_ID], kSW_HIDE);
    const ChsBlock* chs = c.chs.GetData();
    if (pwr) CHECK_STR(v.texts[CMaintenanceDlg::IDC_POWER], "POWER ON");
    CHECK_EQ(v.shown[CMaintenanceDlg::IDC_DEGAUSS], chs->maintFlags[0] ? kSW_SHOW : kSW_HIDE);
    CHECK_EQ(v.shown[CMaintenanceDlg::IDC_1106], kSW_SHOW);
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService"}));
    if (!aging) return;
    CHECK_STR(v.texts[CMaintenanceDlg::IDC_AGING], "Aging ON");
    // Aging on: write 1, wait 200, read back (ok first try), 3 s.
    c.bus->ops.clear();
    c.sleeps.clear();
    dlg.OnAging();
    CHECK(OpStrs(c.bus->ops) == std::vector<std::string>({StrFormat("W %04x 1 f1", aging), StrFormat("R %04x 1 f1", aging)}));
    CHECK(c.sleeps == std::vector<int>({1000, 200, 3000}));
    CHECK_EQ(mg.agingState, 1u);
    CHECK_STR(v.texts[CMaintenanceDlg::IDC_AGING], "Aging OFF");
    // Read-back failing: three tries, no state change.
    c.bus->ops.clear();
    c.bus->failReadAnyRow[aging] = 0;
    dlg.OnAging();
    CHECK_EQ(c.bus->ops.size(), 6u);
    CHECK_EQ(mg.agingState, 1u);
    c.bus->failReadAnyRow.clear();
    // OnOK with aging on switches it off, then leaves service mode.
    c.bus->ops.clear();
    c.monitor.calls.clear();
    dlg.OnOK();
    CHECK(OpStrs(c.bus->ops) == std::vector<std::string>({StrFormat("W %04x 0 f1", aging), StrFormat("R %04x 0 f1", aging)}));
    CHECK(c.monitor.calls == std::vector<std::string>({"ExitService"}));
    CHECK_EQ(mg.agingState, 0u);
    CHECK_EQ(v.endResult, kIDOK);
    // Degauss and power.
    c.bus->ops.clear();
    dlg.OnDegauss();
    CHECK(OpStrs(c.bus->ops) == std::vector<std::string>({StrFormat("W %04x 1 f1", deg)}));
    c.monitor.calls.clear();
    c.sleeps.clear();
    v.calls.clear();
    mg.powerState = 0;
    dlg.OnPower();
    CHECK(c.monitor.calls == std::vector<std::string>({"PowerOn"}));
    CHECK(c.sleeps == std::vector<int>({1000, 1000}));
    CHECK_EQ(mg.powerState, 1u);
    CHECK_STR(v.texts[CMaintenanceDlg::IDC_POWER], "POWER OFF");
    dlg.OnPower();
    CHECK_EQ(mg.powerState, 0u);
    CHECK_STR(c.monitor.calls.back(), "PowerOff");
    CHECK(std::find(v.calls.begin(), v.calls.end(), "Flush") != v.calls.end());
}

TEST(maintenance_link_failed_closes)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    c.g.bEcsLinkFailed = 1;
    MaintGlobals mg;
    MaintView v;
    FakeSg sg;
    CMaintenanceDlg dlg(c.g, mg, v, sg);
    dlg.OnInitDialog();
    CHECK(c.bus->ops.empty());
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService"}));
    CHECK_EQ(v.endResult, kIDOK);
}

// ============================================================================================
// CPasswordDlg / CEtiDlg
// ============================================================================================
class PwView : public FakeViewT<IPasswordView> {
public:
    std::string text;
    std::string GetControlText(int) override { return text; }
};

TEST(password_and_eti)
{
    PwView v;
    CPasswordDlg p(v);
    v.text = "get_eti";
    p.OnOK();
    CHECK_EQ(p.ok(), 0);
    v.text = "GET_ETI";
    p.OnOK();
    CHECK_EQ(p.ok(), 1);
    CHECK_EQ(v.endResult, kIDOK);
    p.OnCancel();
    CHECK_EQ(p.ok(), 0);
    CHECK_EQ(v.endResult, kIDCANCEL);
    CHECK(CPasswordDlg::DdxControls() == std::vector<int>({1108}));
    FakeViewT<IDlgView> ev;
    CEtiDlg e(ev);
    e.hours = 1234.56f;
    e.OnInitDialog();
    CHECK_STR(ev.texts[CEtiDlg::IDC_HOURS], "1234.6    ");
}

// ============================================================================================
// CMpuDlg: MpuWriteDefaults
// ============================================================================================
// The expected register traffic, computed from the std and mdl tables independently of the dialog.
struct ExpOp {
    char kind;
    WORD h;
    int value;
    int flags;
    int row;   // -2: don't care
};

std::vector<ExpOp> ExpectedMpuWrite(Chassis& c, const CMdlData& mdl)
{
    std::vector<ExpOp> e;
    const StdBlock* sd = c.std.GetData();
    const MdlBlock* md = mdl.GetData();
    e.push_back({'W', Item(c, CHS_ITEM_ERASE_UMT), 0, 1, -2});
    int page = 0, mode = 0, last = 0;
    std::map<WORD, int> written;   // last value written per handle (the fake bus stores writes)
    auto W = [&](WORD h, int v, int flags, int row) { e.push_back({'W', h, v, flags, row}); written[h] = v; };
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        e.push_back({'R', (WORD)blk.preReg, 0, 1, -2});
        auto it = written.find((WORD)blk.preReg);
        last = it == written.end() ? 0 : it->second;
        const int limit = last == 0 ? 0xff : last;   // the pre register limits the rows
        if (blk.rows == 0) {
            for (int k = 0; k < blk.n; ++k) {
                WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
                if (blk.flag[k] == -1) { last = 0; continue; }
                if (blk.flag[k] == -99) { last = 1; continue; }
                last = md->mpuData[page][k];
                W(h, last, 0, -2);
            }
            ++page;
        } else {
            for (int r = 0; r < blk.rows && r < limit; ++r)
                for (int k = 0; k < blk.n; ++k) {
                    WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
                    if (blk.flag[k] == -1) { last = 0; continue; }
                    int idx = r * 30 + k;
                    last = idx < 900 ? md->mpuMode[mode].grid[idx / 30][idx % 30] : 0;
                    W(h, last, 0, r);
                }
            ++mode;
        }
        if (blk.postReg) W((WORD)blk.postReg, 0, 1, -2);
    }
    e.push_back({'W', 1, last, 1, -2});
    return e;
}

void CheckMpuWrite(const char* stdf, const char* chsf, const char* busf, const char* mdlf)
{
    Chassis c(stdf, chsf, busf);
    CMdlData mdl;
    CHECK(c.ok);
    CHECK(mdl.Load(DataPath(mdlf)) != 0);
    c.g.mdl = &mdl;
    MpuView v;
    CMpuDlg dlg(c.g, v);
    dlg.OnInitDialog();
    CHECK_EQ(c.g.blockCount, c.std.GetData()->count);
    CHECK(v.log == std::vector<std::string>({" === Mpu Data List ==="}));
    c.bus->ops.clear();
    c.monitor.calls.clear();
    c.sleeps.clear();
    CHECK_EQ(dlg.MpuWriteDefaults(), 1);
    std::vector<ExpOp> exp = ExpectedMpuWrite(c, mdl);
    CHECK_EQ(c.bus->ops.size(), exp.size());
    std::size_t n = std::min(exp.size(), c.bus->ops.size());
    int bad = 0;
    for (std::size_t i = 0; i < n && bad < 5; ++i) {
        const RegOp& o = c.bus->ops[i];
        const ExpOp& x = exp[i];
        bool ok = o.kind == x.kind && o.handle == x.h && o.flags == x.flags && (x.row == -2 || o.row == x.row) &&
                  (x.kind == 'R' || o.value == x.value);
        if (!ok) {
            ++bad;
            std::printf("  op %u: got %s row %d, expected %c %04x %d f%d row %d\n", (unsigned)i, OpStr(o).c_str(),
                        o.row, x.kind, x.h, x.value, x.flags, x.row);
        }
    }
    CHECK_EQ(bad, 0);
    // Std sequences around the writes; one 2 s wait per post register; final 100 + 100 ms.
    CHECK(c.monitor.calls == std::vector<std::string>({"SeqA", "SeqB"}));
    int posts = 0;
    for (int b = 0; b < c.std.GetData()->count; ++b) posts += c.std.GetData()->blocks[b].postReg != 0;
    CHECK_EQ((int)std::count(c.sleeps.begin(), c.sleeps.end(), 2000), posts);
    CHECK_EQ(v.progress.back(), 100);
    CHECK_EQ(v.shown[CMpuDlg::IDC_GO], kSW_HIDE);
    CHECK_EQ(v.shown[CMpuDlg::IDC_DISPLAY], kSW_HIDE);   // not debug
    CHECK_STR(v.log[1], StrFormat("LABEL = %-15s", FieldString(c.std.GetData()->blocks[0].name, 20).c_str()));
}

TEST(mpu_write_defaults_cr1_exact_sequence) { if (HaveOriginal()) CheckMpuWrite("CR1.std", "CR1.chs", "CR1.ec2", "3549.mdl"); }
TEST(mpu_write_defaults_g1_exact_sequence) { if (HaveOriginal()) CheckMpuWrite("G1.std", "G1.chs", "G1.bus", "9186.mdl"); }

TEST(mpu_comm_error_and_display_toggle)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    MpuView v;
    CMpuDlg dlg(c.g, v);
    dlg.OnInitDialog();
    // Make the first value write of block 0 fail with no answer.
    const StdMpuBlock& b0 = c.std.GetData()->blocks[0];
    int k = 0;
    while (k < b0.n && (b0.flag[k] == -1 || b0.flag[k] == -99)) ++k;
    WORD h = (WORD)((b0.block << 8) | b0.idx[k]);
    c.bus->failWrite[FakeBus::Key(h, b0.rows ? 0 : c.bus->RowOf(h))] = 0x20000001;
    CHECK_EQ(dlg.MpuWriteDefaults(), 0);
    CHECK(v.boxes == std::vector<std::string>({"Check RS232C line"}));
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService", "SeqA"}));
    dlg.OnDisplayData();
    CHECK_EQ(v.shown[CMpuDlg::IDC_LIST], kSW_SHOW);
    dlg.OnDisplayData();
    CHECK_EQ(v.shown[CMpuDlg::IDC_LIST], kSW_HIDE);
    dlg.OnOK();
    CHECK_STR(c.monitor.calls.back(), "ExitService");
}

TEST(mpu_sp3_sp4_blocks_m1_box)
{
    if (!HaveOriginal()) return;
    Chassis c("M1_Box.std", "M1_Box.chs", "M1_Box.ec2");
    CHECK(c.ok);
    MpuView v;
    CMpuDlg dlg(c.g, v);
    dlg.OnInitDialog();
    const StdBlock* sd = c.std.GetData();
    int b3 = -1;
    for (int b = 0; b < sd->count; ++b)
        if (std::strncmp(sd->blocks[b].name, "SP3", 3) == 0) { b3 = b; break; }
    CHECK(b3 >= 0);
    if (b3 < 0) return;
    const StdMpuBlock& blk = sd->blocks[b3];
    c.g.regCount = blk.n;
    WORD h0 = (WORD)((blk.block << 8) | blk.idx[0]);
    c.bus->mem[FakeBus::Key(h0, c.bus->RowOf(h0))] = 7;   // selector value to restore
    c.bus->ops.clear();
    dlg.MpuWriteBlock((short)b3, 0, 0);
    // Type 3: R h0; per row 1..rows: W h0=row, W regs 2..n-1 (flags 0), W 1, [post]; finally W h0 = 7.
    std::vector<std::string> ops = OpStrs(c.bus->ops);
    CHECK(!ops.empty());
    if (ops.empty()) return;
    CHECK_STR(ops.front(), StrFormat("R %04x 7 f1", h0));
    CHECK_STR(ops.back(), StrFormat("W %04x 7 f1", h0));
    int perRow = 1 + (blk.n - 2) + 1 + (blk.postReg ? 2 : 0);
    CHECK_EQ((int)ops.size(), 2 + blk.rows * perRow);
    if (blk.rows > 0) CHECK_STR(ops[1], StrFormat("W %04x 1 f1", h0));
}

// ============================================================================================
// CViewerDlg
// ============================================================================================
TEST(viewer_lists_saved_block_values)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    c.g.modelName = "CPD-G520";
    c.g.mdlFile = "3549.mdl";
    // Distinct values in the monitor, saved with CSaveDataDlg.
    const StdBlock* sd = c.std.GetData();
    int sel = -1;   // first single-page block
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        if (sel < 0 && blk.rows == 0) sel = b;
        for (int k = 0; k < blk.n; ++k) {
            WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
            for (int row = -1; row < 30; ++row) c.bus->mem[FakeBus::Key(h, row)] = 100 + k;   // any group row
        }
    }
    CHECK(sel >= 0);
    MemoryDlgFile file;
    c.g.dataFilePath = "C:/backup/cr1.dat";
    c.g.blockCount = sd->count;   // what the Save dialog's OnInitDialog sets
    c.g.groupCount = c.bus->GetGroupCount();
    {
        FakeDataViewT<ISaveDataView> sv;
        CSaveDataDlg save(c.g, sv, file);
        CHECK_EQ(save.SaveFromMonitor(), 1);
    }
        ViewerGlobals vg;
    ViewerView v;
    v.fileResult.result = kIDOK;
    v.fileResult.fileName = "cr1.dat";
    v.fileResult.pathName = "C:/backup/cr1.dat";
    c.settings.WriteString("WINDAS", "SAVE_PATH", "C:/backup");
    CViewerDlg dlg(c.g, vg, v, file);
    dlg.OnInitDialog();
    CHECK_STR(v.lastFileReq.initialDir, "C:/backup");
    CHECK_STR(v.lastFileReq.filter, "FILE(*.dat)|*.dat|ALL FILES|*.*||");
    CHECK_EQ((int)v.log.size(), 1 + sd->count);
    CHECK_STR(v.log[1], StrFormat("%2d:%-20s", 1, FieldString(sd->blocks[0].name, 20).c_str()));
    CHECK_STR(v.texts[CViewerDlg::IDC_FILENAME], "cr1.dat");
    v.curSel = sel + 1;
    dlg.OnDblclkList();
    const StdMpuBlock& blk = sd->blocks[sel];
    std::vector<std::string> exp = {" === Data List === ",
                                    StrFormat("LABEL = %-15s", FieldString(blk.name, 20).c_str())};
    for (int k = 0; k < blk.n; ++k) {
        WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
        const char* n = c.bus->GetRegName(h);
        if (blk.flag[k] == -1) exp.push_back(StrFormat("%3d:%-15s:SKIP", k + 1, n));
        else if (blk.flag[k] == -99) exp.push_back(StrFormat("%3d:%-15s:%-5d", k + 1, n, 1));
        else exp.push_back(StrFormat("%3d:%-15s:%-5d ", k + 1, n, 100 + k));
    }
    CHECK(v.log == exp);
    for (std::size_t i = 0; i < v.log.size() && i < exp.size(); ++i)
        if (v.log[i] != exp[i]) { std::printf("  line %u: \"%s\" vs \"%s\"\n", (unsigned)i, v.log[i].c_str(), exp[i].c_str()); break; }
    if (v.log.size() != exp.size()) std::printf("  %u lines vs %u\n", (unsigned)v.log.size(), (unsigned)exp.size());
    CHECK(v.boxes.empty());
    CHECK(!file.IsOpen());
    // Another model: asked once; No stops.
    c.g.modelName = "OTHER";
    v.answers = {kIDNO, kIDNO};
    CHECK_EQ(dlg.ViewFile(), 0);
    CHECK_EQ((int)v.boxes.size(), 1);
    file.Close();
    CHECK_EQ(dlg.ViewFile(), 0);   // asked again (Yes not given)
    file.Close();
    CHECK_EQ(dlg.ViewFile(), 1);   // default answer Yes
    CHECK_EQ(vg.modelAsked, 1);
    CHECK_EQ(dlg.ViewFile(), 1);
    CHECK_EQ((int)v.boxes.size(), 3);
}

TEST(viewer_cancelled_file_dialog)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    MemoryDlgFile file;
    ViewerGlobals vg;
    ViewerView v;
    CViewerDlg dlg(c.g, vg, v, file);
    dlg.OnInitDialog();
    CHECK_EQ(v.endResult, kIDCANCEL);
    CHECK_EQ((int)v.log.size(), 1);
}

// ============================================================================================
// CModelSelDlg with the real mdlsel.ins
// ============================================================================================
class ModelSelView : public FakeViewT<IModelSelView> {
public:
    int row = 0, col = 0, gridRow = 0, gridCol = 0, gridRowSel = 0, rows = 0, cols = 0;
    bool focus = true;
    std::map<std::pair<int, int>, std::string> cells;
    std::vector<std::string> grid;   // every grid call
    void GridSetCols(int n) override { cols = n; grid.push_back(StrFormat("Cols %d", n)); }
    void GridSetRows(int n) override { rows = n; grid.push_back(StrFormat("Rows %d", n)); }
    void GridSetColWidth(int c, int w) override { grid.push_back(StrFormat("ColWidth %d %d", c, w)); }
    void GridSetRowHeight(int r, int h) override { grid.push_back(StrFormat("RowHeight %d %d", r, h)); }
    void GridSetRow(int r) override { row = r; grid.push_back(StrFormat("Row %d", r)); }
    void GridSetCol(int c) override { col = c; grid.push_back(StrFormat("Col %d", c)); }
    void GridSetCellAlignment(int a) override { grid.push_back(StrFormat("Align %d", a)); }
    void GridSetText(const std::string& s) override { cells[{row, col}] = s; grid.push_back("Text " + s); }
    void GridSetRedraw(bool on) override { grid.push_back(on ? "Redraw 1" : "Redraw 0"); }
    int GridGetRow() override { return gridRow; }
    int GridGetCol() override { return gridCol; }
    int GridGetRowSel() override { return gridRowSel; }
    void GridSetFocus() override { grid.push_back("Focus"); }
    bool GridHasFocus() override { return focus; }
};

struct ModelSelOps : IModelSelOps {
    DlgGlobals* g = nullptr;
    std::vector<std::string> calls;
    void EcsSetType(short t) override { calls.push_back(StrFormat("EcsType %d", t)); }
    void SaveLastModelToRegistry() override { calls.push_back("SavePrev " + g->modelName + " " + g->mdlFile); }
    void ReloadCurrentModel() override { calls.push_back("Reload " + g->mdlFile); }
};

int FindRow(const ModelSelView& v, const std::string& name, int nRows)
{
    for (int r = 1; r <= nRows; ++r) {
        auto it = v.cells.find({r, 1});
        if (it != v.cells.end() && it->second == name) return r;
    }
    return -1;
}

TEST(model_sel_real_mdlsel_list_sort_and_select)
{
    if (!HaveOriginal()) return;
    DlgGlobals g;
    MemorySettings settings;
    g.settings = &settings;
    ModelDbContext db;
    db.exeDir = Root();
    db.keyEnv = NoServiceKeyEnv();
    ModelSelView v;
    ModelSelOps ops;
    ops.g = &g;
    CModelSelDlg dlg(g, v, ops, db);
    const int n = (int)dlg.Models().size();
    CHECK(n > 20);
    CHECK_EQ(dlg.OnInitDialog(), 0);
    CHECK_EQ(dlg.DisplayCount(), (short)n);
    // Grid setup calls in order.
    CHECK_STR(v.grid[0], "Cols 9");
    CHECK_STR(v.grid[1], StrFormat("Rows %d", n + 1));
    CHECK_STR(v.grid[2], "ColWidth 0 600");
    CHECK_STR(v.grid[10], "ColWidth 8 4650");
    CHECK_STR(v.cells[std::make_pair(0, 1)], "MODEL NAME");
    CHECK_STR(v.cells[std::make_pair(0, 8)], "DESCRIPTION");
    CHECK_STR(v.cells[std::make_pair(1, 0)], "1");
    CHECK_STR(v.grid.back(), "Focus");
    // Each data row shows its display table row.
    for (int i = 0; i < n; ++i) {
        const ModelDisplayRow& d = dlg.Display()[i];
        CHECK_STR(v.cells[std::make_pair(i + 1, 1)], std::string(d.name, strnlen(d.name, sizeof d.name)));
        CHECK_STR(v.cells[std::make_pair(i + 1, 3)], std::string(d.mdlFile, strnlen(d.mdlFile, sizeof d.mdlFile)));
    }
    // Every model in the file: name/mdl match the decoded records.
    CHECK_STR(dlg.Models()[0].Name(), std::string(dlg.Display()[0].name));
    // Header click on MODEL NAME (row 1, RowSel > 1): sorted ascending, records and order follow.
    v.gridRow = 1;
    v.gridCol = 1;
    v.gridRowSel = 2;
    dlg.OnClickGrid();
    for (int i = 0; i + 1 < n; ++i) CHECK(std::strcmp(dlg.Display()[i].name, dlg.Display()[i + 1].name) <= 0);
    for (int i = 0; i < n; ++i) CHECK_STR(dlg.Models()[i].Name(), std::string(dlg.Display()[i].name));
    std::vector<short> ord = dlg.Order();
    std::sort(ord.begin(), ord.end());
    for (int i = 0; i < n; ++i) CHECK_EQ(ord[i], (short)(i + 1));
    // Customer sort.
    v.gridCol = 5;
    dlg.OnClickGrid();
    for (int i = 0; i + 1 < n; ++i) CHECK(std::strcmp(dlg.Display()[i].customer, dlg.Display()[i + 1].customer) <= 0);
    // Double-click selects the row's model.
    struct Want { const char* name; const char* mdl; };
    const Want wants[] = {{"CPD-G520", "3549.mdl"}, {"P1130", "9328.mdl"}, {"P1110", "9186.mdl"}};
    for (const Want& w : wants) {
        int r = FindRow(v, w.name, n);
        CHECK(r > 0);
        if (r <= 0) { std::printf("  model %s not in the list\n", w.name); continue; }
        ops.calls.clear();
        v.gridRow = r;
        dlg.SelectModelRow();
        const ModelRecord& rec = dlg.Models()[r - 1];
        CHECK_STR(g.modelName, w.name);
        CHECK_STR(g.mdlFile, w.mdl);
        CHECK_STR(v.texts[CModelSelDlg::IDC_MODEL], w.name);
        CHECK(ops.calls == std::vector<std::string>({StrFormat("EcsType %d", rec.comType),
                                                     std::string("SavePrev ") + w.name + " " + w.mdl,
                                                     std::string("Reload ") + w.mdl}));
        CHECK_EQ(settings.GetInt("WINDAS", "ECS_TYPE", -1), (int)rec.comType);
        CHECK(v.endResult == -1);   // the dialog stays open
    }
    // Enter on the grid selects too; Esc cancels; other keys are eaten, arrows pass.
    ops.calls.clear();
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN), 1);
    CHECK_EQ(ops.calls.size(), 3u);
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_DOWN), 0);
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_HOME), 1);
    v.focus = false;
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN), 1);
    CHECK_EQ(v.endResult, kIDOK);
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_ESCAPE), 1);
    CHECK_EQ(v.endResult, kIDCANCEL);
    // Header row double-click does nothing.
    ops.calls.clear();
    v.gridRow = 0;
    dlg.SelectModelRow();
    CHECK(ops.calls.empty());
}

// ============================================================================================
// CExpertDlg: release list, key handlers, H/V, polarity, sync
// ============================================================================================
class ExpertView2 : public FakeViewT<IExpertView> {
public:
    int row = 0, col = 0, gridRow = 0, gridCol = 0;
    std::map<std::pair<int, int>, std::string> cells;
    std::vector<std::string> grid;
    void GridSetRow(int r) override { row = r; grid.push_back(StrFormat("Row %d", r)); }
    int GridGetRow() override { return gridRow; }
    void GridSetCol(int c) override { col = c; grid.push_back(StrFormat("Col %d", c)); }
    void GridSetText(const std::string& s) override { cells[{row, col}] = s; grid.push_back("Text " + s); }
    void GridSetRows(int n) override { grid.push_back(StrFormat("Rows %d", n)); }
    void GridSetColWidth(int c, int w) override { grid.push_back(StrFormat("ColWidth %d %d", c, w)); }
    void GridSetRowHeight(int r, int h) override { grid.push_back(StrFormat("RowHeight %d %d", r, h)); }
    void GridSetCellAlignment(int a) override { grid.push_back(StrFormat("Align %d", a)); }
    int GridGetCol() override { return gridCol; }
    std::string GridGetText() override { return cells[{gridRow, gridCol}]; }
    void GridSetRowSel(int r) override { grid.push_back(StrFormat("RowSel %d", r)); }
    void RunViewerDlg() override {}
    void RunDownloadTimingDlg() override {}
};

struct Rel2 : IReleaseInfo {
    std::string LastReleaseText() override { return "1.48"; }
    std::vector<ReleaseRecord> ReadRecords() override { return {{"1.47", "Ed", "2001/1/1"}, {"1.48", "Fr", "2002/2/2"}}; }
};

TEST(expert_release_list_grid_calls)
{
    DlgGlobals g;
    ExpertGlobals ex;
    ExpertView2 v;
    Rel2 rel;
    CExpertDlg dlg(g, ex, v, 1, &rel);
    dlg.OnReleaseVer();
    std::vector<std::string> exp = {"ColWidth 0 400", "ColWidth 1 1200", "ColWidth 2 1700", "ColWidth 3 1700",
                                    "ColWidth 4 0", "ColWidth 5 0", "ColWidth 6 0", "Row 0",
                                    "Col 1", "Align 4", "Text Version", "Col 2", "Align 4", "Text Editer",
                                    "Col 3", "Align 4", "Text Date", "Rows 3"};
    for (int r = 1; r <= 2; ++r) {
        const char* recs[2][3] = {{"1.47", "Ed", "2001/1/1"}, {"1.48", "Fr", "2002/2/2"}};
        exp.push_back(StrFormat("RowHeight %d 240", r));
        exp.push_back("Col 0");
        exp.push_back(StrFormat("Row %d", r));
        exp.push_back(StrFormat("Text %d", r));
        exp.push_back("Col 1");
        exp.push_back("Align 1");
        exp.push_back(std::string("Text ") + recs[r - 1][0]);
        exp.push_back("Col 2");
        exp.push_back(std::string("Text ") + recs[r - 1][1]);
        exp.push_back("Col 3");
        exp.push_back(std::string("Text ") + recs[r - 1][2]);
    }
    CHECK(v.grid == exp);
    CHECK_EQ(v.shown[CExpertDlg::IDC_GRID], kSW_SHOW);
}

TEST(expert_edit_handlers)
{
    DlgGlobals g;
    g.rowCount = 3;
    ExpertGlobals ex;
    ExpertView2 v;
    CExpertDlg dlg(g, ex, v, 1);
    dlg.OnHPlus();
    dlg.OnSync();
    CHECK(v.boxes == std::vector<std::string>({"Select Mode !", "Select Mode !"}));
    ex.selMode = 1;
    ex.table[3][1] = 10;
    v.row = 2;
    dlg.OnHPlus();
    dlg.OnHPlus();
    dlg.OnHMinus();
    CHECK_EQ(ex.table[3][1], 11);
    CHECK_STR(v.cells[std::make_pair(2, 4)], "   11");
    CHECK_STR(v.cells[std::make_pair(2, 6)], " mod");
    dlg.OnVMinus();
    CHECK_EQ(ex.table[4][1], -1);
    CHECK_STR(v.cells[std::make_pair(2, 5)], "   -1");
    dlg.OnVPlus();
    CHECK_EQ(ex.table[4][1], 0);
    dlg.OnHPolarity();
    CHECK_EQ(ex.table[1][1], 1);
    CHECK_STR(v.cells[std::make_pair(2, 2)], "  -");
    dlg.OnHPolarity();
    CHECK_EQ(ex.table[1][1], 0);
    CHECK_STR(v.cells[std::make_pair(2, 2)], "  +");
    ex.table[2][1] = 5;
    dlg.OnVPolarity();
    CHECK_EQ(ex.table[2][1], 0);
    // Sync cycles 0 -> 2 -> 3 -> 0, unknown values unchanged with "".
    v.grid.clear();
    dlg.OnSync();
    CHECK_EQ(ex.table[0][1], 2);
    CHECK(v.grid == std::vector<std::string>({"Col 1", "Text COMP", "Col 6", "Text  mod", "Col 0", "Row 1",
                                              "RowSel 3", "Row 2"}));
    dlg.OnSync();
    CHECK_EQ(ex.table[0][1], 3);
    dlg.OnSync();
    CHECK_EQ(ex.table[0][1], 0);
    ex.table[0][1] = 1;
    dlg.OnSync();
    CHECK_EQ(ex.table[0][1], 1);
    CHECK_STR(v.cells[std::make_pair(2, 1)], "");
    CHECK_EQ(ex.syncCount, 3);
    // Key handlers on H (col 4) row 2 = mode 1.
    v.gridRow = 2;
    v.gridCol = 4;
    v.row = 2;
    v.col = 4;
    v.cells[{2, 4}] = "1";
    short key = '2';
    dlg.OnKeyPressGrid(&key);
    CHECK_STR(v.cells[std::make_pair(2, 4)], "12");
    CHECK_EQ(ex.table[3][1], 12);
    CHECK_EQ(v.col, 4);   // back on the edited column
    CHECK_STR(v.cells[std::make_pair(2, 6)], " mod");
    key = kVK_BACK;
    dlg.OnKeyDownGrid(&key, 0);
    CHECK_STR(v.cells[std::make_pair(2, 4)], "1");
    CHECK_EQ(ex.keyCode, (short)kVK_BACK);
    key = 'z';   // outside '0'..'`': not appended, value re-parsed
    dlg.OnKeyPressGrid(&key);
    CHECK_STR(v.cells[std::make_pair(2, 4)], "1");
    CHECK_EQ(ex.table[3][1], 1);
    // Other columns are ignored.
    v.gridCol = 2;
    key = '5';
    v.grid.clear();
    dlg.OnKeyPressGrid(&key);
    CHECK(v.grid.empty());
}

} // namespace
