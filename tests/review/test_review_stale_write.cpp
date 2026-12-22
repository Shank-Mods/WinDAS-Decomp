// Review tests (docs/review_safety.md, finding S1). Characterisation tests: they PASS while the rebuild
// reproduces the original's stale write in CEcsBus::WriteRegRaw (0x40c1c0), and will FAIL once it is
// fixed (then flip the expectations). No COM port is touched (FakeTransport).
// They run with strict writes OFF (the default, CEcsBus::SetStrictWrites); the strict-ON counterparts are
// in tests/ecs/test_ecs_strict.cpp.
//
// Build and run from the repo root: `mingw32-make test-review` (area "review", links ecs). Manual build (one command line; the trailing backslashes were dropped to avoid -Wcomment):
//   PATH=$HOME/tools/mingw64/bin:$PATH g++ -std=c++17 -O1 -g -Isrc/core -Itests/common -Itests/ecs
//     -o build/test_review.exe src/core/common/types.cpp tests/common/minitest_main.cpp
//     src/core/ecs/ecs_bus.cpp src/core/ecs/ecs_port.cpp src/core/ecs/serial_port.cpp
//     tests/review/test_review_stale_write.cpp && ./build/test_review.exe
#include "minitest.h"
#include "../ecs/fake_transport.h"   // relative: the Makefile only adds -Itests/common
#include "ecs/ecs_bus.h"
#include <memory>
#include <string>
#include <vector>

using namespace windas;
using windas_test::FakeTransport;

namespace {

struct Rig {
    FakeTransport port;
    std::unique_ptr<CEcsMonitor> bus;
    bool ok = false;
    Rig()
    {
        EcsSetType(2);
        EcsSetMessageBoxHandler([](const std::string&) {});
        bus.reset(new CEcsMonitor(&port));
        ok = bus->LoadFile(std::string(WINDAS_ORIGINAL) + "/data/CR1.ec2") != 0;
        if (!ok) std::printf("  SKIP: CR1.ec2 not found\n");
        port.ClearLog();
    }
    ~Rig() { EcsSetMessageBoxHandler(nullptr); }
};

Bytes WithSum(Bytes b)
{
    unsigned s = 0;
    for (BYTE x : b) s += x;
    b.push_back(static_cast<BYTE>(s));
    return b;
}

const Bytes kAck = {0x50, 0x03, 0x53};
const Bytes kNak = {0x60, 0x03, 0x05};   // monitor rejects, error code 5

} // namespace

// A block register write whose read-back is rejected sends the PREVIOUS block's data (here the COLOR
// block) to the UMT block, without this register's new value, and WriteReg reports success.
TEST(review_block_write_after_nak_sends_other_blocks_data)
{
    Rig r;
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    int v = 0;
    // Read COL 00 (0x0800): COL_B_Rd (cmd 11) reply carries 13 data bytes -> m_dataBuf.
    r.port.Reply(WithSum({0x50, 0x10, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD}));
    CHECK_EQ(b.ReadReg(0x0800, v, 1), 1);
    r.port.ClearLog();
    // UMT_H Fre (0x0903): block command 12. Read-back (cmd 14) NAKed, the write is ACKed.
    r.port.Reply(kNak);
    r.port.Reply(kAck);
    CHECK_EQ(b.WriteReg(0x0903, 0x123, 1), 1);   // reported as success, no retry
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2) {
        // F1 0A 15 61 B D[4]: the four data bytes are COLOR bytes, not UMT data and not 0x0123.
        CHECK(r.port.packets[1] == WithSum({0xF1, 0x0A, 0x15, 0x61, 0x00, 0xC1, 0xC2, 0xC3, 0xC4}));
    }
}

// A read-back with a bad checksum leaves the corrupt reply data in m_dataBuf; the block write sends it.
TEST(review_block_write_after_bad_checksum_sends_corrupt_data)
{
    Rig r;
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    Bytes bad = WithSum({0x50, 0x07, 0xAA, 0xBB, 0xCC, 0xDD});
    bad.back() ^= 0x01;   // one bit wrong in the checksum
    r.port.Reply(bad);
    r.port.Reply(kAck);
    CHECK_EQ(b.WriteReg(0x0903, 0x123, 1), 1);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2)
        CHECK(r.port.packets[1] == WithSum({0xF1, 0x0A, 0x15, 0x61, 0x00, 0xAA, 0xBB, 0xCC, 0xDD}));
}

// A masked bit field (Key on/off, 0x0202: byte 0x9F, bit 1) whose read-modify-write read is rejected:
// the WHOLE byte at 0x9F is overwritten with whatever m_dataBuf[0] held (here CONTRAST's value 0x40),
// which also changes the other bits of 0x9F (Aging on/off is bit 0 of the same byte).
TEST(review_masked_write_after_nak_overwrites_whole_byte)
{
    Rig r;
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    int v = 0;
    r.port.Reply(WithSum({0x50, 0x04, 0x40}));
    CHECK_EQ(b.ReadReg(0x1128, v, 1), 1);   // CONTRAST = 0x40
    r.port.ClearLog();
    r.port.Reply(kNak);
    r.port.Reply(kAck);
    CHECK_EQ(b.WriteReg(0x0202, 1, 1), 1);
    CHECK_EQ(r.port.packets.size(), 2u);
    if (r.port.packets.size() == 2)
        CHECK(r.port.packets[1] == WithSum({0xF1, 0x07, 0x01, 0x01, 0x9F, 0x40}));
}

// When the stale write is itself rejected, WriteReg retries the whole sequence: the stale data goes out
// twice.
TEST(review_retry_sends_stale_write_twice)
{
    Rig r;
    if (!r.ok) return;
    CEcsBus& b = *r.bus;
    r.port.Reply(kNak);
    r.port.Reply(kNak);
    r.port.Reply(kNak);
    r.port.Reply(kNak);
    CHECK_EQ(b.WriteReg(0x0903, 0x123, 1), static_cast<int>(ECS_ERR_NAK_BASE) + 5);
    CHECK_EQ(r.port.packets.size(), 4u);   // read, write, read, write
    if (r.port.packets.size() == 4) {
        CHECK(r.port.packets[1][0] == 0xF1);
        CHECK(r.port.packets[3][0] == 0xF1);
    }
}
