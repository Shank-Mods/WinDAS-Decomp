#include "app/windas_app.h"
#include "data/data_io.h"
#include <cstring>
#include <filesystem>

namespace windas {

namespace {

std::string CwdPath(const char* name) {
    const std::string dir = g_app.host ? g_app.host->CurrentDir() : std::string(".");
    return JoinPath(dir, name);
}

const char* ReleaseFileName(short kind) {
    if (kind == 1) return "windas.rls";
    if (kind == 2) return "wincat.rls";
    return nullptr;
}

// CFileException::m_cause == fileNotFound (2) after a failed CFile::Open with an exception object.
bool NotFound(const std::string& path) {
    std::error_code ec;
    return !std::filesystem::exists(path, ec);
}

} // namespace

// Original: 0x439d50 FUN_00439d50
CReleaseFile::CReleaseFile() {}
// Original: 0x439d67 FUN_00439d67
// Original: 0x43aab0 (compiler-generated: scalar deleting destructor, vtable slot 0: call ~CReleaseFile; if (flags & 1) operator delete)
CReleaseFile::~CReleaseFile() {}

// Original: 0x439fbb GetReleaseCount
short GetReleaseCount(short kind) {
    const char* name = ReleaseFileName(kind);
    if (!name) return -1;
    const std::string path = CwdPath(name);
    CFileReader f;
    if (!f.Open(path)) {
        AppMessageBox(NotFound(path) ? "Release Version File Not Found!" : "Release Version File Err!");
        return -1;
    }
    const unsigned len = static_cast<unsigned>(f.GetLength());
    return static_cast<short>(static_cast<short>(len / kReleaseRecSize) - 1);
}

// Original: 0x439d7b FUN_00439d7b
short ReadReleaseRecords(BYTE* buf, short kind, short count) {
    const char* name = ReleaseFileName(kind);
    if (!name) return -1;
    CFileReader f;
    if (!f.Open(CwdPath(name))) {
        // ORIGINAL BUG (message text only): Open gets no CFileException*, so the cause tested is the
        // constructor's 0 and the text is always "RELEASE File Err!", even for a missing file.
        AppMessageBox("RELEASE File Err!");
        return -1;
    }
    if (!buf) return 1;   // DEVIATION: the original would write through a NULL buffer
    f.Read(buf, kReleaseRecSize);   // header, overwritten by the first record below
    for (short i = 0; i < count; ++i) f.Read(buf + i * kReleaseSlotSize, kReleaseRecSize);
    return 1;
}

// Original: 0x43a1cd FUN_0043a1cd
short WriteReleaseRecords(const BYTE* slots, short kind, short count, const int now[5]) {
    const char* name = ReleaseFileName(kind);
    if (!name) return -1;
    const std::string rlsPath = CwdPath(name);
    // CFile::Open(modeCreate | modeWrite): creates or truncates.
    if (!CFileWriter().SaveAs(rlsPath)) {
        AppMessageBox(NotFound(rlsPath) ? "Release Version File Not Found!" : "Release Version File Err!");
        return -1;
    }
    const std::string expPath = CwdPath("serv.exp");
    if (kind == 1 && !CFileWriter().SaveAs(expPath)) {
        AppMessageBox(NotFound(expPath) ? "Expert File Not Found!" : "Expert File Err!");
        return -1;
    }
    BYTE header[kReleaseRecSize] = {};   // DEVIATION: bytes 0x18..0x33 are uninitialised stack in the original
    const int head[6] = {count + 1, now[0], now[1], now[2], now[3], now[4]};
    std::memcpy(header, head, sizeof head);
    CFileWriter rls;
    rls.Write(header, kReleaseRecSize);
    if (kind == 1) {
        CFileWriter exp;
        exp.Write(header, kReleaseRecSize);
        exp.SaveAs(expPath);
    }
    for (short i = 0; i < count; ++i) rls.Write(slots + i * kReleaseSlotSize, kReleaseRecSize);
    rls.SaveAs(rlsPath);
    return 1;
}

// Original: 0x43a596 FUN_0043a596
short GetLastReleaseInfo(char* out, short kind) {
    const short n = GetReleaseCount(kind);
    if (n > 0) {
        std::vector<BYTE> mem(static_cast<std::size_t>(n) * kReleaseRecSize, 0);   // calloc(n, 0x34)
        if (ReadReleaseRecords(mem.data(), kind, n) == -1) return -1;
        const BYTE* last = mem.data() + (n - 1) * kReleaseSlotSize;
        // strcpy x3. DEVIATION: bounded to the field sizes.
        std::strncpy(out, reinterpret_cast<const char*>(last), 15);
        std::strncpy(out + 0xf, reinterpret_cast<const char*>(last + 0xf), 16);
        std::strncpy(out + 0x1f, reinterpret_cast<const char*>(last + 0x1f), 20);
    }
    return -1;   // ORIGINAL BUG (kept): 0xffff on every path
}

// Original: 0x43a682 CheckExpertFile
short CheckExpertFile() {
    const std::string rlsPath = CwdPath("windas.rls");
    CFileReader rls;
    if (!rls.Open(rlsPath)) {
        AppMessageBox(NotFound(rlsPath) ? "Release Version File Not Found!" : "Release Version File Err!");
        return -1;
    }
    CFileReader exp;
    if (!exp.Open(CwdPath("serv.exp"))) {
        // "Expert File Not Found!" / "Expert File Err!" is formatted but never shown.
        return -1;
    }
    int a[13] = {}, b[13] = {};   // DEVIATION: zeroed (a short file leaves stack bytes in the original)
    rls.Read(a, kReleaseRecSize);
    exp.Read(b, kReleaseRecSize);
    for (int i = 0; i < 6; ++i)
        if (a[i] != b[i]) return -1;
    return 1;
}

// Original: 0x443d4a CWINDASApp::CWINDASApp
CWINDASApp::CWINDASApp() {}

// Original: 0x444c00 CWINDASApp::~CWINDASApp
// Original: 0x444bd0 (compiler-generated: scalar deleting destructor, vtable slot 1: call ~CWINDASApp; if (flags & 1) CObject::operator delete)
CWINDASApp::~CWINDASApp() {}

// Original: 0x443daa CWINDASApp::InitInstance
int CWINDASApp::InitInstance(bool processShellCommandOk) {
    if (!processShellCommandOk) return 0;
    CReleaseFile rf;
    const short n = GetReleaseCount(1);
    m_title = kTitlePrefix;
    if (n > 0) {
        std::vector<BYTE> slots(static_cast<std::size_t>(n) * kReleaseSlotSize + 1, 0);   // calloc(0x33, n) (+1, see ReadReleaseRecords)
        ReadReleaseRecords(slots.data(), 1, n);
        const char* last = reinterpret_cast<const char*>(slots.data() + (n - 1) * kReleaseSlotSize);
        std::size_t len = 0;
        while (len < kReleaseSlotSize && last[len]) ++len;
        m_title.append(last, len);
    }
    // DEVIATION: with windas.rls missing (n = -1) the original calls calloc(0x33, -1), gets NULL and then
    // reads the version from NULL - 0x66 (crash). We keep the bare prefix.

    g_app.bExpert = (CheckExpertFile() == 1) ? 1 : 0;
    if (g_app.host && g_app.host->CanOpenFile(kSrvKeyPath)) g_app.bExpert = 1;
    return 1;
}

} // namespace windas
