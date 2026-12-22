// Strict-writes safety switch (CEcsBus::SetStrictWrites, kEcsStrictWritesDefault; docs/review_safety.md
// S1, docs/rebuild_ecs.md "Wave 3 safety"). No COM port is touched (FakeTransport).
//
// OFF (default): WriteRegRaw 0x40c1c0 behaves exactly like the original, including the stale write after
// a failed read-back. ON: after a NAK / bad checksum / timeout on the read-back nothing is sent for that
// write and the read's error code is returned.
#include "minitest.h"
#include "fake_transport.h"
#include "ecs/ecs_bus.h"
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace windas;
using windas_test::FakeTransport;

namespace {

struct StrictRig {
    FakeTransport port;
    std::unique_ptr<CEcsMonitor> bus;
    std::vector<std::string> boxes;
    bool ok = false;

    explicit StrictRig(int strict)   // -1 = leave the default, 0 = set off, 1 = set on
    {
        EcsSetType(2);
        EcsSetMessageBoxHandler([this](const std::string& s) { boxes.push_back(s); });
        bus.reset(new CEcsMonitor(&port));
        if (strict >= 0) bus->SetStrictWrites(strict != 0);
        ok = bus->LoadFile(std::string(WINDAS_ORIGINAL) + "/data/CR1.ec2") != 0;
        if (!ok) std::printf("  SKIP: CR1.ec2 not found\n");
        port.ClearLog();
    }
    ~StrictRig() { EcsSetMessageBoxHandler(nullptr); }
};

Bytes StrictWithSum(Bytes b)
{
    unsigned s = 0;
    for (BYTE x : b) s += x;
    b.push_back(static_cast<BYTE>(s));
    return b;
}

const Bytes kAck = {0x50, 0x03, 0x53};
const Bytes kNak5 = {0x60, 0x03, 0x05};   // reject, error code 5
const int kNakCode5 = static_cast<int>(0x20001000u + 5);
const int kTimeoutCode = 0x20000001;
const int kChecksumCode = 0x20000002;

// CR1 UMT_H Fre (0x0903): block write cmd 12, read-back cmd 14 (4-byte block at 0x61).
Bytes UmtReadPacket() { return StrictWithSum({0xF0, 0x07, 0x15, 0x61, 0x00, 0x01}); }
// CR1 Key on/off (0x0202): masked bit at 0x9F, read cmd 28.
Bytes KeyReadPacket() { return StrictWithSum({0xF0, 0x07, 0x01, 0x01, 0x9F, 0x01}); }

Bytes BadSumBlock()
{
    Bytes bad = StrictWithSum({0x50, 0x07, 0xAA, 0xBB, 0xCC, 0xDD});
    bad.back() ^= 0x01;
    return bad;
}

// One fixed scenario covering success and every read-back failure kind, as a full byte trace.
Bytes RunMixedScenario(StrictRig& r, std::vector<int>* results)
{
    CEcsBus& b = *r.bus;
    int v = 0;
    // 1. successful block read-modify-write
    r.port.Reply(StrictWithSum({0x50, 0x07, 0xAB, 0xCD, 0x11, 0x22}));
    r.port.Reply(kAck);
    results->push_back(b.WriteReg(0x0903, 0x123, 1));
    // 2. COLOR read, then block write whose read-back is NAKed
    r.port.Reply(StrictWithSum({0x50, 0x10, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD}));
    results->push_back(b.ReadReg(0x0800, v, 1));
    r.port.Reply(kNak5);
    r.port.Reply(kAck);
    r.port.Reply(kNak5);   // only consumed with strict on (retry)
    r.port.Reply(kNak5);
    results->push_back(b.WriteReg(0x0903, 0x123, 1));
    r.port.rx.clear();
    // 3. bad checksum read-back
    r.port.Reply(BadSumBlock());
    r.port.Reply(kAck);
    results->push_back(b.WriteReg(0x0903, 0x124, 1));
    r.port.rx.clear();
    // 4. masked write, read NAKed
    r.port.Reply(kNak5);
    r.port.Reply(kAck);
    results->push_back(b.WriteReg(0x0202, 1, 1));
    r.port.rx.clear();
    // 5. timeout (no reply at all)
    results->push_back(b.WriteReg(0x0903, 0x125, 1));
    return r.port.written;
}

} // namespace

TEST(strict_writes_default_is_off)
{
    CHECK(!kEcsStrictWritesDefault);
    StrictRig r(-1);
    CHECK(!r.bus->GetStrictWrites());
    r.bus->SetStrictWrites(true);
    CHECK(r.bus->GetStrictWrites());
}

// OFF: the byte trace is the same with the default bus and an explicit SetStrictWrites(false), and it
// still contains the original's stale writes (the full expectations are in tests/review).
TEST(strict_writes_off_trace_identical_to_original)
{
    StrictRig a(-1), b(0);
    if (!a.ok || !b.ok) return;
    std::vector<int> ra, rb;
    Bytes ta = RunMixedScenario(a, &ra);
    Bytes tb = RunMixedScenario(b, &rb);
    CHECK(ta == tb);
    CHECK(ra == rb);
    CHECK_EQ(ra.size(), 6u);
    if (ra.size() == 6) {
        CHECK_EQ(ra[0], 1);
        CHECK_EQ(ra[2], 1);             // stale write ACKed -> reported as success
        CHECK_EQ(ra[3], 1);
        CHECK_EQ(ra[4], 1);
        CHECK_EQ(ra[5], kTimeoutCode);
    }
    // the stale COLOR data went to the UMT block
    bool found = false;
    Bytes stale = StrictWithSum({0xF1, 0x0A, 0x15, 0x61, 0x00, 0xC1, 0xC2, 0xC3, 0xC4});
    for (const Bytes& p : a.port.packets) found = found || p == stale;
    CHECK(found);
}

// ON, success path: same bytes as OFF.
TEST(strict_writes_on_success_path_unchanged)
{
    StrictRig off(0), on(1);
    if (!off.ok || !on.ok) return;
    for (StrictRig* r : {&off, &on}) {
        r->port.Reply(StrictWithSum({0x50, 0x07, 0xAB, 0xCD, 0x11, 0x22}));
        r->port.Reply(kAck);
        CHECK_EQ(r->bus->WriteReg(0x0903, 0x123, 1), 1);
        r->port.Reply(StrictWithSum({0x50, 0x04, 0xF0}));
        r->port.Reply(kAck);
        CHECK_EQ(r->bus->WriteReg(0x0202, 1, 1), 1);
        CHECK(r->port.rx.empty());
    }
    CHECK(off.port.written == on.port.written);
    CHECK_EQ(on.port.packets.size(), 4u);
}

// ON, NAK on the block read-back: only the reads go out (WriteReg tries twice), the NAK code is returned.
TEST(strict_writes_on_nak_sends_nothing)
{
    StrictRig r(1);
    if (!r.ok) return;
    int v = 0;
    r.port.Reply(StrictWithSum({0x50, 0x10, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD}));
    CHECK_EQ(r.bus->ReadReg(0x0800, v, 1), 1);
    r.port.ClearLog();
    r.boxes.clear();
    r.port.Reply(kNak5);
    r.port.Reply(kNak5);
    CHECK_EQ(r.bus->WriteReg(0x0903, 0x123, 1), kNakCode5);
    CHECK_EQ(r.port.packets.size(), 2u);
    for (const Bytes& p : r.port.packets) CHECK(p == UmtReadPacket());
    CHECK_EQ(r.boxes.size(), 1u);   // one "ECS2 ERROR Code" box after the 2 tries, as for any failed WriteReg
}

// ON, bad checksum on the read-back: the corrupt data is not written back; the checksum error is returned.
TEST(strict_writes_on_bad_checksum_sends_nothing)
{
    StrictRig r(1);
    if (!r.ok) return;
    r.port.Reply(BadSumBlock());
    r.port.Reply(BadSumBlock());
    CHECK_EQ(r.bus->WriteReg(0x0903, 0x123, 1), kChecksumCode);
    CHECK_EQ(r.port.packets.size(), 2u);
    for (const Bytes& p : r.port.packets) CHECK(p == UmtReadPacket());
}

// ON, timeout on the read-back: nothing else is sent; 0x20000001 is returned.
TEST(strict_writes_on_timeout_sends_nothing)
{
    StrictRig r(1);
    if (!r.ok) return;
    CHECK_EQ(r.bus->WriteReg(0x0903, 0x123, 1), kTimeoutCode);
    CHECK_EQ(r.port.packets.size(), 2u);
    for (const Bytes& p : r.port.packets) CHECK(p == UmtReadPacket());
}

// ON, masked field whose read is NAKed: the whole byte 0x9F is not overwritten.
TEST(strict_writes_on_masked_nak_sends_nothing)
{
    StrictRig r(1);
    if (!r.ok) return;
    int v = 0;
    r.port.Reply(StrictWithSum({0x50, 0x04, 0x40}));
    CHECK_EQ(r.bus->ReadReg(0x1128, v, 1), 1);
    r.port.ClearLog();
    r.port.Reply(kNak5);
    r.port.Reply(kNak5);
    CHECK_EQ(r.bus->WriteReg(0x0202, 1, 1), kNakCode5);
    CHECK_EQ(r.port.packets.size(), 2u);
    for (const Bytes& p : r.port.packets) CHECK(p == KeyReadPacket());
}

// ON: a skipped write drops the read cache, so a later cached (flags 0) read goes to the monitor instead
// of answering with the unsent value from the shadow buffer. With OFF it is answered from the shadow.
TEST(strict_writes_on_skip_drops_read_cache)
{
    StrictRig off(0), on(1);
    if (!off.ok || !on.ok) return;
    for (StrictRig* r : {&off, &on}) {
        int v = 0;
        r->port.Reply(StrictWithSum({0x50, 0x07, 0xAB, 0xCD, 0x11, 0x22}));
        CHECK_EQ(r->bus->ReadReg(0x0903, v, 1), 1);
        r->port.Reply(kNak5);
        r->port.Reply(kNak5);
        r->port.Reply(kNak5);
        r->port.Reply(kNak5);
        r->bus->WriteReg(0x0903, 0x123, 1);
        r->port.rx.clear();
        r->port.ClearLog();
        r->port.Reply(StrictWithSum({0x50, 0x07, 0xAB, 0xCD, 0x11, 0x22}));
        CHECK_EQ(r->bus->ReadReg(0x0903, v, 0), 1);
    }
    CHECK_EQ(off.port.packets.size(), 0u);   // original: answered from the shadow buffer
    CHECK_EQ(on.port.packets.size(), 1u);
    if (on.port.packets.size() == 1) CHECK(on.port.packets[0] == UmtReadPacket());
}
