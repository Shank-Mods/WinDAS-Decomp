// CChsData: one chassis (.chs file). The original keeps a 0x974-byte block at this+4 and the rest of
// the program reads it through pointers set by SetChassisGlobals 0x43d9a0:
//   DAT_00460674 = block, DAT_00460670 = +0x14 (timing table), DAT_0046066c = +0x12c (item table),
//   DAT_00460664 = +0x2b8 (failure list), DAT_00460668 = +0x81c (thunk registers).
// The .chs file is a raw dump of the block's first 0x85c bytes; the loader asks for 0x974 bytes, so
// the last 0x118 bytes always keep their Clear() values. Field tables: docs/rebuild_data.md.
//
// Every "handle" below is a register handle (block << 8 | index) into the chassis .bus/.ec2 tables
// (docs/notes_cmdtable.md); 0 means "none".
#pragma once
#include "common/types.h"
#include "data_io.h"
#include <functional>
#include <memory>
#include <string>

namespace windas {

// 0x118-byte preset-timing table at chs+0x14 (used by the Fact preset dialogs); a second copy at
// chs+0x85c is filled only by Clear() and never read.
struct ChsTimingTable {
    short count;            // +0x00 number of slider handles used by CFactPresetDlg::OnHScroll
    short handles[30];      // +0x02 slider registers (0x41280f / 0x4171c0 write handles[i])
    short w3e[30];          // +0x3e UNSURE: per-slider value (CR1: 0x5f, 0x6c, ...); no reader traced
    BYTE  b7a[30];          // +0x7a UNSURE: zero in every file; no reader traced
    short w98[30];          // +0x98 UNSURE: more UMT-block handles (CR1 0x0906..0x090c); no reader traced
    short presetRegs[5];    // +0xd4 = chs+0xe8: the 5 registers written per preset (0x40b074, 0x40f344)
    short wde;              // +0xde UNSURE (CR1 1, G1 2)
    short we0[10];          // +0xe0 UNSURE: handles (CR1 0x090d, 0x090f, 0x090f)
    short wf4[10];          // +0xf4 UNSURE: zero in CR1/G1
    int   d108[4];          // +0x108 UNSURE
};
static_assert(sizeof(ChsTimingTable) == 0x118, "ChsTimingTable must be 0x118 bytes");

// Failure-status register with names for its 8 bits (CFailureDlg 0x418c0d / 0x418e56).
struct ChsFailure {
    short reg;              // +0x00 status register; 0 ends the list
    char  bitNames[8][16];  // +0x02 name of bit k ("" = not shown)
};
static_assert(sizeof(ChsFailure) == 0x82, "ChsFailure must be 0x82 bytes");

// Register/value list run on entering / leaving service mode (MonitorEnterService 0x43dab2,
// MonitorExitService 0x43ded7). A register named "Timer" means sleep value x 100 ms.
struct ChsRegList {
    int   d0;               // +0x00 UNSURE: zero everywhere; not read
    short regs[10];         // +0x04 handles, 0-terminated
    short values[10];       // +0x18
};
static_assert(sizeof(ChsRegList) == 0x2c, "ChsRegList must be 0x2c bytes");

// The 0x974-byte chassis block.
struct ChsBlock {
    char           stdFile[16];     // 0x000 .std file name, e.g. "CR1.std" (LoadModel's next file)
    short          w10;             // 0x010 UNSURE: 1 in every file and after Clear; no reader traced
    BYTE           pad12[2];        // 0x012
    ChsTimingTable timing;          // 0x014 (DAT_00460670)
    short          items[70];       // 0x12c well-known register table (DAT_0046066c), see rebuild_data.md
    signed char    menuFlags[5][10];// 0x1b8 char in the original (movsx at 0x41d907/0x41d93e); 1 = enabled; +0x1c3 Fact preset menu, +0x1c4 Maintenance menu
    BYTE           pad1ea[2];       // 0x1ea
    int            d1ec;            // 0x1ec UNSURE: zero everywhere; not read
    short          w1f0[100];       // 0x1f0 UNSURE: zero everywhere; not read
    ChsFailure     failure[5];      // 0x2b8 (DAT_00460664); Failure menu enabled iff failure[0].reg != 0
    BYTE           pad542[2];       // 0x542
    int            sliderCount;     // 0x544 pairs used by CStepDlg::SetupSliders 0x434682
    short          sliderA[50];     // 0x548 register shown on a slider ...
    short          sliderB[50];     // 0x5ac ... and the paired register used with it
    ChsRegList     enterService;    // 0x610
    ChsRegList     exitService;     // 0x63c
    char           name[16];        // 0x668 chassis name, e.g. "CR1"
    short          sgWait;          // 0x678 pattern-generator settle wait, x 100 ms (0x405026)
    BYTE           z67a[0x1a2];     // 0x67a zero in Clear; not read (G1 has 0xCD junk here)
    short          thunkRegs[30];   // 0x81c (DAT_00460668) registers the one-line thunks 0x40978b.. write 1 to
    signed char    maintFlags[4];   // 0x858 char in the original (movsx at 0x420ade..); Maintenance dialog buttons enabled (0x4209d3 reads +0x858..0x85a)
    ChsTimingTable timingDefault;   // 0x85c beyond the file: always Clear()'s defaults, never read
};
static_assert(sizeof(ChsBlock) == 0x974, "ChsBlock must be 0x974 bytes");

// Byte offsets into the item table (chs+0x12c), as used by the code. Names are from the CR1/G1
// register names they point at and from the code that uses them (see rebuild_data.md for sources).
enum ChsItem : int {
    CHS_ITEM_CONTRAST     = 0x00,
    CHS_ITEM_BRIGHTNESS   = 0x02,
    CHS_ITEM_N_FACT_PRE   = 0x06,
    CHS_ITEM_NEXT_U_MODE  = 0x0c,
    CHS_ITEM_SERVICE_SAVE = 0x14,
    CHS_ITEM_RESTORE      = 0x1a,
    CHS_ITEM_ERASE_UMT    = 0x1e,
    CHS_ITEM_ETI_UPPER    = 0x34,
    CHS_ITEM_ETI_LOWER    = 0x36,
    CHS_ITEM_POWER        = 0x64,   // MonitorPowerOn/Off; PowerOff writes handle+1 on one path (UNSURE why)
    CHS_ITEM_KEY_ON_OFF   = 0x66,
    CHS_ITEM_UMT_ON_OFF   = 0x68,
    CHS_ITEM_DEGAUSS      = 0x6a,
    CHS_ITEM_AGING        = 0x6c,   // CMaintenanceDlg::OnAging 0x421220 (likely)
};

class CChsData {
public:
    // Original: 0x404950 CChsData::CChsData
    CChsData();
    // Original: 0x40497b CChsData::~CChsData
    ~CChsData();
    CChsData(CChsData&&) = default;
    CChsData& operator=(CChsData&&) = default;

    // Original: 0x40499f CChsData::GetData
    ChsBlock* GetData() { return m_data.get(); }
    const ChsBlock* GetData() const { return m_data.get(); }

    // Original: 0x4049b0 FUN_004049b0 (proposed CChsData::Clear)
    void Clear();

    // Original: 0x404e68 CChsData::Load
    // Returns the CFile::Open result (1 opened / 0 not). Clears, then reads the file.
    int Load(const std::string& path);

    // Original: 0x404f1f FUN_00404f1f (proposed CChsData::LoadFile(CFile*))
    // One Read of 0x974 bytes; returns the byte count read.
    unsigned LoadFile(CFileReader& file);

    // Original: 0x404f4b FUN_00404f4b (proposed CChsData::Save; no callers)
    int Save(const std::string& path) const;

    // Original: 0x404ffd FUN_00404ffd (proposed CChsData::SaveFile(CFile*)): writes all 0x974 bytes.
    int SaveFile(CFileWriter& file) const;

    // Original: 0x405026 FUN_00405026 (proposed CChsData::WaitSg)
    // Sleeps sgWait x 100 ms if 0 <= sgWait < 0x100. `sleepMs` defaults to a real sleep.
    void WaitSg(const std::function<void(int ms)>& sleepMs = std::function<void(int)>()) const;

    std::string StdFile() const { return FieldString(m_data->stdFile, sizeof(m_data->stdFile)); }

private:
    std::unique_ptr<ChsBlock> m_data;   // this+4: malloc(0x974)
};

} // namespace windas
