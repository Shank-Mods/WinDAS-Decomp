// CWINDASApp::InitInstance (title, expert flag), release-record files, help text, mdlsel writers.
// Shipped files are only read; files are written only under build/test_app_tmp.
#include "app_test_support.h"
#include "app/app_files.h"
#include "app/windas_app.h"
#include <cstring>
#include <filesystem>

using namespace windas;
namespace fs = std::filesystem;

namespace {

struct HostScope {
    RecordingAppHost host;
    explicit HostScope(const std::string& dir) {
        ResetAppGlobals();
        host.moduleDir = dir;
        host.currentDir = dir;
        g_app.host = &host;
    }
    ~HostScope() {
        g_app.host = nullptr;
        ResetAppGlobals();
    }
};

std::string TmpDir(const char* sub) {
    fs::path p = fs::path("build") / "test_app_tmp" / sub;
    std::error_code ec;
    fs::remove_all(p, ec);
    fs::create_directories(p, ec);
    return p.generic_string();
}

void CopyFile(const std::string& from, const std::string& to) {
    std::error_code ec;
    fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
}

} // namespace

TEST(app_init_instance_title_and_expert) {
    if (!app_test::HaveOriginal()) return;
    HostScope s(WINDAS_ORIGINAL);
    CWINDASApp app;
    CHECK_EQ(app.InitInstance(false), 0);
    CHECK_EQ(app.InitInstance(true), 1);
    // windas.rls: 28 records -> 27 releases, the last is "1.690.126" (2002/11/01).
    CHECK(app.MainTitle() == std::string(CWINDASApp::kTitlePrefix) + "1.690.126");
    // serv.exp equals the windas.rls header -> expert mode.
    CHECK_EQ(g_app.bExpert, 1);
    CHECK(s.host.messages.empty());
}

TEST(release_count_and_records) {
    if (!app_test::HaveOriginal()) return;
    HostScope s(WINDAS_ORIGINAL);
    CHECK_EQ(GetReleaseCount(1), 27);
    std::vector<BYTE> buf(27 * kReleaseSlotSize + 1, 0);
    CHECK_EQ(ReadReleaseRecords(buf.data(), 1, 27), 1);
    CHECK(std::strcmp(reinterpret_cast<const char*>(buf.data()), "CR1 Beta") == 0);
    CHECK(std::strcmp(reinterpret_cast<const char*>(buf.data() + 26 * kReleaseSlotSize), "1.690.126") == 0);
    char info[0x34] = {};
    CHECK_EQ(GetLastReleaseInfo(info, 1), -1);   // ORIGINAL BUG: -1 also on success
    CHECK(std::strcmp(info, "1.690.126") == 0);
    CHECK(std::strcmp(info + 0xf, "Sasaki") == 0);
    CHECK(std::strcmp(info + 0x1f, "2002/11/01 12:42") == 0);
    CHECK_EQ(CheckExpertFile(), 1);
    CHECK(s.host.messages.empty());
}

TEST(release_missing_files_messages) {
    HostScope s(TmpDir("norls"));
    CHECK_EQ(GetReleaseCount(1), -1);
    CHECK_EQ(GetReleaseCount(3), -1);
    BYTE b[0x40] = {};
    CHECK_EQ(ReadReleaseRecords(b, 1, 1), -1);
    CHECK_EQ(CheckExpertFile(), -1);
    CWINDASApp app;
    CHECK_EQ(app.InitInstance(true), 1);
    CHECK(app.MainTitle() == CWINDASApp::kTitlePrefix);
    CHECK_EQ(g_app.bExpert, 0);
    std::vector<std::string> want = {
        "Release Version File Not Found!",   // GetReleaseCount(1)
        "RELEASE File Err!",                 // ReadReleaseRecords: never "Not Found"
        "Release Version File Not Found!",   // CheckExpertFile
        "Release Version File Not Found!",   // InitInstance -> GetReleaseCount
        "Release Version File Not Found!",   // InitInstance -> CheckExpertFile
    };
    CHECK(s.host.messages == want);
}

TEST(release_srvkey_turns_expert_on) {
    HostScope s(TmpDir("srvkey"));
    s.host.openableFiles.push_back(CWINDASApp::kSrvKeyPath);
    CWINDASApp app;
    app.InitInstance(true);
    CHECK_EQ(g_app.bExpert, 1);
}

TEST(release_write_then_read_round_trip) {
    const std::string dir = TmpDir("rlswrite");
    HostScope s(dir);
    std::vector<BYTE> slots(2 * kReleaseSlotSize + 1, 0);
    std::strcpy(reinterpret_cast<char*>(slots.data()), "1.0");
    std::strcpy(reinterpret_cast<char*>(slots.data() + kReleaseSlotSize), "2.0");
    std::strcpy(reinterpret_cast<char*>(slots.data() + kReleaseSlotSize + 0xf), "me");
    const int now[5] = {2026, 12, 17, 9, 30};
    CHECK_EQ(WriteReleaseRecords(slots.data(), 1, 2, now), 1);
    CHECK_EQ((int)fs::file_size(dir + "/windas.rls"), 3 * kReleaseRecSize);
    CHECK_EQ((int)fs::file_size(dir + "/serv.exp"), kReleaseRecSize);
    CHECK_EQ(GetReleaseCount(1), 2);
    CHECK_EQ(CheckExpertFile(), 1);
    CWINDASApp app;
    app.InitInstance(true);
    CHECK(app.MainTitle() == std::string(CWINDASApp::kTitlePrefix) + "2.0");
    CHECK_EQ(g_app.bExpert, 1);
    CHECK(s.host.messages.empty());
}

TEST(help_text_dashlp) {
    if (!app_test::HaveOriginal()) return;
    HostScope s(WINDAS_ORIGINAL);
    CHelpTextFile h;
    CHECK_EQ(HelpText_GetCount(1), 2);
    HelpTextRecord r[2];
    CHECK(HelpText_Read(r, 2, 1));
    CHECK_EQ(r[0].kind, 0x15);
    CHECK(std::strcmp(r[0].model, "GDM-FW9010") == 0);
    CHECK(std::strcmp(r[0].text, "Please execute FactoryPreset within Procedure.") == 0);
    // catshlp.txt is not shipped
    CHECK_EQ(HelpText_GetCount(2), -1);
    CHECK((s.host.messages == std::vector<std::string>{"CATS HELP File Err!"}));
}

TEST(mdlsel_writers_encode_in_place_and_keep_tail) {
    if (!app_test::HaveOriginal()) return;
    const std::string dir = TmpDir("mdlsel");
    HostScope s(dir);
    // Missing file: CFile(modeWrite) would throw; nothing is created.
    LookupRecord one{};
    CHECK(!CyaDb_Write(&one, 1));
    CHECK(!fs::exists(dir + "/mdlsel.cya"));

    CopyFile(std::string(WINDAS_ORIGINAL) + "/mdlsel.cya", dir + "/mdlsel.cya");
    CopyFile(std::string(WINDAS_ORIGINAL) + "/mdlsel.cus", dir + "/mdlsel.cus");
    const auto cyaSize = fs::file_size(dir + "/mdlsel.cya");
    CFileReader orig;
    CHECK(orig.Open(dir + "/mdlsel.cya"));
    LookupRecord first{};
    orig.Read(&first, sizeof first);
    // Decode record 0 as the reader does, write it back: the file must be unchanged.
    LookupRecord rec = first;
    NibbleSwapDecode(reinterpret_cast<char*>(&rec) + 2, 9);
    CHECK(CyaDb_Write(&rec, 1));
    CHECK(std::memcmp(&rec, &first, sizeof rec) == 0);    // encoded in place (ORIGINAL BUG kept)
    CHECK_EQ(fs::file_size(dir + "/mdlsel.cya"), cyaSize);   // not truncated
    CFileReader again;
    CHECK(again.Open(dir + "/mdlsel.cya"));
    CFileReader src;
    CHECK(src.Open(std::string(WINDAS_ORIGINAL) + "/mdlsel.cya"));
    CHECK(again.GetLength() == src.GetLength());
    std::vector<BYTE> a(again.GetLength()), b(src.GetLength());
    again.Read(a.data(), (unsigned)a.size());
    src.Read(b.data(), (unsigned)b.size());
    CHECK(a == b);

    CustomerRecord c{};
    CFileReader cus;
    CHECK(cus.Open(dir + "/mdlsel.cus"));
    cus.Read(&c, sizeof c);
    CustomerRecord enc = c;
    NibbleSwapDecode(reinterpret_cast<char*>(&c) + 2, 0x13);
    CHECK(CusDb_Write(&c, 1));
    CHECK(std::memcmp(&c, &enc, sizeof c) == 0);
}
