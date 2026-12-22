// .prc adjustment-procedure files: record layout, typed parameter views and the loader.
// Ground truth: windas.exe.bak, CStepDlg::LoadPrc 0x42f074 and CPrcRunDlg::ExecStep 0x4302e2
// (decomp/raw), docs/notes_prc.md, tools/prc.py.
//
// File = N records of 0x80 bytes. Record 0 is the header, records 1..N-1 are steps; the last
// one is always an END (0x28) record. Each record is one union struct that the editor (DasEdit)
// wrote to disk whole, so bytes outside the fields of the record's step code are stale data.
#pragma once
#include "common/types.h"
#include <string>

namespace windas {
namespace prc {

constexpr int kRecordSize = 0x80;   // bytes per record on disk
constexpr int kMaxSteps   = 255;    // loader reads records 1..255
constexpr int kSlotCount  = 256;    // in-memory slots: header + 255 steps

// Step codes (record byte 0x19, "JOB"). Names without a JOB_ prefix in the exe's log strings are
// ours (the exe has no name string for them); see docs/notes_prc.md section 4.
enum PrcStepCode : BYTE {
    STEP_ADJUST          = 0x01,  // ours: sliders for up to 8 registers, waits for a button
    STEP_MESSAGE         = 0x02,  // ours: messages and buttons only, waits
    JOB_SERVICE_SAVE     = 0x03,
    JOB_USER_SAVE        = 0x04,
    JOB_COLOR_SAVE       = 0x05,
    JOB_AUDIO_SAVE       = 0x06,
    JOB_READ             = 0x07,
    JOB_WRITE            = 0x08,
    JOB_REG_WRITE        = 0x09,
    JOB_FACTORY          = 0x0A,
    JOB_FAIL_INFO        = 0x0B,
    JOB_MATH             = 0x0C,
    STEP_SKIP            = 0x0D,  // exe logs "=== SKIP done ==="
    JOB_ABL              = 0x0E,
    JOB_RSV_SET          = 0x0F,
    JOB_RSV_READ         = 0x10,
    JOB_RSV_WRITE        = 0x11,
    JOB_RGB_MIN_JMP      = 0x12,
    JOB_RGB_MAX_JMP      = 0x13,
    JOB_IRE_SET          = 0x14,
    JOB_MAX_MIN          = 0x15,
    JOB_SG_SET           = 0x16,
    JOB_DCNV_COND        = 0x17,
    JOB_DCNV_RST         = 0x18,
    STEP_DCNV_ADJUST     = 0x19,  // ours
    STEP_DCNV_TABLE      = 0x1A,  // ours, handled inside RunSteps
    STEP_ADJUST_MONITOR  = 0x1B,  // ours
    STEP_PRODUCT_INFO    = 0x1C,  // ours
    STEP_ADJUST_RESULT   = 0x1D,  // ours
    STEP_POLARITY_SWEEP  = 0x1E,  // ours (UNSURE what it is for)
    STEP_POLARITY_SHOW   = 0x1F,  // ours
    STEP_END             = 0x28,  // ours; never executed (it sits at index step_count)
    STEP_EMPTY           = 0x63,  // preset into unused memory slots by OnInitDialog; never on disk
};

// Offsets inside a step record (common part).
enum : int {
    REC_NAME    = 0x00,  // char[20], shown as " %-20s"
    REC_SIGNAL  = 0x14,  // u8 timing no. for the pattern generator (255 = unchanged, 201 = model default)
    REC_PATTERN = 0x15,  // u8 pattern no. 0..16 (255 = unchanged, 14 = IRE window)
    REC_RGB     = 0x16,  // u8 colour no. 0..6 / 10..16 (255 = unchanged)
    REC_WAIT    = 0x17,  // u8 wait code 1..40 (PrcWait 0x435867)
    REC_CODE    = 0x19,  // u8 step code (PrcStepCode)
    REC_PARAMS  = 0x1A,  // 0x64-byte parameter union
};

// One 0x80-byte record exactly as on disk. In memory the original keeps records at a stride of
// 0x82 (two unused bytes per slot); that padding is never read, so it is not modelled.
struct PrcRecord {
    BYTE raw[kRecordSize];

    BYTE  U8(int off) const  { return raw[off]; }
    WORD  U16(int off) const { return (WORD)(raw[off] | (raw[off + 1] << 8)); }
    short S16(int off) const { return (short)U16(off); }
    // NUL-terminated string starting at off. The original prints these with %s, which would run
    // past the field (and the record) if no NUL is present.
    // DEVIATION: original reads until a NUL wherever it is; we stop at the end of the record.
    std::string Str(int off) const;

    // Step header fields
    std::string Name() const { return Str(REC_NAME); }
    BYTE Signal() const   { return raw[REC_SIGNAL]; }
    BYTE Pattern() const  { return raw[REC_PATTERN]; }
    BYTE Rgb() const      { return raw[REC_RGB]; }
    BYTE WaitCode() const { return raw[REC_WAIT]; }
    BYTE Code() const     { return raw[REC_CODE]; }

    // Header record (record 0) fields
    std::string ChassisName() const { return Str(0x00); }   // char[12], not read by windas.exe
    std::string Title() const       { return Str(0x0C); }   // char[30], "%-30s"
    short StepCount() const         { return S16(0x2A); }   // includes the END record
};

// ---------------------------------------------------------------------------------------------
// Typed views of the parameter union, one per step code. Field offsets are record offsets and
// were read from the handlers in ExecStep 0x4302e2 (this+0x15e+rec*0x82+off). List terminators
// are NOT applied here: each handler applies its own rule (0xFFFF, < 1, 0, ...) exactly as the
// original does.
// ---------------------------------------------------------------------------------------------

// Common "screen" block of codes 0x01, 0x02, 0x1B..0x1F.
struct PrcScreenParams {
    WORD msgIds[8];   // 0x1A: message ids (hi byte 'A'..'Z' = table, lo byte = index), end 0xFFFF
    BYTE btnIds[5];   // 0x2A: F1..F5 button ids, end 0
    BYTE jumps[5];    // 0x2F: jump target per button, 0 = next step
    static PrcScreenParams Decode(const PrcRecord& r);
};

// 0x01 ADJUST
struct PrcAdjustParams {
    PrcScreenParams screen;
    WORD adjRegs[8];  // 0x34: registers to adjust; list ends at the first value < 1 (signed)
    static PrcAdjustParams Decode(const PrcRecord& r);
};

// 0x07 JOB_READ / 0x08 JOB_WRITE
struct PrcRegVarParams {
    WORD regs[25];    // 0x1A: registers, end 0xFFFF
    BYTE vIndex[25];  // 0x4C: V variable per register (valid 1..100)
    static PrcRegVarParams Decode(const PrcRecord& r);
};

// 0x09 JOB_REG_WRITE
struct PrcRegWriteParams {
    WORD  regs[25];   // 0x1A: registers, end 0xFFFF
    short values[25]; // 0x4C: constant per register
    static PrcRegWriteParams Decode(const PrcRecord& r);
};

// 0x0C JOB_MATH
struct PrcMathParams {
    std::string expr; // 0x1A: NUL-terminated "Vn=expr"
    static PrcMathParams Decode(const PrcRecord& r);
};

// 0x0E JOB_ABL
struct PrcAblParams {
    BYTE vIndex;      // 0x1A
    static PrcAblParams Decode(const PrcRecord& r);
};

// 0x0F JOB_RSV_SET
struct PrcRsvSetParams {
    WORD regs[25];    // 0x1A: all 25 are copied; 0xFFFF entries are skipped by the readers
    static PrcRsvSetParams Decode(const PrcRecord& r);
};

// 0x12 JOB_RGB_MIN_JMP / 0x13 JOB_RGB_MAX_JMP
struct PrcRgbJumpParams {
    WORD regs[3];     // 0x1A
    BYTE jumps[3];    // 0x20: step paired with each register, must be 1..step_count-1
    static PrcRgbJumpParams Decode(const PrcRecord& r);
};

// 0x14 JOB_IRE_SET
struct PrcIreParams {
    short ire;        // 0x1A: 0..100
    short boxPct;     // 0x1C: 0..100
    static PrcIreParams Decode(const PrcRecord& r);
};

// 0x15 JOB_MAX_MIN
struct PrcMaxMinParams {
    short mode;       // 0x1A: 1 = max, 2 = min
    BYTE  vList[25];  // 0x1C: V indices, end 0
    BYTE  resultV;    // 0x35
    static PrcMaxMinParams Decode(const PrcRecord& r);
};

// 0x16 JOB_SG_SET
struct PrcSgSetParams {
    WORD setReg;        // 0x1A: written with 1 unless 0xFFFF
    WORD toggleReg[3];  // 0x1C/0x1E/0x20: colour toggle registers for SG type 9 (0xFFFF = keep)
    static PrcSgSetParams Decode(const PrcRecord& r);
};

// 0x17 JOB_DCNV_COND
struct PrcDcnvCondParams {
    BYTE cols;          // 0x1A
    BYTE rows;          // 0x1B
    BYTE rowJumps[15];  // 0x1C: BYPASS target per grid row (row y uses rowJumps[y-1])
    WORD resetReg;      // 0x36: used by CDcnvPointDlg::OnSave 0x40ab9a
    static PrcDcnvCondParams Decode(const PrcRecord& r);
};

// 0x18 JOB_DCNV_RST
struct PrcDcnvRstParams {
    WORD  baseRegs[11]; // 0x1A: end 0
    short values[11];   // 0x30
    BYTE  counts[11];   // 0x46: number of consecutive registers from base
    static PrcDcnvRstParams Decode(const PrcRecord& r);
};

// 0x19 DCNV_ADJUST
struct PrcDcnvAdjustParams {
    BYTE x;             // 0x1A: grid point
    BYTE y;             // 0x1B
    WORD adjRegs[8];    // 0x1C (only 4 are used: ExecStep zeroes entry 4)
    BYTE btnIds[5];     // 0x2C (only 4 are used: ExecStep zeroes entry 4)
    BYTE jumps[5];      // 0x31
    WORD msgIds[5];     // 0x36 (only 5 copied; display reads up to 8)
    static PrcDcnvAdjustParams Decode(const PrcRecord& r);
};

// 0x1A DCNV_TABLE
struct PrcDcnvTableParams {
    short column;       // 0x1A: 1..4
    WORD  regs[48];     // 0x1C
    static PrcDcnvTableParams Decode(const PrcRecord& r);
};

// 0x1B ADJUST_MONITOR
struct PrcAdjustMonitorParams {
    PrcScreenParams screen;
    WORD  adjRegs[8];   // 0x34
    WORD  monRegs[8];   // 0x44: read-back registers (only 4 displayed)
    short monDelays[8]; // 0x54: ms before each read-back
    static PrcAdjustMonitorParams Decode(const PrcRecord& r);
};

// 0x1C PRODUCT_INFO
struct PrcProductInfoParams {
    PrcScreenParams screen;
    WORD regs[6];       // 0x34: year, week, serial byte 0..3 (LSB first)
    static PrcProductInfoParams Decode(const PrcRecord& r);
};

// 0x1D ADJUST_RESULT
struct PrcAdjustResultParams {
    PrcScreenParams screen;
    WORD  adjRegs[8];   // 0x34
    WORD  monRegs[2];   // 0x46, 0x48
    WORD  triggerReg;   // 0x4A
    short triggerValue; // 0x4C
    static PrcAdjustResultParams Decode(const PrcRecord& r);
};

// ---------------------------------------------------------------------------------------------
// The record array of CStepDlg (this+0x15e, pointer at this+0x8360) plus the loader.
// ---------------------------------------------------------------------------------------------
class CPrcFile {
public:
    CPrcFile();

    // Part of CStepDlg::OnInitDialog 0x42e3e7: every slot 1..255 gets name[0]=0 and code 0x63
    // before loading, so slots past the end of the file act like SKIP steps.
    void PresetSlots();

    // Original: 0x42f074 CStepDlg::LoadPrc (file part; the window title is built by the runner).
    // CFile::Open, Read(header, 0x80), then Read(slot i, 0x80) for i = 1..255 until a read
    // returns fewer than 0x80 bytes. A short read still copies its bytes into the slot.
    // No header field is validated.
    // UNSURE: when the file cannot be opened the original calls CFile::Read on a closed CFile,
    // which throws a CFileException out of OnInitDialog. We return false instead.
    bool LoadPrc(const std::string& path);
    void LoadFromBytes(const Bytes& data);

    const PrcRecord& Record(int i) const { return m_rec[i]; }
    PrcRecord& Record(int i) { return m_rec[i]; }
    const PrcRecord& Header() const { return m_rec[0]; }

    int RecordsRead() const { return m_recordsRead; }     // full step records read (excl. header)
    int TrailingBytes() const { return m_trailing; }      // bytes of a final short read (0 = none)

private:
    PrcRecord m_rec[kSlotCount];
    int m_recordsRead;
    int m_trailing;
};

} // namespace prc
} // namespace windas
