// CWINDASApp (theApp; ctor 0x443d4a) and the release-record file helpers it uses at startup
// (CReleaseFile 0x439d50.., CheckExpertFile 0x43a682).
//
// windas.rls (WinDAS) / wincat.rls (WinCAT, kind 2): 0x34-byte records. Record 0 is a header
// {int count, year, month, day, hour, minute, 28 bytes} written by WriteReleaseRecords; records 1..n are
// {char version[15], char author[16], char date[20], char flag} (one per release). serv.exp is a copy of
// the header record: CheckExpertFile compares the first 6 ints of the two files, and a match turns on the
// expert menu (g_bExpert). All of these open bare relative names, i.e. in the current directory.
#pragma once
#include "app/app_globals.h"
#include <string>
#include <vector>

namespace windas {

constexpr int kReleaseRecSize = 0x34;    // size of a record in the file
constexpr int kReleaseSlotSize = 0x33;   // stride the readers use in memory (each read spills 1 byte)

// Empty helper object (vtable 0x451eb4) the original constructs around the release calls.
class CReleaseFile {
public:
    // Original: 0x439d50 FUN_00439d50 (CReleaseFile::CReleaseFile)
    CReleaseFile();
    // Original: 0x439d67 FUN_00439d67 (CReleaseFile::~CReleaseFile)
    ~CReleaseFile();
};

// Original: 0x439fbb GetReleaseCount(short kind): records after the header, or -1 (with a message box).
short GetReleaseCount(short kind);

// Original: 0x439d7b FUN_00439d7b (proposed ReadReleaseRecords(buf, kind, count))
// Reads the header into slot 0, then `count` records at a 0x33-byte stride (each read of 0x34 bytes
// overwrites the next slot's first byte), so slot k ends up holding record k+1. Returns 1 or -1.
// `buf` must hold count * 0x33 + 1 bytes (DEVIATION: the original allocates count * 0x33 and the last
// read writes one byte past it).
short ReadReleaseRecords(BYTE* buf, short kind, short count);

// Original: 0x43a1cd FUN_0043a1cd (proposed WriteReleaseRecords(slots, kind, count); no callers)
// Rewrites windas.rls (and serv.exp for kind 1): header {count+1, now}, then `count` 0x34-byte records
// taken at a 0x33-byte stride from `slots`. `now` = {year, month, day, hour, minute} (CTime::GetTickCount).
short WriteReleaseRecords(const BYTE* slots, short kind, short count, const int now[5]);

// Original: 0x43a596 FUN_0043a596 (proposed GetLastReleaseInfo(out, kind); no callers)
// Copies the last record's version (out+0), author (out+0xf) and date (out+0x1f). out: 0x34 bytes.
// ORIGINAL BUG (kept): returns -1 (0xffff) on success too.
short GetLastReleaseInfo(char* out, short kind);

// Original: 0x43a682 CheckExpertFile: 1 if serv.exp's first 6 ints equal windas.rls's, else -1.
short CheckExpertFile();

class CWINDASApp {
public:
    // Original: 0x443d4a CWINDASApp::CWINDASApp
    CWINDASApp();
    // Original: 0x444c00 CWINDASApp::~CWINDASApp
    ~CWINDASApp();

    // Original: 0x443daa CWINDASApp::InitInstance (the non-UI part)
    // The MFC shell does AfxEnableControlContainer, Enable3dControls, SetRegistryKey(kRegistryKey),
    // LoadStdProfileSettings(kMruCount), the CSingleDocTemplate (IDR 0x80; CWINDASDoc/CMainFrame/
    // CWINDASView), ParseCommandLine and ProcessShellCommand (which constructs CWINDASDoc), then calls
    // this with the ProcessShellCommand result. Returns 0 if that failed; else builds the window title
    // (MainTitle()) and sets g_app.bExpert, and returns 1. The shell then shows the window with the title.
    int InitInstance(bool processShellCommandOk);

    const std::string& MainTitle() const { return m_title; }

    static constexpr const char* kRegistryKey = "WINDAS";
    static constexpr int kMruCount = 4;
    static constexpr const char* kTitlePrefix =
        "  New Window DAS Program                                 Release Ver ";
    static constexpr const char* kSrvKeyPath = "C:\\Windows\\System\\srvkey.key";

private:
    std::string m_title;
};

} // namespace windas
