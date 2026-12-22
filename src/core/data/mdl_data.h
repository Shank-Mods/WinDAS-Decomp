// CMdlData: one model (.mdl file). The original keeps a 0x8C00-byte block at this+4 (global
// pointer DAT_0046067c) and the rest of the program reads it by offset; MdlBlock below is that block
// with every offset named. Format notes: docs/notes_models.md section 2, docs/rebuild_data.md.
//
// NAMES.md calls 0x41ead0 / 0x41f5ae "CModel::Clear" / "CModel::Load(CFile*)": that is the same class
// (CMdlData::Load 0x41f4ff calls 0x41f5ae on `this`), so they are CMdlData methods here.
#pragma once
#include "common/types.h"
#include "data_io.h"
#include <memory>
#include <string>

namespace windas {

// Timing record, 0x50 bytes (PRE_PARA, ADJ_PARA, AVPRE_PARA).
struct MdlTiming {
    char  name[16];      // 0x00 e.g. "VGA_60Hz"
    float dotClockMHz;   // 0x10
    float fhKHz;         // 0x14
    float fvHz;          // 0x18
    BYTE  pad1c[4];      // 0x1c never set (0xCC in files)
    short h[6];          // 0x20 H total, blank, front porch, sync, back porch, active (pixels)
    short v[6];          // 0x2c V total, blank, front porch, sync, back porch, active (lines)
    BYTE  syncType;      // 0x38 0 / 2 / 3 (meaning UNSURE, see notes_models.md)
    BYTE  flag39;        // 0x39 probably H sync polarity (guess)
    BYTE  flag3a;        // 0x3a probably V sync polarity (guess)
    BYTE  flag3b;        // 0x3b probably interlace (guess)
    char  sizeStr[8];    // 0x3c e.g. "388*291"; default "111*222"
    short w44;           // 0x44 small number in PRE records (guess: SG timing program number)
    BYTE  tail46[10];    // 0x46 always zero
};
static_assert(sizeof(MdlTiming) == 0x50, "MdlTiming must be 0x50 bytes");

// MPU_MODE block, 0x710 bytes.
struct MdlMpuMode {
    int   head;           // 0x000
    short grid[30][30];   // 0x004 row stride 0x3c (meaning of rows/columns UNSURE)
    char  tail[4];        // 0x70c "PREP" after Clear (see CMdlData::Clear)
};
static_assert(sizeof(MdlMpuMode) == 0x710, "MdlMpuMode must be 0x710 bytes");

// The 0x8C00-byte model block.
struct MdlBlock {
    char       chsFile[16];        // 0x0000 chassis file name, e.g. "CR1.chs"
    short      nPre;               // 0x0010 PRE_PARA count (capacity 30)
    short      nAdj;               // 0x0012 ADJ_PARA count (capacity 20)
    short      defaultPre;         // 0x0014 1-based PRE index used for timing id 201
    short      w16;                // 0x0016 read and written, never used (0xCDCD in most files)
    MdlTiming  pre[30];            // 0x0018
    MdlTiming  adj[20];            // 0x0978
    BYTE       curTiming[0x74];    // 0x0fb8 runtime only: current timing (CModel::SelectTiming 0x420190)
    int        nMpuData;           // 0x102c MPU_DATA count (capacity 20)
    int        nMpuMode;           // 0x1030 MPU_MODE count (capacity 10)
    short      mpuData[20][256];   // 0x1034 register defaults, indexed by register index in a block
    MdlMpuMode mpuMode[10];        // 0x3834
    int        nPrc;               // 0x7ed4 procedure count
    char       prc[30][16];        // 0x7ed8 .prc base names (Procedure menu)
    int        nTup;               // 0x80b8 touch-up count
    char       tup[5][16];         // 0x80bc touch-up .prc names
    BYTE       tupExtra[0x74];     // 0x810c read/written with TUP_DATA, all zero in every file
    short      spA[15][6];         // 0x8180 SPECIAL tables (meaning UNSURE)
    short      spB[5][10];         // 0x8234
    short      spC[5][10];         // 0x8298
    short      spD[5][15][10];     // 0x82fc
    short      nAvPre;             // 0x88d8 AVPRE_PARA count (capacity 10)
    BYTE       pad88da[2];         // 0x88da
    MdlTiming  avPre[10];          // 0x88dc
    unsigned short umtNo;          // 0x8bfc (unsigned: zero-extended at 0x41d9d8, 0x437fa5, 0x4400e2, 0x440220) 1-based MPU_MODE block for UMT Init (valid 1..30)
    BYTE       pad8bfe[2];         // 0x8bfe
};
static_assert(sizeof(MdlBlock) == 0x8C00, "MdlBlock must be 0x8C00 bytes");

class CMdlData {
public:
    // Original: 0x41ea70 CMdlData::CMdlData
    CMdlData();
    // Original: 0x41ea9b CMdlData::~CMdlData
    ~CMdlData();
    CMdlData(CMdlData&&) = default;
    CMdlData& operator=(CMdlData&&) = default;

    // Original: 0x41eabf CMdlData::GetData
    MdlBlock* GetData() { return m_data.get(); }
    const MdlBlock* GetData() const { return m_data.get(); }

    // Original: 0x41ead0 CModel::Clear
    void Clear();

    // Original: 0x41f4ff CMdlData::Load
    // Returns the CFile::Open result (nonzero = opened), NOT whether the contents were good.
    int Load(const std::string& path);

    // Original: 0x41f5ae CModel::Load(CFile*)
    // Returns 1, or 0 when the magic dword isn't "MDL=" (after "*.mdl data is wrong." is shown).
    int Load(CFileReader& file);

    // Original: 0x41fbb8 CMdlData::Save(CFile*)
    int Save(CFileWriter& file) const;

    // Original: 0x41fb06 FUN_0041fb06 (proposed CMdlData::SaveFile; no callers in the original)
    int SaveFile(const std::string& path) const;

    // Rebuild accessors.
    std::string ChsFile() const { return FieldString(m_data->chsFile, sizeof(m_data->chsFile)); }

private:
    std::unique_ptr<MdlBlock> m_data;   // this+4: malloc(0x8c00)
};

} // namespace windas
