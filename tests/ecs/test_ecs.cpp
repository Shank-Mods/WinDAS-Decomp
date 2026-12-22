// Tests for the ECS protocol stack (src/core/ecs). Run from the repo root (make test-ecs).
// Uses the original data files (CR1.ec2, G1.bus) and docs/dump_*_cmds.txt; tests that need them skip
// with a note if they are missing. No real COM port is touched: everything goes through FakeTransport.
#include "minitest.h"
#include "fake_transport.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

using namespace windas;
using windas_test::FakeTransport;

namespace {

const std::string kData = std::string(WINDAS_ORIGINAL) + "/data/";

struct Rig {
    FakeTransport port;
    std::unique_ptr<CEcsMonitor> bus;
    std::vector<std::string> boxes;
    bool ok = false;

    Rig(const std::string& file, int type)
    {
        EcsSetType(type);
        EcsSetMessageBoxHandler([this](const std::string& s) { boxes.push_back(s); });
        bus.reset(new CEcsMonitor(&port));
        ok = bus->LoadFile(kData + file) != 0;
        if (!ok) std::printf("  SKIP: %s%s not found\n", kData.c_str(), file.c_str());
        port.ClearLog();
    }
    ~Rig()
    {
        EcsSetMessageBoxHandler(nullptr);
        EcsSetLogCapture(nullptr);
        EcsSetLogging(0);
    }
};

BYTE Sum8(const Bytes& b)
{
    unsigned s = 0;
    for (BYTE x : b) s += x;
    return static_cast<BYTE>(s);
}

Bytes WithSum(Bytes b)
{
    b.push_back(Sum8(b));
    return b;
}

std::string Hex(const Bytes& b)
{
    std::string s;
    char t[4];
    for (BYTE x : b) {
        std::snprintf(t, sizeof t, "%02X ", x);
        s += t;
    }
    return s;
}

#define CHECK_BYTES(a, b) do { Bytes _x = (a), _y = (b); if (_x != _y) { \
    std::printf("  FAIL %s:%d: %s\n    got      %s\n    expected %s\n", __FILE__, __LINE__, #a, \
                Hex(_x).c_str(), Hex(_y).c_str()); ++minitest::Failures(); } } while (0)

// Command names and modes from docs/dump_<chassis>_cmds.txt (written by tools/ecs_cmds.py):
// rows "  id  name(20 chars)  mode  send -> reply" after the "--- commands:" line.
struct DumpCmd { int id; std::string name; int mode; };
std::vector<DumpCmd> ReadDump(const std::string& path)
{
    std::vector<DumpCmd> out;
    std::ifstream f(path);
    std::string line;
    bool in = false;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind("--- commands:", 0) == 0) { in = true; std::getline(f, line); continue; }
        if (!in) continue;
        if (line.rfind("---", 0) == 0) break;
        if (line.size() < 32) continue;
        DumpCmd c;
        c.id = std::stoi(line.substr(0, 4));
        std::string name = line.substr(6, 20);
        while (!name.empty() && name.back() == ' ') name.pop_back();
        c.name = name;
        c.mode = std::stoi(line.substr(26, 5));
        out.push_back(c);
    }
    return out;
}

struct PacketCase {
    const char* file;
    int type, cmd, argA, argB;
    Bytes data, send, reply, replyData;
};
const PacketCase kPacketCases[] = {
#include "expected_packets.inc"
};

} // namespace

// ---------------------------------------------------------------------------------------------
// Loading
// ---------------------------------------------------------------------------------------------

TEST(load_cr1_ec2)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    CHECK_EQ(b.GetCommandCount(), 40);
    CHECK_EQ(b.GetGroupCount(), 17);
    CHECK_EQ(b.GetBlockCount(), 19);
    CHECK_EQ(b.GetRegCount(), 682);
    auto dump = ReadDump("docs/dump_cr1_cmds.txt");
    CHECK_EQ(dump.size(), 40u);
    for (const auto& d : dump) {
        EcsCommand c = b.GetCommand(d.id);
        if (c.Name() != d.name) std::printf("  cmd %d: '%s' vs dump '%s'\n", d.id, c.Name().c_str(), d.name.c_str());
        CHECK(c.Name() == d.name);
        CHECK_EQ(static_cast<int>(c.Mode()), d.mode);
    }
    // Spot checks against docs/notes_cmdtable.md
    CHECK_EQ(b.GetBlockStart(0x0D), 222);
    CHECK_EQ(b.GetBlockStart(0x12), 665);
    CHECK(std::string(b.GetRegName(0x1128)) == "CONTRAST");
    CHECK(std::string(b.GetRegName(0x1129)) == "BRIGHTNESS");
    CHECK(std::string(b.GetRegName(0x0200)) == "#Power On");
    CHECK(std::string(b.GetBlock(0x12)->Name()) == "Reg_16_1");
    EcsReg contrast = b.GetReg(647);
    CHECK_EQ(contrast.WCmd(), 36);
    CHECK_EQ(contrast.WArgA(), 0x28);
    CHECK_EQ(contrast.RCmd(), 37);
    CHECK_EQ(contrast.Group(), 14);
    CHECK_EQ(b.GetRegMax(0x1128), 255);
    CHECK_EQ(b.GetRegMin(0x1128), 0);
    CHECK_EQ(b.GetRegMax(0x0903), 32000);   // UMT_H Fre: group 6 R_W (16)
    int v = 300;
    CHECK_EQ(b.ClampToRange(647, &v), 2);
    CHECK_EQ(v, 255);
    CHECK((b.GetGroup(15).Flags() & 4) != 0);   // Reg 16(0-65000) is 16-bit
    CHECK_EQ(b.GetGroup(16).TimeoutClass(), 6); // SW (8) 40s
}

TEST(load_g1_bus)
{
    Rig r("G1.bus", 1);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    CHECK_EQ(b.GetCommandCount(), 43);
    CHECK_EQ(b.GetGroupCount(), 42);
    CHECK_EQ(b.GetBlockCount(), 14);
    CHECK_EQ(b.GetRegCount(), 469);
    auto dump = ReadDump("docs/dump_g1_cmds.txt");
    CHECK_EQ(dump.size(), 43u);
    for (const auto& d : dump) {
        EcsCommand c = b.GetCommand(d.id);
        if (c.Name() != d.name) std::printf("  cmd %d: '%s' vs dump '%s'\n", d.id, c.Name().c_str(), d.name.c_str());
        CHECK(c.Name() == d.name);
        CHECK_EQ(static_cast<int>(c.Mode()), d.mode);
    }
    CHECK(std::string(b.GetRegName(0x02B9)) == "CONTRAST");
    CHECK_EQ(b.GetGroup(9).Min(), -128);
}

TEST(load_missing_file_returns_zero)
{
    FakeTransport port;
    std::unique_ptr<CEcsBus> b(new CEcsBus(&port));
    CHECK_EQ(b->LoadFile("tests/ecs/no_such_file.ec2"), 0);
    CHECK_EQ(b->GetCommandCount(), 0);
}

TEST(port_ctor_configures_9600_8n1)
{
    FakeTransport port;
    std::unique_ptr<CEcsBus> b(new CEcsBus(&port));
    CHECK_EQ(port.configures.size(), 1u);
    if (!port.configures.empty()) {
        CHECK_EQ(port.configures[0].baud, 9600u);
        CHECK_EQ(port.configures[0].byteSize, 8);
        CHECK_EQ(port.configures[0].parity, 0);
        CHECK_EQ(port.configures[0].stopBits, 0);
        CHECK_EQ(port.configures[0].timeoutMs, 3000u);
    }
    CHECK_EQ(EcsIsLogging(), 0);
}

// ---------------------------------------------------------------------------------------------
// Packet building and reply parsing, cross-checked with tests/ecs/gen_expected.py
// ---------------------------------------------------------------------------------------------

TEST(transact_matches_python_expansion)
{
    int n = 0;
    for (const auto& c : kPacketCases) {
        Rig r(c.file, c.type);
        if (!r.ok) return;
        BYTE send[kEcsBufSize] = {};
        BYTE reply[kEcsBufSize] = {};
        for (size_t i = 0; i < c.data.size(); ++i) send[i] = c.data[i];
        r.port.Reply(c.reply);
        int res = r.bus->Transact(c.cmd, static_cast<BYTE>(c.argA), static_cast<BYTE>(c.argB), send, reply);
        if (res != 1) std::printf("  case %s cmd %d: result 0x%X\n", c.file, c.cmd, res);
        CHECK_EQ(res, 1);
        CHECK_EQ(r.port.purges, 1);
        CHECK_EQ(r.port.packets.size(), 1u);
        CHECK_BYTES(r.port.written, c.send);
        CHECK_BYTES(Bytes(reply, reply + c.replyData.size()), c.replyData);
        CHECK(r.port.rx.empty());   // the whole reply was consumed, nothing more
        ++n;
    }
    CHECK_EQ(n, 20);
}

TEST(transact_cmd0_sends_nothing)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    CHECK_EQ(r.bus->Transact(0, 1, 2, s, q), 1);
    CHECK(r.port.written.empty());
    CHECK_EQ(r.port.purges, 0);
}

TEST(ecs2_reply_bad_checksum)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    r.port.Reply({0x50, 0x04, 0x9B, 0xEE});   // sum should be 0xEF
    CHECK_EQ(r.bus->Transact(37, 0x28, 0, s, q), ECS_ERR_FORMAT);
    CHECK_EQ(r.bus->LastErrorCode(), ECS_ERR_FORMAT);
    CHECK(r.bus->LastErrorCommand().Name() == "REG_8_5_rd(8)");
    CHECK(r.boxes.empty());
}

TEST(ecs2_reply_nak)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    r.port.Reply({0x60, 0x03, 0x05});   // rejected, code 5 (length 3 -> 3 bytes read)
    CHECK_EQ(r.bus->Transact(36, 0x28, 0, s, q), 0x20001005);
    CHECK(r.port.rx.empty());
    CHECK_EQ(r.bus->LastErrorCode(), 0x20001005);
    // direct check of the reply parser
    BYTE rep[kEcsBufSize] = {0x60, 0x04, 0x22, 0x00};
    EcsCommand c = r.bus->GetCommand(36);
    CHECK_EQ(EcsCheckReply2(c.ReplyTemplate(), 17, rep, q), 0x20001022);
}

TEST(ecs2_reply_literal_mismatch_shows_box)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    r.port.Reply({0x51, 0x03, 0x54});
    CHECK_EQ(r.bus->Transact(36, 0x28, 0, s, q), ECS_ERR_FORMAT);
    CHECK_EQ(r.boxes.size(), 1u);
    if (!r.boxes.empty()) CHECK(r.boxes[0] == "Format FIX data is missing!");
}

TEST(ecs2_timeout)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    // No reply at all: RecvPacket gives 0x20000003, Transact maps it to 0x20000001.
    CHECK_EQ(r.bus->Transact(36, 0x28, 0, s, q), ECS_ERR_COMM);
    CHECK_EQ(r.port.reads, 1);
    // Partial reply (2 of 3 bytes)
    r.port.Reply({0x50, 0x03});
    CHECK_EQ(r.bus->Transact(36, 0x28, 0, s, q), ECS_ERR_COMM);
    BYTE buf[kEcsBufSize] = {};
    CHECK_EQ(r.bus->RecvPacket(buf, kEcsBufSize), ECS_ERR_TIMEOUT);
    // Write failure
    r.port.failWrites = true;
    CHECK_EQ(r.bus->Transact(36, 0x28, 0, s, q), ECS_ERR_COMM);
}

TEST(ecs1_reply_errors)
{
    Rig r("G1.bus", 1);
    if (!r.ok) return;
    BYTE s[kEcsBufSize] = {}, q[kEcsBufSize] = {};
    r.port.Reply({0x51, 0xFF});
    CHECK_EQ(r.bus->Transact(4, 0x10, 0, s, q), ECS_ERR_FORMAT);
    r.port.Reply({0x50, 0x00, 0xFF});   // extra byte before the 0xFF
    CHECK_EQ(r.bus->Transact(4, 0x10, 0, s, q), ECS_ERR_FORMAT);
    CHECK_EQ(r.bus->Transact(4, 0x10, 0, s, q), ECS_ERR_COMM);   // no reply
    // type 1 has no NAK: a 0x60 is just a mismatch
    r.port.Reply({0x60, 0xFF});
    CHECK_EQ(r.bus->Transact(4, 0x10, 0, s, q), ECS_ERR_FORMAT);
    CHECK(r.boxes.empty());
}

TEST(ecs2_send_stops_at_length_byte)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    // SendPacketRaw sends byte[1] bytes even if the buffer holds more.
    BYTE pkt[kEcsBufSize] = {0xF1, 0x03, 0xAA, 0xBB, 0xCC};
    CHECK_EQ(r.bus->SendPacketRaw(pkt, kEcsBufSize), 1);
    CHECK_BYTES(r.port.written, Bytes({0xF1, 0x03, 0xAA}));
}

TEST(log_format_ecs2)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    std::string log = "stale";
    EcsSetLogCapture(&log);
    EcsOpenLog();
    CHECK_EQ(EcsIsLogging(), 1);
    CHECK(log.empty());
    BYTE s[kEcsBufSize] = {0x80}, q[kEcsBufSize] = {};
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(r.bus->Transact(28, 0x10, 0, s, q), 1);
    CHECK(log == "f1,07,01,01,10,80,8a,=> 50,03,53,\r\n");
    // timeout: the byte slot is logged (stale buffer content), no CRLF
    log.clear();
    CHECK_EQ(r.bus->Transact(28, 0x10, 0, s, q), ECS_ERR_COMM);
    CHECK(log == "f1,07,01,01,10,80,8a,=> 50,");
    EcsCloseLog();
    CHECK_EQ(EcsIsLogging(), 0);
}

TEST(log_format_ecs1)
{
    Rig r("G1.bus", 1);
    if (!r.ok) return;
    std::string log;
    EcsSetLogCapture(&log);
    EcsOpenLog();
    BYTE s[kEcsBufSize] = {0xAB}, q[kEcsBufSize] = {};
    r.port.Reply({0x50, 0xFF});
    CHECK_EQ(r.bus->Transact(4, 0x10, 0, s, q), 1);
    CHECK(log == "01,20,10,0a,0b,ff,=> 50,ff,\r\n");
    EcsCloseLog();
}

// ---------------------------------------------------------------------------------------------
// Register layer on real CR1 / G1 registers
// ---------------------------------------------------------------------------------------------

TEST(cr1_contrast_write_read)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x1128, 0xC8, 1), 1);
    CHECK_EQ(r.port.packets.size(), 1u);
    CHECK_BYTES(r.port.written, Bytes({0xF1, 0x07, 0x01, 0x05, 0x28, 0xC8, 0xEE}));
    // group 14 has timeout class 7: no 20 s switch, but the port is always reset to 3000 ms
    CHECK_EQ(r.port.configures.size(), 1u);
    if (!r.port.configures.empty()) CHECK_EQ(r.port.configures[0].timeoutMs, 3000u);

    r.port.ClearLog();
    r.port.Reply({0x50, 0x04, 0x9B, 0xEF});
    int v = -1;
    CHECK_EQ(b.ReadReg(0x1128, v, 1), 1);
    CHECK_EQ(v, 0x9B);
    CHECK_BYTES(r.port.written, Bytes({0xF0, 0x07, 0x01, 0x05, 0x28, 0x01, 0x26}));
    CHECK_EQ(b.GetReg(647).RawValue(), 0x9Bu);

    // Same read again with flags 0: answered from the shadow buffer, nothing sent.
    r.port.ClearLog();
    v = -1;
    CHECK_EQ(b.ReadReg(0x1128, v, 0), 1);
    CHECK_EQ(v, 0x9B);
    CHECK(r.port.written.empty());
}

TEST(group0_register_is_noop)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    int v = 77;
    CHECK_EQ(r.bus->ReadReg(0x0000, v, 1), 1);   // "NON"
    CHECK_EQ(v, 0);
    CHECK_EQ(r.bus->WriteReg(0x0000, 5, 1), 1);
    CHECK(r.port.written.empty());
    CHECK(r.port.configures.empty());
}

TEST(cr1_16bit_word_mode)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // Reg_16_1 3 (0x1203): cmd 38/39 (mode 2), group 15 (16-bit): one packet, high byte first.
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x1203, 0x1234, 1), 1);
    CHECK_BYTES(r.port.written, Bytes({0xF1, 0x08, 0x02, 0x0A, 0x03, 0x12, 0x34, 0x4E}));
    r.port.ClearLog();
    r.port.Reply({0x50, 0x05, 0xBE, 0xEF, 0x02});
    int v = 0;
    CHECK_EQ(b.ReadReg(0x1203, v, 1), 1);
    CHECK_EQ(v, 0xBEEF);
    CHECK_BYTES(r.port.written, Bytes({0xF0, 0x07, 0x02, 0x0A, 0x03, 0x01, 0x07}));
}

TEST(cr1_block_read_modify_write)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // UMT_H Fre (0x0903, REG 65): write cmd 12 UMT_B_Wrt_Fre (mode 1, block), read cmd 14, offset 0,
    // group 6 R_W (16), mask 0x7FF. WriteReg first reads the 4-byte block, merges the 11-bit field
    // into the 16-bit word at offset 0 and writes the whole block back.
    r.port.Reply(WithSum({0x50, 0x07, 0xAB, 0xCD, 0x11, 0x22}));
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x0903, 0x123, 1), 1);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        CHECK_BYTES(r.port.packets[0], WithSum({0xF0, 0x07, 0x15, 0x61, 0x00, 0x01}));
        // (0xABCD & ~0x7FF) + 0x123 = 0xA923
        CHECK_BYTES(r.port.packets[1], WithSum({0xF1, 0x0A, 0x15, 0x61, 0x00, 0xA9, 0x23, 0x11, 0x22}));
    }
    CHECK_EQ(b.GetReg(65).RawValue(), 0xABCDu);   // raw value cached by the read

    // Deferred write (flags 0) to the next field of the same block: merged from the shadow copy,
    // nothing sent yet. UMT_V Fre (0x0904): offset 2, mask 0x3FFF; shadow word at 2 is 0x1122.
    r.port.ClearLog();
    CHECK_EQ(b.WriteReg(0x0904, 0x0456, 0), 1);
    CHECK(r.port.written.empty());
    CHECK_EQ(b.DataBuffer()[2], 0x04);
    CHECK_EQ(b.DataBuffer()[3], 0x56);

    // The next operation on another write triple flushes the pending block write first.
    r.port.Reply({0x50, 0x03, 0x53});
    r.port.Reply({0x50, 0x04, 0x7F, 0xD3});
    int v = 0;
    CHECK_EQ(b.ReadReg(0x1128, v, 1), 1);
    CHECK_EQ(v, 0x7F);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        CHECK_BYTES(r.port.packets[0], WithSum({0xF1, 0x0A, 0x15, 0x61, 0x00, 0xA9, 0x23, 0x04, 0x56}));
        CHECK_BYTES(r.port.packets[1], WithSum({0xF0, 0x07, 0x01, 0x05, 0x28, 0x01}));
    }
}

TEST(cr1_masked_bit_field)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // Key on/off (0x0202): cmd 28/29 at 0x9F, group 14, shift 1, mask 1 -> read, then write bit 1.
    r.port.Reply(WithSum({0x50, 0x04, 0xF0}));
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x0202, 1, 1), 1);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        CHECK_BYTES(r.port.packets[0], WithSum({0xF0, 0x07, 0x01, 0x01, 0x9F, 0x01}));
        CHECK_BYTES(r.port.packets[1], WithSum({0xF1, 0x07, 0x01, 0x01, 0x9F, 0xF2}));
    }
    // reading it back from the shadow copy: (0xF2 >> 1) & 1
    r.port.ClearLog();
    int v = -1;
    CHECK_EQ(b.ReadReg(0x0202, v, 0), 1);
    CHECK_EQ(v, 1);
}

TEST(cr1_16bit_with_byte_command)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // Not used by CR1/G1 data: make CONTRAST's group 16-bit to exercise the mode-0 16-bit path.
    EcsGroup g = b.GetGroup(14);
    g.raw[0x14] |= 4;
    b.SetGroup(14, g);
    r.port.Reply({0x50, 0x03, 0x53});
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x1128, 0x1234, 1), 1);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        CHECK_BYTES(r.port.packets[0], WithSum({0xF1, 0x07, 0x01, 0x05, 0x28, 0x12}));   // high byte at A
        CHECK_BYTES(r.port.packets[1], WithSum({0xF1, 0x07, 0x01, 0x05, 0x29, 0x34}));   // low byte at A+1
    }
    r.port.ClearLog();
    r.port.Reply(WithSum({0x50, 0x04, 0x56}));
    r.port.Reply(WithSum({0x50, 0x04, 0x78}));
    int v = 0;
    CHECK_EQ(b.ReadReg(0x1128, v, 1), 1);
    CHECK_EQ(v, 0x5678);
    CHECK_EQ(r.port.packets.size(), 2u);
    CHECK_EQ(r.boxes.size(), 1u);   // the "case not considered" Shift-JIS box
}

TEST(cr1_timeout_class_6)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    // BCM (0x0401): group 16 "SW (8) 40s" -> 20000 ms for the call, then back to 3000.
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(r.bus->WriteReg(0x0401, 1, 1), 1);
    CHECK_BYTES(r.port.written, WithSum({0xF1, 0x07, 0x01, 0xF2, 0x05, 0x01}));
    CHECK_EQ(r.port.configures.size(), 2u);
    if (r.port.configures.size() == 2) {
        CHECK_EQ(r.port.configures[0].timeoutMs, 20000u);
        CHECK_EQ(r.port.configures[1].timeoutMs, 3000u);
    }
}

TEST(cr1_errors_retry_and_box)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // NAK twice: two attempts, then "ECS2 ERROR Code :05"
    r.port.Reply({0x60, 0x03, 0x05});
    r.port.Reply({0x60, 0x03, 0x05});
    int v = 0;
    CHECK_EQ(b.ReadReg(0x1128, v, 1), 0x20001005);
    CHECK_EQ(r.port.packets.size(), 2u);
    CHECK_EQ(r.boxes.size(), 1u);
    if (!r.boxes.empty()) CHECK(r.boxes.back() == "ECS2 ERROR Code :05");
    // Bad checksum: the box shows the sign-extended difference
    r.boxes.clear();
    r.port.Reply({0x50, 0x04, 0x01, 0x00});
    r.port.Reply({0x50, 0x04, 0x01, 0x00});
    CHECK_EQ(b.ReadReg(0x1128, v, 1), ECS_ERR_FORMAT);
    if (!r.boxes.empty()) CHECK(r.boxes.back() == "ECS2 ERROR Code :FFFFF002");
    // Write with no reply: two attempts, no box (WriteReg skips 0x20000001)
    r.boxes.clear();
    r.port.ClearLog();
    CHECK_EQ(b.WriteReg(0x1128, 1, 1), ECS_ERR_COMM);
    CHECK_EQ(r.port.packets.size(), 2u);
    CHECK(r.boxes.empty());
    // Read with no reply does show a box
    CHECK_EQ(b.ReadReg(0x1128, v, 1), ECS_ERR_COMM);
    CHECK_EQ(r.boxes.size(), 1u);
    if (!r.boxes.empty()) CHECK(r.boxes.back() == "ECS2 ERROR Code :FFFFF001");
}

TEST(g1_contrast_write_read)
{
    Rig r("G1.bus", 1);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    // CONTRAST (0x02B9): cmd 2 REG write(16) / cmd 3 REG read(16), group 8 (16-bit): nibbles.
    r.port.Reply({0x50, 0xFF});
    CHECK_EQ(b.WriteReg(0x02B9, 0x012C, 1), 1);
    CHECK_BYTES(r.port.written, Bytes({0x01, 0x10, 0xB9, 0x00, 0x01, 0x02, 0x0C, 0xFF}));
    r.port.ClearLog();
    r.port.Reply({0x50, 0x00, 0x0F, 0x00, 0x0A, 0xFF});
    int v = 0;
    CHECK_EQ(b.ReadReg(0x02B9, v, 1), 1);
    CHECK_EQ(v, 0x0F0A & 0xFFFF);
    CHECK_BYTES(r.port.written, Bytes({0x09, 0x10, 0xB9, 0xFF}));
    // ECS (type 1) never shows the ECS2 error box
    r.port.ClearLog();
    CHECK_EQ(b.ReadReg(0x02B9, v, 1), ECS_ERR_COMM);
    CHECK(r.boxes.empty());
}

TEST(read_reg_direct_h)
{
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    // COL 01 (0x0801): read-2 triplet is cmd 0 (NON), so ReadRegDirect sends nothing and returns the
    // byte already in the data buffer at offset +0x18 (here 0).
    DWORD v = 99;
    CHECK_EQ(r.bus->ReadRegDirectH(0x0801, &v, 1), 1);
    CHECK_EQ(v, 0u);
    CHECK(r.port.written.empty());
}

TEST(pending_write_reflush_after_flags0_read)
{
    // Documents a faithful quirk (docs/rebuild_ecs.md): ReadRegRaw stores its flags in the pending-write
    // flags (+0x438). After a flags-0 read, the last write counts as unsent again, and the next operation
    // on another write triple re-sends it with the data buffer, which now holds the read's reply.
    // The original's bulk loops call ClearCache first, which prevents this.
    Rig r("CR1.ec2", 2);
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x1128, 0xC8, 1), 1);           // CONTRAST = 0xC8, sent
    r.port.Reply(WithSum({0x50, 0x04, 0x40}));
    int v = 0;
    CHECK_EQ(b.ReadReg(0x1129, v, 0), 1);               // BRIGHTNESS, flags 0 -> reply data 0x40
    CHECK_EQ(v, 0x40);
    r.port.ClearLog();
    r.port.Reply({0x50, 0x03, 0x53});
    r.port.Reply(WithSum({0x50, 0x04, 0x00}));
    CHECK_EQ(b.ReadReg(0x0202, v, 1), 1);               // Key on/off: different write triple
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        CHECK_BYTES(r.port.packets[0], WithSum({0xF1, 0x07, 0x01, 0x05, 0x28, 0x40}));   // CONTRAST re-sent with 0x40
        CHECK_BYTES(r.port.packets[1], WithSum({0xF0, 0x07, 0x01, 0x01, 0x9F, 0x01}));
    }

    // Same sequence after ClearCache: no re-send.
    r.port.Reply({0x50, 0x03, 0x53});
    CHECK_EQ(b.WriteReg(0x1128, 0xC8, 1), 1);
    b.ClearCache();
    r.port.Reply(WithSum({0x50, 0x04, 0x40}));
    CHECK_EQ(b.ReadReg(0x1129, v, 0), 1);
    r.port.ClearLog();
    r.port.Reply(WithSum({0x50, 0x04, 0x00}));
    CHECK_EQ(b.ReadReg(0x0202, v, 1), 1);
    CHECK_EQ(r.port.packets.size(), 1u);
}
