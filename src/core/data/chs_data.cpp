#include "chs_data.h"
#include <chrono>
#include <cstddef>
#include <cstring>
#include <thread>

namespace windas {

static_assert(offsetof(ChsTimingTable, w3e) == 0x3e, "");
static_assert(offsetof(ChsTimingTable, b7a) == 0x7a, "");
static_assert(offsetof(ChsTimingTable, w98) == 0x98, "");
static_assert(offsetof(ChsTimingTable, presetRegs) == 0xd4, "");
static_assert(offsetof(ChsTimingTable, we0) == 0xe0, "");
static_assert(offsetof(ChsTimingTable, d108) == 0x108, "");
static_assert(offsetof(ChsBlock, timing) == 0x14, "");
static_assert(offsetof(ChsBlock, timing) + offsetof(ChsTimingTable, presetRegs) == 0xe8, "chs+0xe8");
static_assert(offsetof(ChsBlock, items) == 0x12c, "");
static_assert(offsetof(ChsBlock, menuFlags) == 0x1b8, "");
static_assert(offsetof(ChsBlock, d1ec) == 0x1ec, "");
static_assert(offsetof(ChsBlock, failure) == 0x2b8, "");
static_assert(offsetof(ChsBlock, sliderCount) == 0x544, "");
static_assert(offsetof(ChsBlock, sliderA) == 0x548, "");
static_assert(offsetof(ChsBlock, sliderB) == 0x5ac, "");
static_assert(offsetof(ChsBlock, enterService) == 0x610, "");
static_assert(offsetof(ChsBlock, exitService) == 0x63c, "");
static_assert(offsetof(ChsBlock, name) == 0x668, "");
static_assert(offsetof(ChsBlock, sgWait) == 0x678, "");
static_assert(offsetof(ChsBlock, thunkRegs) == 0x81c, "");
static_assert(offsetof(ChsBlock, maintFlags) == 0x858, "");
static_assert(offsetof(ChsBlock, timingDefault) == 0x85c, "");

// Original: 0x404950 CChsData::CChsData
CChsData::CChsData() : m_data(new ChsBlock) {
    // DEVIATION: original malloc(0x974) is uninitialised; we zero it (Clear() leaves stdFile, the
    // padding, thunkRegs and maintFlags untouched).
    std::memset(m_data.get(), 0, sizeof(ChsBlock));
}

// Original: 0x40497b CChsData::~CChsData
// Original: 0x405090 (compiler-generated: scalar deleting destructor, vtable 0x44f6bc slot 0: call ~CChsData; if (flags & 1) operator delete)
// The original resets the vtable and free()s the 0x974-byte block at this+4; m_data owns it here.
CChsData::~CChsData() = default;

// Original: 0x4049b0 FUN_004049b0 (proposed CChsData::Clear)
// Builds default sub-records on the stack and copies them in.
void CChsData::Clear() {
    ChsBlock& d = *m_data;

    // Default timing table (stack local_1e8.., 0x118 bytes): count 2, handles 0x201.., w3e 2, 4, 6 ...
    ChsTimingTable tim;
    std::memset(&tim, 0, sizeof(tim));
    tim.count = 2;
    for (int i = 0; i < 30; ++i) {
        tim.handles[i] = static_cast<short>(i + 0x201);
        tim.w3e[i] = static_cast<short>(i * 2 + 2);
    }

    // Default failure record (stack local_26c.., 0x82 bytes): reg 0 and eight strcpy(name, "").
    // DEVIATION (unreproducible): the bytes after each name's NUL are uninitialised stack in the
    // original; we zero them.
    ChsFailure fail;
    std::memset(&fail, 0, sizeof(fail));

    d.w10 = 1;
    d.timing = tim;
    std::memset(d.items, 0, sizeof(d.items));
    d.timingDefault = tim;
    std::memset(d.menuFlags, 1, sizeof(d.menuFlags));
    d.d1ec = 0;
    std::memset(d.w1f0, 0, sizeof(d.w1f0));
    for (int i = 0; i < 5; ++i) d.failure[i] = fail;
    d.sliderCount = 0;
    std::memset(d.sliderA, 0, sizeof(d.sliderA));
    std::memset(d.sliderB, 0, sizeof(d.sliderB));
    std::memset(&d.enterService, 0, sizeof(d.enterService));
    std::memset(&d.exitService, 0, sizeof(d.exitService));
    std::strcpy(d.name, "");   // DAT_0045f7ec = ""
    d.sgWait = 0;
    std::memset(d.z67a, 0, sizeof(d.z67a));
}

// Original: 0x404e68 CChsData::Load
int CChsData::Load(const std::string& path) {
    CFileReader file;
    int opened = file.Open(path) ? 1 : 0;   // CFile::Open(path, 0x40)
    if (opened) {
        Clear();
        LoadFile(file);
    }
    return opened;
}

// Original: 0x404f1f FUN_00404f1f
unsigned CChsData::LoadFile(CFileReader& file) {
    return file.Read(m_data.get(), 0x974);
}

// Original: 0x404f4b FUN_00404f4b
int CChsData::Save(const std::string& path) const {
    CFileWriter w;
    SaveFile(w);
    return w.SaveAs(path) ? 1 : 0;   // CFile::Open(path, 0x1021)
}

// Original: 0x404ffd FUN_00404ffd
// Writes the whole 0x974-byte block, so a saved file is 0x118 bytes longer than the shipped ones.
int CChsData::SaveFile(CFileWriter& file) const {
    file.Write(m_data.get(), 0x974);
    return 1;
}

// Original: 0x405026 FUN_00405026
void CChsData::WaitSg(const std::function<void(int ms)>& sleepMs) const {
    short n = m_data->sgWait;
    if (n > -1 && n < 0x100) {
        for (short i = 0; i < n; ++i) {
            if (sleepMs) sleepMs(100);
            else std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

} // namespace windas
