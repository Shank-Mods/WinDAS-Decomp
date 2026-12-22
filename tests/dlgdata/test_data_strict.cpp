// Wave 3 safety: Save/Load (backup/restore) behind the bus's strict-writes switch (review S2, S3, S4 and
// the comm-error stop). Everything runs on generated backups through the fake bus/monitor with injected
// failures, over the real CR1 (3549) and G1 (9186) tables and the SP1/SP2/SP3/SP4 chassis tables
// (SLM1, ST21, M1_Box).
//
// Strict OFF: the "golden" digests below were produced by the data_dlgs.cpp from before this change
// (every register op, file byte, message box, log line, monitor call, sleep and return code of each
// scenario). The current code must give exactly the same digest with the switch at its default and
// with an explicit SetStrictWrites(false).
#include "fakes.h"
#include "dlgdata/data_dlgs.h"
#include <cstring>

using namespace windas;
using namespace dlgtest;

namespace {

using SaveView = FakeDataViewT<ISaveDataView>;
using LoadView = FakeDataViewT<ILoadDataView>;

// FakeBus plus failures on a handle whatever the row, and failures only for flags == 1 (the special
// blocks and post registers use flags 1, the normal blocks flags 0; their handles can overlap).
class InjBus : public FakeBus {
public:
    std::map<WORD, int> failWriteAnyRow;
    std::map<WORD, int> failReadF1, failWriteF1;
    int ReadReg(WORD handle, int& value, int flags) override
    {
        auto it = failReadF1.find(handle);
        if (flags == 1 && it != failReadF1.end()) {
            ops.push_back({'R', handle, 0, flags, RowOf(handle)});
            return it->second;
        }
        return FakeBus::ReadReg(handle, value, flags);
    }
    int WriteReg(WORD handle, int value, int flags) override
    {
        auto it = failWriteAnyRow.find(handle);
        bool fail = it != failWriteAnyRow.end();
        int code = fail ? it->second : 0;
        if (!fail && flags == 1) {
            auto f1 = failWriteF1.find(handle);
            fail = f1 != failWriteF1.end();
            code = fail ? f1->second : 0;
        }
        if (fail) {
            ops.push_back({'W', handle, value, flags, RowOf(handle)});
            return code;
        }
        return FakeBus::WriteReg(handle, value, flags);
    }
};

enum class Mode { Default, Off, On };

struct Rig {
    Chassis c;
    InjBus* bus = nullptr;
    Rig(const char* chassis, const char* busExt, const char* model, const char* mdl, Mode mode)
        : c(std::string(chassis) + ".std", std::string(chassis) + ".chs", std::string(chassis) + busExt)
    {
        bus = new InjBus();
        bool busOk = bus->LoadFile(DataPath(std::string(chassis) + busExt)) != 0;
        c.ok = c.ok && busOk;
        c.bus.reset(bus);
        c.g.ecs = bus;
        if (mode == Mode::Off) bus->SetStrictWrites(false);
        if (mode == Mode::On) bus->SetStrictWrites(true);
        c.g.modelName = model;
        c.g.mdlFile = mdl;
        c.g.blockCount = c.std.GetCount();
        c.g.groupCount = bus->GetGroupCount();
        c.g.dataFilePath = "C:/backup/test.dat";
    }
};

Rig* NewCr1(Mode m) { return new Rig("CR1", ".ec2", "CPD-G520", "3549.mdl", m); }
Rig* NewG1(Mode m) { return new Rig("G1", ".bus", "P1110", "9186.mdl", m); }
Rig* NewSlm1(Mode m) { return new Rig("SLM1", ".ec2", "SLM1-TEST", "slm1.mdl", m); }
Rig* NewSt21(Mode m) { return new Rig("ST21", ".bus", "ST21-TEST", "st21.mdl", m); }
Rig* NewM1(Mode m) { return new Rig("M1_Box", ".ec2", "M1-TEST", "m1.mdl", m); }

bool IsSp(const StdMpuBlock& b) { return (b.name[0] == 'S' && b.name[1] == 'P') || (b.name[0] == 's' && b.name[1] == 'p'); }

// Distinct values for every register the std names (0..3999, so "%5d" never cuts them).
void Fill(Rig& r, unsigned seed)
{
    const StdBlock* sd = r.c.std.GetData();
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        int rows = (blk.rows && !IsSp(blk)) ? blk.rows : 1;
        for (int row = 0; row < rows; ++row)
            for (int k = 0; k < blk.n; ++k) {
                WORD h = (WORD)((blk.block << 8) | blk.idx[k]);
                int key = (blk.rows && !IsSp(blk)) ? row : r.bus->RowOf(h);
                r.bus->mem[FakeBus::Key(h, key)] = (int)((h * 131u + (unsigned)row * 977u + seed) % 4000u);
            }
    }
}

const StdMpuBlock* FindBlock(Rig& r, const char* prefix)
{
    const StdBlock* sd = r.c.std.GetData();
    for (int b = 0; b < sd->count; ++b)
        if (std::strncmp(sd->blocks[b].name, prefix, std::strlen(prefix)) == 0) return &sd->blocks[b];
    return nullptr;
}
WORD H(const StdMpuBlock& b, int k) { return (WORD)((b.block << 8) | b.idx[k]); }

// File size of a complete, aligned backup for this std (special blocks included).
std::size_t AlignedSize(const CStdData& std)
{
    std::size_t s = 48;
    const StdBlock* sd = std.GetData();
    for (int b = 0; b < sd->count; ++b) {
        const StdMpuBlock& blk = sd->blocks[b];
        s += 16;
        if (IsSp(blk)) {
            int t = blk.name[2] - '0';
            int n = blk.n;
            if (t == 1) s += (std::size_t)7 * (blk.flag[0] + 1) * (blk.flag[1] + 1) * (n > 2 ? n - 2 : 0);
            if (t == 2) s += (std::size_t)7 * (n > 1 ? n - 1 : 0);
            if (t == 3) s += (std::size_t)7 * blk.rows * (n > 2 ? n - 2 : 0);
            if (t == 4) s += (std::size_t)7 * blk.rows * (n > 1 ? n - 1 : 0);
        } else if (blk.rows == 0) {
            s += (std::size_t)7 * blk.n;
        } else {
            s += (std::size_t)blk.rows * (16 + 7 * blk.n);
        }
    }
    return s;
}

// ---- trace and digest ----
struct Trace {
    std::string s;
    void Add(const std::string& t) { s += t; s += '\n'; }
};

void TraceRun(Trace& t, const char* what, int rc, Rig& r, const RecordingView& v, const std::vector<int>& progress,
              const MemoryDlgFile& f)
{
    t.Add(StrFormat("== %s rc=%d", what, rc));
    for (const RegOp& op : r.bus->ops)
        t.Add(StrFormat("%c %04x %d f%d r%d", op.kind, op.handle, op.value, op.flags, op.row));
    for (auto& b : v.boxes) t.Add("box " + b);
    for (auto& l : v.log) t.Add("log " + l);
    for (auto& c : v.calls) t.Add("call " + c);
    for (int p : progress) t.Add(StrFormat("prog %d", p));
    for (auto& m : r.c.monitor.calls) t.Add("mon " + m);
    for (int ms : r.c.sleeps) t.Add(StrFormat("sleep %d", ms));
    t.Add(StrFormat("file %u open=%d close=%d", (unsigned)f.data.size(), f.IsOpen() ? 1 : 0, f.closeCount));
    t.s.append(f.data.begin(), f.data.end());
    t.Add("");
    r.bus->ops.clear();
    r.c.monitor.calls.clear();
    r.c.sleeps.clear();
}

std::string Digest(const std::string& s)
{
    unsigned long long h = 1469598103934665603ull;
    for (unsigned char ch : s) { h ^= ch; h *= 1099511628211ull; }
    return StrFormat("%016llx", h);
}

int DoSave(Rig& r, MemoryDlgFile& f, SaveView& v)
{
    CSaveDataDlg d(r.c.g, v, f);
    return d.SaveFromMonitor();
}
int DoLoad(Rig& r, MemoryDlgFile& f, LoadView& v)
{
    CLoadDataDlg d(r.c.g, v, f);
    return d.LoadToMonitor();
}

// One save on `src` and one load of that file on `dst`, both traced.
void SaveThenLoad(Trace& t, Rig& src, Rig& dst, MemoryDlgFile* out = nullptr)
{
    MemoryDlgFile f;
    SaveView sv;
    int rc = DoSave(src, f, sv);
    TraceRun(t, "save", rc, src, sv, sv.progress, f);
    MemoryDlgFile in;
    in.data = f.data;
    LoadView lv;
    rc = DoLoad(dst, in, lv);
    TraceRun(t, "load", rc, dst, lv, lv.progress, in);
    if (out) *out = f;
}

// ---- the scenarios (each builds its own rigs in `mode`) ----
std::string ScCr1Clean(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewCr1(m)), d(NewCr1(m));
    Fill(*s, 7); Fill(*d, 1234);
    SaveThenLoad(t, *s, *d);
    return t.s;
}
std::string ScG1Clean(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewG1(m)), d(NewG1(m));
    Fill(*s, 99); Fill(*d, 5);
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// S2: a failed read in a CR1 row block (Fact Free row 0, 0x0700), then Load of that file.
std::string ScCr1RowFail(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewCr1(m)), d(NewCr1(m));
    Fill(*s, 11); Fill(*d, 22);
    s->bus->failRead[FakeBus::Key(0x0700, 0)] = ECS_ERR_FORMAT;
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// G1 row block failure in the middle of a row (UMT-like block found by rows > 0).
std::string ScG1RowFail(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewG1(m)), d(NewG1(m));
    Fill(*s, 3); Fill(*d, 4);
    const StdBlock* sd = s->c.std.GetData();
    for (int b = 0; b < sd->count; ++b)
        if (sd->blocks[b].rows > 1 && sd->blocks[b].n > 3) {
            s->bus->failRead[FakeBus::Key(H(sd->blocks[b], 2), 1)] = ECS_ERR_NAK_BASE + 2;
            break;
        }
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// Comm error on a deferred write in CR1 Reg_16_1 (0x1203), the block with the Service Save post register.
std::string ScCr1LoadComm(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewCr1(m)), d(NewCr1(m));
    Fill(*s, 8);
    d->bus->failWriteAnyRow[0x1203] = ECS_ERR_COMM;
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// Comm error on CR1's FRUSH at the end of Load.
std::string ScCr1FrushComm(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewCr1(m)), d(NewCr1(m));
    Fill(*s, 9);
    d->bus->failWriteAnyRow[0x0001] = ECS_ERR_COMM;
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// SP1 (SLM1): a failed value read (=err= in the file), then a Load with a comm error on a value write.
std::string ScSlm1Sp1(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewSlm1(m)), d(NewSlm1(m));
    Fill(*s, 13); Fill(*d, 14);
    const StdMpuBlock* b = FindBlock(*s, "SP1");
    if (!b || b->n < 6) return "no SP1";
    s->bus->failReadAnyRow[H(*b, 3)] = ECS_ERR_NAK_BASE + 1;
    MemoryDlgFile f;
    SaveThenLoad(t, *s, *d, &f);   // clean load of the =err= file
    std::unique_ptr<Rig> d2(NewSlm1(m));
    d2->bus->failWriteF1[H(*b, 5)] = ECS_ERR_COMM;   // the SP1 write (Reg_8_1 holds the same handle)
    MemoryDlgFile in; in.data = f.data;
    LoadView lv;
    int rc = DoLoad(*d2, in, lv);
    TraceRun(t, "load-comm", rc, *d2, lv, lv.progress, in);
    return t.s;
}
// SP2 (ST21): selector read fails on Save and on Load, plus one value read failure (=err=).
std::string ScSt21Sp2(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewSt21(m)), d(NewSt21(m));
    Fill(*s, 17); Fill(*d, 18);
    const StdMpuBlock* b = FindBlock(*s, "SP2");
    if (!b || b->n < 3) return "no SP2";
    s->bus->failReadAnyRow[H(*b, 0)] = ECS_ERR_NAK_BASE + 4;
    s->bus->failReadAnyRow[H(*b, 2)] = ECS_ERR_FORMAT;
    d->bus->failReadAnyRow[H(*b, 0)] = ECS_ERR_TIMEOUT;
    SaveThenLoad(t, *s, *d);
    return t.s;
}
// SP2 (ST21): comm error on the selector read (Load), then on a value read (Save).
std::string ScSt21Comm(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewSt21(m)), d(NewSt21(m));
    Fill(*s, 19);
    const StdMpuBlock* b = FindBlock(*s, "SP2");
    if (!b || b->n < 3) return "no SP2";
    d->bus->failReadAnyRow[H(*b, 0)] = ECS_ERR_COMM;
    SaveThenLoad(t, *s, *d);
    std::unique_ptr<Rig> s2(NewSt21(m));
    s2->bus->failReadF1[H(*b, 1)] = ECS_ERR_COMM;   // the SP2 read (REG holds the same handle)
    MemoryDlgFile f;
    SaveView sv;
    int rc = DoSave(*s2, f, sv);
    TraceRun(t, "save-comm", rc, *s2, sv, sv.progress, f);
    return t.s;
}
// SP3/SP4 (M1_Box): selector reads fail, one value read fails, then a comm error on an SP3 value write.
std::string ScM1Sp34(Mode m)
{
    Trace t;
    std::unique_ptr<Rig> s(NewM1(m)), d(NewM1(m));
    Fill(*s, 23); Fill(*d, 24);
    const StdMpuBlock* b3 = FindBlock(*s, "SP3");
    const StdMpuBlock* b4 = FindBlock(*s, "SP4");
    if (!b3 || !b4 || b3->n < 4 || b4->n < 3) return "no SP3/SP4";
    s->bus->failReadAnyRow[H(*b3, 0)] = ECS_ERR_NAK_BASE + 5;
    s->bus->failReadAnyRow[H(*b4, 0)] = ECS_ERR_FORMAT;
    s->bus->failReadAnyRow[H(*b4, 2)] = ECS_ERR_FORMAT;
    d->bus->failReadAnyRow[H(*b3, 0)] = ECS_ERR_FORMAT;
    d->bus->failReadAnyRow[H(*b4, 0)] = ECS_ERR_NAK_BASE + 6;
    MemoryDlgFile f;
    SaveThenLoad(t, *s, *d, &f);
    std::unique_ptr<Rig> d2(NewM1(m));
    d2->bus->failWriteAnyRow[H(*b3, 3)] = ECS_ERR_COMM;
    MemoryDlgFile in; in.data = f.data;
    LoadView lv;
    int rc = DoLoad(*d2, in, lv);
    TraceRun(t, "load-comm", rc, *d2, lv, lv.progress, in);
    return t.s;
}

struct Scenario {
    const char* name;
    std::string (*run)(Mode);
    const char* golden;   // digest from the pre-change data_dlgs.cpp
};

const Scenario kScenarios[] = {
    {"cr1_clean", ScCr1Clean, "f30e12c755956880"},
    {"g1_clean", ScG1Clean, "6dabccb712571400"},
    {"cr1_row_fail", ScCr1RowFail, "83b41d5afffb2d77"},
    {"g1_row_fail", ScG1RowFail, "003a32f3805d599d"},
    {"cr1_load_comm", ScCr1LoadComm, "c6a0dd7e31a708b8"},
    {"cr1_frush_comm", ScCr1FrushComm, "b23bce89920b4e50"},
    {"slm1_sp1", ScSlm1Sp1, "f94586dd75295a9f"},
    {"st21_sp2", ScSt21Sp2, "2ce6d091f22030f1"},
    {"st21_comm", ScSt21Comm, "e78666e91c7ea5f8"},
    {"m1_sp34", ScM1Sp34, "f557eb7d147a720f"},
};

std::vector<std::size_t> WritesTo(const FakeBus& bus, WORD h)
{
    std::vector<std::size_t> r;
    for (std::size_t i = 0; i < bus.ops.size(); ++i)
        if (bus.ops[i].kind == 'W' && bus.ops[i].handle == h) r.push_back(i);
    return r;
}
bool HasBox(const RecordingView& v, const std::string& part)
{
    for (auto& b : v.boxes) if (b.find(part) != std::string::npos) return true;
    return false;
}

} // namespace

// ============================================================================================
// Strict OFF: identical to the original
// ============================================================================================
TEST(strict_default_is_off_on_dialog_bus)
{
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(NewCr1(Mode::Default));
    CHECK(r->c.ok);
    CHECK(!r->bus->GetStrictWrites());
}

TEST(strict_off_traces_match_pre_change_goldens)
{
    if (!HaveOriginal()) return;
    for (const Scenario& sc : kScenarios) {
        std::string a = sc.run(Mode::Default);
        std::string b = sc.run(Mode::Off);
        std::string da = Digest(a), db = Digest(b);
        if (da != sc.golden || db != sc.golden)
            std::printf("  %s: default %s off %s golden %s\n", sc.name, da.c_str(), db.c_str(), sc.golden);
        CHECK_STR(da, sc.golden);
        CHECK_STR(db, sc.golden);
    }
}

// ============================================================================================
// Clean round trips: byte-identical on both chassis in both modes (and identical between modes)
// ============================================================================================
static void CheckRoundTrip(Rig* (*make)(Mode), unsigned seed)
{
    std::string traceOff, traceOn;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(make(m)), d(make(m));
        CHECK(s->c.ok && d->c.ok);
        Fill(*s, seed);
        Fill(*d, seed + 1000);
        // A first Save settles the special-block selectors in the source (SP1 leaves them at
        // flag[0]/flag[1], and on SLM1 they are also registers of Reg_8_1), so the round trip is a fixed point.
        { MemoryDlgFile f0; SaveView v0; DoSave(*s, f0, v0); s->bus->ops.clear(); s->c.monitor.calls.clear(); s->c.sleeps.clear(); }
        Trace t;
        MemoryDlgFile f1;
        SaveThenLoad(t, *s, *d, &f1);
        CHECK_EQ(f1.data.size(), AlignedSize(s->c.std));
        // Save again from the restored monitor: same bytes.
        MemoryDlgFile f2;
        SaveView sv;
        CHECK_EQ(DoSave(*d, f2, sv), 1);
        CHECK(sv.boxes.empty());
        CHECK(f2.data == f1.data);
        (m == Mode::Off ? traceOff : traceOn) = t.s;
    }
    CHECK(traceOff == traceOn);   // no failure: the strict path sends and writes exactly the same
}

TEST(strict_roundtrip_cr1_3549_both_modes) { if (HaveOriginal()) CheckRoundTrip(NewCr1, 7); }
TEST(strict_roundtrip_g1_9186_both_modes) { if (HaveOriginal()) CheckRoundTrip(NewG1, 99); }
TEST(strict_roundtrip_special_blocks_both_modes)
{
    if (!HaveOriginal()) return;
    CheckRoundTrip(NewSlm1, 31);
    CheckRoundTrip(NewSt21, 32);
    CheckRoundTrip(NewM1, 33);
}

// ============================================================================================
// S2: a failed row-block read keeps the file aligned
// ============================================================================================
static void CheckRowFail(Rig* (*make)(Mode), WORD h, int row, unsigned seed)
{
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(make(m)), d(make(m));
        Fill(*s, seed);
        Fill(*d, seed + 500);
        s->bus->failRead[FakeBus::Key(h, row)] = ECS_ERR_FORMAT;
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        std::size_t want = AlignedSize(s->c.std);
        if (m == Mode::Off) {
            CHECK_EQ(f.data.size(), want - 7);   // ORIGINAL BUG kept
            continue;
        }
        CHECK_EQ(f.data.size(), want);
        std::string str(f.data.begin(), f.data.end());
        CHECK(str.find("=err=  ") != std::string::npos);
        // Load it: every register but the failed one gets the source value; the failed one is not written.
        std::map<long, int> before = d->bus->mem;
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        CHECK_EQ(DoLoad(*d, in, lv), 1);
        CHECK(lv.boxes.empty());
        int failedWrites = 0, diffs = 0;
        for (const RegOp& op : d->bus->ops)
            if (op.kind == 'W' && op.flags == 0 && op.handle == h && op.row == row) ++failedWrites;
        CHECK_EQ(failedWrites, 0);
        CHECK_EQ(d->bus->mem[FakeBus::Key(h, row)], before[FakeBus::Key(h, row)]);
        for (const RegOp& op : d->bus->ops) {
            if (op.kind != 'W' || op.flags != 0) continue;
            if (d->bus->mem[FakeBus::Key(op.handle, op.row)] != s->bus->mem[FakeBus::Key(op.handle, op.row)]) ++diffs;
        }
        CHECK_EQ(diffs, 0);
        bool passLogged = false;
        for (auto& l : lv.log) if (l.find(":=err= Pass") != std::string::npos) passLogged = true;
        CHECK(passLogged);
    }
}

TEST(strict_s2_row_read_error_keeps_file_aligned_cr1) { if (HaveOriginal()) CheckRowFail(NewCr1, 0x0700, 0, 11); }
TEST(strict_s2_row_read_error_keeps_file_aligned_g1)
{
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> probe(NewG1(Mode::Off));
    const StdBlock* sd = probe->c.std.GetData();
    for (int b = 0; b < sd->count; ++b)
        if (sd->blocks[b].rows > 1 && sd->blocks[b].n > 3) {
            CheckRowFail(NewG1, H(sd->blocks[b], 2), 1, 3);
            return;
        }
    CHECK(false);   // G1 has a row block
}

// ============================================================================================
// S3: no selector "restore" from a failed read
// ============================================================================================
TEST(strict_s3_sp2_selector_not_restored_after_failed_read)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewSt21(m)), d(NewSt21(m));
        Fill(*s, 41); Fill(*d, 42);
        const StdMpuBlock* b = FindBlock(*s, "SP2");
        CHECK(b != nullptr);
        if (!b) return;
        WORD h0 = H(*b, 0);
        s->bus->failReadAnyRow[h0] = ECS_ERR_NAK_BASE + 4;
        d->bus->failReadAnyRow[h0] = ECS_ERR_FORMAT;
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        CHECK_EQ(f.data.size(), AlignedSize(s->c.std));
        std::vector<std::size_t> w = WritesTo(*s->bus, h0);
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        CHECK_EQ(DoLoad(*d, in, lv), 1);
        std::vector<std::size_t> wl = WritesTo(*d->bus, h0);
        if (m == Mode::Off) {
            // ORIGINAL BUG: select flag[0], then "restore" 0 (nothing was read).
            CHECK_EQ(w.size(), 2u);
            if (w.size() == 2) CHECK_EQ(s->bus->ops[w[1]].value, 0);
            CHECK_EQ(wl.size(), 2u);
            CHECK(sv.boxes.empty());
        } else {
            CHECK_EQ(w.size(), 1u);    // only the selection
            if (!w.empty()) CHECK_EQ(s->bus->ops[w[0]].value, (int)b->flag[0]);
            CHECK_EQ(wl.size(), 1u);
            CHECK(HasBox(sv, "NOT restored"));
            CHECK(HasBox(lv, "NOT restored"));
            CHECK_EQ(sv.boxes.size(), 1u);
            CHECK_EQ(lv.boxes.size(), 1u);
        }
    }
}

TEST(strict_s3_sp3_sp4_selector_not_restored_after_failed_read)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewM1(m)), d(NewM1(m));
        Fill(*s, 51); Fill(*d, 52);
        const StdMpuBlock* b3 = FindBlock(*s, "SP3");
        const StdMpuBlock* b4 = FindBlock(*s, "SP4");
        CHECK(b3 && b4);
        if (!b3 || !b4) return;
        for (const StdMpuBlock* b : {b3, b4}) {
            s->bus->failReadAnyRow[H(*b, 0)] = ECS_ERR_FORMAT;
            d->bus->failReadAnyRow[H(*b, 0)] = ECS_ERR_NAK_BASE + 1;
        }
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        CHECK_EQ(f.data.size(), AlignedSize(s->c.std));
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        CHECK_EQ(DoLoad(*d, in, lv), 1);
        for (const StdMpuBlock* b : {b3, b4}) {
            WORD h0 = H(*b, 0);
            int first = (b == b3) ? 1 : 0;   // SP3 rows 1..rows, SP4 rows 0..rows-1
            for (FakeBus* bus : {static_cast<FakeBus*>(s->bus), static_cast<FakeBus*>(d->bus)}) {
                std::vector<std::size_t> w = WritesTo(*bus, h0);
                std::size_t rows = b->rows;
                if (m == Mode::Off) {
                    CHECK_EQ(w.size(), rows + 1);   // ORIGINAL BUG: + the "restore" of 0
                    if (w.size() == rows + 1) CHECK_EQ(bus->ops[w.back()].value, 0);
                } else {
                    CHECK_EQ(w.size(), rows);       // only the row selections
                    if (!w.empty()) CHECK_EQ(bus->ops[w.back()].value, first + (int)rows - 1);
                }
            }
        }
        if (m == Mode::On) {
            CHECK_EQ(sv.boxes.size(), 2u);
            CHECK_EQ(lv.boxes.size(), 2u);
            CHECK(HasBox(sv, "NOT restored") && HasBox(lv, "NOT restored"));
        } else {
            CHECK(sv.boxes.empty() && lv.boxes.empty());
        }
    }
}

TEST(strict_s3_good_selector_read_still_restored)
{
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> d(NewSt21(Mode::On)), s(NewSt21(Mode::On));
    Fill(*s, 61);
    const StdMpuBlock* b = FindBlock(*d, "SP2");
    CHECK(b != nullptr);
    if (!b) return;
    WORD h0 = H(*b, 0);
    d->bus->mem[FakeBus::Key(h0, d->bus->RowOf(h0))] = 3;
    MemoryDlgFile f;
    SaveView sv;
    CHECK_EQ(DoSave(*s, f, sv), 1);
    MemoryDlgFile in; in.data = f.data;
    LoadView lv;
    CHECK_EQ(DoLoad(*d, in, lv), 1);
    std::vector<std::size_t> w = WritesTo(*d->bus, h0);
    CHECK_EQ(w.size(), 2u);
    if (w.size() == 2) CHECK_EQ(d->bus->ops[w[1]].value, 3);
    CHECK(lv.boxes.empty());
}

// ============================================================================================
// S4: no write for an "=err=" entry in a special block
// ============================================================================================
TEST(strict_s4_special_block_err_entry_not_written)
{
    if (!HaveOriginal()) return;
    struct Case { Rig* (*make)(Mode); const char* prefix; int k; };
    const Case cases[] = {{NewSlm1, "SP1", 3}, {NewSt21, "SP2", 2}, {NewM1, "SP3", 3}, {NewM1, "SP4", 2}};
    for (const Case& cs : cases) {
        for (Mode m : {Mode::Off, Mode::On}) {
            std::unique_ptr<Rig> s(cs.make(m)), d(cs.make(m));
            Fill(*s, 71); Fill(*d, 72);
            const StdMpuBlock* b = FindBlock(*s, cs.prefix);
            CHECK(b != nullptr);
            if (!b) continue;
            WORD hk = H(*b, cs.k), hprev = H(*b, cs.k - 1);
            s->bus->failReadAnyRow[hk] = ECS_ERR_NAK_BASE + 7;
            MemoryDlgFile f;
            SaveView sv;
            CHECK_EQ(DoSave(*s, f, sv), 1);
            CHECK_EQ(f.data.size(), AlignedSize(s->c.std));   // special blocks already write =err=
            MemoryDlgFile in; in.data = f.data;
            LoadView lv;
            CHECK_EQ(DoLoad(*d, in, lv), 1);
            std::vector<std::size_t> w = WritesTo(*d->bus, hk);
            if (m == Mode::Off) {
                // ORIGINAL BUG: the previous register's value is written to hk.
                CHECK(!w.empty());
                int prev = s->bus->mem[FakeBus::Key(hprev, s->bus->RowOf(hprev))];
                for (std::size_t i : w) CHECK_EQ(d->bus->ops[i].value, prev);
            } else {
                CHECK(w.empty());
                bool pass = false;
                for (auto& l : lv.log) if (l.find(":=err= Pass") != std::string::npos) pass = true;
                CHECK(pass);
                CHECK(lv.boxes.empty());
            }
        }
    }
}

// ============================================================================================
// Comm error on Load: stop before any further write, no Service Save, say so
// ============================================================================================
static void CheckStoppedAtLastOp(Rig& d, WORD failed, LoadView& lv, int rc)
{
    CHECK_EQ(rc, 0);
    CHECK(!d.bus->ops.empty());
    if (!d.bus->ops.empty()) CHECK_EQ(d.bus->ops.back().handle, failed);   // nothing after the failing op
    CHECK(lv.boxes == std::vector<std::string>({CLoadDataDlg::kStrictCommStopText}));
    CHECK(d.c.monitor.calls == std::vector<std::string>({"SeqA"}));        // no sequence B
}

TEST(strict_load_comm_error_main_block_stops_without_service_save)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewCr1(m)), d(NewCr1(m));
        Fill(*s, 81);
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        d->bus->failWriteAnyRow[0x1203] = ECS_ERR_COMM;   // CR1 Reg_16_1, post register 0x0300 Service Save
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        CLoadDataDlg dlg(d->c.g, lv, in);
        int rc = dlg.LoadToMonitor();
        CHECK(WritesTo(*d->bus, 0x0300).empty());   // the original already stops here (no Service Save)
        if (m == Mode::Off) {
            CHECK_EQ(rc, 0);
            CHECK(lv.boxes == std::vector<std::string>({"Check RS232C line"}));
            CHECK(!dlg.CommAborted());
        } else {
            CheckStoppedAtLastOp(*d, 0x1203, lv, rc);
            CHECK(dlg.CommAborted());
        }
    }
}

TEST(strict_load_comm_error_on_frush_skips_sequence_b)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewG1(m)), d(NewG1(m));
        Fill(*s, 82);
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        d->bus->failWriteAnyRow[0x0001] = ECS_ERR_COMM;
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        int rc = DoLoad(*d, in, lv);
        if (m == Mode::Off) {
            CHECK_EQ(rc, 1);   // original: ignored, sequence B runs
            CHECK(d->c.monitor.calls == std::vector<std::string>({"SeqA", "SeqB"}));
        } else {
            CheckStoppedAtLastOp(*d, 0x0001, lv, rc);
        }
    }
}

TEST(strict_load_comm_error_sp1_no_post_register_no_further_block)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewSlm1(m)), d(NewSlm1(m));
        Fill(*s, 83);
        const StdMpuBlock* b = FindBlock(*s, "SP1");
        CHECK(b != nullptr);
        if (!b) return;
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        WORD hf = H(*b, 4);
        d->bus->failWriteF1[hf] = ECS_ERR_COMM;   // only the SP1 write (Reg_8_1 holds the same handle)
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        int rc = DoLoad(*d, in, lv);
        std::size_t failAt = 0;
        for (std::size_t i = 0; i < d->bus->ops.size(); ++i)
            if (d->bus->ops[i].handle == hf && d->bus->ops[i].flags == 1) { failAt = i; break; }
        bool postAfter = false;
        for (std::size_t i = failAt + 1; i < d->bus->ops.size(); ++i)
            if (b->postReg && d->bus->ops[i].handle == (WORD)b->postReg) postAfter = true;
        if (m == Mode::Off) {
            CHECK_EQ(lv.boxes.size(), 1u);
            CHECK(d->bus->ops.size() > failAt + 1);   // ORIGINAL BUG: it goes on writing
            if (b->postReg) CHECK(postAfter);           // ... including the post register
        } else {
            CHECK(!postAfter);
            CheckStoppedAtLastOp(*d, hf, lv, rc);
        }
    }
}

TEST(strict_load_comm_error_on_selector_read_writes_nothing_more)
{
    if (!HaveOriginal()) return;
    for (const char* prefix : {"SP2", "SP3", "SP4"}) {
        bool st21 = std::strcmp(prefix, "SP2") == 0;
        std::unique_ptr<Rig> s(st21 ? NewSt21(Mode::On) : NewM1(Mode::On));
        std::unique_ptr<Rig> d(st21 ? NewSt21(Mode::On) : NewM1(Mode::On));
        Fill(*s, 84);
        const StdMpuBlock* b = FindBlock(*s, prefix);
        CHECK(b != nullptr);
        if (!b) continue;
        MemoryDlgFile f;
        SaveView sv;
        CHECK_EQ(DoSave(*s, f, sv), 1);
        WORD h0 = H(*b, 0);
        d->bus->failReadAnyRow[h0] = ECS_ERR_COMM;
        MemoryDlgFile in; in.data = f.data;
        LoadView lv;
        int rc = DoLoad(*d, in, lv);
        CHECK(!d->bus->ops.empty());
        if (!d->bus->ops.empty()) {
            CHECK_EQ(d->bus->ops.back().kind, 'R');   // the failing selector read is the last op
            CHECK_EQ(d->bus->ops.back().handle, h0);
        }
        CHECK(WritesTo(*d->bus, h0).empty());
        CHECK_EQ(rc, 0);
        CHECK(lv.boxes == std::vector<std::string>({CLoadDataDlg::kStrictCommStopText}));
        CHECK(d->c.monitor.calls == std::vector<std::string>({"SeqA"}));
    }
}

TEST(strict_load_comm_error_sp3_value_write_stops)
{
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> s(NewM1(Mode::On)), d(NewM1(Mode::On));
    Fill(*s, 85);
    const StdMpuBlock* b = FindBlock(*s, "SP3");
    CHECK(b != nullptr);
    if (!b) return;
    MemoryDlgFile f;
    SaveView sv;
    CHECK_EQ(DoSave(*s, f, sv), 1);
    WORD hf = H(*b, 3);
    d->bus->failWriteF1[hf] = ECS_ERR_COMM;
    MemoryDlgFile in; in.data = f.data;
    LoadView lv;
    CheckStoppedAtLastOp(*d, hf, lv, DoLoad(*d, in, lv));
}

// Save side: a comm error inside a special block stops the whole Save when strict (no more selector writes).
TEST(strict_save_comm_error_in_special_block_stops)
{
    if (!HaveOriginal()) return;
    for (Mode m : {Mode::Off, Mode::On}) {
        std::unique_ptr<Rig> s(NewSt21(m));
        Fill(*s, 86);
        const StdMpuBlock* b = FindBlock(*s, "SP2");
        CHECK(b != nullptr);
        if (!b) return;
        WORD hf = H(*b, 1);
        s->bus->failReadF1[hf] = ECS_ERR_COMM;   // only the SP2 read (REG holds the same handle)
        MemoryDlgFile f;
        SaveView sv;
        CSaveDataDlg dlg(s->c.g, sv, f);
        int rc = dlg.SaveFromMonitor();
        CHECK(sv.boxes == std::vector<std::string>({"Check RS232C line"}));
        if (m == Mode::Off) {
            CHECK(!dlg.CommAborted());
            // The original goes on (SP2 is ST21's last block: FRUSH, close, sequence B) and reports success.
            CHECK_EQ(rc, 1);
            CHECK(s->c.monitor.calls == std::vector<std::string>({"SeqA", "PowerOn", "PowerOff", "SeqB"}));
        } else {
            CHECK_EQ(rc, 0);
            CHECK(dlg.CommAborted());
            CHECK(!s->bus->ops.empty());
            if (!s->bus->ops.empty()) CHECK_EQ(s->bus->ops.back().handle, hf);   // no FRUSH, no restore
            CHECK(s->c.monitor.calls == std::vector<std::string>({"SeqA", "PowerOn", "PowerOff"}));
        }
    }
}
