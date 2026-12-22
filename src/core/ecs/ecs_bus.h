// CEcsBus: the register layer on top of CEcsPort (original ctor 0x40bea0, vtable 0x45069c), and
// CEcsMonitor (ctor 0x40b870, vtable 0x450698), the object the program actually creates (g_pEcs).
//
// A register handle is (block << 8) | index; REG index = GetBlockStart(block) + index. Each REG record
// names the command ids and address bytes used to read and write it (docs/notes_cmdtable.md section 3).
//
// NAMES.md lists some of these functions under the class name CEcsDevice (session 3 naming). They are
// the same class: CEcsDevice::CEcsDevice 0x40bfae is just CEcsBus's second (default) constructor, with
// the same vtable 0x45069c. The rebuild uses CEcsBus throughout.
#pragma once
#include "ecs/ecs_port.h"
#include <string>

namespace windas {

constexpr int kEcsRegTableSize   = 4000;    // calloc(4000, 0x24)
constexpr int kEcsGroupTableSize = 100;     // calloc(100, 0x20)
constexpr int kEcsBlockTableSize = 0x100;   // calloc(0x100, 0x10); also the size of blockStart[] (+0x458)
constexpr int kEcsTbl4Size       = 0x100;   // calloc(0x100, 0x24) at +0x454: purpose unknown, never loaded

// SAFETY SWITCH "strict writes" (rebuild-only; docs/review_safety.md finding S1, docs/rebuild_ecs.md
// "Wave 3 safety"). The original WriteRegRaw 0x40c1c0 still sends the final write after its read-back
// (block read, masked read-modify-write read, or high byte of a 16-bit byte-command write) failed, with
// stale or corrupt buffer data, and reports success if that write is ACKed.
//   false (DEFAULT) = original behaviour, wire-identical to windas.exe (the golden traces need this).
//   true            = after such a failure nothing more is sent for that write; the error is returned.
// The owner has not decided yet. To turn it on:
//   - for one bus at run time: bus.SetStrictWrites(true) right after creating the CEcsMonitor, or
//   - for every bus created afterwards: change this constant to true and rebuild.
constexpr bool kEcsStrictWritesDefault = false;

// REG record, 0x24 bytes. Fields are kept as raw bytes because the original reads every byte field as a
// signed char (movsx) when it uses it as a number; the accessors return the raw byte.
struct EcsReg {
    BYTE raw[0x24] = {};
    const char* Name() const { return reinterpret_cast<const char*>(raw); }   // char[16]
    BYTE WCmd() const   { return raw[0x10]; }   // write: command id
    BYTE WArgA() const  { return raw[0x11]; }   // write: arg A (address)
    BYTE WOff() const   { return raw[0x12]; }   // write: offset of the value in the data buffer
    BYTE RCmd() const   { return raw[0x13]; }   // read: command id
    BYTE RArgA() const  { return raw[0x14]; }   // read: arg A
    BYTE ROff() const   { return raw[0x15]; }   // read: offset in the reply data
    BYTE R2Cmd() const  { return raw[0x16]; }   // second read triplet (ReadRegDirect only)
    BYTE R2ArgA() const { return raw[0x17]; }
    BYTE R2Off() const  { return raw[0x18]; }
    BYTE Group() const  { return raw[0x19]; }   // GRP index; 0 = no-op register
    BYTE Shift() const  { return raw[0x1a]; }
    DWORD Mask() const  { return Dword(0x1c); } // 0 means 0xFFFF
    DWORD RawValue() const { return Dword(0x20); }   // cached raw value (set by ReadRegRaw)
    void SetRawValue(DWORD v);
    DWORD Dword(int off) const;
};

// GRP record, 0x20 bytes.
struct EcsGroup {
    BYTE raw[0x20] = {};
    const char* Name() const { return reinterpret_cast<const char*>(raw); }   // char[16]
    DWORD ArgBSource() const;                   // +0x10 (meaning UNSURE, see notes_cmdtable.md)
    BYTE Flags() const { return raw[0x14]; }    // bit 2 (0x04) = 16-bit value
    BYTE TimeoutClass() const { return raw[0x15]; }   // 6 = 20 s port timeout
    BYTE ArgB() const { return raw[0x16]; }     // arg B for Transact
    int Max() const;                            // +0x18
    int Min() const;                            // +0x1c
};

// R_B record, 0x10 bytes.
struct EcsBlock {
    BYTE raw[0x10] = {};
    BYTE Count() const { return raw[0]; }
    const char* Name() const { return reinterpret_cast<const char*>(raw + 1); }   // char[15]
};

class CEcsBus : public CEcsPort, public IRegisterIO {
public:
    // Original: 0x40bea0 CEcsBus::CEcsBus(int portNo)
    explicit CEcsBus(ITransport* transport);
    // Original: 0x40bfae CEcsDevice::CEcsDevice() (default ctor of the same class; no port)
    CEcsBus();
    // Original: 0x40c0aa (destructor)
    // Original: 0x40d900 (scalar deleting destructor, vtable slot 0: ~CEcsBus + delete if flag & 1)
    ~CEcsBus() override;

    // ---- loading ----
    // Original: 0x40d612 CEcsBus::LoadFile(CString path). Returns nonzero if the file opened.
    int LoadFile(const std::string& path);
    // Original: 0x40d098 CEcsDevice::LoadTables(CFile*): FOR (LoadCommands), GRP, R_B, REG, then
    // BuildBlockIndex.
    int LoadTables(EcsFileReader& file);
    // Original: 0x40d017 CEcsDevice::BuildBlockIndex
    void BuildBlockIndex();

    // ---- saving (no callers in windas.exe; mirror of the loaders) ----
    // Original: 0x40d29c CEcsDevice::SaveTables(CFile*): FOR (SaveCommands), GRP, R_B, REG. Returns 1.
    int SaveTables(EcsFileWriter& file) const;
    // Original: 0x40d4f9 CEcsDevice::SaveFile(CString name): opens m_path + "\\" + name with
    // modeCreate|modeWrite|shareDenyWrite (0x1021) and calls SaveTables. Returns nonzero if it opened.
    int SaveFile(const std::string& name) const;
    // Original: 0x40d4a5 CEcsBus::SetFileName(CString): sets the directory (+0x858) SaveFile uses.
    void SetFileName(const std::string& dir) { m_path = dir; }
    const std::string& GetFileName() const { return m_path; }   // rebuild-only view

    // ---- table access ----
    // Original: 0x40cdb5 CEcsBus::GetReg(out, idx) (returns a copy)
    EcsReg GetReg(int idx) const;
    // Original: 0x40cd89 CEcsDevice::SetReg(idx, rec)
    void SetReg(int idx, const EcsReg& rec);
    // Original: 0x40cde4 (returns a pointer to REG record idx). Name ours.
    const EcsReg* GetRegPtr(int idx) const;
    // Original: 0x40ce2e CEcsBus::GetGroup(out, idx)
    EcsGroup GetGroup(int idx) const;
    // Original: 0x40ce02 CEcsDevice::SetGroup(idx, rec)
    void SetGroup(int idx, const EcsGroup& rec);
    // Original: 0x40cecc CEcsDevice::GetBlock(idx) (returns a pointer)
    const EcsBlock* GetBlock(int idx) const;
    // Original: 0x40ce5d CEcsBus::SetBlock(idx, rec) (16-byte record by value)
    void SetBlock(int idx, const EcsBlock& rec);
    // Original: 0x40ce92 CEcsBus::GetBlockRec(out, idx) (returns a copy)
    EcsBlock GetBlockRec(int idx) const;
    // Fourth table (+0x454, 0x100 x 0x24 bytes): allocated, never loaded or saved; only these accessors.
    // Original: 0x40ceea CEcsBus::SetAux(idx, rec) (0x24-byte record by value)
    void SetAux(int idx, const BYTE (&rec)[0x24]);
    // Original: 0x40cf16 CEcsBus::GetAux(out, idx) (copies 0x24 bytes out)
    void GetAux(int idx, BYTE (&out)[0x24]) const;
    // Original: 0x40cf45 CEcsBus::GetAuxPtr(idx)
    const BYTE* GetAuxPtr(int idx) const;
    // Original: 0x40d07e CEcsBus::GetBlockStart(block)
    int GetBlockStart(int block) const;
    // Original: 0x40d792 CEcsBus::GetRegName(handle): pointer to the REG record, whose first field is
    // the name. Callers test the first character (e.g. '#' in MonitorPowerOn).
    const char* GetRegName(WORD handle) const;
    // Original: 0x40d7db (same, with block and index separately). Name ours.
    const char* GetRegNameByBlock(int block, int index) const;
    // Original: 0x40d816 (group max of the register's group, as a short). Name ours.
    short GetRegMax(WORD handle) const;
    // Original: 0x40d884 (group min, as a short). Name ours.
    short GetRegMin(WORD handle) const;
    // Original: 0x40d6cd (clamp *value to the group range of REG idx: 2 = clamped to max,
    // 0 = clamped to min, 1 = in range). Name ours.
    int ClampToRange(int idx, int* value) const;

    // Original: 0x40cf7c CEcsBus::GetRegCount (name ours)
    int GetRegCount() const { return m_regCount; }
    // Original: 0x40cf63 CEcsBus::SetRegCount (name ours)
    void SetRegCount(int n) { m_regCount = n; }
    // Original: 0x40cfa9 CEcsDevice::GetGroupCount
    int GetGroupCount() const { return m_groupCount; }
    // Original: 0x40cf90 CEcsBus::SetGroupCount (name ours)
    void SetGroupCount(int n) { m_groupCount = n; }
    // Original: 0x40cfd6 CEcsDevice::GetBlockCount
    int GetBlockCount() const { return m_blockCount; }
    // Original: 0x40cfbd CEcsBus::SetBlockCount (name ours)
    void SetBlockCount(int n) { m_blockCount = n; }
    // Original: 0x40d003 CEcsBus::GetAuxCount (+0x224)
    int GetAuxCount() const { return m_tbl4Count; }
    // Original: 0x40cfea CEcsBus::SetAuxCount
    void SetAuxCount(int n) { m_tbl4Count = n; }

    // ---- register I/O ----
    // Original: 0x40b8d0 CEcsBus::ReadReg(handle, &value, flags)
    int ReadReg(WORD handle, int& value, int flags) override;
    // Original: 0x40ba83 CEcsBus::WriteReg(handle, value, flags)
    int WriteReg(WORD handle, int value, int flags) override;
    // Original: 0x40bc39 CEcsDevice::ReadRegDirectH(handle, &value, flags) (no callers found)
    int ReadRegDirectH(WORD handle, DWORD* value, DWORD flags);

    // Original: 0x40c1c0 CEcsBus::WriteRegRaw(regIdx, argB, value, flags)
    int WriteRegRaw(int regIdx, int argB, int value, DWORD flags);
    // Original: 0x40c637 CEcsBus::ReadRegRaw(regIdx, argB, &value, flags)
    int ReadRegRaw(int regIdx, int argB, DWORD* value, DWORD flags);
    // Original: 0x40ca8e CEcsBus::ReadRegDirect(regIdx, argB, &value, flags)
    int ReadRegDirect(int regIdx, int argB, DWORD* value, DWORD flags);

    // Original: 0x40c14d CEcsBus::ClearCache: forget the pending write and the last read.
    void ClearCache();

    // Rebuild-only views of the two register buffers (+0x228 data/reply buffer, +0x328 shadow copy).
    const BYTE* DataBuffer() const { return m_dataBuf; }
    const BYTE* ShadowBuffer() const { return m_shadowBuf; }

    // Rebuild-only safety switch (see kEcsStrictWritesDefault above). Not part of the original class.
    void SetStrictWrites(bool on) { m_strictWrites = on; }
    bool GetStrictWrites() const { return m_strictWrites; }

protected:
    // Flush check shared by WriteRegRaw / ReadRegRaw / ReadRegDirect: if a write is pending (flags bit 0
    // was clear) and it is not for this register's write triple, send it now.
    // Returns 1 if nothing to do or the flush succeeded (and sets *flushed), else the Transact error.
    int FlushPendingWrite(const EcsReg& reg, int argB, bool* flushed);

    int m_regCount = 1;                       // +0x218
    int m_groupCount = 1;                     // +0x21c
    int m_blockCount = 1;                     // +0x220
    int m_tbl4Count = 1;                      // +0x224
    BYTE m_dataBuf[kEcsBufSize] = {};         // +0x228: data sent by writes, reply data of reads
    BYTE m_shadowBuf[kEcsBufSize] = {};       // +0x328: copy of the last read reply (read cache)
    int m_pendCmd = -1;                       // +0x428: last write: command id
    int m_pendArgA = -1;                      // +0x42c:             arg A
    int m_pendArgB = -1;                      // +0x430:             arg B
    int m_pendNone = -1;                      // +0x434: 0 after a write succeeded, -1 after ClearCache
    DWORD m_flags = 0xFFFFFFFF;               // +0x438: flags of the last op; bit 0 clear = write not sent
    int m_lastRdCmd = -1;                     // +0x43c: last read: command id
    int m_lastRdArgA = -1;                    // +0x440:            arg A
    int m_lastRdArgB = -1;                    // +0x444:            arg B
    EcsReg m_regs[kEcsRegTableSize];          // +0x448 (pointer in the original)
    EcsGroup m_groups[kEcsGroupTableSize];    // +0x44c
    EcsBlock m_blocks[kEcsBlockTableSize];    // +0x450
    BYTE m_tbl4[kEcsTbl4Size][0x24] = {};     // +0x454 (unused by everything rebuilt here)
    int m_blockStart[kEcsBlockTableSize] = {};// +0x458
    std::string m_path;                       // +0x858 (SetFileName/SaveFile only; no callers in the exe)
    bool m_strictWrites = kEcsStrictWritesDefault;   // rebuild-only (not in the original 0x85c layout)
};

class CEcsMonitor : public CEcsBus {
public:
    // Original: 0x40b870 CEcsMonitor::CEcsMonitor(int portNo)
    explicit CEcsMonitor(ITransport* transport) : CEcsBus(transport) {}
    // Original: 0x40b895 (default ctor)
    CEcsMonitor() : CEcsBus() {}
    // Original: 0x40b8b4 (destructor)
    // Original: 0x40be70 (scalar deleting destructor, vtable slot 0)
    ~CEcsMonitor() override = default;

    // CEcsMonitor forwarding thunks (address range 0x40b870..0x40be6e, same as the ctors). Each just
    // calls the CEcsBus method; NAMES.md lists 0x40bdf1 as CEcsDevice::LoadFile (= this class's thunk).
    // Original: 0x40bdf1 CEcsDevice::LoadFile(CString) -> CEcsBus::LoadFile
    int LoadFile(const std::string& path) { return CEcsBus::LoadFile(path); }
    // Original: 0x40bd93 CEcsMonitor::SetFileName(CString) -> CEcsBus::SetFileName 0x40d4a5
    void SetFileName(const std::string& dir) { CEcsBus::SetFileName(dir); }
    // Original: 0x40bd7a CEcsMonitor::GetRegPtr -> 0x40cde4
    const EcsReg* GetRegPtr(int idx) const { return CEcsBus::GetRegPtr(idx); }
    // Original: 0x40be5b CEcsMonitor::GetRegCount -> 0x40cf7c
    int GetRegCount() const { return CEcsBus::GetRegCount(); }
};

} // namespace windas
