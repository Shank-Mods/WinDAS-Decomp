#include "model_db.h"
#include "data_io.h"
#include <cctype>
#include <cstring>

namespace windas {

// ---------------------------------------------------------------------------

// Original: 0x4051cc NibbleSwapDecode
// Swaps the nibbles of n bytes into a 256-byte stack buffer, NUL-terminates it at n, then strcpy's it
// back, so the result ends at the first NUL (a 0x00 byte stays 0x00).
void NibbleSwapDecode(char* s, short n) {
    BYTE buf[256];
    short count = n;
    if (count > 255) {
        // DEVIATION: original has no limit; n > 255 overflows its 256-byte stack buffer.
        // Every caller passes 4..0x27.
        count = 255;
    }
    short i = 0;
    for (; i < count; ++i) {
        BYTE c = static_cast<BYTE>(s[i]);
        buf[i] = static_cast<BYTE>((c << 4) | (c >> 4));
    }
    buf[i] = 0;
    std::strcpy(s, reinterpret_cast<const char*>(buf));
}

// Original: 0x4050eb NibbleSwapEncode
// Same body as NibbleSwapDecode (nibble swapping is its own inverse).
void NibbleSwapEncode(char* s, short n) {
    NibbleSwapDecode(s, n);
}

std::string ModelRecord::Name() const { return FieldString(name, sizeof(name)); }
std::string ModelRecord::MdlFile() const { return FieldString(mdlFile, sizeof(mdlFile)); }
std::string ModelRecord::CatsProc() const { return FieldString(catsProc, sizeof(catsProc)); }
std::string ModelRecord::Desc() const { return FieldString(desc, sizeof(desc)); }
std::string LookupRecord::Text() const { return FieldString(text, sizeof(text)); }
std::string CustomerRecord::Text() const { return FieldString(text, sizeof(text)); }

// ---------------------------------------------------------------------------

ServiceKeyEnv NoServiceKeyEnv() {
    ServiceKeyEnv env;
    env.logicalDriveStrings = [] { return std::string(); };
    env.driveType = [](const std::string&) { return 0u; };
    env.findFile = [](const std::string&) { return false; };
    env.readFile = [](const std::string&, Bytes&) { return false; };
    return env;
}

// Original: 0x42a16b FindServiceKeyFile
short FindServiceKeyFile(char* out5, const ServiceKeyEnv& env) {
    // GetLogicalDriveStringsA(0xff, buf)
    char drives[0x100] = {0};
    std::string ds = env.logicalDriveStrings ? env.logicalDriveStrings() : std::string();
    if (ds.empty()) return -1;
    std::memcpy(drives, ds.data(), ds.size() < 0xff ? ds.size() : 0xff);

    // Collect every letter of the drive list until the double NUL.
    char letters[0x100];
    short nLetters = 0;
    for (WORD i = 0; i < 0xff; ++i) {
        if (drives[i] == '\0') {
            if (drives[i + 1] == '\0') {
                letters[nLetters] = '\0';
                break;
            }
        } else if (std::isalpha(static_cast<unsigned char>(drives[i]))) {
            letters[nLetters] = drives[i];
            ++nLetters;
        }
    }

    // Original: 0x42a2d3 FindServiceKeyFile2
    // Not a separate function: 0x42a2d3 is the `++k` continuation of this second loop (Ghidra split the
    // function there because of the catch funclet 0x42a41c). FindServiceKeyFile runs 0x42a16b..0x42a4a8
    // and ends with `ret 4`; it is a __thiscall member (ecx saved at ebp-0x288), most likely of
    // CServiceKey (vtable 0x451a98, ctor 0x42a140 right before it). The second NibbleCodec-like local at
    // ebp-0x138 is a CNibbleCodec (ctor 0x4050c0 / dtor 0x4050d7).
    for (short k = 0; k < nLetters; ++k) {
        std::string root(1, letters[k]);
        root += ":\\";
        if (env.driveType(root) != 3) continue;          // DRIVE_FIXED only
        std::string dir = root + "windows\\system";
        if (!env.findFile(dir)) continue;
        std::string path = dir + "\\srvkey.key";
        Bytes data;
        if (!env.readFile(path, data)) {
            // The CFile constructor throws; Catch_0042a41c returns -1 at once (other drives aren't tried).
            return -1;
        }
        // CFile::Read(out5, 5): a shorter file copies fewer bytes and leaves the rest as it was.
        std::size_t n = data.size() < 5 ? data.size() : 5;
        std::memcpy(out5, data.data(), n);
        NibbleSwapDecode(out5, 4);
        return 1;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// mdlsel.ins / mdlsel.sel

// The GetCount/Read/Write prologue: pick the file by service key.
// UNSURE (harmless): the original passes a NULL CFileException* to CFile::Open, so the exception
// object it tests (cause == fileNotFound) is never filled in and the "File Not Found!" text can never
// be chosen; we reproduce that and always show "File Err!".
static std::string ModelDbPath(const ModelDbContext& ctx, std::string& errText) {
    char key[8] = {0};
    if (FindServiceKeyFile(key, ctx.keyEnv) == 1) {
        errText = "DB(MASTER) File Err!";
        return JoinPath(ctx.exeDir, "mdlsel.sel");
    }
    errText = "DB(INSTALL) File Err!";
    return JoinPath(ctx.exeDir, "mdlsel.ins");
}

// Original: 0x42475b ModelDb_GetCount
short ModelDb_GetCount(const ModelDbContext& ctx) {
    std::string err;
    std::string path = ModelDbPath(ctx, err);
    CFileReader f;
    if (!f.Open(path)) {
        DataMessageBox(err);
        return -1;
    }
    DWORD len = static_cast<DWORD>(f.GetLength());
    return static_cast<short>(len >> 7);
}

// Original: 0x424a68 ModelDb_Read
// Reads up to `count` whole 0x80-byte records; stops at the first short read. Does not decode.
short ModelDb_Read(const ModelDbContext& ctx, ModelRecord* recs, short count) {
    std::string err;
    std::string path = ModelDbPath(ctx, err);
    CFileReader f;
    if (!f.Open(path)) {
        DataMessageBox(err);
        return -1;
    }
    for (short i = 0; i < count; ++i) {
        if (f.Read(&recs[i], 0x80) <= 0x7f) break;
    }
    return 1;
}

// Original: 0x424da8 ModelDb_Write
// Records with every field empty are skipped. Each written record is encoded in place, written and
// decoded back (encode/decode lengths are strlen, so the bytes after the NUL are kept as they are).
short ModelDb_Write(const ModelDbContext& ctx, ModelRecord* recs, short count, short master) {
    std::string path;
    std::string err;
    if (master == 1) {
        path = JoinPath(ctx.exeDir, "mdlsel.sel");
        err = "DB(MASTER) File Err!";
    } else {
        path = JoinPath(ctx.exeDir, "mdlsel.ins");
        err = "DB(INSTALL) File Err!";
    }
    CFileWriter w;
    for (short i = 0; i < count; ++i) {
        ModelRecord& r = recs[i];
        bool empty = r.name[0] == '\0' && r.mdlFile[0] == '\0' && r.catsProc[0] == '\0' && r.cya == 0 &&
                     r.cus == 0 && r.comType == 0 && r.mai == 0 && r.desc[0] == '\0';
        if (empty) continue;
        char* fields[4] = {r.name, r.mdlFile, r.catsProc, r.desc};
        for (char* fld : fields) NibbleSwapEncode(fld, static_cast<short>(std::strlen(fld)));
        w.Write(&r, 0x80);
        for (char* fld : fields) NibbleSwapDecode(fld, static_cast<short>(std::strlen(fld)));
    }
    // UNSURE (order only): the original opens the file (modeCreate|modeWrite) before the loop; we build
    // the bytes first and create the file at the end. Same file contents, same failure result.
    if (!w.SaveAs(path)) {
        DataMessageBox(err);
        return -1;
    }
    return 1;
}

// Original: part of 0x422a55 CModelSelDlg::CModelSelDlg (and 0x4258eb): the four decodes per record
void ModelDb_DecodeRecord(ModelRecord& rec) {
    NibbleSwapDecode(rec.name, 0x13);
    NibbleSwapDecode(rec.mdlFile, 9);
    NibbleSwapDecode(rec.catsProc, 9);
    NibbleSwapDecode(rec.desc, 0x27);
}

// ---------------------------------------------------------------------------
// Lookup files. The four originals are copies of each other with a different file name, record
// size, decode length and message text.

struct LookupSpec {
    const char* file;
    unsigned recSize;
    short decodeLen;
    const char* kind;      // "CHASSIS File ..." etc.
    const char* readKind;  // the read function's message uses a typo for mdlsel.cya
};
static const LookupSpec kCya = {"mdlsel.cya", 0x0C, 9, "CHASSIS", "SHASSIS"};
static const LookupSpec kCus = {"mdlsel.cus", 0x16, 0x13, "CUSTOMER", "CUSTOMER"};
static const LookupSpec kCmm = {"mdlsel.cmm", 0x0C, 9, "COMTYPE", "COMTYPE"};
static const LookupSpec kMai = {"mdlsel.mai", 0x0C, 9, "MiconVer", "MiconVer"};

// 0x40435b and copies: CFile(path, modeRead) (throws if missing), GetLength() / record size.
static short LookupGetCount(const std::string& exeDir, const LookupSpec& spec) {
    std::string path = JoinPath(exeDir, spec.file);
    CFileReader f;
    if (!f.Open(path)) {
        // Catch handler: cause 2 (fileNotFound) -> "Not Found!", anything else "Err!". Returns -1.
        DataMessageBox(std::string(spec.kind) + (DataFileExists(path) ? " File Err!" : " File Not Found!"));
        return -1;
    }
    DWORD len = static_cast<DWORD>(f.GetLength());
    return static_cast<short>(len / spec.recSize);
}

// 0x40453d and copies: read records one at a time and decode the text of each. On a short read the
// partly read record is still decoded, then the loop stops.
static bool LookupRead(const std::string& exeDir, const LookupSpec& spec, BYTE* recs, short count) {
    std::string path = JoinPath(exeDir, spec.file);
    CFileReader f;
    if (!f.Open(path)) {
        DataMessageBox(std::string(DataFileExists(path) ? spec.readKind : spec.kind) +
                       (DataFileExists(path) ? " File Read Err!" : " File Not Found!"));
        return false;
    }
    for (short i = 0; i < count; ++i) {
        BYTE* rec = recs + i * spec.recSize;
        unsigned got = f.Read(rec, spec.recSize);
        NibbleSwapDecode(reinterpret_cast<char*>(rec + 2), spec.decodeLen);
        if (got < spec.recSize) break;
    }
    return true;
}

// Original: 0x40435b CyaDb_GetCount
short CyaDb_GetCount(const std::string& exeDir) { return LookupGetCount(exeDir, kCya); }
// Original: 0x40453d CyaDb_Read
bool CyaDb_Read(const std::string& exeDir, LookupRecord* recs, short count) {
    return LookupRead(exeDir, kCya, reinterpret_cast<BYTE*>(recs), count);
}
// Original: 0x40a04b CusDb_GetCount
short CusDb_GetCount(const std::string& exeDir) { return LookupGetCount(exeDir, kCus); }
// Original: 0x40a22d CusDb_Read
bool CusDb_Read(const std::string& exeDir, CustomerRecord* recs, short count) {
    return LookupRead(exeDir, kCus, reinterpret_cast<BYTE*>(recs), count);
}
// Original: 0x40555b CmmDb_GetCount
short CmmDb_GetCount(const std::string& exeDir) { return LookupGetCount(exeDir, kCmm); }
// Original: 0x40573d CmmDb_Read
bool CmmDb_Read(const std::string& exeDir, LookupRecord* recs, short count) {
    return LookupRead(exeDir, kCmm, reinterpret_cast<BYTE*>(recs), count);
}
// Original: 0x42237b MaiDb_GetCount
short MaiDb_GetCount(const std::string& exeDir) { return LookupGetCount(exeDir, kMai); }
// Original: 0x42255d MaiDb_Read
bool MaiDb_Read(const std::string& exeDir, LookupRecord* recs, short count) {
    return LookupRead(exeDir, kMai, reinterpret_cast<BYTE*>(recs), count);
}

// ---------------------------------------------------------------------------

// strcpy with the destination size known. All sources are decoded strings that the decode length
// already bounds below the destination size, so this never truncates on real data.
template <std::size_t N>
static void CopyField(char (&dst)[N], const char* src) {
    std::size_t n = std::strlen(src);
    if (n >= N) n = N - 1;  // DEVIATION: original strcpy is unbounded (can't overflow on decoded data)
    std::memcpy(dst, src, n);
    dst[n] = '\0';
}

// Original: 0x4258eb ModelDb_BuildDisplayTable
short ModelDb_BuildDisplayTable(const ModelDbContext& ctx, std::vector<ModelDisplayRow>& out) {
    short n = ModelDb_GetCount(ctx);
    if (n < 1) return -1;
    std::vector<ModelRecord> recs(static_cast<std::size_t>(n));   // calloc(n, 0x80)
    std::memset(recs.data(), 0, recs.size() * sizeof(ModelRecord));
    out.assign(static_cast<std::size_t>(n), ModelDisplayRow());   // calloc(n, 0xaa)
    std::memset(out.data(), 0, out.size() * sizeof(ModelDisplayRow));
    if (ModelDb_Read(ctx, recs.data(), n) != 1) return -1;
    for (auto& r : recs) ModelDb_DecodeRecord(r);

    std::vector<LookupRecord> cya, cmm, mai;
    std::vector<CustomerRecord> cus;
    short nCya = CyaDb_GetCount(ctx.exeDir);
    if (nCya > 0) {
        cya.assign(static_cast<std::size_t>(nCya), LookupRecord());
        std::memset(cya.data(), 0, cya.size() * sizeof(LookupRecord));
        CyaDb_Read(ctx.exeDir, cya.data(), nCya);
    }
    short nCus = CusDb_GetCount(ctx.exeDir);
    if (nCus > 0) {
        cus.assign(static_cast<std::size_t>(nCus), CustomerRecord());
        std::memset(cus.data(), 0, cus.size() * sizeof(CustomerRecord));
        CusDb_Read(ctx.exeDir, cus.data(), nCus);
    }
    short nCmm = CmmDb_GetCount(ctx.exeDir);
    if (nCmm > 0) {
        cmm.assign(static_cast<std::size_t>(nCmm), LookupRecord());
        std::memset(cmm.data(), 0, cmm.size() * sizeof(LookupRecord));
        CmmDb_Read(ctx.exeDir, cmm.data(), nCmm);
    }
    short nMai = MaiDb_GetCount(ctx.exeDir);
    if (nMai > 0) {
        mai.assign(static_cast<std::size_t>(nMai), LookupRecord());
        std::memset(mai.data(), 0, mai.size() * sizeof(LookupRecord));
        MaiDb_Read(ctx.exeDir, mai.data(), nMai);
    }

    for (short i = 0; i < n; ++i) {
        const ModelRecord& r = recs[static_cast<std::size_t>(i)];
        ModelDisplayRow& row = out[static_cast<std::size_t>(i)];
        CopyField(row.name, r.name);
        CopyField(row.mdlFile, r.mdlFile);
        CopyField(row.catsProc, r.catsProc);
        std::strncpy(row.desc, r.desc, 0x27);
        for (const auto& c : cya) {
            if (r.cya == c.id) { CopyField(row.chassis, c.text); break; }
        }
        for (const auto& c : cus) {
            if (r.cus == c.id) { CopyField(row.customer, c.text); break; }
        }
        for (const auto& c : cmm) {
            if (r.comType == c.id) { CopyField(row.comType, c.text); break; }
        }
        for (const auto& c : mai) {
            if (r.mai == c.id) { CopyField(row.version, c.text); break; }
        }
    }
    return n;
}

// ---------------------------------------------------------------------------

bool ModelDb_LoadAll(const ModelDbContext& ctx, std::vector<ModelRecord>& out) {
    out.clear();
    short n = ModelDb_GetCount(ctx);
    if (n < 0) return false;
    out.assign(static_cast<std::size_t>(n), ModelRecord());       // calloc(n, 0x80)
    std::memset(out.data(), 0, out.size() * sizeof(ModelRecord));
    if (ModelDb_Read(ctx, out.data(), n) != 1) return false;
    for (auto& r : out) ModelDb_DecodeRecord(r);
    return true;
}

const ModelRecord* ModelDb_FindByMdlFile(const std::vector<ModelRecord>& recs, const std::string& mdlFile) {
    for (const auto& r : recs) {
        if (r.MdlFile() == mdlFile) return &r;
    }
    return nullptr;
}

} // namespace windas
