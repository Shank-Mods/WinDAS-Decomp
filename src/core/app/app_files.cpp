#include "app/app_files.h"
#include "data/data_io.h"
#include <cstring>

namespace windas {

namespace {

std::string HelpPath(short kind) {
    // GetModuleFileNameA folder + "\dashlp.txt" / "\catshlp.txt"
    const std::string dir = g_app.host ? g_app.host->ModuleDir() : std::string(".");
    return JoinPath(dir, kind == 1 ? "dashlp.txt" : "catshlp.txt");
}

std::string CwdPath(const char* name) {
    const std::string dir = g_app.host ? g_app.host->CurrentDir() : std::string(".");
    return JoinPath(dir, name);
}

// CFile(name, modeWrite) + Write(...) + Close: overwrite from the start, keep the tail.
template <class Rec>
bool WriteLookup(const char* name, Rec* recs, short count, short encodeLen) {
    const std::string path = CwdPath(name);
    CFileReader old;
    if (!old.Open(path)) return false;   // DEVIATION: the CFile constructor would throw
    Bytes data(old.GetLength());
    if (!data.empty()) old.Read(data.data(), static_cast<unsigned>(data.size()));
    std::size_t pos = 0;
    for (short i = 0; i < count; ++i) {
        char* p = reinterpret_cast<char*>(&recs[i]);
        NibbleSwapEncode(p + 2, encodeLen);
        if (data.size() < pos + sizeof(Rec)) data.resize(pos + sizeof(Rec));
        std::memcpy(data.data() + pos, p, sizeof(Rec));
        pos += sizeof(Rec);
    }
    CFileWriter w;
    if (!data.empty()) w.Write(data.data(), static_cast<unsigned>(data.size()));
    return w.SaveAs(path);
}

} // namespace

// Original: 0x4192f0 CHelpTextFile::CHelpTextFile
CHelpTextFile::CHelpTextFile() {}
// Original: 0x419307 CHelpTextFile::~CHelpTextFile
// Original: 0x4197e0 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CHelpTextFile; if (flags & 1) operator delete)
CHelpTextFile::~CHelpTextFile() {}

// Original: 0x419513 CHelpTextFile::GetCount
short HelpText_GetCount(short kind) {
    CFileReader f;
    if (!f.Open(HelpPath(kind))) {
        // ORIGINAL BUG (message text only): Open gets no CFileException*, so the cause is always the
        // constructor's 0 and the "... Not Found!" texts are never chosen.
        AppMessageBox(kind == 1 ? "DAS_HELP File Err!" : "CATS HELP File Err!");
        return -1;
    }
    return static_cast<short>(static_cast<unsigned>(f.GetLength()) / kHelpRecSize);
}

// Original: 0x41931b CHelpTextFile::Read
bool HelpText_Read(HelpTextRecord* buf, short count, short kind) {
    CFileReader f;
    if (!f.Open(HelpPath(kind))) return false;   // DEVIATION: see header
    for (short i = 0; i < count; ++i) f.Read(&buf[i], kHelpRecSize);
    return true;
}

// Original: 0x404330 CMdlSelCya::CMdlSelCya
CMdlSelCya::CMdlSelCya() {}
// Original: 0x404347 CMdlSelCya::~CMdlSelCya
// Original: 0x404910 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CMdlSelCya; if (flags & 1) operator delete)
CMdlSelCya::~CMdlSelCya() {}
// Original: 0x405530 CMdlSelCmm::CMdlSelCmm
CMdlSelCmm::CMdlSelCmm() {}
// Original: 0x405547 CMdlSelCmm::~CMdlSelCmm
// Original: 0x405b10 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CMdlSelCmm; if (flags & 1) operator delete)
CMdlSelCmm::~CMdlSelCmm() {}
// Original: 0x40a020 CMdlSelCus::CMdlSelCus
CMdlSelCus::CMdlSelCus() {}
// Original: 0x40a037 CMdlSelCus::~CMdlSelCus
// Original: 0x40a600 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CMdlSelCus; if (flags & 1) operator delete)
CMdlSelCus::~CMdlSelCus() {}
// Original: 0x422350 CMdlSelMai::CMdlSelMai
CMdlSelMai::CMdlSelMai() {}
// Original: 0x422367 CMdlSelMai::~CMdlSelMai
// Original: 0x422930 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CMdlSelMai; if (flags & 1) operator delete)
CMdlSelMai::~CMdlSelMai() {}

// Original: 0x40479a CMdlSelCya::Write
bool CyaDb_Write(LookupRecord* recs, short count) {
    CNibbleCodec codec;
    return WriteLookup("mdlsel.cya", recs, count, 9);
}

// Original: 0x40599a CMdlSelCmm::Write
bool CmmDb_Write(LookupRecord* recs, short count) {
    CNibbleCodec codec;
    return WriteLookup("mdlsel.cmm", recs, count, 9);
}

// Original: 0x40a48a CMdlSelCus::Write
bool CusDb_Write(CustomerRecord* recs, short count) {
    CNibbleCodec codec;
    return WriteLookup("mdlsel.cus", recs, count, 0x13);
}

// Original: 0x4227ba CMdlSelMai::Write
bool MaiDb_Write(LookupRecord* recs, short count) {
    CNibbleCodec codec;
    return WriteLookup("mdlsel.mai", recs, count, 9);
}

// Original: 0x4050c0 CNibbleCodec::CNibbleCodec
CNibbleCodec::CNibbleCodec() {}
// Original: 0x4050d7 CNibbleCodec::~CNibbleCodec
// Original: 0x4052b0 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CNibbleCodec; if (flags & 1) operator delete)
CNibbleCodec::~CNibbleCodec() {}
// Original: 0x424730 CModelDb::CModelDb
CModelDb::CModelDb() {}
// Original: 0x424747 CModelDb::~CModelDb
// Original: 0x425870 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CModelDb; if (flags & 1) operator delete)
CModelDb::~CModelDb() {}
// Original: 0x4258a0 CModelDisplayTable::CModelDisplayTable
CModelDisplayTable::CModelDisplayTable() {}
// Original: 0x4258b7 CModelDisplayTable::~CModelDisplayTable
// Original: 0x425f40 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CModelDisplayTable; if (flags & 1) operator delete)
CModelDisplayTable::~CModelDisplayTable() {}
// Original: 0x42a140 CServiceKey::CServiceKey
CServiceKey::CServiceKey() {}
// Original: 0x42a157 CServiceKey::~CServiceKey
// Original: 0x42a4b0 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CServiceKey; if (flags & 1) operator delete)
CServiceKey::~CServiceKey() {}

// Original: 0x4258cb ModelDb_FreeDisplayTable
void ModelDb_FreeDisplayTable(std::vector<ModelDisplayRow>& table) {
    table.clear();
    table.shrink_to_fit();
}

} // namespace windas
