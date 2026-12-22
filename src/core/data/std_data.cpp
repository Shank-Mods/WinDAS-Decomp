#include "std_data.h"
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace windas {

static_assert(offsetof(StdMpuBlock, rows) == 0x14, "");
static_assert(offsetof(StdMpuBlock, preReg) == 0x16, "");
static_assert(offsetof(StdMpuBlock, postReg) == 0x18, "");
static_assert(offsetof(StdMpuBlock, block) == 0x1a, "");
static_assert(offsetof(StdMpuBlock, idx) == 0x1b, "");
static_assert(offsetof(StdMpuBlock, flag) == 0x11b, "");
static_assert(offsetof(StdBlock, seqB) == 0x50, "");
static_assert(offsetof(StdBlock, count) == 0xa0, "");
static_assert(offsetof(StdBlock, blocks) == 0xa4, "");
static_assert(offsetof(StdBlock, busFile) == 0x3fec, "");

// Original: 0x43f9f0 CStdData::CStdData
CStdData::CStdData() : m_data(new StdBlock) {
    // DEVIATION: original malloc(0x404c) is uninitialised; we zero it.
    std::memset(m_data.get(), 0, sizeof(StdBlock));
}

// Original: 0x43fa1b CStdData::~CStdData
// Original: 0x43fe90 (compiler-generated: scalar deleting destructor, vtable 0x452010 slot 0: call ~CStdData; if (flags & 1) operator delete)
// The original resets the vtable and free()s the 0x404c-byte block at this+4; m_data owns it here.
CStdData::~CStdData() = default;

// Original: 0x43fd3e FUN_0043fd3e
// Zeroes both sequences, writes one default block named "TEST1" and sets count = 1. Blocks 1..29 and
// busFile are left alone.
void CStdData::Clear() {
    StdBlock& d = *m_data;
    for (int i = 0; i < 10; ++i) {
        d.seqA[i].reg = 0;
        d.seqA[i].value = 0;
        d.seqB[i].reg = 0;
        d.seqB[i].value = 0;
    }
    // DEVIATION (unreproducible): the original's stack record leaves the bytes of name after
    // "TEST1\0" and the last flag byte uninitialised; we zero them.
    StdMpuBlock blk;
    std::memset(&blk, 0, sizeof(blk));
    std::snprintf(blk.name, sizeof(blk.name), "TEST1");   // sprintf(local_228, "TEST1")
    d.blocks[0] = blk;
    d.count = 1;
}

// Original: 0x43fa99 FUN_0043fa99
void CStdData::SetBusFile(const char* name) {
    // DEVIATION: original strcpy is unbounded; we stop at the 0x60-byte field end.
    std::size_t n = std::strlen(name);
    if (n >= sizeof(m_data->busFile)) n = sizeof(m_data->busFile) - 1;
    std::memcpy(m_data->busFile, name, n);
    m_data->busFile[n] = '\0';
}

// Original: 0x43fc13 CStdData::Load
int CStdData::Load(const std::string& path) {
    CFileReader file;
    int opened = file.Open(path) ? 1 : 0;   // CFile::Open(path, 0x40)
    if (opened) LoadFile(file);
    return opened;
}

// Original: 0x43fcce FUN_0043fcce
unsigned CStdData::LoadFile(CFileReader& file) {
    char hdr[8] = {0};
    file.Read(hdr, 4);   // "===="  ignored
    file.Read(hdr, 4);   // "STD="  ignored (not checked)
    file.Read(hdr, 4);   // "===="
    file.Read(hdr, 4);   // "===="
    return file.Read(m_data.get(), 0x404c);
}

// Original: 0x43fabf FUN_0043fabf
int CStdData::Save(const std::string& path) const {
    CFileWriter w;
    SaveFile(w);
    return w.SaveAs(path) ? 1 : 0;   // CFile::Open(path, 0x1021)
}

// Original: 0x43fb7d FUN_0043fb7d
int CStdData::SaveFile(CFileWriter& file) const {
    char eq[8];
    char tag[8];
    std::strcpy(eq, "====");    // DAT_0045ebc4
    std::strcpy(tag, "STD=");   // DAT_0045ebcc
    file.Write(eq, 4);
    file.Write(tag, 4);
    file.Write(eq, 4);
    file.Write(eq, 4);
    file.Write(m_data.get(), 0x404c);
    return 1;
}

} // namespace windas
