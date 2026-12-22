// Tests for the data layer: model DB, .mdl, .chs, .std and the load chain.
// Expected values come from the Python parsers (tests/data/gen_expected.py -> expected_*.txt).
// Tests that need the original files skip (with a note) if original/windas is missing.
#include "minitest.h"
#include "data/chs_data.h"
#include "data/data_io.h"
#include "data/load_chain.h"
#include "data/mdl_data.h"
#include "data/model_db.h"
#include "data/std_data.h"
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

using namespace windas;

#define CHECK_STR(a, b) do { std::string _sa = (a), _sb = (b); if (_sa != _sb) { \
    std::printf("  FAIL %s:%d: %s == %s (got \"%s\" vs \"%s\")\n", __FILE__, __LINE__, #a, #b, \
    _sa.c_str(), _sb.c_str()); ++minitest::Failures(); } } while (0)

namespace {

const std::string kRoot = WINDAS_ORIGINAL;
const std::string kData = kRoot + "/data/";

bool HaveOriginal() {
    if (DataFileExists(kRoot + "/mdlsel.ins")) return true;
    std::printf("  (skipped: %s not found)\n", kRoot.c_str());
    return false;
}

// Records every DataMessageBox text while alive.
struct MessageCapture {
    std::vector<std::string> msgs;
    MessageCapture() { SetDataMessageBox([this](const std::string& s) { msgs.push_back(s); }); }
    ~MessageCapture() { SetDataMessageBox(MessageBoxFn()); }
};

using Row = std::vector<std::string>;

std::vector<Row> ReadTsv(const std::string& path) {
    std::vector<Row> rows;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        Row r;
        std::string cell;
        std::istringstream ss(line);
        while (std::getline(ss, cell, '\t')) r.push_back(cell);
        rows.push_back(r);
    }
    return rows;
}

std::string Hex16(int v) {
    char b[8];
    std::snprintf(b, sizeof(b), "%04x", v & 0xFFFF);
    return b;
}

ModelDbContext ShippedDb() {
    ModelDbContext ctx;
    ctx.exeDir = kRoot;
    ctx.keyEnv = NoServiceKeyEnv();   // never look at the real \windows\system
    return ctx;
}

std::vector<std::string> ListFiles(const std::string& dir, const std::string& ext) {
    std::vector<std::string> out;
    for (const auto& e : std::filesystem::directory_iterator(dir)) {
        std::string ext2 = e.path().extension().string();
        for (auto& c : ext2) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (ext2 == ext) out.push_back(e.path().filename().string());
    }
    return out;
}

} // namespace

// ---------------------------------------------------------------------------
// Nibble swap

TEST(nibble_swap_decode_and_encode) {
    char s[8] = {0x54, 0x34, 0x35, 0x00, 0x11, 0x22, 0, 0};   // "ECS" encoded
    NibbleSwapDecode(s, 6);
    CHECK_STR(s, "ECS");
    CHECK_EQ(s[3], 0);
    CHECK_EQ(s[4], 0x11);   // bytes after the copied NUL are not touched
    NibbleSwapEncode(s, 3);
    CHECK_EQ(static_cast<unsigned char>(s[0]), 0x54u);
    CHECK_EQ(static_cast<unsigned char>(s[2]), 0x35u);
    char t[4] = {'x', 'y', 'z', 0};
    NibbleSwapDecode(t, 0);   // n = 0: empty string
    CHECK_EQ(t[0], 0);
}

// ---------------------------------------------------------------------------
// Service key and DB file choice

namespace {
ServiceKeyEnv FakeEnv(const std::map<std::string, unsigned>& types, const std::vector<std::string>& dirs,
                      const std::map<std::string, Bytes>& files, std::vector<std::string>* log) {
    ServiceKeyEnv env;
    env.logicalDriveStrings = [] { return std::string("A:\\\0C:\\\0D:\\\0E:\\\0\0", 17); };
    env.driveType = [types, log](const std::string& root) {
        if (log) log->push_back("type " + root);
        auto it = types.find(root);
        return it == types.end() ? 1u : it->second;
    };
    env.findFile = [dirs, log](const std::string& p) {
        if (log) log->push_back("find " + p);
        for (const auto& d : dirs) if (d == p) return true;
        return false;
    };
    env.readFile = [files, log](const std::string& p, Bytes& data) {
        if (log) log->push_back("read " + p);
        auto it = files.find(p);
        if (it == files.end()) return false;
        data = it->second;
        return true;
    };
    return env;
}
} // namespace

TEST(service_key_found_on_fixed_drive) {
    std::vector<std::string> log;
    // A: removable (2), C: fixed without the folder, D: fixed with folder + key, E: never reached.
    ServiceKeyEnv env = FakeEnv({{"A:\\", 2}, {"C:\\", 3}, {"D:\\", 3}, {"E:\\", 3}},
                                {"D:\\windows\\system"},
                                {{"D:\\windows\\system\\srvkey.key", Bytes{0x13, 0x23, 0x33, 0x43, 0x99}}}, &log);
    char key[8] = {0, 0, 0, 0, 0, 0x7f, 0, 0};
    CHECK_EQ(FindServiceKeyFile(key, env), 1);
    CHECK_STR(key, "1234");          // first 4 bytes nibble-decoded, NUL at 4
    CHECK_EQ(key[5], 0x7f);          // only 5 bytes written
    std::vector<std::string> want = {"type A:\\", "type C:\\", "find C:\\windows\\system", "type D:\\",
                                     "find D:\\windows\\system", "read D:\\windows\\system\\srvkey.key"};
    CHECK(log == want);
}

TEST(service_key_folder_without_key_stops_search) {
    // C:\windows\system exists (true on modern Windows) but has no srvkey.key: the CFile constructor
    // throws and the catch returns -1 without trying D:, even though D: has a key.
    std::vector<std::string> log;
    ServiceKeyEnv env = FakeEnv({{"C:\\", 3}, {"D:\\", 3}}, {"C:\\windows\\system", "D:\\windows\\system"},
                                {{"D:\\windows\\system\\srvkey.key", Bytes{0x13, 0x23, 0x33, 0x43, 0}}}, &log);
    char key[8] = {0};
    CHECK_EQ(FindServiceKeyFile(key, env), -1);
    CHECK_STR(log.back(), "read C:\\windows\\system\\srvkey.key");
    CHECK_EQ(FindServiceKeyFile(key, NoServiceKeyEnv()), -1);
}

TEST(service_key_switches_to_mdlsel_sel) {
    if (!HaveOriginal()) return;
    MessageCapture cap;
    ModelDbContext ctx = ShippedDb();
    ctx.keyEnv = FakeEnv({{"C:\\", 3}}, {"C:\\windows\\system"},
                         {{"C:\\windows\\system\\srvkey.key", Bytes{0, 0, 0, 0, 0}}}, nullptr);
    // mdlsel.sel isn't shipped, so the master DB can't be opened.
    CHECK_EQ(ModelDb_GetCount(ctx), -1);
    CHECK(cap.msgs.size() == 1 && cap.msgs[0] == "DB(MASTER) File Err!");
    ModelRecord r[1];
    CHECK_EQ(ModelDb_Read(ctx, r, 1), -1);
}

TEST(model_db_missing_install_file) {
    MessageCapture cap;
    ModelDbContext ctx;
    ctx.exeDir = "tests/data/no_such_dir";
    ctx.keyEnv = NoServiceKeyEnv();
    CHECK_EQ(ModelDb_GetCount(ctx), -1);
    CHECK(cap.msgs.size() == 1 && cap.msgs[0] == "DB(INSTALL) File Err!");
    CHECK_EQ(CyaDb_GetCount(ctx.exeDir), -1);
    CHECK_STR(cap.msgs.back(), "CHASSIS File Not Found!");
    LookupRecord lr[1];
    CHECK(!MaiDb_Read(ctx.exeDir, lr, 1));
    CHECK_STR(cap.msgs.back(), "MiconVer File Not Found!");
}

// ---------------------------------------------------------------------------
// Model DB contents

TEST(model_db_all_records_match_python) {
    if (!HaveOriginal()) return;
    ModelDbContext ctx = ShippedDb();
    CHECK_EQ(ModelDb_GetCount(ctx), 225);
    std::vector<ModelRecord> recs;
    CHECK(ModelDb_LoadAll(ctx, recs));
    CHECK_EQ(recs.size(), 225u);
    auto rows = ReadTsv("tests/data/expected_mdlsel.txt");
    CHECK_EQ(rows.size(), 225u);
    for (std::size_t i = 0; i < rows.size() && i < recs.size(); ++i) {
        const Row& w = rows[i];
        const ModelRecord& r = recs[i];
        CHECK_STR(r.Name(), w[1]);
        CHECK_STR(r.MdlFile(), w[2]);
        CHECK_STR(r.CatsProc(), w[3]);
        CHECK_EQ(r.cya, std::stoi(w[4]));
        CHECK_EQ(r.cus, std::stoi(w[5]));
        CHECK_EQ(r.comType, std::stoi(w[6]));
        CHECK_EQ(r.mai, std::stoi(w[7]));
        CHECK_STR(r.Desc(), w[8] == "-" ? std::string() : w[8]);
    }
}

TEST(model_db_target_rows) {
    if (!HaveOriginal()) return;
    ModelDbContext ctx = ShippedDb();
    std::vector<ModelDisplayRow> rows;
    CHECK_EQ(ModelDb_BuildDisplayTable(ctx, rows), 225);
    int seen = 0;
    for (const auto& r : rows) {
        std::string name = FieldString(r.name, sizeof(r.name));
        std::string mdl = FieldString(r.mdlFile, sizeof(r.mdlFile));
        std::string chs = FieldString(r.chassis, sizeof(r.chassis));
        std::string com = FieldString(r.comType, sizeof(r.comType));
        std::string cus = FieldString(r.customer, sizeof(r.customer));
        if (name == "CPD-G520") {
            ++seen;
            CHECK_STR(mdl, "3549"); CHECK_STR(chs, "CR1"); CHECK_STR(com, "ECS2"); CHECK_STR(cus, "SONY");
            CHECK_STR(FieldString(r.version, sizeof(r.version)), "1.00");
        } else if (name == "P1130") {
            ++seen;
            CHECK_STR(mdl, "9328"); CHECK_STR(chs, "CR1"); CHECK_STR(com, "ECS2"); CHECK_STR(cus, "DELL");
            CHECK_STR(FieldString(r.catsProc, sizeof(r.catsProc)), "9331");
        } else if (name == "P1110") {
            ++seen;
            CHECK_STR(mdl, "9186"); CHECK_STR(chs, "G1"); CHECK_STR(com, "ECS"); CHECK_STR(cus, "DELL");
        }
    }
    CHECK_EQ(seen, 3);

    std::vector<ModelRecord> recs;
    CHECK(ModelDb_LoadAll(ctx, recs));
    const ModelRecord* g520 = ModelDb_FindByMdlFile(recs, "3549");
    CHECK(g520 && g520->Name() == "CPD-G520" && g520->comType == 2 && g520->cya == 4);
    const ModelRecord* p1110 = ModelDb_FindByMdlFile(recs, "9186");
    CHECK(p1110 && p1110->Name() == "P1110" && p1110->comType == 1 && p1110->cya == 1);
    CHECK(ModelDb_FindByMdlFile(recs, "nope") == nullptr);
}

TEST(model_db_lookup_files) {
    if (!HaveOriginal()) return;
    CHECK_EQ(CyaDb_GetCount(kRoot), 21);
    CHECK_EQ(CusDb_GetCount(kRoot), 17);
    CHECK_EQ(CmmDb_GetCount(kRoot), 3);
    CHECK_EQ(MaiDb_GetCount(kRoot), 2);
    std::vector<LookupRecord> cya(21), cmm(3), mai(2);
    std::vector<CustomerRecord> cus(17);
    CHECK(CyaDb_Read(kRoot, cya.data(), 21));
    CHECK(CusDb_Read(kRoot, cus.data(), 17));
    CHECK(CmmDb_Read(kRoot, cmm.data(), 3));
    CHECK(MaiDb_Read(kRoot, mai.data(), 2));
    CHECK_EQ(cya[3].id, 4); CHECK_STR(cya[3].Text(), "CR1");
    CHECK_EQ(cya[0].id, 1); CHECK_STR(cya[0].Text(), "G1");
    CHECK_STR(cus[6].Text(), "OEM STD");
    CHECK_EQ(cus[10].id, 11); CHECK_STR(cus[10].Text(), "HP");
    CHECK_STR(cmm[0].Text(), "ECS"); CHECK_STR(cmm[1].Text(), "ECS2"); CHECK_STR(cmm[2].Text(), "IIC");
    CHECK_STR(mai[1].Text(), "1.01");
}

TEST(model_db_write_round_trip) {
    if (!HaveOriginal()) return;
    ModelDbContext ctx = ShippedDb();
    std::vector<ModelRecord> recs;
    CHECK(ModelDb_LoadAll(ctx, recs));
    ModelDbContext out;
    out.exeDir = "build/test_data_tmp";
    out.keyEnv = NoServiceKeyEnv();
    std::filesystem::create_directories(out.exeDir);
    CHECK_EQ(ModelDb_Write(out, recs.data(), static_cast<short>(recs.size()), 0), 1);
    Bytes a, b;
    CHECK(ReadWholeFile(kRoot + "/mdlsel.ins", a));
    CHECK(ReadWholeFile(out.exeDir + "/mdlsel.ins", b));
    CHECK(a == b);   // decode/encode is lossless, including the junk after each NUL
    CHECK_STR(recs[4].Name(), "CPD-G520");   // records are decoded again after the write
}

// ---------------------------------------------------------------------------
// .mdl

TEST(mdl_clear_defaults) {
    CMdlData m;
    m.Clear();
    const MdlBlock* d = m.GetData();
    CHECK_EQ(d->nPre, 0);
    CHECK_EQ(d->nMpuMode, 0);
    CHECK_STR(FieldString(d->pre[29].sizeStr, 8), "111*222");
    CHECK_STR(FieldString(d->avPre[0].name, 16), "");
    CHECK(std::memcmp(d->mpuMode[9].tail, "PREP", 4) == 0);
    CHECK_STR(FieldString(d->prc[0], 16), "");
}

TEST(mdl_bad_magic) {
    MessageCapture cap;
    CMdlData m;
    CFileReader f;
    std::string junk = "====XXX=========CR1.chs";
    f.Attach(Bytes(junk.begin(), junk.end()));
    CHECK_EQ(m.Load(f), 0);
    CHECK(cap.msgs.size() == 1 && cap.msgs[0] == " *.mdl data is wrong.\nPlease check file ");
    CHECK_EQ(f.GetPosition(), 16u);
    CHECK_EQ(m.Load(std::string("tests/data/no_such.mdl")), 0);
}

TEST(mdl_all_files_parse_and_match_python) {
    if (!HaveOriginal()) return;
    auto rows = ReadTsv("tests/data/expected_mdl.txt");
    CHECK_EQ(rows.size(), 184u);
    CHECK_EQ(ListFiles(kData, ".mdl").size(), 184u);
    MessageCapture cap;
    int roundTripOk = 0;
    for (const Row& w : rows) {
        const std::string path = kData + w[0];
        CFileReader f;
        CHECK(f.Open(path));
        CMdlData m;
        CHECK_EQ(m.Load(f), 1);
        if (f.GetPosition() != f.GetLength())
            std::printf("  %s: %d leftover bytes\n", w[0].c_str(), (int)(f.GetLength() - f.GetPosition()));
        CHECK_EQ(f.GetPosition(), f.GetLength());   // no leftover bytes
        CHECK_EQ(f.GetLength(), std::stoul(w[1]));
        const MdlBlock* d = m.GetData();
        CHECK_STR(m.ChsFile(), w[2]);
        CHECK_EQ(d->nPre, std::stoi(w[3]));
        CHECK_EQ(d->nAdj, std::stoi(w[4]));
        CHECK_EQ(d->defaultPre, std::stoi(w[5]));
        CHECK_EQ(d->w16 & 0xFFFF, std::stoi(w[6]));
        CHECK_EQ(d->nMpuData, std::stoi(w[7]));
        CHECK_EQ(d->nMpuMode, std::stoi(w[8]));
        CHECK_EQ(d->nPrc, std::stoi(w[9]));
        CHECK_EQ(d->nTup, std::stoi(w[10]));
        CHECK_EQ(d->nAvPre, std::stoi(w[11]));
        CHECK_EQ(d->umtNo, std::stoi(w[12]));
        if (d->nPre > 0) {
            CHECK_STR(FieldString(d->pre[0].name, 16), w[13]);
            DWORD bits;
            std::memcpy(&bits, &d->pre[0].fhKHz, 4);
            char hx[12];
            std::snprintf(hx, sizeof(hx), "%08x", static_cast<unsigned>(bits));
            CHECK_STR(hx, w[14]);
            CHECK_EQ(d->pre[0].h[0], std::stoi(w[15]));
            CHECK_EQ(d->pre[0].v[5], std::stoi(w[16]));
        }
        CHECK_STR(FieldString(d->prc[0], 16), w[17] == "-" ? std::string() : w[17]);
        long long sumData = 0, sumMode = 0;
        for (int i = 0; i < d->nMpuData; ++i)
            for (int k = 0; k < 256; ++k) sumData += d->mpuData[i][k];
        for (int i = 0; i < d->nMpuMode; ++i)
            for (int r = 0; r < 30; ++r)
                for (int c = 0; c < 30; ++c) sumMode += d->mpuMode[i].grid[r][c];
        CHECK_EQ(sumData, std::stoll(w[18]));
        CHECK_EQ(sumMode, std::stoll(w[19]));
        CHECK_EQ(d->nMpuMode > 0 ? d->mpuMode[0].head : 0, std::stoi(w[20]));
        // Save writes back the identical file.
        CFileWriter out;
        CHECK_EQ(m.Save(out), 1);
        Bytes orig;
        ReadWholeFile(path, orig);
        if (out.Data() == orig) ++roundTripOk;
        else std::printf("  %s: Save output differs\n", w[0].c_str());
    }
    CHECK_EQ(roundTripOk, 184);
    CHECK(cap.msgs.empty());
}

TEST(mdl_cr1_values) {
    if (!HaveOriginal()) return;
    CMdlData m;
    CHECK_EQ(m.Load(kData + "3549.mdl"), 1);
    const MdlBlock* d = m.GetData();
    CHECK_STR(m.ChsFile(), "CR1.chs");
    CHECK(std::memcmp(d->mpuMode[0].tail, "PREP", 4) == 0 || d->nMpuMode == 0);
    // Row 0 of MPU_MODE block 0 holds the model number one char per cell ("3549").
    CHECK_EQ(d->mpuMode[0].grid[0][0], '3');
    CHECK_EQ(d->mpuMode[0].grid[0][3], '9');
}

// ---------------------------------------------------------------------------
// .chs / .std

TEST(chs_clear_defaults) {
    CChsData c;
    c.Clear();
    const ChsBlock* d = c.GetData();
    CHECK_EQ(d->w10, 1);
    CHECK_EQ(d->timing.count, 2);
    CHECK_EQ(d->timing.handles[0], 0x201);
    CHECK_EQ(d->timing.handles[29], 0x21e);
    CHECK_EQ(d->timing.w3e[29], 60);
    CHECK_EQ(d->menuFlags[4][9], 1);
    CHECK(std::memcmp(&d->timing, &d->timingDefault, sizeof(ChsTimingTable)) == 0);
}

TEST(chs_all_files_load_and_match_python) {
    if (!HaveOriginal()) return;
    auto rows = ReadTsv("tests/data/expected_chs_std.txt");
    int nChs = 0;
    for (const Row& w : rows) {
        if (w[0] != "chs") continue;
        ++nChs;
        const std::string path = kData + w[1];
        CChsData c;
        CHECK_EQ(c.Load(path), 1);
        CFileReader f;
        CHECK(f.Open(path));
        CChsData c2;
        c2.Clear();
        CHECK_EQ(c2.LoadFile(f), 0x85cu);   // short read: the file is 0x85c bytes, the block 0x974
        const ChsBlock* d = c.GetData();
        CHECK_STR(c.StdFile(), w[2]);
        CHECK_STR(FieldString(d->name, 16), w[3]);
        CHECK_EQ(d->sgWait, std::stoi(w[4]));
        CHECK_EQ(d->timing.count, std::stoi(w[5]));
        std::string regs;
        for (int i = 0; i < 5; ++i) regs += (i ? "," : "") + Hex16(d->timing.presetRegs[i]);
        CHECK_STR(regs, w[6]);
        CHECK_STR(Hex16(d->failure[0].reg), w[7]);
        int nItems = 0;
        for (short v : d->items) nItems += v != 0;
        CHECK_EQ(nItems, std::stoi(w[8]));
        // The part beyond the file keeps Clear()'s defaults.
        CHECK_EQ(d->timingDefault.count, 2);
        CHECK_EQ(d->timingDefault.handles[0], 0x201);
        // SaveFile writes the whole 0x974 block; its first 0x85c bytes are the file.
        CFileWriter out;
        c.SaveFile(out);
        Bytes orig;
        ReadWholeFile(path, orig);
        CHECK_EQ(out.Data().size(), 0x974u);
        CHECK(orig.size() == 0x85c && std::memcmp(out.Data().data(), orig.data(), 0x85c) == 0);
    }
    CHECK_EQ(nChs, 27);
    CHECK_EQ(static_cast<int>(ListFiles(kData, ".chs").size()), nChs);
}

TEST(std_all_files_load_and_match_python) {
    if (!HaveOriginal()) return;
    auto rows = ReadTsv("tests/data/expected_chs_std.txt");
    int nStd = 0;
    for (const Row& w : rows) {
        if (w[0] != "std") continue;
        ++nStd;
        const std::string path = kData + w[1];
        CStdData s;
        CHECK_EQ(s.Load(path), 1);
        CFileReader f;
        CHECK(f.Open(path));
        CStdData s2;
        CHECK_EQ(s2.LoadFile(f), 0x404cu);
        CHECK_EQ(f.GetPosition(), f.GetLength());
        CHECK_STR(s.BusFile(), w[2]);
        CHECK_STR(s.GetBusFile(), w[2]);
        CHECK_EQ(s.GetCount(), std::stoi(w[3]));
        const StdMpuBlock& b0 = s.GetData()->blocks[0];
        CHECK_STR(FieldString(b0.name, 20), w[4] == "-" ? std::string() : w[4]);
        CHECK_EQ(b0.n, std::stoi(w[5]));
        CHECK_EQ(b0.block, std::stoi(w[6]));
        CFileWriter out;
        s.SaveFile(out);
        Bytes orig;
        ReadWholeFile(path, orig);
        CHECK(out.Data() == orig);
    }
    CHECK_EQ(nStd, 26);
    CHECK_EQ(static_cast<int>(ListFiles(kData, ".std").size()), nStd);
}

TEST(std_cr1_fields) {
    if (!HaveOriginal()) return;
    CStdData s;
    CHECK_EQ(s.Load(kData + "CR1.std"), 1);
    const StdBlock* d = s.GetData();
    CHECK_EQ(d->seqA[0].reg, 0x201);
    CHECK_EQ(d->seqA[1].reg, 0x100);
    CHECK_EQ(d->seqA[1].value, 20);
    CHECK_EQ(d->seqA[2].reg, 0);
    CHECK_EQ(d->seqB[0].reg, 0x200);
    CHECK_EQ(d->count, 12);
    CHECK_STR(FieldString(d->blocks[2].name, 20), "UMT");
    CHECK_EQ(d->blocks[2].rows, 30);
    CHECK_EQ(d->blocks[2].n, 17);
    CHECK_EQ(d->blocks[2].postReg, 0x303);
    CHECK_EQ(d->blocks[2].flag[16], -1);
    CHECK_EQ(d->blocks[6].n, 175);   // Reg_8_1, 175 registers as in CR1.ec2
}

TEST(std_clear_and_bus_name) {
    CStdData s;
    s.Clear();
    CHECK_EQ(s.GetCount(), 1);
    CHECK_STR(FieldString(s.GetData()->blocks[0].name, 20), "TEST1");
    s.SetBusFile("X.ec2");
    CHECK_STR(s.BusFile(), "X.ec2");
    s.SetCount(7);
    CHECK_EQ(s.GetData()->count, 7);
}

TEST(chs_wait_sg) {
    if (!HaveOriginal()) return;
    CChsData c;
    CHECK_EQ(c.Load(kData + "CR1.chs"), 1);
    int calls = 0, total = 0;
    c.WaitSg([&](int ms) { ++calls; total += ms; });
    CHECK_EQ(calls, 12);
    CHECK_EQ(total, 1200);
    c.GetData()->sgWait = 0x100;   // out of range: no wait
    calls = 0;
    c.WaitSg([&](int) { ++calls; });
    CHECK_EQ(calls, 0);
}

// ---------------------------------------------------------------------------
// Load chain

TEST(load_chain_targets) {
    if (!HaveOriginal()) return;
    MessageCapture cap;
    ModelDbContext db = ShippedDb();
    struct Want { const char* mdl; const char* chs; const char* std_; const char* bus; EcsType type; short com; };
    const Want wants[] = {
        {"3549", "CR1.chs", "CR1.std", "CR1.ec2", EcsType::ECS2, 2},   // Sony CPD-G520
        {"9328", "CR1.chs", "CR1.std", "CR1.ec2", EcsType::ECS2, 2},   // "P1130" (DELL in the DB)
        {"9186", "G1.chs", "G1.std", "G1.bus", EcsType::ECS, 1},       // "P1110"
    };
    for (const Want& w : wants) {
        CMdlData mdl;
        CChsData chs;
        CStdData stdData;
        SelectModelResult r = SelectModel(db, w.mdl, mdl, chs, stdData, EcsType::ECS2);
        CHECK_EQ(r.status, LOAD_MODEL_OK);
        CHECK(r.inDb);
        CHECK_EQ(r.comType, w.com);
        CHECK(r.ecsType == w.type);
        CHECK_STR(r.files.mdlFile, std::string(w.mdl) + ".mdl");
        CHECK_STR(r.files.chsFile, w.chs);
        CHECK_STR(r.files.stdFile, w.std_);
        CHECK_STR(r.files.busFile, w.bus);
        CHECK_STR(r.busPath, kData + w.bus);
        CHECK(DataFileExists(r.busPath));
    }
    CHECK(cap.msgs.empty());
}

TEST(load_chain_failures) {
    if (!HaveOriginal()) return;
    MessageCapture cap;
    CMdlData mdl;
    CChsData chs;
    CStdData stdData;
    ModelFiles files;
    std::string bus;
    files.chsFile = "old.chs";
    CHECK_EQ(LoadModelData(kRoot, "nope.mdl", mdl, chs, stdData, files, bus), LOAD_MODEL_NO_MDL);
    CHECK(cap.msgs.size() == 1 && cap.msgs[0] == "No mdl Files");
    CHECK(files.mdlFile.empty() && files.chsFile.empty() && bus.empty());

    // A model not in the DB keeps the fallback type (File > Open / registry restore path).
    ModelDbContext db = ShippedDb();
    SelectModelResult r = SelectModel(db, "nope", mdl, chs, stdData, EcsType::ECS2);
    CHECK(!r.inDb);
    CHECK(r.ecsType == EcsType::ECS2);
    CHECK_EQ(r.status, LOAD_MODEL_NO_MDL);

    // Missing chassis file: build a model pointing at a chassis that doesn't exist.
    CMdlData m2;
    CHECK_EQ(m2.Load(kData + "3549.mdl"), 1);
    std::strcpy(m2.GetData()->chsFile, "NOPE.chs");
    std::filesystem::create_directories("build/test_data_tmp/data");
    CHECK_EQ(m2.SaveFile("build/test_data_tmp/data/nochs.mdl"), 1);
    cap.msgs.clear();
    CHECK_EQ(LoadModelData("build/test_data_tmp", "nochs.mdl", mdl, chs, stdData, files, bus), LOAD_MODEL_NO_CHS);
    CHECK(cap.msgs.size() == 1 && cap.msgs[0] == "No chs Files ");
    CHECK_STR(files.mdlFile, "nochs.mdl");
    CHECK(files.chsFile.empty());
}
