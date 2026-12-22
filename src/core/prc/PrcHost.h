// What the procedure engine needs from the rest of WinDAS besides register I/O, the pattern
// generator and the window: register metadata, ECS cache/group control, the standard-mode
// sequences, SG plumbing, plus the chassis/model data tables it reads directly.
#pragma once
#include "common/types.h"
#include <string>
#include <vector>

namespace windas {
namespace prc {

class IPrcHost {
public:
    virtual ~IPrcHost() = default;
    // CEcsBus::GetRegName 0x40d792 (register name from the bus file).
    virtual std::string GetRegName(WORD handle) = 0;
    // 0x40d816 / 0x40d884: register range (group max at +0x18 / min at +0x1c), as short.
    virtual short GetRegMax(WORD handle) = 0;
    virtual short GetRegMin(WORD handle) = 0;
    // CEcsBus::ClearCache 0x40c14d.
    virtual void ClearCache() = 0;
    // JobPolaritySweep/Show: for every ECS group (CEcsDevice::GetGroup) whose field +0x10 is
    // non-zero, set byte +0x12 to modeIndex and SetGroup it back.
    // UNSURE: meaning of those group fields (looks like "mode select" for multi-mode registers).
    virtual void SetGroupModeIndex(int modeIndex) = 0;
    virtual void RunStdSequenceA() = 0;      // RunStdSequenceA
    virtual void RunStdSequenceB() = 0;      // RunStdSequenceB
    // CSgCtrl::GetSgType 0x43eb6b (8 = manual SG, 9 = monitor-internal pattern).
    virtual int GetSgType() = 0;
    // CModel::SelectTiming (load timing no. into the SG parameter block); the runner also
    // reports the change to IPatternGenerator::SetSignal.
    virtual void SgSelectTiming(int signal) { (void)signal; }
    // FUN_0043e95b (copy timing into the SG parameter block) and FUN_0043efa8 (send to the SG).
    virtual void SgCopyTiming() = 0;
    virtual void SgSend() = 0;
    // 0x4606b0 / 0x4606b2: IRE level and window size used by pattern 13; set before SgSend.
    virtual void SgSetIreWindow(int ire, int boxPct) = 0;
};

// One standard-mode entry of the .std data (DAT_00460660, 0x21c bytes each); only the fields
// the polarity jobs read.
struct PrcStdModeEntry {
    bool  enabled = false;        // +0xb8
    BYTE  block = 0;              // +0xbe
    std::vector<BYTE> indices;    // +0xbf.. (count at +0xb9)
    short resetReg = 0;           // +0xbc
};

// Chassis / model data the engine reads straight from global tables (SetChassisGlobals 0x43d9a0).
struct PrcChassisData {
    // DAT_0046066c = chs+0x12c (special registers)
    WORD regModeCount   = 0;   // +0x0c NEXT_U_MODE
    WORD regServiceSave = 0;   // +0x14
    WORD regUserSave    = 0;   // +0x16
    WORD regAudioSave   = 0;   // +0x18
    WORD regColorSave   = 0;   // +0x22
    WORD regAbl         = 0;   // +0x28
    WORD regHFreq       = 0;   // +0x2a
    WORD regVFreq       = 0;   // +0x2c
    WORD regSyncStatus  = 0;   // +0x2e
    WORD regMode        = 0;   // +0x32
    // DAT_00460674 = chs data
    std::vector<short> linkFrom;   // +0x548 (count at +0x544)
    std::vector<short> linkTo;     // +0x5ac
    short sgSettleCount = 0;       // +0x678: SG settle time in 100 ms units (used if 0..255)
    // DAT_0046067c = model data
    short presetTimings = 0;       // +0x10
    short userTimings   = 0;       // +0x12
    short defaultTiming = 0;       // +0x14 (used for signal 201)
    WORD  umtNo         = 0;       // +0x8bfc (1-based index among enabled std entries)
    // DAT_00460660 = std mode entries (count from FUN_0043fa5b)
    std::vector<PrcStdModeEntry> stdModes;
    // g_bDebug (0x460696)
    bool debug = false;
};

} // namespace prc
} // namespace windas
