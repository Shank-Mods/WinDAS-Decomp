#include "ecs/ecs_bus.h"
#include <cstdio>
#include <cstring>

namespace windas {

extern int g_ecsType;   // ecs_port.cpp (0x45f930)

namespace {
// The original uses every REG/GRP byte field as a signed char (movsx) when it becomes an int.
inline int S8(BYTE b) { return static_cast<int>(static_cast<signed char>(b)); }

// Buffer access with the rebuild's bounds guard. The original indexes the 0x100-byte buffers with
// signed-char offsets (+1) and no check.
// DEVIATION: out-of-range reads give 0 and out-of-range writes are dropped. With shipped data the
// offsets are 0..14 and never leave the buffer.
inline BYTE BufGet(const BYTE* buf, int i) { return (i >= 0 && i < kEcsBufSize) ? buf[i] : 0; }
inline void BufSet(BYTE* buf, int i, BYTE v) { if (i >= 0 && i < kEcsBufSize) buf[i] = v; }

// "ECS2 ERROR Code :%02X" (0x4599e4 / 0x4599fc) with (short)(code - 0x20001000), sign-extended:
// a NAK shows its code ("ECS2 ERROR Code :05"); other errors show e.g. "FFFFF002".
std::string Ecs2ErrorText(int code)
{
    short s = static_cast<short>(static_cast<DWORD>(code) - 0x20001000u);
    char buf[64];
    std::snprintf(buf, sizeof buf, "ECS2 ERROR Code :%02X", static_cast<unsigned>(static_cast<int>(s)));
    return buf;
}

// Shift-JIS message at 0x459a14 ("this case has not been considered / returning the value by
// calculation is not done either"), shown by ReadRegRaw for a 16-bit register read with a mode-0 command.
const char kMsgCaseNotConsidered[] =
    "\x82\xb1\x82\xcc\x83\x50\x81\x5b\x83\x58\x82\xcd\x8c\x9f\x93\xa2\x82\xb5\x82\xc4\x82\xa2\x82\xc8"
    "\x82\xa2\x0a\x8c\x76\x8e\x5a\x82\xc5\x92\x6c\x95\xd4\x82\xb7\x82\xcc\x82\xe0\x8f\x6f\x97\x88\x82"
    "\xc4\x82\xa2\x82\xc8\x82\xa2";
} // namespace

// ---------------------------------------------------------------------------------------------
// Record helpers (rebuild-only)
// ---------------------------------------------------------------------------------------------
DWORD EcsReg::Dword(int off) const
{
    return DWORD(raw[off]) | DWORD(raw[off + 1]) << 8 | DWORD(raw[off + 2]) << 16 | DWORD(raw[off + 3]) << 24;
}

void EcsReg::SetRawValue(DWORD v)
{
    raw[0x20] = BYTE(v);
    raw[0x21] = BYTE(v >> 8);
    raw[0x22] = BYTE(v >> 16);
    raw[0x23] = BYTE(v >> 24);
}

DWORD EcsGroup::ArgBSource() const
{
    return DWORD(raw[0x10]) | DWORD(raw[0x11]) << 8 | DWORD(raw[0x12]) << 16 | DWORD(raw[0x13]) << 24;
}

int EcsGroup::Max() const
{
    return static_cast<int>(DWORD(raw[0x18]) | DWORD(raw[0x19]) << 8 | DWORD(raw[0x1a]) << 16 | DWORD(raw[0x1b]) << 24);
}

int EcsGroup::Min() const
{
    return static_cast<int>(DWORD(raw[0x1c]) | DWORD(raw[0x1d]) << 8 | DWORD(raw[0x1e]) << 16 | DWORD(raw[0x1f]) << 24);
}

// ---------------------------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------------------------

// Original: 0x40bea0 CEcsBus::CEcsBus
CEcsBus::CEcsBus(ITransport* transport) : CEcsPort(transport)
{
    ClearCache();
    // calloc'd tables (zeroed by the member initialisers)
    m_regCount = 1;
    m_groupCount = 1;
    m_blockCount = 1;
    m_tbl4Count = 1;
    m_blockStart[0] = 0;
}

// Original: 0x40bfae CEcsDevice::CEcsDevice (default ctor of CEcsBus)
// DEVIATION: this ctor does not call ClearCache in the original, so the pending-write / last-read
// fields are uninitialised there; we start them at the ClearCache values. blockStart[1..] is also
// uninitialised in the original (both ctors); zero here.
CEcsBus::CEcsBus() : CEcsPort()
{
    m_regCount = 1;
    m_groupCount = 1;
    m_blockCount = 1;
    m_tbl4Count = 1;
    m_blockStart[0] = 0;
}

// Original: 0x40c0aa (CEcsBus destructor: frees the four tables, then the CEcsPort destructor)
CEcsBus::~CEcsBus() = default;

// Original: 0x40c14d CEcsBus::ClearCache
void CEcsBus::ClearCache()
{
    m_pendCmd = -1;
    m_pendArgA = -1;
    m_pendArgB = -1;
    m_pendNone = -1;
    m_flags = 0xFFFFFFFF;
    m_lastRdCmd = -1;
    m_lastRdArgA = -1;
    m_lastRdArgB = -1;
}

// ---------------------------------------------------------------------------------------------
// Loading
// ---------------------------------------------------------------------------------------------

// Original: 0x40d612 CEcsBus::LoadFile
// CFile::Open(path, modeRead|shareDenyNone); if it opened, LoadTables (its result is ignored).
int CEcsBus::LoadFile(const std::string& path)
{
    Bytes data;
    if (!ReadWholeFile(path, data)) return 0;
    EcsFileReader f(data);
    LoadTables(f);
    return 1;
}

// Original: 0x40d4f9 CEcsDevice::SaveFile
// Path = m_path + "\\" (0x459a6c) + name; CFile::Open(path, 0x1021). SaveTables' result is ignored.
int CEcsBus::SaveFile(const std::string& name) const
{
    std::string path = m_path + "\\" + name;
    Bytes data;
    EcsFileWriter w(data);
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return 0;
    SaveTables(w);
    std::size_t n = data.empty() ? 0 : std::fwrite(data.data(), 1, data.size(), f);
    std::fclose(f);
    // UNSURE: a failed CFile::Write throws a CFileException in the original (uncaught here: no
    // caller). We still return 1 because the file opened; a short write leaves a short file.
    (void)n;
    return 1;
}

// Original: 0x40d29c CEcsDevice::SaveTables
// Section order and markers as LoadTables expects: "====" (0x459a4c) then the section tag
// ("GRP=" 0x459a54, "R_B=" 0x459a5c, "REG=" 0x459a64), the count, "====", the records.
int CEcsBus::SaveTables(EcsFileWriter& file) const
{
    static const char kSep[8] = "====";
    auto writeInt = [&](int v) {
        BYTE b[4] = { BYTE(v), BYTE(v >> 8), BYTE(v >> 16), BYTE(v >> 24) };
        file.Write(b, 4);
    };
    auto header = [&](const char* tag, int count) {
        file.Write(kSep, 4);
        file.Write(tag, 4);
        writeInt(count);
        file.Write(kSep, 4);
    };
    static const BYTE kZero[0x24] = {};
    SaveCommands(file);
    // DEVIATION (all three loops): the original reads past its tables for a count above the
    // capacity; we write zero records there (the loaders never store more).
    header("GRP=", m_groupCount);
    for (int i = 0; i < m_groupCount; ++i)
        file.Write(i < kEcsGroupTableSize ? m_groups[i].raw : kZero, 0x20);
    header("R_B=", m_blockCount);
    for (int i = 0; i < m_blockCount; ++i)
        file.Write(i < kEcsBlockTableSize ? m_blocks[i].raw : kZero, 0x10);
    header("REG=", m_regCount);
    for (int i = 0; i < m_regCount; ++i)
        file.Write(i < kEcsRegTableSize ? m_regs[i].raw : kZero, 0x24);
    return 1;
}

// Original: 0x40d098 CEcsDevice::LoadTables
// Each section: 16-byte header (only the count at +8 is used), then the records. GRP and R_B stop
// silently on a short read and keep the header count; REG sets the count to the records read.
// DEVIATION (all three): the original reads records past the calloc'd table sizes (100 / 0x100 / 4000)
// without a check. We consume the bytes but drop records beyond the table.
int CEcsBus::LoadTables(EcsFileReader& file)
{
    BYTE dummy[8];
    LoadCommands(file);

    file.Read(dummy, 4);
    file.Read(dummy, 4);
    EcsReadInt32(file, m_groupCount);
    file.Read(dummy, 4);
    for (int i = 0; i < m_groupCount; ++i) {
        BYTE rec[0x20];
        std::size_t n = file.Read(rec, sizeof rec);
        if (i < kEcsGroupTableSize) std::memcpy(m_groups[i].raw, rec, n);
        if (n != sizeof rec) break;
    }

    file.Read(dummy, 4);
    file.Read(dummy, 4);
    EcsReadInt32(file, m_blockCount);
    file.Read(dummy, 4);
    for (int i = 0; i < m_blockCount; ++i) {
        BYTE rec[0x10];
        std::size_t n = file.Read(rec, sizeof rec);
        if (i < kEcsBlockTableSize) std::memcpy(m_blocks[i].raw, rec, n);
        if (n != sizeof rec) break;
    }

    file.Read(dummy, 4);
    file.Read(dummy, 4);
    int result = static_cast<int>(EcsReadInt32(file, m_regCount));
    file.Read(dummy, 4);
    int i = 0;
    for (; i < m_regCount; ++i) {
        BYTE rec[0x24];
        std::size_t n = file.Read(rec, sizeof rec);
        if (i < kEcsRegTableSize) std::memcpy(m_regs[i].raw, rec, n);
        if (n != sizeof rec) {
            result = 0;
            m_regCount = i;   // only on a short read, as in the original
            break;
        }
        result = 0x24;
    }
    BuildBlockIndex();
    return result;
}

// Original: 0x40d017 CEcsDevice::BuildBlockIndex
// blockStart[b] = sum of the REG counts of blocks 0..b-1.
void CEcsBus::BuildBlockIndex()
{
    int start = 0;
    for (int b = 0; b < GetBlockCount(); ++b) {
        if (b >= kEcsBlockTableSize) break;   // DEVIATION: original writes past blockStart[0x100]
        m_blockStart[b] = start;
        start += GetBlock(b)->Count();
    }
}

// ---------------------------------------------------------------------------------------------
// Table access
// ---------------------------------------------------------------------------------------------

// Original: 0x40cdb5 CEcsBus::GetReg
// DEVIATION (all accessors below): the original has no index checks. Out-of-range indices return an
// all-zero record (group 0, so Read/WriteReg treat it as a no-op) and setters ignore them.
EcsReg CEcsBus::GetReg(int idx) const
{
    if (idx < 0 || idx >= kEcsRegTableSize) return EcsReg();
    return m_regs[idx];
}

// Original: 0x40cd89 CEcsDevice::SetReg
void CEcsBus::SetReg(int idx, const EcsReg& rec)
{
    if (idx < 0 || idx >= kEcsRegTableSize) return;
    m_regs[idx] = rec;
}

// Original: 0x40cde4
const EcsReg* CEcsBus::GetRegPtr(int idx) const
{
    static const EcsReg kEmpty;
    if (idx < 0 || idx >= kEcsRegTableSize) return &kEmpty;
    return &m_regs[idx];
}

// Original: 0x40ce2e CEcsBus::GetGroup
EcsGroup CEcsBus::GetGroup(int idx) const
{
    if (idx < 0 || idx >= kEcsGroupTableSize) return EcsGroup();
    return m_groups[idx];
}

// Original: 0x40ce02 CEcsDevice::SetGroup
void CEcsBus::SetGroup(int idx, const EcsGroup& rec)
{
    if (idx < 0 || idx >= kEcsGroupTableSize) return;
    m_groups[idx] = rec;
}

// Original: 0x40cecc CEcsDevice::GetBlock
const EcsBlock* CEcsBus::GetBlock(int idx) const
{
    static const EcsBlock kEmpty;
    if (idx < 0 || idx >= kEcsBlockTableSize) return &kEmpty;
    return &m_blocks[idx];
}

// Original: 0x40ce5d CEcsBus::SetBlock
void CEcsBus::SetBlock(int idx, const EcsBlock& rec)
{
    // DEVIATION: index checked (original writes outside the table).
    if (idx < 0 || idx >= kEcsBlockTableSize) return;
    m_blocks[idx] = rec;
}

// Original: 0x40ce92 CEcsBus::GetBlockRec
EcsBlock CEcsBus::GetBlockRec(int idx) const
{
    return *GetBlock(idx);   // DEVIATION: out of range gives a zero record (as GetBlock)
}

// Original: 0x40ceea CEcsBus::SetAux
void CEcsBus::SetAux(int idx, const BYTE (&rec)[0x24])
{
    if (idx < 0 || idx >= kEcsTbl4Size) return;   // DEVIATION: index checked
    std::memcpy(m_tbl4[idx], rec, 0x24);
}

// Original: 0x40cf16 CEcsBus::GetAux
void CEcsBus::GetAux(int idx, BYTE (&out)[0x24]) const
{
    if (idx < 0 || idx >= kEcsTbl4Size) { std::memset(out, 0, 0x24); return; }   // DEVIATION
    std::memcpy(out, m_tbl4[idx], 0x24);
}

// Original: 0x40cf45 CEcsBus::GetAuxPtr
const BYTE* CEcsBus::GetAuxPtr(int idx) const
{
    static const BYTE kEmpty[0x24] = {};
    if (idx < 0 || idx >= kEcsTbl4Size) return kEmpty;   // DEVIATION: index checked
    return m_tbl4[idx];
}

// Original: 0x40d07e CEcsBus::GetBlockStart
int CEcsBus::GetBlockStart(int block) const
{
    if (block < 0 || block >= kEcsBlockTableSize) return 0;   // DEVIATION: guard (handles give 0..255)
    return m_blockStart[block];
}

// Original: 0x40d792 CEcsBus::GetRegName
const char* CEcsBus::GetRegName(WORD handle) const
{
    int idx = GetBlockStart((handle & 0xff00) >> 8);
    return GetRegPtr(idx + (handle & 0xff))->Name();
}

// Original: 0x40d7db
const char* CEcsBus::GetRegNameByBlock(int block, int index) const
{
    int idx = GetBlockStart(block);
    return GetRegPtr(idx + (index & 0xff))->Name();
}

// Original: 0x40d816
short CEcsBus::GetRegMax(WORD handle) const
{
    int idx = GetBlockStart((handle & 0xff00) >> 8) + (handle & 0xff);
    EcsGroup g = GetGroup(S8(GetRegPtr(idx)->Group()));
    return static_cast<short>(g.Max());
}

// Original: 0x40d884
short CEcsBus::GetRegMin(WORD handle) const
{
    int idx = GetBlockStart((handle & 0xff00) >> 8) + (handle & 0xff);
    EcsGroup g = GetGroup(S8(GetRegPtr(idx)->Group()));
    return static_cast<short>(g.Min());
}

// Original: 0x40d6cd
int CEcsBus::ClampToRange(int idx, int* value) const
{
    EcsGroup g = GetGroup(S8(GetRegPtr(idx)->Group()));
    if (g.Max() < *value) {
        *value = g.Max();
        return 2;
    }
    if (*value < g.Min()) {
        *value = g.Min();
        return 0;
    }
    return 1;
}

// ---------------------------------------------------------------------------------------------
// Register I/O
// ---------------------------------------------------------------------------------------------

// The pending-write flush at the top of 0x40c1c0 / 0x40c637 / 0x40ca8e (inlined three times in the
// original). A write made with flags bit 0 clear is not sent; it is sent here when the next register
// operation uses a different write triple (cmd, argA, argB).
int CEcsBus::FlushPendingWrite(const EcsReg& reg, int argB, bool* flushed)
{
    *flushed = false;
    if ((m_flags & 1) == 0 &&
        (m_pendCmd != S8(reg.WCmd()) || static_cast<DWORD>(m_pendArgA) != reg.WArgA() || m_pendArgB != argB) &&
        m_pendNone == 0) {
        BYTE reply[kEcsBufSize];
        int r = Transact(m_pendCmd, static_cast<BYTE>(m_pendArgA), static_cast<BYTE>(m_pendArgB), m_dataBuf, reply);
        if (r != 1) return r;
        m_flags |= 1;
        *flushed = true;
    }
    return 1;
}

// Original: 0x40b8d0 CEcsBus::ReadReg
int CEcsBus::ReadReg(WORD handle, int& value, int flags)
{
    int block = (handle & 0xff00) >> 8;
    int regIdx = GetBlockStart(block) + (handle & 0xff);
    EcsReg reg = GetReg(regIdx);
    int grp = S8(reg.Group());
    if (grp == 0) {
        value = 0;
        return 1;
    }
    EcsGroup g = GetGroup(grp);
    if (S8(g.TimeoutClass()) == 6) Configure(9600, 8, 0, 0, 20000);

    int result = 0;
    DWORD v = static_cast<DWORD>(value);
    for (int tries = 0; tries < 2; ++tries) {
        result = ReadRegRaw(regIdx, S8(g.ArgB()), &v, static_cast<DWORD>(flags));
        if (result == 1) break;
    }
    value = static_cast<int>(v);
    // Every failure (not only a NAK) shows the box for ECS2.
    if (result != 1 && g_ecsType == 2) EcsMessageBox(Ecs2ErrorText(result));
    Configure(9600, 8, 0, 0, 3000);   // always, also when the timeout was not raised
    return result;
}

// Original: 0x40ba83 CEcsBus::WriteReg
int CEcsBus::WriteReg(WORD handle, int value, int flags)
{
    int block = (handle & 0xff00) >> 8;
    int regIdx = GetBlockStart(block) + (handle & 0xff);
    EcsReg reg = GetReg(regIdx);
    int grp = S8(reg.Group());
    if (grp == 0) return 1;
    EcsGroup g = GetGroup(grp);
    if (S8(g.TimeoutClass()) == 6) Configure(9600, 8, 0, 0, 20000);

    int result = 0;
    for (int tries = 0; tries < 2; ++tries) {
        result = WriteRegRaw(regIdx, S8(g.ArgB()), value, static_cast<DWORD>(flags));
        if (result == 1) break;
    }
    // Unlike ReadReg, no box for 0x20000001 (no reply).
    if (result != 1 && g_ecsType == 2 && result != ECS_ERR_COMM) EcsMessageBox(Ecs2ErrorText(result));
    Configure(9600, 8, 0, 0, 3000);
    return result;
}

// Original: 0x40bc39 CEcsDevice::ReadRegDirectH
// Like ReadReg but through ReadRegDirect, without the 20 s timeout and without the message box.
int CEcsBus::ReadRegDirectH(WORD handle, DWORD* value, DWORD flags)
{
    int block = (handle & 0xff00) >> 8;
    int regIdx = GetBlockStart(block) + (handle & 0xff);
    EcsReg reg = GetReg(regIdx);
    int grp = S8(reg.Group());
    if (grp == 0) {
        *value = 0;
        return 1;
    }
    EcsGroup g = GetGroup(grp);
    int result = 0;
    for (int tries = 0; tries < 2; ++tries) {
        result = ReadRegDirect(regIdx, S8(g.ArgB()), value, flags);
        if (result == 1) break;
    }
    if (result == 1) {
        for (int i = 0; i < GetGroupCount(); ++i) {
            EcsGroup gi = GetGroup(i);
            if (static_cast<int>(gi.ArgBSource()) == regIdx) {
                // ORIGINAL BUG: the original stores the value into arg B (+0x16) of its local copy of
                // the group and never writes it back (no SetGroup), so this loop has no effect.
                // Presumably it was meant to set the run-time arg B of the groups that take it from
                // this register (GRP +0x10). Kept as a no-op.
                gi.raw[0x16] = static_cast<BYTE>(*value);
            }
        }
    }
    return result;
}

// Original: 0x40c1c0 CEcsBus::WriteRegRaw
int CEcsBus::WriteRegRaw(int regIdx, int argB, int value, DWORD flags)
{
    EcsReg reg = GetReg(regIdx);
    bool flushed = false;
    int r = FlushPendingWrite(reg, argB, &flushed);
    if (r != 1) return r;

    int wCmd = S8(reg.WCmd());
    BYTE argA = reg.WArgA();
    EcsCommand cmd = GetCommand(wCmd);
    DWORD mode = cmd.Mode();
    BYTE reply[kEcsBufSize];   // DEVIATION: 32 bytes in the original (directly followed by readBack)

    DWORD readBack = 0xFFFFFFFF;   // local_a4
    int result = 1;
    DWORD v = static_cast<DWORD>(value);
    if (mode == 1) {
        // Block command: read the whole block first (fills m_dataBuf), so the write sends it back
        // with only this register's bytes changed.
        result = ReadRegRaw(regIdx, argB, &readBack, flags);
    }
    if (result == 1) {
        DWORD mask = reg.Mask();
        if (mask == 0 || mask == 0xFFFF) {
            // whole value; the shift is not applied in this case
        } else {
            // Masked field: read-modify-write of (mask << shift) in the cached raw value.
            if (readBack == 0xFFFFFFFF) result = ReadRegRaw(regIdx, argB, &readBack, flags);
            // The result of that read is not checked before the merge (faithful).
            reg = GetReg(regIdx);
            DWORD sh = reg.Shift() & 0x1f;
            DWORD fieldMask = mask << sh;
            v = (reg.RawValue() & ~fieldMask) + ((v << sh) & fieldMask);
        }
    }

    int woff = S8(reg.WOff());   // local_f4
    int roff = S8(reg.ROff());   // local_8
    if (result == 1) {
        EcsGroup g = GetGroup(S8(reg.Group()));
        if (g.Flags() & 4) {
            // 16-bit value, high byte first.
            BYTE hi = static_cast<BYTE>(v >> 8);
            if (mode == 0) {
                // Byte command: the high byte goes out at once to address A (at data offset 0, not
                // woff), the low byte to address A+1 below.
                BufSet(m_dataBuf, 0, hi);
                BufSet(m_shadowBuf, 0, hi);
                result = Transact(wCmd, argA, static_cast<BYTE>(argB), m_dataBuf, reply);
                argA = static_cast<BYTE>(argA + 1);
                roff = S8(static_cast<BYTE>(roff + 1));
            } else {
                BufSet(m_dataBuf, woff, hi);
                BufSet(m_shadowBuf, roff, hi);
                woff = S8(static_cast<BYTE>(woff + 1));
                roff = S8(static_cast<BYTE>(roff + 1));
            }
        }
    }
    if (result == 1) BufSet(m_dataBuf, woff, static_cast<BYTE>(v));
    BufSet(m_shadowBuf, roff, static_cast<BYTE>(v));   // unconditional in the original

    if (m_strictWrites && result != 1) {
        // DEVIATION (SAFETY SWITCH, only when SetStrictWrites(true); default off, see
        // kEcsStrictWritesDefault in ecs_bus.h and docs/review_safety.md S1): the read-back (block or
        // masked read) or the high-byte write failed, so m_dataBuf holds stale or corrupt data. Send
        // nothing more for this write and return that error. The read cache is dropped too, because the
        // shadow buffer now holds the failed reply plus this unsent value.
        m_flags = 0xFFFFFFFF;
        m_lastRdCmd = -1;
        m_lastRdArgA = -1;
        m_lastRdArgB = -1;
        return result;
    }

    if (flags & 1) {
        // ORIGINAL BUG (error path only): this send is not gated on `result`. If the block read-back
        // or the high-byte write above failed, the write still goes out, with whatever m_dataBuf
        // holds (stale data for a block). On success paths it behaves as intended. Reproduced because
        // the wire bytes must match the original; see docs/rebuild_ecs.md (open question). This is the
        // path taken with strict writes OFF (the default); the strict branch above returns earlier.
        result = Transact(wCmd, argA, static_cast<BYTE>(argB), m_dataBuf, reply);
    }
    if (result == 1) {
        m_pendCmd = wCmd;
        m_pendArgA = argA;    // already +1 for a 16-bit value with a byte command
        m_pendArgB = argB;
        m_pendNone = 0;
        m_flags = flags;      // bit 0 clear: this write has not been sent yet
    } else {
        m_flags = 0xFFFFFFFF;
    }
    (void)flushed;   // the original sets a local here that is overwritten before use
    return result;
}

// Original: 0x40c637 CEcsBus::ReadRegRaw
int CEcsBus::ReadRegRaw(int regIdx, int argB, DWORD* value, DWORD flags)
{
    EcsReg reg = GetReg(regIdx);
    bool flushed = false;
    int r = FlushPendingWrite(reg, argB, &flushed);
    if (r != 1) return r;

    int rCmd = S8(reg.RCmd());
    BYTE rArgA = reg.RArgA();
    int roff = S8(reg.ROff());
    int grp = S8(reg.Group());
    int result;
    DWORD raw;

    if ((flags & 1) == 0 && m_lastRdCmd == rCmd && static_cast<DWORD>(m_lastRdArgA) == rArgA && m_lastRdArgB == argB) {
        // Same read as last time and no forced read: answer from the shadow copy.
        raw = BufGet(m_shadowBuf, roff);
        if (GetGroup(grp).Flags() & 4) raw = raw * 0x100 + BufGet(m_shadowBuf, roff + 1);
        result = 1;
    } else {
        // UNSURE/DEVIATION: the original passes an uninitialised 256-byte stack buffer as send data.
        // Read templates have no data tokens, so it is never sent; we pass zeros.
        BYTE sendDummy[kEcsBufSize] = {};
        // The reply data lands in m_dataBuf (+0x228), which is also the write buffer: this is how a
        // block write gets the current block contents.
        result = Transact(rCmd, rArgA, static_cast<BYTE>(argB), sendDummy, m_dataBuf);
        // The result is not checked before the buffer is used (faithful).
        raw = BufGet(m_dataBuf, roff);
        EcsCommand cmd = GetCommand(rCmd);
        if (GetGroup(grp).Flags() & 4) {
            if (cmd.Mode() == 0) {
                // 16-bit value through a byte command: second read at A+1 (A = high byte). The original
                // then shows a Shift-JIS box saying this case is not handled.
                result = Transact(rCmd, static_cast<BYTE>(rArgA + 1), static_cast<BYTE>(argB), sendDummy, m_dataBuf);
                raw = raw * 0x100 + BufGet(m_dataBuf, roff);
                EcsMessageBox(kMsgCaseNotConsidered);
            } else {
                raw = raw * 0x100 + BufGet(m_dataBuf, roff + 1);   // big-endian in the reply
            }
        }
        std::memcpy(m_shadowBuf, m_dataBuf, kEcsBufSize);
    }

    reg.SetRawValue(raw);   // cache the full raw value in REG +0x20 (also after a failed read)
    SetReg(regIdx, reg);
    DWORD mask = reg.Mask() == 0 ? 0xFFFF : reg.Mask();
    *value = static_cast<DWORD>(static_cast<int>(raw) >> (reg.Shift() & 0x1f)) & mask;

    if (result == 1) {
        m_lastRdCmd = rCmd;
        m_lastRdArgA = rArgA;
        m_lastRdArgB = argB;
        // UNSURE: this also overwrites the pending-write flags (+0x438). After a read with flags bit 0
        // clear, the last write counts as "not sent" again, so the next operation on a different write
        // triple re-sends it (with m_dataBuf, which now holds this read's reply data). Reproduced as
        // decompiled; only the bulk load/save loops pass flags 0. See docs/rebuild_ecs.md.
        m_flags = flags;
    } else {
        m_flags = 0xFFFFFFFF;
    }
    (void)flushed;
    return result;
}

// Original: 0x40ca8e CEcsBus::ReadRegDirect
// Uncached read through the second triplet (REG +0x16..0x18). Updates no cache state.
int CEcsBus::ReadRegDirect(int regIdx, int argB, DWORD* value, DWORD flags)
{
    EcsReg reg = GetReg(regIdx);
    bool flushed = false;
    int r = FlushPendingWrite(reg, argB, &flushed);
    if (r != 1) return r;

    // DEVIATION: the original's result variable is uninitialised when neither the flush nor the read
    // below runs (only possible when the pending write triple equals this register's read-2 triple).
    // We start at 1, what the flush or a cmd-0 Transact would have returned.
    int result = 1;
    int r2Cmd = S8(reg.R2Cmd());
    BYTE r2ArgA = reg.R2ArgA();
    BYTE sendDummy[kEcsBufSize] = {};   // see ReadRegRaw
    // UNSURE: this compares with the pending *write* triple (+0x428..), not the last read. Kept.
    if ((flags & 1) != 0 || m_pendCmd != r2Cmd || static_cast<DWORD>(m_pendArgA) != r2ArgA || m_pendArgB != argB)
        result = Transact(r2Cmd, r2ArgA, static_cast<BYTE>(argB), sendDummy, m_dataBuf);

    DWORD v = BufGet(m_dataBuf, S8(reg.R2Off()));
    EcsCommand cmd = GetCommand(r2Cmd);
    if (GetGroup(S8(reg.Group())).Flags() & 4) {
        if (cmd.Mode() == 0) {
            // UNSURE: here A is the LOW byte and A+1 (taken at offset +0x15) the high byte, the
            // opposite of WriteRegRaw/ReadRegRaw. Reproduced as decompiled.
            result = Transact(r2Cmd, static_cast<BYTE>(r2ArgA + 1), static_cast<BYTE>(argB), sendDummy, m_dataBuf);
            v = v + BufGet(m_dataBuf, S8(reg.ROff())) * 0x100u;
        } else {
            v = v * 0x100 + BufGet(m_dataBuf, S8(reg.ROff()));
        }
    }
    DWORD mask = reg.Mask() == 0 ? 0xFFFF : reg.Mask();
    *value = static_cast<DWORD>(static_cast<int>(v) >> (reg.Shift() & 0x1f)) & mask;
    (void)flushed;
    return result;
}

} // namespace windas
