// CStdData: the chassis "standard" file (.std). The original keeps a 0x404c-byte block at this+4
// (global DAT_00460660, set by CGlobals::SetStd 0x43d97b). The file is a 16-byte header
// ("====STD=========", read and ignored) followed by a raw dump of the block. Field tables:
// docs/rebuild_data.md.
#pragma once
#include "common/types.h"
#include "data_io.h"
#include <memory>
#include <string>

namespace windas {

// One write of a register sequence (RunStdSequenceA 0x43e540 / RunStdSequenceB 0x43e69b).
// The list ends at the first reg == 0; a register named "Timer" means sleep value x 100 ms.
struct StdSeqEntry {
    int reg;      // register handle
    int value;
};
static_assert(sizeof(StdSeqEntry) == 8, "StdSeqEntry must be 8 bytes");

// MPU data block descriptor, 0x21c bytes: which registers a block of MPU_DATA / MPU_MODE values goes to
// (MpuWriteDefaults 0x4264ea, CLoadDataDlg 0x41a1db.., CSaveDataDlg 0x43c6db, 0x40b616).
struct StdMpuBlock {
    char        name[20];     // +0x00 e.g. "UMT", "Reg_8_1"
    BYTE        rows;         // +0x14 0 = one MPU_DATA page; >0 = MPU_MODE rows (UMT 30, TDT 30) (likely)
    BYTE        n;            // +0x15 number of registers
    short       preReg;       // +0x16 read before the block is written (UNSURE what for)
    short       postReg;      // +0x18 written with 0 after the block, if nonzero (e.g. a save command)
    BYTE        block;        // +0x1a register block = handle high byte
    BYTE        idx[256];     // +0x1b handle low byte of register k
    signed char flag[257];    // +0x11b per register: -1 / -99 = not written from the model (MpuWriteDefaults only logs it), else written
};
static_assert(sizeof(StdMpuBlock) == 0x21c, "StdMpuBlock must be 0x21c bytes");

// The 0x404c-byte std block.
struct StdBlock {
    StdSeqEntry seqA[10];         // 0x0000 RunStdSequenceA
    StdSeqEntry seqB[10];         // 0x0050 RunStdSequenceB
    int         count;            // 0x00a0 number of used StdMpuBlocks (0x43fa3f / 0x43fa5b)
    StdMpuBlock blocks[30];       // 0x00a4
    char        busFile[0x60];    // 0x3fec .bus / .ec2 file name, e.g. "CR1.ec2" (LoadModel's next file)
};
static_assert(sizeof(StdBlock) == 0x404c, "StdBlock must be 0x404c bytes");

class CStdData {
public:
    // Original: 0x43f9f0 CStdData::CStdData
    CStdData();
    // Original: 0x43fa1b CStdData::~CStdData
    ~CStdData();
    CStdData(CStdData&&) = default;
    CStdData& operator=(CStdData&&) = default;

    // Original: 0x43fa72 CStdData::GetData
    StdBlock* GetData() { return m_data.get(); }
    const StdBlock* GetData() const { return m_data.get(); }

    // Original: 0x43fd3e FUN_0043fd3e (proposed CStdData::Clear; no callers, Load does not call it)
    void Clear();

    // Original: 0x43fa3f FUN_0043fa3f (proposed CStdData::SetCount)
    void SetCount(int n) { m_data->count = n; }
    // Original: 0x43fa5b FUN_0043fa5b (proposed CStdData::GetCount)
    int GetCount() const { return m_data->count; }
    // Original: 0x43fa83 FUN_0043fa83 (proposed CStdData::GetBusFile): returns data+0x3fec
    const char* GetBusFile() const { return m_data->busFile; }
    // Original: 0x43fa99 FUN_0043fa99 (proposed CStdData::SetBusFile)
    void SetBusFile(const char* name);

    // Original: 0x43fc13 CStdData::Load
    // Returns the CFile::Open result. Does NOT clear first: a short file keeps the old bytes.
    int Load(const std::string& path);

    // Original: 0x43fcce FUN_0043fcce (proposed CStdData::LoadFile(CFile*)); returns bytes of the block read.
    unsigned LoadFile(CFileReader& file);

    // Original: 0x43fabf FUN_0043fabf (proposed CStdData::Save; no callers)
    int Save(const std::string& path) const;

    // Original: 0x43fb7d FUN_0043fb7d (proposed CStdData::SaveFile(CFile*))
    int SaveFile(CFileWriter& file) const;

    std::string BusFile() const { return FieldString(m_data->busFile, sizeof(m_data->busFile)); }

private:
    std::unique_ptr<StdBlock> m_data;   // this+4: malloc(0x404c)
};

} // namespace windas
