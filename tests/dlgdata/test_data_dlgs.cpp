// Save/Load (settings backup and restore) tests, through a fake register bus over the real CR1/G1 tables.
#include "fakes.h"
#include "dlgdata/data_dlgs.h"
#include <cstdlib>
#include <cstring>

using namespace windas;
using namespace dlgtest;

namespace {

using SaveView = FakeDataViewT<ISaveDataView>;
using LoadView = FakeDataViewT<ILoadDataView>;

// Expected register order for Save (reads) / Load (writes), computed from the std table independently
// of the dialog code: blocks in order; rows; registers k, skipping -1 always and -99 in single-page blocks.
struct Expected {
    std::vector<std::pair<WORD, int>> regs;   // (handle, row or -1)
    std::size_t fileSize = 48;
};

Expected ExpectedOrder(const CStdData& std)
{
    Expected e;
    const StdBlock* sd = std.GetData();
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        e.fileSize += 16;
        if (blk.rows == 0) {
            for (int k = 0; k < blk.n; ++k) {
                e.fileSize += 7;
                if (blk.flag[k] == -1 || blk.flag[k] == -99) continue;
                e.regs.push_back({(WORD)((blk.block << 8) | blk.idx[k]), -1});
            }
        } else {
            for (int r = 0; r < blk.rows; ++r) {
                e.fileSize += 16;
                for (int k = 0; k < blk.n; ++k) {
                    e.fileSize += 7;
                    if (blk.flag[k] == -1) continue;
                    e.regs.push_back({(WORD)((blk.block << 8) | blk.idx[k]), r});
                }
            }
        }
    }
    return e;
}

// Fill the fake monitor memory with distinct values for every register the std names.
void FillMemory(Chassis& c, unsigned seed)
{
    const StdBlock* sd = c.std.GetData();
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        int rows = blk.rows ? blk.rows : 1;
        for (int r = 0; r < rows; ++r)
            for (int k = 0; k < blk.n; ++k) {
                WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
                int row = c.bus->RowOf(h);
                (void)row;
                int v = (int)((h * 131u + (unsigned)r * 977u + seed) % 4000u);   // 0..3999: fits "%5d"
                c.bus->mem[FakeBus::Key(h, blk.rows ? r : c.bus->RowOf(h))] = v;
            }
    }
}

bool RunSave(Chassis& c, MemoryDlgFile& file, SaveView& view)
{
    c.g.dataFilePath = "C:/backup/cr1.dat";
    CSaveDataDlg dlg(c.g, view, file);
    return dlg.SaveFromMonitor() == 1;
}

int RunLoad(Chassis& c, MemoryDlgFile& file, LoadView& view)
{
    c.g.dataFilePath = "C:/backup/cr1.dat";
    CLoadDataDlg dlg(c.g, view, file);
    return dlg.LoadToMonitor();
}

void SetupNames(Chassis& c, const std::string& model, const std::string& mdl)
{
    c.g.modelName = model;
    c.g.mdlFile = mdl;
    c.g.blockCount = c.std.GetCount();
    c.g.groupCount = c.bus->GetGroupCount();
}

} // namespace

TEST(save_load_roundtrip_cr1_exact_order)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    CHECK(src.ok);
    SetupNames(src, "CPD-G520", "3549.mdl");
    FillMemory(src, 7);
    Expected exp = ExpectedOrder(src.std);

    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    CHECK(sv.boxes.empty());
    CHECK_EQ(file.data.size(), exp.fileSize);
    CHECK_EQ(file.closeCount, 1);
    // Header: three 16-byte "%-15s" fields.
    CHECK(std::memcmp(file.data.data(), "CPD-G520       \0", 16) == 0);
    CHECK(std::memcmp(file.data.data() + 16, "3549.mdl       \0", 16) == 0);
    CHECK(std::memcmp(file.data.data() + 32, "CR1.std        \0", 16) == 0);
    // First block "Fact Free" has rows: label, then the row header with the label's 2 stale bytes.
    CHECK(std::memcmp(file.data.data() + 48, "=Fact Free     \0", 16) == 0);
    CHECK(std::memcmp(file.data.data() + 64, "=Mode = 0    \0 \0", 16) == 0);

    // Save: reads in exactly the expected order, all flags 0, each on the right row; then FRUSH.
    std::vector<RegOp> reads, others;
    for (const RegOp& op : src.bus->ops) (op.kind == 'R' ? reads : others).push_back(op);
    CHECK_EQ(reads.size(), exp.regs.size());
    bool orderOk = reads.size() == exp.regs.size();
    for (std::size_t i = 0; orderOk && i < reads.size(); ++i) {
        if (reads[i].handle != exp.regs[i].first || reads[i].flags != 0) orderOk = false;
        if (exp.regs[i].second >= 0 && reads[i].row != exp.regs[i].second) orderOk = false;
    }
    CHECK(orderOk);
    CHECK_EQ(others.size(), 1u);
    if (others.size() == 1) {
        CHECK_EQ(others[0].kind, 'W');
        CHECK_EQ(others[0].handle, 1);   // FRUSH
        CHECK_EQ(others[0].flags, 1);
    }
    CHECK(src.monitor.calls == std::vector<std::string>({"SeqA", "SeqB"}));

    // Load into a second monitor whose memory is different.
    Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(dst, "CPD-G520", "3549.mdl");
    FillMemory(dst, 1234);
    std::map<long, int> before = dst.bus->mem;
    MemoryDlgFile in;
    in.data = file.data;
    LoadView lv;
    CHECK_EQ(RunLoad(dst, in, lv), 1);
    CHECK(lv.boxes.empty());

    // Writes: deferred (flags 0) in the same order as Save's reads; post registers (flags 1) after their
    // block: CR1 UMT -> 0x0303 Restore, Reg_16_1 -> 0x0300 Service Save; then FRUSH.
    std::vector<RegOp> writes0, writes1;
    for (const RegOp& op : dst.bus->ops) {
        CHECK_EQ(op.kind, 'W');
        (op.flags == 0 ? writes0 : writes1).push_back(op);
    }
    CHECK_EQ(writes0.size(), exp.regs.size());
    orderOk = writes0.size() == exp.regs.size();
    for (std::size_t i = 0; orderOk && i < writes0.size(); ++i) {
        if (writes0[i].handle != exp.regs[i].first) orderOk = false;
        if (exp.regs[i].second >= 0 && writes0[i].row != exp.regs[i].second) orderOk = false;
    }
    CHECK(orderOk);
    CHECK_EQ(writes1.size(), 3u);
    if (writes1.size() == 3) {
        CHECK_EQ(writes1[0].handle, 0x0303); CHECK_EQ(writes1[0].value, 0);
        CHECK_EQ(writes1[1].handle, 0x0300); CHECK_EQ(writes1[1].value, 0);
        CHECK_EQ(writes1[2].handle, 0x0001);
    }
    CHECK(dst.sleeps == std::vector<int>({2000, 2000, 100, 100}));

    // Memory identical to the source for every register Load writes; registers flagged -1/-99 untouched.
    int diffs = 0;
    for (auto& r : exp.regs) {
        long key = FakeBus::Key(r.first, r.second >= 0 ? r.second : dst.bus->RowOf(r.first));
        if (dst.bus->mem[key] != src.bus->mem[key]) ++diffs;
    }
    CHECK_EQ(diffs, 0);
    int untouchedChanged = 0;
    for (auto& kv : before) {
        bool written = false;
        for (auto& r : exp.regs)
            if (FakeBus::Key(r.first, r.second >= 0 ? r.second : dst.bus->RowOf(r.first)) == kv.first) { written = true; break; }
        if (!written && dst.bus->mem[kv.first] != kv.second && (kv.first & 0xffff) != 0x0303 && (kv.first & 0xffff) != 0x0300 &&
            (kv.first & 0xffff) != 0x0001)
            ++untouchedChanged;
    }
    CHECK_EQ(untouchedChanged, 0);
    CHECK(dst.monitor.calls == std::vector<std::string>({"SeqA", "SeqB"}));
}

TEST(save_load_roundtrip_g1)
{
    if (!HaveOriginal()) return;
    Chassis src("G1.std", "G1.chs", "G1.bus");
    CHECK(src.ok);
    SetupNames(src, "P1110", "9186.mdl");
    FillMemory(src, 99);
    Expected exp = ExpectedOrder(src.std);
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    CHECK_EQ(file.data.size(), exp.fileSize);
    Chassis dst("G1.std", "G1.chs", "G1.bus");
    SetupNames(dst, "P1110", "9186.mdl");
    MemoryDlgFile in;
    in.data = file.data;
    LoadView lv;
    CHECK_EQ(RunLoad(dst, in, lv), 1);
    int diffs = 0, writes = 0;
    for (auto& r : exp.regs) {
        long key = FakeBus::Key(r.first, r.second >= 0 ? r.second : dst.bus->RowOf(r.first));
        if (dst.bus->mem[key] != src.bus->mem[key]) ++diffs;
    }
    for (auto& op : dst.bus->ops) if (op.flags == 0) ++writes;
    CHECK_EQ(diffs, 0);
    CHECK_EQ((std::size_t)writes, exp.regs.size());
    // G1 REG block: post register 0x0100 (Service Save) written with 0, flags 1, then FRUSH last.
    CHECK_EQ(dst.bus->ops.back().handle, 1);
}

TEST(load_model_mismatch_asks_and_no_refuses)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    FillMemory(src, 3);
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));

    // Same chassis, other model (P1130 uses CR1 too): Yes/No question; No -> stop, nothing written.
    Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(dst, "P1130", "9328.mdl");
    MemoryDlgFile in;
    in.data = file.data;
    LoadView lv;
    lv.answers = {kIDNO};
    CHECK_EQ(RunLoad(dst, in, lv), 0);
    CHECK_EQ(lv.boxes.size(), 1u);
    if (!lv.boxes.empty())
        CHECK_STR(lv.boxes[0], "Now  model = P1130          \nSave model = CPD-G520       \n\nLoad OK?");
    CHECK(dst.bus->ops.empty());
    CHECK(dst.monitor.calls == std::vector<std::string>({"SeqA"}));   // RunStdSequenceA ran, B did not

    // Yes -> the load goes ahead.
    Chassis dst2("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(dst2, "P1130", "9328.mdl");
    MemoryDlgFile in2;
    in2.data = file.data;
    LoadView lv2;
    lv2.answers = {kIDYES};
    CHECK_EQ(RunLoad(dst2, in2, lv2), 1);
    CHECK(!dst2.bus->ops.empty());
}

TEST(load_other_chassis_refused)
{
    if (!HaveOriginal()) return;
    Chassis src("G1.std", "G1.chs", "G1.bus");
    SetupNames(src, "P1110", "9186.mdl");
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    // Load a G1 backup into a CR1 monitor: model differs (answer Yes), then the std check refuses.
    Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(dst, "P1130", "9328.mdl");
    MemoryDlgFile in;
    in.data = file.data;
    LoadView lv;
    lv.answers = {kIDYES};
    CHECK_EQ(RunLoad(dst, in, lv), 0);
    CHECK_EQ(lv.boxes.size(), 2u);
    if (lv.boxes.size() == 2)
        CHECK_STR(lv.boxes[1], "Now using std = CR1.std        \nSave data std = G1.std         \n\nSave format is different !");
    CHECK(dst.bus->ops.empty());
}

TEST(load_bad_label_and_bad_mode_header_stop)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    {
        Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
        SetupNames(dst, "CPD-G520", "3549.mdl");
        MemoryDlgFile in;
        in.data = file.data;
        in.data[48] = 'X';   // first label
        LoadView lv;
        CHECK_EQ(RunLoad(dst, in, lv), 0);
        CHECK(lv.boxes == std::vector<std::string>({"Label data different"}));
        CHECK(dst.bus->ops.empty());
    }
    {
        Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
        SetupNames(dst, "CPD-G520", "3549.mdl");
        MemoryDlgFile in;
        in.data = file.data;
        in.data[64 + 3] = 'x';   // "=Mox..." fails the 4-character check
        LoadView lv;
        CHECK_EQ(RunLoad(dst, in, lv), 0);
        CHECK(lv.boxes == std::vector<std::string>({"Mode data different"}));
    }
    {
        // The block name itself is not compared: a renamed label still loads.
        Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
        SetupNames(dst, "CPD-G520", "3549.mdl");
        MemoryDlgFile in;
        in.data = file.data;
        in.data[50] = 'Z';
        LoadView lv;
        CHECK_EQ(RunLoad(dst, in, lv), 1);
    }
}

TEST(load_err_entry_is_skipped)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    FillMemory(src, 5);
    // Make the first read of block SCAP1 (0x0b00, single page) fail with a NAK: Save writes "=err=".
    src.bus->failReadAnyRow[0x0b00] = ECS_ERR_NAK_BASE + 3;
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    std::string s(file.data.begin(), file.data.end());
    CHECK(s.find("=err=  ") != std::string::npos);
    Chassis dst("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(dst, "CPD-G520", "3549.mdl");
    MemoryDlgFile in;
    in.data = file.data;
    LoadView lv;
    CHECK_EQ(RunLoad(dst, in, lv), 1);
    int w0b00 = 0;
    for (auto& op : dst.bus->ops) if (op.handle == 0x0b00) ++w0b00;
    CHECK_EQ(w0b00, 0);   // "=err= Pass": not written
    bool logged = false;
    for (auto& l : lv.log) if (l.find(":=err= Pass") != std::string::npos) logged = true;
    CHECK(logged);
}

TEST(save_comm_error_stops_with_message)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    src.bus->failReadAnyRow[0x0b05] = ECS_ERR_COMM;
    MemoryDlgFile file;
    SaveView sv;
    src.g.dataFilePath = "x.dat";
    CSaveDataDlg dlg(src.g, sv, file);
    CHECK_EQ(dlg.SaveFromMonitor(), 0);
    CHECK(sv.boxes == std::vector<std::string>({"Check RS232C line"}));
    CHECK(file.IsOpen());   // left open, as the original (closed by ~CFile)
    CHECK(src.monitor.calls == std::vector<std::string>({"SeqA"}));
}

// CR1's SCAP1/SCAP2 registers use group 5 "R_W (8)", the same row group as Fact Free/COLOR/UMT/TDT, so
// Save and Load access them with arg B = 29, the last TDT row (SelectRow never resets it).
TEST(cr1_scap_blocks_use_leftover_row_29)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    int scapRow = -2;
    for (auto& op : src.bus->ops) if (op.handle == 0x0b00) scapRow = op.row;
    CHECK_EQ(scapRow, 29);
    CHECK_EQ((int)(signed char)src.bus->GetGroup(5).ArgB(), 29);   // and it stays so afterwards
}

TEST(save_value_formatting_and_16bit_truncation)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    // Reg_16_1 is block 0x12 (single page). Put -1 (0xFFFF), 0x8000 and 0xD8F0 in its first registers.
    int r1200 = src.bus->RowOf(0x1200);
    src.bus->mem[FakeBus::Key(0x1200, r1200)] = 0xFFFF;
    src.bus->mem[FakeBus::Key(0x1201, src.bus->RowOf(0x1201))] = 0x8000;
    src.bus->mem[FakeBus::Key(0x1202, src.bus->RowOf(0x1202))] = 0xD8F0;
    src.bus->mem[FakeBus::Key(0x1203, src.bus->RowOf(0x1203))] = 12345;
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    std::string s(file.data.begin(), file.data.end());
    std::size_t at = s.find("=Reg_16_1      ");
    CHECK(at != std::string::npos);
    if (at != std::string::npos) {
        CHECK_STR(s.substr(at + 16, 7), "   -1  ");
        CHECK_STR(s.substr(at + 23, 7), "-3276  ");   // -32768 cut to 5 characters (ORIGINAL BUG)
        CHECK_STR(s.substr(at + 30, 7), "-1000  ");   // -10000 cut
        CHECK_STR(s.substr(at + 37, 7), "12345  ");
    }
}

TEST(save_row_read_error_shifts_file)
{
    if (!HaveOriginal()) return;
    Chassis src("CR1.std", "CR1.chs", "CR1.ec2");
    SetupNames(src, "CPD-G520", "3549.mdl");
    Expected exp = ExpectedOrder(src.std);
    // A failed read inside a row block (Fact Free, row 0, register 0x0700) writes nothing.
    src.bus->failRead[FakeBus::Key(0x0700, 0)] = ECS_ERR_FORMAT;
    MemoryDlgFile file;
    SaveView sv;
    CHECK(RunSave(src, file, sv));
    CHECK_EQ(file.data.size(), exp.fileSize - 7);   // ORIGINAL BUG: 7 bytes missing
}

TEST(load_save_dialog_init_and_buttons)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    c.settings.WriteString("WINDAS", "SAVE_PATH", "D:\\old\\");
    MemoryDlgFile file;
    SaveView sv;
    sv.fileResult.result = kIDOK;
    sv.fileResult.fileName = "fw.dat";
    sv.fileResult.pathName = "E:\\bak\\fw.dat";
    CSaveDataDlg dlg(c.g, sv, file);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    CHECK_EQ(sv.lastFileReq.open, false);
    CHECK_STR(sv.lastFileReq.initialDir, "D:\\old\\");
    CHECK_STR(sv.lastFileReq.title, "Save the data from monitor to File");
    CHECK_STR(c.settings.GetString("WINDAS", "SAVE_PATH", ""), "E:\\bak\\");
    CHECK_STR(sv.texts[CSaveDataDlg::IDC_FILENAME], "Save File :fw.dat");
    CHECK_EQ(c.g.blockCount, 12);
    CHECK(sv.log == std::vector<std::string>({" === Save Data List ==="}));
    dlg.OnDisplayData();
    CHECK_EQ(sv.shown[CSaveDataDlg::IDC_LIST], kSW_SHOW);
    dlg.OnDisplayData();
    CHECK_EQ(sv.shown[CSaveDataDlg::IDC_LIST], kSW_HIDE);
    dlg.OnOK();
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService", "ExitService"}));
    CHECK_EQ(sv.endResult, kIDOK);

    // Link failure: OnInitDialog closes via OnOK without leaving service mode.
    Chassis c2("CR1.std", "CR1.chs", "CR1.ec2");
    c2.g.bEcsLinkFailed = 1;
    LoadView lv;
    CLoadDataDlg ld(c2.g, lv, file);
    ld.OnInitDialog();
    CHECK_EQ(lv.endResult, kIDOK);
    CHECK(c2.monitor.calls == std::vector<std::string>({"EnterService"}));
    CtlColorResult cc = ld.OnCtlColor(kCTLCOLOR_DLG);
    CHECK(cc.custom && cc.brushColor == 0xc8e6c8);
}

// The owner's backup (outside the repo, read only): Load it through the fake bus with the G1W tables.
TEST(owner_fw900_backup_loads)
{
    const char* home = std::getenv("USERPROFILE");
    const std::string path = std::string(home ? home : ".") + "/Downloads/OLD WINDAS/FW900 Backup Maybe/Fw900.dat";
    Bytes data;
    if (!ReadWholeFile(path, data)) { std::printf("  (skipped: %s not found)\n", path.c_str()); return; }
    if (!HaveOriginal()) return;
    Chassis dst("G1W.std", "G1W.chs", "G1W.bus");
    CHECK(dst.ok);
    SetupNames(dst, "GDM-FW900", "3536.mdl");
    MemoryDlgFile in;
    in.data = data;
    LoadView lv;
    CHECK_EQ(RunLoad(dst, in, lv), 1);
    CHECK(lv.boxes.empty());
    Expected exp = ExpectedOrder(dst.std);
    CHECK_EQ(data.size(), exp.fileSize);
    int w0 = 0;
    for (auto& op : dst.bus->ops) if (op.flags == 0) ++w0;
    CHECK_EQ((std::size_t)w0, exp.regs.size());
    // Spot values (from tools/backup_file.py --values): REG 0x0200 = 149, UMT row 1 0x0504 = 7008.
    CHECK_EQ(dst.bus->mem[FakeBus::Key(0x0200, dst.bus->RowOf(0x0200))], 149);
    CHECK_EQ(dst.bus->mem[FakeBus::Key(0x0504, 1)], 7008);
    // Saving it back from that memory gives the same bytes.
    MemoryDlgFile out;
    SaveView sv;
    dst.g.dataFilePath = "x.dat";
    CSaveDataDlg sd(dst.g, sv, out);
    CHECK_EQ(sd.SaveFromMonitor(), 1);
    CHECK(out.data == data);
}
