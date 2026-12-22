// Integration test bench (src/core/integ): SimMonitor, the C++/Python cross-check, end-to-end tests
// through the data load chain and CEcsBus, and golden traces. Run from the repo root (make test-integ).
//
// Environment:
//   WINDAS_PYTHON         interpreter for the cross-check (default "python"); if it can't run, the
//                         cross-check tests print SKIP.
//   WINDAS_UPDATE_GOLDEN  set (any value) to rewrite every golden log in tests/integ/golden from this build.
#include "minitest.h"
#include "ecs/ecs_bus.h"
#include "integ/golden_trace.h"
#include "integ/prc_hook.h"
#include "integ/sim_monitor.h"
#include "integ/sim_session.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace windas;
namespace fs = std::filesystem;

namespace {

const std::string kRoot = WINDAS_ORIGINAL;
const std::string kData = kRoot + "/data/";
const std::string kGoldenDir = "tests/integ/golden";

bool HaveOriginal()
{
    if (fs::exists(kRoot + "/mdlsel.ins") && fs::exists(kData + "CR1.ec2") && fs::exists(kData + "G1.bus"))
        return true;
    std::printf("  SKIP: %s not found\n", kRoot.c_str());
    return false;
}

Bytes H(const char* hex)
{
    Bytes b;
    std::istringstream is(hex);
    std::string w;
    while (is >> w) b.push_back(static_cast<BYTE>(std::strtol(w.c_str(), nullptr, 16)));
    return b;
}

Bytes WithSum(Bytes b)
{
    unsigned s = 0;
    for (BYTE x : b) s += x;
    b.push_back(static_cast<BYTE>(s));
    return b;
}

std::string ReadFile(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

bool WriteFile(const fs::path& p, const std::string& s)
{
    std::ofstream f(p, std::ios::binary);
    f << s;
    return static_cast<bool>(f);
}

#define CHECK_STR(a, b) do { std::string _x = (a), _y = (b); if (_x != _y) { \
    std::printf("  FAIL %s:%d: %s\n    got:  %s\n    want: %s\n", __FILE__, __LINE__, #a, _x.c_str(), _y.c_str()); \
    ++minitest::Failures(); } } while (0)

// Shows where two logs first differ.
void ReportDiff(const std::string& what, const std::string& a, const std::string& b)
{
    std::size_t i = 0;
    while (i < a.size() && i < b.size() && a[i] == b[i]) ++i;
    std::size_t from = i > 40 ? i - 40 : 0;
    std::printf("  %s differ at byte %zu (sizes %zu / %zu)\n    a: ...%s\n    b: ...%s\n", what.c_str(), i,
                a.size(), b.size(), a.substr(from, 100).c_str(), b.substr(from, 100).c_str());
}

// ---------------------------------------------------------------- Python fake runner
fs::path TempDir()
{
    fs::path d = fs::temp_directory_path() / "windas_integ";
    std::error_code ec;
    fs::create_directories(d, ec);
    return d;
}

std::string Python()
{
    const char* p = std::getenv("WINDAS_PYTHON");
    return p && *p ? p : "python";
}

#ifdef _WIN32
const char* kNull = "NUL";
#else
const char* kNull = "/dev/null";
#endif

bool PythonAvailable()
{
    static int state = -1;
    if (state < 0) {
        std::string cmd = Python() + " -I -c \"import json\" >" + kNull + " 2>&1";
        state = std::system(cmd.c_str()) == 0 ? 1 : 0;
        if (!state) std::printf("  (python not runnable as '%s'; set WINDAS_PYTHON)\n", Python().c_str());
    }
    return state == 1;
}

struct PyRun {
    bool ran = false;
    std::string log;
    std::string memory;
};

// Runs a session script through tools/fake_monitor.py via tests/integ/run_fake.py.
PyRun RunPythonFake(const std::string& cmdFile, int type, const std::string& script, const std::string& tag)
{
    PyRun r;
    fs::path d = TempDir();
    fs::path sp = d / (tag + ".script"), lp = d / (tag + ".py.log"), mp = d / (tag + ".py.json");
    WriteFile(sp, script);
    std::error_code ec;
    fs::remove(lp, ec);
    fs::remove(mp, ec);
    std::string cmd = Python() + " -I tests/integ/run_fake.py \"" + cmdFile + "\" --type " + std::to_string(type) +
                      " --script \"" + sp.string() + "\" --log \"" + lp.string() + "\" --memory-out \"" +
                      mp.string() + "\"";
    int rc = std::system(cmd.c_str());
    if (rc != 0) {
        std::printf("  FAIL: run_fake.py exited with %d: %s\n", rc, cmd.c_str());
        ++minitest::Failures();
        return r;
    }
    r.ran = true;
    r.log = ReadFile(lp);
    r.memory = ReadFile(mp);
    return r;
}

// Compares a SimMonitor session with the Python fake on the same script: log bytes and memory file bytes.
void CrossCheck(SimMonitor& sim, const std::string& tag)
{
    if (!PythonAvailable()) {
        std::printf("  SKIP cross-check %s\n", tag.c_str());
        return;
    }
    PyRun py = RunPythonFake(sim.CommandFile(), sim.Type(), sim.Script(), tag);
    if (!py.ran) return;
    if (py.log != sim.Log()) {
        ReportDiff(tag + ": C++ / Python logs", sim.Log(), py.log);
        ++minitest::Failures();
    }
    fs::path mine = TempDir() / (tag + ".cpp.json");
    CHECK(sim.SaveMemory(mine.string()));
    std::string cm = ReadFile(mine);
    if (cm != py.memory) {
        ReportDiff(tag + ": C++ / Python memory JSON", cm, py.memory);
        ++minitest::Failures();
    }
}

} // namespace

// ================================================================ SimMonitor unit tests
TEST(sim_loads_tables_like_python)
{
    if (!HaveOriginal()) return;
    SimMonitor cr1, g1;
    CHECK(cr1.LoadCommandFile(kData + "CR1.ec2"));
    CHECK(g1.LoadCommandFile(kData + "G1.bus"));
    CHECK_EQ(cr1.Type(), 2);
    CHECK_EQ(g1.Type(), 1);
    CHECK_EQ(cr1.Commands().size(), 40u);
    CHECK_EQ(g1.Commands().size(), 43u);
    CHECK_STR(cr1.Commands()[28].name, "REG_8_1_wrt(8)");
    CHECK_STR(cr1.SpaceOf(28), "01 01");
    CHECK_STR(cr1.SpaceOf(29), "01 01");
    CHECK_STR(cr1.SpaceOf(10), "12 63");
    CHECK_STR(g1.SpaceOf(2), "10");
    CHECK_STR(g1.SpaceOf(3), "10");
    CHECK_STR(g1.SpaceOf(6), "21 00");
    SimMonitor none;
    CHECK(!none.LoadCommandFile(kData + "no_such.ec2"));
}

TEST(sim_cr1_packets_match_python_vectors)
{
    if (!HaveOriginal()) return;
    SimMonitor m;
    m.LoadCommandFile(kData + "CR1.ec2");
    // tools/test_fake_monitor.py vectors
    CHECK(m.HandlePacket(H("F1 07 01 01 10 80 8A")) == H("50 03 53"));
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 10 01"))) == WithSum(H("50 04 80")));
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 11 01"))) == WithSum(H("50 04 00")));
    CHECK(m.HandlePacket(WithSum(H("F1 08 02 0A 0A 12 34"))) == H("50 03 53"));
    CHECK(m.HandlePacket(WithSum(H("F0 07 02 0A 0A 01"))) == WithSum(H("50 05 12 34")));
    m.NakNext(0x05);
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 01 01"))) == H("60 04 05 69"));
    m.SetNak(29, 7);
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 01 01"))) == WithSum(H("60 04 07")));
    m.ClearNak(29);
    CHECK(m.HandlePacket(H("F1 07 01 01 10 80 8B")).empty());          // bad checksum: no reply
    m.SetUnknownNak(1);
    CHECK(m.HandlePacket(H("F1 07 01 01 10 80 8B")) == H("60 04 01 65"));
    m.DropNext();
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 01 01"))).empty());
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 01 01"))) == WithSum(H("50 04 00")));
    m.BadChecksumNext();
    CHECK(m.HandlePacket(WithSum(H("F0 07 01 01 10 01"))) == H("50 04 80 D5"));   // D4 ^ 1
    CHECK_EQ(m.History().size(), 12u);
    CHECK_EQ(m.History()[0].cmdId, 28);
    CHECK_EQ(m.History()[0].a, 0x10);
    CHECK_EQ(m.History()[7].cmdId, -1);
}

TEST(sim_stream_and_log_text)
{
    if (!HaveOriginal()) return;
    SimMonitor m;
    m.LoadCommandFile(kData + "CR1.ec2");
    Bytes stream = H("F1 07 01 01 10 80 8A");
    Bytes rd = WithSum(H("F0 07 01 01 10 01"));
    stream.insert(stream.end(), rd.begin(), rd.end());
    Bytes out = m.Feed(Bytes(stream.begin(), stream.begin() + 3));
    Bytes o2 = m.Feed(Bytes(stream.begin() + 3, stream.begin() + 9));
    Bytes o3 = m.Feed(Bytes(stream.begin() + 9, stream.end()));
    out.insert(out.end(), o2.begin(), o2.end());
    out.insert(out.end(), o3.begin(), o3.end());
    CHECK(out == H("50 03 53 50 04 80 D4"));
    CHECK_STR(m.Log(), "f1,07,01,01,10,80,8a,=> 50,03,53,\r\nf0,07,01,01,10,01,0a,=> 50,04,80,d4,\r\n");
    // ECS2 resync on an impossible length byte
    m.ClearLog();
    m.Feed(H("00 01"));
    CHECK_STR(m.Log(), "00,=> ");

    SimMonitor g;
    g.LoadCommandFile(kData + "G1.bus");
    Bytes r = g.Feed(H("09 10 20"));
    Bytes r2 = g.Feed(H("FF 81 01 10 7E 00 10 7E 7E 01 FF"));
    r.insert(r.end(), r2.begin(), r2.end());
    CHECK(r == H("50 00 00 00 00 FF 90 50 FF"));
    CHECK_STR(g.Log(), "09,10,20,ff,=> 50,00,00,00,00,ff,\r\n81,01,10,7e,00,10,7e,7e,01,ff,=> 90,50,ff,\r\n");
    // G1 nibble round trips (test_fake_monitor.py)
    CHECK(g.HandlePacket(H("01 10 20 01 02 03 04 FF")) == H("50 FF"));
    CHECK(g.HandlePacket(H("09 10 20 FF")) == H("50 01 02 03 04 FF"));
    g.HandlePacket(H("01 20 33 0A 05 FF"));
    CHECK(g.HandlePacket(H("09 20 33 FF")) == H("50 0A 05 FF"));
    CHECK(g.HandlePacket(H("01 99 FF")).empty());
    g.NakNext(3);   // ECS has no NAK: ignored
    CHECK(g.HandlePacket(H("09 20 33 FF")) == H("50 0A 05 FF"));
}

TEST(sim_memory_json)
{
    if (!HaveOriginal()) return;
    SimMonitor m;
    m.LoadCommandFile(kData + "CR1.ec2");
    CHECK_STR(m.MemoryJson(), "{\n \"default\": 0,\n \"cells\": {}\n}");
    m.HandlePacket(WithSum(H("F1 08 02 0A 0A BE EF")));
    CHECK_STR(m.MemoryJson(), "{\n \"default\": 0,\n \"cells\": {\n  \"02 0A:0:10\": 190,\n  \"02 0A:0:11\": 239\n }\n}");
    fs::path p = TempDir() / "mem_roundtrip.json";
    CHECK(m.SaveMemory(p.string()));
    SimMonitor m2;
    m2.LoadCommandFile(kData + "CR1.ec2");
    CHECK(m2.LoadMemory(p.string()));
    CHECK(m2.HandlePacket(WithSum(H("F0 07 02 0A 0A 01"))) == WithSum(H("50 05 BE EF")));
    // Python's int(v) & 0xFF, extra keys ignored, default not masked
    CHECK(m2.ParseMemoryJson("{\"x\": [1, 2], \"cells\": {\"01 01:0:1\": \"300\", \"01 01:0:2\": -1}, \"default\": 513}"));
    CHECK_EQ(m2.Cells()["01 01:0:1"], 300 & 0xFF);
    CHECK_EQ(m2.Cells()["01 01:0:2"], 0xFF);
    CHECK_EQ(m2.DefaultByte(), 513);
    CHECK(!m2.ParseMemoryJson("{\"cells\": "));
    // address past 0xFF is not wrapped (Python: addr + i)
    m2.Poke("01 01", 0xFF, Bytes{1, 2});
    CHECK_EQ(m2.Cells().count("01 01:0:256"), 1u);
    // scripted values: successive reads
    SimMonitor m3;
    m3.LoadCommandFile(kData + "CR1.ec2");
    m3.ScriptValues("01 01", 0, 0x10, Bytes{7, 8});
    CHECK(m3.HandlePacket(WithSum(H("F0 07 01 01 10 01"))) == WithSum(H("50 04 07")));
    CHECK(m3.HandlePacket(WithSum(H("F0 07 01 01 10 01"))) == WithSum(H("50 04 08")));
    CHECK(m3.HandlePacket(WithSum(H("F0 07 01 01 10 01"))) == WithSum(H("50 04 08")));
}

TEST(sim_script_replays_itself)
{
    if (!HaveOriginal()) return;
    SimMonitor a;
    a.LoadCommandFile(kData + "CR1.ec2");
    a.SetDefaultByte(3);
    a.Poke("01 05", 0x28, Bytes{0x44});
    a.NakNext(5);
    a.Feed(WithSum(H("F0 07 01 05 28 01")));
    a.Feed(WithSum(H("F0 07 01 05 28 01")));
    a.DropNext();
    a.Feed(WithSum(H("F1 07 01 05 28 99")));
    a.BadChecksumNext();
    a.Feed(WithSum(H("F0 07 01 05 29 01")));
    SimMonitor b;
    b.LoadCommandFile(kData + "CR1.ec2");
    std::string err;
    CHECK(b.RunScript(a.Script(), &err));
    if (!err.empty()) std::printf("  %s\n", err.c_str());
    CHECK_STR(b.Log(), a.Log());
    CHECK_STR(b.MemoryJson(), a.MemoryJson());
    CHECK_STR(b.Script(), a.Script());
    CHECK(!b.RunScript("bogus 1", &err));
}

TEST(sim_as_transport_under_cecsbus)
{
    if (!HaveOriginal()) return;
    // Plain CEcsMonitor over SimMonitor (no data chain): the transport side works byte by byte.
    EcsSetType(2);
    SimMonitor sim;
    sim.LoadCommandFile(kData + "CR1.ec2");
    {
        CEcsMonitor bus(&sim);
        CHECK(bus.LoadFile(kData + "CR1.ec2"));
        CHECK_EQ(bus.WriteReg(0x1128, 0x80, 1), 1);
        int v = 0;
        CHECK_EQ(bus.ReadReg(0x1128, v, 1), 1);
        CHECK_EQ(v, 0x80);
        CHECK_EQ(sim.LastBaud(), 9600u);
        CHECK_EQ(sim.LastTimeoutMs(), 3000u);
        // BCM (0x0401): timeout class 6 -> the port goes to 20000 ms for the call
        int before = sim.ConfigureCount();
        bus.WriteReg(0x0401, 1, 1);
        CHECK_EQ(sim.ConfigureCount(), before + 2);
        CHECK_EQ(sim.LastTimeoutMs(), 3000u);
    }
    CHECK_STR(sim.Log().substr(0, 35), "f1,07,01,05,28,80,a6,=> 50,03,53,\r\n");
}

// ================================================================ cross-check C++ / Python
// Every complete command of the table, random A/B/data, plus faults and garbage, through both fakes.
static void FuzzSession(const std::string& file, int type, const std::string& tag)
{
    EcsSetType(type);
    SimMonitor sim;
    CHECK(sim.LoadCommandFile(kData + file));
    unsigned seed = 12345;
    auto rnd = [&seed]() { seed = seed * 1103515245u + 12345u; return (seed >> 16) & 0x7FFF; };
    {
        CEcsMonitor bus(&sim);
        bus.LoadFile(kData + file);
        BYTE data[kEcsBufSize] = {}, reply[kEcsBufSize] = {};
        sim.SetDefaultByte(0x11);
        for (int round = 0; round < 6; ++round) {
            for (int id = 1; id < bus.GetCommandCount(); ++id) {
                for (BYTE& d : data) d = static_cast<BYTE>(rnd());
                if (type == 1)   // ECS: a whole 0xFF data byte would end the packet early (ORIGINAL BUG)
                    for (BYTE& d : data) if (d == 0xFF) d = 0xFE;
                BYTE a = static_cast<BYTE>(rnd() % 0x40), b = static_cast<BYTE>(rnd() % 4);
                int f = rnd() % 16;
                if (f == 0) sim.NakNext(static_cast<int>(rnd() % 0x20));
                if (f == 1) sim.DropNext();
                if (f == 2) sim.BadChecksumNext();
                if (f == 3) sim.SetNak(id, 0x0E);
                if (f == 4) sim.ClearNak(id);
                if (f == 5) sim.Poke(sim.SpaceOf(id), a, Bytes{BYTE(rnd()), BYTE(rnd())}, b);
                if (f == 6) sim.SetUnknownNak(2);
                if (f == 7) sim.ClearUnknownNak();
                bus.Transact(id, a, b, data, reply);
            }
            // garbage: unknown packets and (ECS2) a resync
            if (type == 2) {
                for (BYTE x : WithSum(H("F7 05 01 02"))) sim.WriteByte(x);
                for (BYTE x : H("00 02 F0 07 01 01 10 01 0A")) sim.WriteByte(x);
            } else {
                for (BYTE x : H("01 99 FF 09 10 20 0F FF")) sim.WriteByte(x);
            }
        }
    }
    CrossCheck(sim, tag);
}

TEST(crosscheck_cr1_fuzz_session)
{
    if (!HaveOriginal()) return;
    FuzzSession("CR1.ec2", 2, "fuzz_cr1");
}

TEST(crosscheck_g1_fuzz_session)
{
    if (!HaveOriginal()) return;
    FuzzSession("G1.bus", 1, "fuzz_g1");
}

TEST(crosscheck_memory_file_start)
{
    if (!HaveOriginal()) return;
    // A session that starts from a memory JSON: loaded cells become part of the script.
    SimMonitor sim;
    sim.LoadCommandFile(kData + "CR1.ec2");
    CHECK(sim.ParseMemoryJson("{\"default\": 7, \"cells\": {\"01 05:0:40\": 200, \"02 0A:0:3\": 18}}"));
    sim.Feed(WithSum(H("F0 07 01 05 28 01")));
    sim.Feed(WithSum(H("F0 07 02 0A 03 01")));
    sim.Feed(WithSum(H("F0 07 01 05 29 01")));
    CHECK(sim.Log().find("50,04,c8,1c,") != std::string::npos);
    CrossCheck(sim, "memfile_cr1");
}

// ================================================================ end to end (data chain + CEcsBus)
TEST(e2e_models_select_through_data_chain)
{
    if (!HaveOriginal()) return;
    struct M { const char* base; const char* bus; int type; WORD contrast; } models[] = {
        {"3549", "CR1.ec2", 2, 0x1128}, {"9328", "CR1.ec2", 2, 0x1128}, {"9186", "G1.bus", 1, 0x02B9}};
    for (const M& m : models) {
        SimSession s;
        CHECK(s.Open(kRoot, m.base));
        if (!s.Error().empty()) { std::printf("  %s\n", s.Error().c_str()); continue; }
        CHECK_STR(s.Model().files.busFile, m.bus);
        CHECK_EQ(static_cast<int>(s.Model().ecsType), m.type);
        CHECK_EQ(EcsGetType(), m.type);
        CHECK_EQ(s.Monitor().Type(), m.type);
        // CONTRAST is the first entry of the chassis item table (chs+0x12c)
        CHECK_EQ(static_cast<WORD>(s.Chs().GetData()->items[CHS_ITEM_CONTRAST / 2]), m.contrast);
        WORD h = 0;
        CHECK(s.FindReg("CONTRAST", h));
        CHECK_EQ(h, m.contrast);
        // write, read back, memory holds the value at the register's address
        int value = (m.type == 1) ? 0x0155 : 0xA5;
        CHECK_EQ(s.Registers().WriteReg(h, value, 1), 1);
        int v = 0;
        CHECK_EQ(s.Registers().ReadReg(h, v, 1), 1);
        CHECK_EQ(v, value);
        const EcsReg* reg = s.Bus().GetRegPtr(s.Bus().GetBlockStart(h >> 8) + (h & 0xFF));
        Bytes cell = s.Monitor().Peek(s.WriteSpace(h), reg->WArgA(), m.type == 1 ? 2 : 1, s.GroupArgB(h));
        if (m.type == 1) CHECK(cell == Bytes({0x01, 0x55}));
        else CHECK(cell == Bytes({0xA5}));
        CHECK_STR(s.ReadSpace(h), s.WriteSpace(h));
        // both sides log the same bytes when every packet is answered
        CHECK_STR(s.WinLog(), s.Monitor().Log());
        CHECK(!s.WinLog().empty());
    }
}

TEST(e2e_error_paths_and_boxes)
{
    if (!HaveOriginal()) return;
    SimSession s;
    CHECK(s.Open(kRoot, "3549"));
    if (!s.Error().empty()) return;
    WORD h = 0x1128;
    int v = 0;
    s.Monitor().NakNext(0x05, 2);
    CHECK_EQ(s.Registers().ReadReg(h, v, 1), ECS_ERR_NAK_BASE + 5);
    CHECK_EQ(s.Boxes().size(), 1u);
    if (!s.Boxes().empty()) CHECK_STR(s.Boxes().back(), "ECS2 ERROR Code :05");
    s.Monitor().DropNext(2);
    CHECK_EQ(s.Registers().ReadReg(h, v, 1), ECS_ERR_COMM);
    CHECK_EQ(s.Boxes().size(), 2u);
    // a timeout leaves the stale buffer byte in WinDAS's log and nothing in the monitor's
    CHECK(s.WinLog() != s.Monitor().Log());
    CHECK(s.WinLog().find("01,26,=> 60,f0,07") != std::string::npos);
    s.Monitor().DropNext(1);    // first try lost, retry answered
    CHECK_EQ(s.Registers().WriteReg(h, 0x42, 1), 1);
    CHECK(s.Monitor().Peek("01 05", 0x28, 1) == Bytes({0x42}));
    CHECK_EQ(s.Boxes().size(), 2u);
}

// ================================================================ golden traces
TEST(golden_traces)
{
    if (!HaveOriginal()) return;
    const bool update = std::getenv("WINDAS_UPDATE_GOLDEN") != nullptr;
    std::vector<fs::path> files;
    for (const auto& e : fs::directory_iterator(kGoldenDir))
        if (e.path().extension() == ".txt") files.push_back(e.path());
    std::sort(files.begin(), files.end());
    CHECK(files.size() >= 6u);
    for (const fs::path& p : files) {
        GoldenFile g;
        g.name = p.stem().string();
        std::string err;
        if (!ParseGolden(ReadFile(p), g, &err)) {
            std::printf("  FAIL %s: %s\n", g.name.c_str(), err.c_str());
            ++minitest::Failures();
            continue;
        }
        GoldenResult r = RunGolden(g, kRoot);
        for (const auto& e : r.errors) std::printf("  FAIL %s: %s\n", g.name.c_str(), e.c_str());
        if (!r.ok) ++minitest::Failures();
        if (g.mode == "sim") {
            if (!r.timeouts && r.simLog != r.winLog) {
                ReportDiff(g.name + ": WinDAS log / SimMonitor log", r.winLog, r.simLog);
                ++minitest::Failures();
            }
            // the same session through the Python fake
            if (PythonAvailable() && r.ok) {
                PyRun py = RunPythonFake(r.busPath, r.ecsType, r.script, "golden_" + g.name);
                if (py.ran && py.log != r.simLog) {
                    ReportDiff(g.name + ": C++ / Python monitor logs", r.simLog, py.log);
                    ++minitest::Failures();
                }
            }
        }
        if ((update || !g.hasLog) && g.mode == "sim" && r.ok) {
            WriteFile(p, FormatGolden(g, r.winLog));
            std::printf("  golden %s: %s (%zu bytes)\n", g.name.c_str(), g.hasLog ? "rewritten" : "generated",
                        r.winLog.size());
        } else if (!g.hasLog) {
            std::printf("  FAIL %s: no log to compare with\n", g.name.c_str());
            ++minitest::Failures();
        } else if (r.winLog != g.log) {
            ReportDiff(g.name + ": golden / this build", g.log, r.winLog);
            ++minitest::Failures();
        }
    }
}

TEST(golden_log_parser_and_replay)
{
    if (!HaveOriginal()) return;
    SimMonitor cr1;
    cr1.LoadCommandFile(kData + "CR1.ec2");
    // write ok, then a read that timed out on its first byte (stale 0x50 logged), then the retry
    std::string log = "f1,07,01,05,28,80,a6,=> 50,03,53,\r\n"
                      "f0,07,01,05,28,01,26,=> 50,f0,07,01,05,28,01,26,=> 50,04,80,d4,\r\n";
    std::vector<LogExchange> ex;
    std::string err;
    CHECK(ParseWinLog(log, cr1, ex, &err));
    CHECK_EQ(ex.size(), 3u);
    if (ex.size() == 3) {
        CHECK(ex[1].send == WithSum(H("F0 07 01 05 28 01")));
        CHECK(!ex[1].complete);
        CHECK(ex[1].reply.empty());
        CHECK(ex[1].logged == H("50"));
        CHECK(ex[2].complete);
        CHECK(ex[2].reply == H("50 04 80 D4"));
    }
    CHECK(!ParseWinLog("zz,", cr1, ex, &err));
    CHECK(!ParseWinLog("\r\n", cr1, ex, &err));

    GoldenFile g;
    CHECK(ParseGolden("# model: 3549\n# mode: replay\n# step: write CONTRAST 0x80\n"
                      "# step: drop 1\n# step: read CONTRAST expect=0x80\n# --- log ---\n" + log, g, &err));
    CHECK(g.hasLog);
    CHECK_EQ(g.steps.size(), 3u);
    GoldenResult r = RunGolden(g, kRoot);
    for (const auto& e : r.errors) std::printf("  %s\n", e.c_str());
    CHECK(r.ok);
    CHECK_STR(r.winLog, log);
    // a build that sends something else is caught
    GoldenFile bad = g;
    bad.steps = {"write CONTRAST 0x81", "read CONTRAST"};
    GoldenResult rb = RunGolden(bad, kRoot);
    CHECK(!rb.ok);
    CHECK(rb.winLog != log);
}

// ================================================================ procedure engine hook
TEST(prc_hook_active)
{
    // PRC HOOK is active (prc is in AREA_DEPS_integ): every CR1/G1 procedure runs in
    // tests/integ/test_prc_runs.cpp; this only checks the hook end to end on one short procedure.
    CHECK(kIntegHasPrc);
    if (!HaveOriginal()) return;
    SimSession s;
    CHECK(s.Open(kRoot, "3549"));
    PrcSimResult r = RunProcedureOnSim(s, kRoot + "/WinDAS/CR1/cr1_fin_ibm.prc", std::vector<int>{});
    CHECK_EQ(r.status, (int)PRC_RUN_COMPLETED);
    CHECK(!r.regs.empty());
    CHECK(!s.WinLog().empty());
}

