#include "prc/PrcFile.h"
#include <cstring>

namespace windas {
namespace prc {

std::string PrcRecord::Str(int off) const {
    std::string s;
    for (int i = off; i < kRecordSize && raw[i] != 0; ++i) s += (char)raw[i];
    return s;
}

// ---------------------------------------------------------------- typed parameter views

PrcScreenParams PrcScreenParams::Decode(const PrcRecord& r) {
    PrcScreenParams p;
    for (int i = 0; i < 8; ++i) p.msgIds[i] = r.U16(0x1A + 2 * i);
    for (int i = 0; i < 5; ++i) p.btnIds[i] = r.U8(0x2A + i);
    for (int i = 0; i < 5; ++i) p.jumps[i] = r.U8(0x2F + i);
    return p;
}

PrcAdjustParams PrcAdjustParams::Decode(const PrcRecord& r) {
    PrcAdjustParams p;
    p.screen = PrcScreenParams::Decode(r);
    for (int i = 0; i < 8; ++i) p.adjRegs[i] = r.U16(0x34 + 2 * i);
    return p;
}

PrcRegVarParams PrcRegVarParams::Decode(const PrcRecord& r) {
    PrcRegVarParams p;
    for (int i = 0; i < 25; ++i) p.regs[i] = r.U16(0x1A + 2 * i);
    for (int i = 0; i < 25; ++i) p.vIndex[i] = r.U8(0x4C + i);
    return p;
}

PrcRegWriteParams PrcRegWriteParams::Decode(const PrcRecord& r) {
    PrcRegWriteParams p;
    for (int i = 0; i < 25; ++i) p.regs[i] = r.U16(0x1A + 2 * i);
    for (int i = 0; i < 25; ++i) p.values[i] = r.S16(0x4C + 2 * i);
    return p;
}

PrcMathParams PrcMathParams::Decode(const PrcRecord& r) {
    PrcMathParams p;
    p.expr = r.Str(0x1A);
    return p;
}

PrcAblParams PrcAblParams::Decode(const PrcRecord& r) {
    PrcAblParams p;
    p.vIndex = r.U8(0x1A);
    return p;
}

PrcRsvSetParams PrcRsvSetParams::Decode(const PrcRecord& r) {
    PrcRsvSetParams p;
    for (int i = 0; i < 25; ++i) p.regs[i] = r.U16(0x1A + 2 * i);
    return p;
}

PrcRgbJumpParams PrcRgbJumpParams::Decode(const PrcRecord& r) {
    PrcRgbJumpParams p;
    for (int i = 0; i < 3; ++i) p.regs[i] = r.U16(0x1A + 2 * i);
    for (int i = 0; i < 3; ++i) p.jumps[i] = r.U8(0x20 + i);
    return p;
}

PrcIreParams PrcIreParams::Decode(const PrcRecord& r) {
    PrcIreParams p;
    p.ire = r.S16(0x1A);
    p.boxPct = r.S16(0x1C);
    return p;
}

PrcMaxMinParams PrcMaxMinParams::Decode(const PrcRecord& r) {
    PrcMaxMinParams p;
    p.mode = r.S16(0x1A);
    for (int i = 0; i < 25; ++i) p.vList[i] = r.U8(0x1C + i);
    p.resultV = r.U8(0x35);
    return p;
}

PrcSgSetParams PrcSgSetParams::Decode(const PrcRecord& r) {
    PrcSgSetParams p;
    p.setReg = r.U16(0x1A);
    for (int i = 0; i < 3; ++i) p.toggleReg[i] = r.U16(0x1C + 2 * i);
    return p;
}

PrcDcnvCondParams PrcDcnvCondParams::Decode(const PrcRecord& r) {
    PrcDcnvCondParams p;
    p.cols = r.U8(0x1A);
    p.rows = r.U8(0x1B);
    for (int i = 0; i < 15; ++i) p.rowJumps[i] = r.U8(0x1C + i);
    p.resetReg = r.U16(0x36);
    return p;
}

PrcDcnvRstParams PrcDcnvRstParams::Decode(const PrcRecord& r) {
    PrcDcnvRstParams p;
    for (int i = 0; i < 11; ++i) p.baseRegs[i] = r.U16(0x1A + 2 * i);
    for (int i = 0; i < 11; ++i) p.values[i] = r.S16(0x30 + 2 * i);
    for (int i = 0; i < 11; ++i) p.counts[i] = r.U8(0x46 + i);
    return p;
}

PrcDcnvAdjustParams PrcDcnvAdjustParams::Decode(const PrcRecord& r) {
    PrcDcnvAdjustParams p;
    p.x = r.U8(0x1A);
    p.y = r.U8(0x1B);
    for (int i = 0; i < 8; ++i) p.adjRegs[i] = r.U16(0x1C + 2 * i);
    for (int i = 0; i < 5; ++i) p.btnIds[i] = r.U8(0x2C + i);
    for (int i = 0; i < 5; ++i) p.jumps[i] = r.U8(0x31 + i);
    for (int i = 0; i < 5; ++i) p.msgIds[i] = r.U16(0x36 + 2 * i);
    return p;
}

PrcDcnvTableParams PrcDcnvTableParams::Decode(const PrcRecord& r) {
    PrcDcnvTableParams p;
    p.column = r.S16(0x1A);
    for (int i = 0; i < 48; ++i) p.regs[i] = r.U16(0x1C + 2 * i);
    return p;
}

PrcAdjustMonitorParams PrcAdjustMonitorParams::Decode(const PrcRecord& r) {
    PrcAdjustMonitorParams p;
    p.screen = PrcScreenParams::Decode(r);
    for (int i = 0; i < 8; ++i) p.adjRegs[i] = r.U16(0x34 + 2 * i);
    for (int i = 0; i < 8; ++i) p.monRegs[i] = r.U16(0x44 + 2 * i);
    for (int i = 0; i < 8; ++i) p.monDelays[i] = r.S16(0x54 + 2 * i);
    return p;
}

PrcProductInfoParams PrcProductInfoParams::Decode(const PrcRecord& r) {
    PrcProductInfoParams p;
    p.screen = PrcScreenParams::Decode(r);
    for (int i = 0; i < 6; ++i) p.regs[i] = r.U16(0x34 + 2 * i);
    return p;
}

PrcAdjustResultParams PrcAdjustResultParams::Decode(const PrcRecord& r) {
    PrcAdjustResultParams p;
    p.screen = PrcScreenParams::Decode(r);
    for (int i = 0; i < 8; ++i) p.adjRegs[i] = r.U16(0x34 + 2 * i);
    p.monRegs[0] = r.U16(0x46);
    p.monRegs[1] = r.U16(0x48);
    p.triggerReg = r.U16(0x4A);
    p.triggerValue = r.S16(0x4C);
    return p;
}

// ---------------------------------------------------------------- CPrcFile

CPrcFile::CPrcFile() : m_recordsRead(0), m_trailing(0) {
    // DEVIATION: original record array lives inside the (stack-allocated) dialog object and is
    // uninitialised until PresetSlots/LoadPrc; we start from zeros so a short header is defined.
    std::memset(m_rec, 0, sizeof(m_rec));
}

// Original: 0x42e3e7 CStepDlg::OnInitDialog (the slot preset loop before LoadPrc)
void CPrcFile::PresetSlots() {
    for (int i = 1; i < kSlotCount; ++i) {
        m_rec[i].raw[REC_CODE] = STEP_EMPTY;
        m_rec[i].raw[REC_NAME] = 0;
    }
}

// Original: 0x42f074 CStepDlg::LoadPrc (file reading part)
void CPrcFile::LoadFromBytes(const Bytes& data) {
    size_t pos = 0;
    auto readRecord = [&](PrcRecord& rec) -> size_t {   // CFile::Read(buf, 0x80)
        size_t n = data.size() - pos;
        if (n > (size_t)kRecordSize) n = kRecordSize;
        if (n) std::memcpy(rec.raw, data.data() + pos, n);
        pos += n;
        return n;
    };
    m_recordsRead = 0;
    m_trailing = 0;
    readRecord(m_rec[0]);
    for (int i = 1; i < kSlotCount; ++i) {
        size_t n = readRecord(m_rec[i]);
        if (n < (size_t)kRecordSize) {        // loop condition "0x7f < Read(...)"
            m_trailing = (int)n;
            break;
        }
        ++m_recordsRead;
    }
}

bool CPrcFile::LoadPrc(const std::string& path) {
    Bytes data;
    if (!ReadWholeFile(path, data)) return false;
    LoadFromBytes(data);
    return true;
}

} // namespace prc
} // namespace windas
