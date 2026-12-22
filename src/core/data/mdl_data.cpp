#include "mdl_data.h"
#include <cstddef>
#include <cstring>

namespace windas {

// The layout is natural-aligned on every x86/x64 compiler; these pin it to the original offsets.
static_assert(offsetof(MdlTiming, dotClockMHz) == 0x10, "");
static_assert(offsetof(MdlTiming, h) == 0x20, "");
static_assert(offsetof(MdlTiming, v) == 0x2c, "");
static_assert(offsetof(MdlTiming, syncType) == 0x38, "");
static_assert(offsetof(MdlTiming, sizeStr) == 0x3c, "");
static_assert(offsetof(MdlTiming, w44) == 0x44, "");
static_assert(offsetof(MdlMpuMode, tail) == 0x70c, "");
static_assert(offsetof(MdlBlock, nPre) == 0x10, "");
static_assert(offsetof(MdlBlock, pre) == 0x18, "");
static_assert(offsetof(MdlBlock, adj) == 0x978, "");
static_assert(offsetof(MdlBlock, curTiming) == 0xfb8, "");
static_assert(offsetof(MdlBlock, nMpuData) == 0x102c, "");
static_assert(offsetof(MdlBlock, nMpuMode) == 0x1030, "");
static_assert(offsetof(MdlBlock, mpuData) == 0x1034, "");
static_assert(offsetof(MdlBlock, mpuMode) == 0x3834, "");
static_assert(offsetof(MdlBlock, nPrc) == 0x7ed4, "");
static_assert(offsetof(MdlBlock, prc) == 0x7ed8, "");
static_assert(offsetof(MdlBlock, nTup) == 0x80b8, "");
static_assert(offsetof(MdlBlock, tup) == 0x80bc, "");
static_assert(offsetof(MdlBlock, tupExtra) == 0x810c, "");
static_assert(offsetof(MdlBlock, spA) == 0x8180, "");
static_assert(offsetof(MdlBlock, spB) == 0x8234, "");
static_assert(offsetof(MdlBlock, spC) == 0x8298, "");
static_assert(offsetof(MdlBlock, spD) == 0x82fc, "");
static_assert(offsetof(MdlBlock, nAvPre) == 0x88d8, "");
static_assert(offsetof(MdlBlock, avPre) == 0x88dc, "");
static_assert(offsetof(MdlBlock, umtNo) == 0x8bfc, "");

// Original: 0x41ea70 CMdlData::CMdlData
CMdlData::CMdlData() : m_data(new MdlBlock) {
    // DEVIATION: original malloc(0x8c00) leaves the block uninitialised; we zero it so fields that
    // Clear() doesn't set (chsFile, w16, curTiming, umtNo, padding) start as 0 instead of heap junk.
    std::memset(m_data.get(), 0, sizeof(MdlBlock));
}

// Original: 0x41ea9b CMdlData::~CMdlData
// Original: 0x4204e0 (compiler-generated: scalar deleting destructor, vtable 0x45163c slot 0: call ~CMdlData; if (flags & 1) operator delete)
// The original resets the vtable and free()s the 0x8c00-byte block at this+4; m_data owns it here.
CMdlData::~CMdlData() = default;

// Original: 0x41ead0 CModel::Clear
// Sets all counts to 0 and fills every array slot with a default record built on the stack.
void CMdlData::Clear() {
    MdlBlock& d = *m_data;

    // Default timing record (stack local_254.., 0x50 bytes).
    // DEVIATION (unreproducible): the original builds it with strcpy(name, "") and leaves the rest of
    // name and bytes 0x1c..0x1f uninitialised stack; we zero them.
    MdlTiming tim;
    std::memset(&tim, 0, sizeof(tim));
    std::strcpy(tim.sizeStr, "111*222");    // s_111_222_0045a970 (exactly 8 bytes with the NUL)

    // Default MPU_MODE block (stack local_964.., 0x710 bytes): head 0, grid 0, tail "PREP".
    // ORIGINAL BUG (harmless): strcpy("PREP") into the 4-byte tail writes its NUL one byte past the
    // tail, into the first byte of the default timing name, which is already 0.
    MdlMpuMode mode;
    std::memset(&mode, 0, sizeof(mode));
    std::memcpy(mode.tail, "PREP", 4);

    d.nPre = 0;
    d.nAdj = 0;
    d.defaultPre = 0;
    d.nAvPre = 0;
    for (int i = 0; i < 30; ++i) d.pre[i] = tim;
    for (int i = 0; i < 20; ++i) d.adj[i] = tim;
    for (int i = 0; i < 10; ++i) d.avPre[i] = tim;
    d.nMpuData = 0;
    d.nMpuMode = 0;
    for (int i = 0; i < 20; ++i) std::memset(d.mpuData[i], 0, sizeof(d.mpuData[i]));
    for (int i = 0; i < 10; ++i) d.mpuMode[i] = mode;
    d.nPrc = 0;
    for (int i = 0; i < 30; ++i) std::strcpy(d.prc[i], "");   // DAT_0045fe58 = ""
    d.nTup = 0;
    for (int i = 0; i < 5; ++i) std::strcpy(d.tup[i], "");    // DAT_0045fe5c = ""
    std::memset(d.tupExtra, 0, sizeof(d.tupExtra));
    std::memset(d.spA, 0, sizeof(d.spA));
    std::memset(d.spB, 0, sizeof(d.spB));
    std::memset(d.spC, 0, sizeof(d.spC));
    std::memset(d.spD, 0, sizeof(d.spD));
    // Not touched by Clear: chsFile, w16, curTiming, umtNo.
}

// Original: 0x41f4ff CMdlData::Load
int CMdlData::Load(const std::string& path) {
    CFileReader file;
    int opened = file.Open(path) ? 1 : 0;   // CFile::Open(path, modeRead|shareDenyNone)
    if (opened) {
        // ORIGINAL BUG: the result of Load(CFile*) is ignored, so a file with a bad magic still
        // "loads" (after the error box) and LoadModel goes on to the chassis file.
        Load(file);
    }
    return opened;
}

// Reads `count` records of `size` bytes into an array of `capacity` slots.
// DEVIATION: the original has no capacity check and writes past the array (into the following
// fields, or past the 0x8C00 block) for a too-large count. We read the extra records into nothing so
// the file position still matches. No shipped file exceeds a capacity.
static void ReadRecords(CFileReader& f, void* array, int capacity, int count, unsigned size) {
    BYTE* p = static_cast<BYTE*>(array);
    for (int i = 0; i < count; ++i) {
        if (i < capacity) f.Read(p + static_cast<std::size_t>(i) * size, size);
        else f.Skip(size);
    }
}

// Original: 0x41f5ae CModel::Load(CFile*)
int CMdlData::Load(CFileReader& f) {
    int result = 1;
    Clear();
    // DEVIATION: original stack buffers are uninitialised; matters only for files shorter than 8 bytes.
    char filler[8] = {0};
    char magic[8] = {0};
    char tag[20] = {0};
    f.Read(filler, 4);   // "===="  ignored
    f.Read(magic, 4);    // "MDL="  the only check
    f.Read(filler, 4);   // "===="  ignored
    f.Read(filler, 4);   // "===="  ignored
    if (std::strncmp(magic, "MDL=", 4) != 0) {
        DataMessageBox(" *.mdl data is wrong.\nPlease check file ");
        return 0;
    }
    MdlBlock& d = *m_data;
    f.Read(d.chsFile, 0x10);
    f.Read(&d.nPre, 2);
    f.Read(&d.nAdj, 2);
    f.Read(&d.defaultPre, 2);
    f.Read(&d.w16, 2);
    f.Read(&d.nMpuData, 4);
    f.Read(&d.nMpuMode, 4);
    f.Read(&d.nPrc, 4);
    f.Read(&d.nTup, 4);
    f.Read(filler, 4);   // "===="
    f.Read(filler, 4);   // "===="
    // Section tags are read and ignored.
    f.Read(tag, 0x10);   // ====PRE_PARA====
    ReadRecords(f, d.pre, 30, d.nPre, 0x50);
    f.Read(tag, 0x10);   // ====ADJ_PARA====
    ReadRecords(f, d.adj, 20, d.nAdj, 0x50);
    f.Read(tag, 0x10);   // ====MPU_DATA====
    ReadRecords(f, d.mpuData, 20, d.nMpuData, 0x200);
    f.Read(tag, 0x10);   // ====MPU_MODE====
    ReadRecords(f, d.mpuMode, 10, d.nMpuMode, 0x710);
    f.Read(tag, 0x10);   // ====PRC_DATA====
    f.Read(&d.nPrc, 4);  // re-read; this value wins
    f.Read(d.prc, 0x1e0);
    f.Read(tag, 0x10);   // ====TUP_DATA====
    f.Read(&d.nTup, 4);  // re-read
    f.Read(d.tup, 0x50);
    f.Read(d.tupExtra, 0x74);
    f.Read(tag, 0x10);   // ====SPECIAL ====
    for (int i = 0; i < 15; ++i) f.Read(d.spA[i], 0xc);
    for (int i = 0; i < 5; ++i) f.Read(d.spB[i], 0x14);
    for (int i = 0; i < 5; ++i) f.Read(d.spC[i], 0x14);
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 15; ++j) f.Read(d.spD[i][j], 0x14);
    f.Read(tag, 0x10);   // ===AVPRE_PARA===
    f.Read(&d.nAvPre, 2);
    ReadRecords(f, d.avPre, 10, d.nAvPre, 0x50);
    f.Read(tag, 0x10);   // ====UMT_NO====
    f.Read(&d.umtNo, 2);
    return result;
}

// Original: 0x41fbb8 CMdlData::Save(CFile*)
int CMdlData::Save(CFileWriter& f) const {
    const MdlBlock& d = *m_data;
    char eq[8];
    char mdl[8];
    char tag[20];
    std::strcpy(eq, "====");
    std::strcpy(mdl, "MDL=");
    f.Write(eq, 4);
    f.Write(mdl, 4);
    f.Write(eq, 4);
    f.Write(eq, 4);
    f.Write(d.chsFile, 0x10);
    f.Write(&d.nPre, 2);
    f.Write(&d.nAdj, 2);
    f.Write(&d.defaultPre, 2);
    f.Write(&d.w16, 2);
    f.Write(&d.nMpuData, 4);
    f.Write(&d.nMpuMode, 4);
    f.Write(&d.nPrc, 4);
    f.Write(&d.nTup, 4);
    f.Write(eq, 4);
    f.Write(eq, 4);
    // Each tag is strcpy'd into the same 20-byte buffer and 16 bytes of it are written.
    // DEVIATION: like the original the loops below have no capacity check; we clamp them to the array
    // size (the original would write whatever memory follows).
    auto clamp = [](int n, int cap) { return n < cap ? n : cap; };
    std::strcpy(tag, "====PRE_PARA====");
    f.Write(tag, 0x10);
    for (int i = 0; i < clamp(d.nPre, 30); ++i) f.Write(&d.pre[i], 0x50);
    std::strcpy(tag, "====ADJ_PARA====");
    f.Write(tag, 0x10);
    for (int i = 0; i < clamp(d.nAdj, 20); ++i) f.Write(&d.adj[i], 0x50);
    std::strcpy(tag, "====MPU_DATA====");
    f.Write(tag, 0x10);
    for (int i = 0; i < clamp(d.nMpuData, 20); ++i) f.Write(d.mpuData[i], 0x200);
    std::strcpy(tag, "====MPU_MODE====");
    f.Write(tag, 0x10);
    for (int i = 0; i < clamp(d.nMpuMode, 10); ++i) f.Write(&d.mpuMode[i], 0x710);
    std::strcpy(tag, "====PRC_DATA====");
    f.Write(tag, 0x10);
    f.Write(&d.nPrc, 4);
    f.Write(d.prc, 0x1e0);
    std::strcpy(tag, "====TUP_DATA====");
    f.Write(tag, 0x10);
    f.Write(&d.nTup, 4);
    f.Write(d.tup, 0x50);
    f.Write(d.tupExtra, 0x74);
    std::strcpy(tag, "====SPECIAL ====");
    f.Write(tag, 0x10);
    for (int i = 0; i < 15; ++i) f.Write(d.spA[i], 0xc);
    for (int i = 0; i < 5; ++i) f.Write(d.spB[i], 0x14);
    for (int i = 0; i < 5; ++i) f.Write(d.spC[i], 0x14);
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 15; ++j) f.Write(d.spD[i][j], 0x14);
    std::strcpy(tag, "===AVPRE_PARA===");
    f.Write(tag, 0x10);
    f.Write(&d.nAvPre, 2);
    for (int i = 0; i < clamp(d.nAvPre, 10); ++i) f.Write(&d.avPre[i], 0x50);
    // ORIGINAL BUG (kept, it is in every shipped file): "====UMT_NO====" is 14 chars, so the 16 bytes
    // written are the tag, its NUL, and the stale last byte of "===AVPRE_PARA===" ('=').
    std::strcpy(tag, "====UMT_NO====");
    f.Write(tag, 0x10);
    f.Write(&d.umtNo, 2);
    return 1;
}

// Original: 0x41fb06 FUN_0041fb06 (CFile::Open(path, modeCreate|modeWrite|shareDenyWrite = 0x1021) + Save)
int CMdlData::SaveFile(const std::string& path) const {
    CFileWriter w;
    Save(w);
    return w.SaveAs(path) ? 1 : 0;
}

} // namespace windas
