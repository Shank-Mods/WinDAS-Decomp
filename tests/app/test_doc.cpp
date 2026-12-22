// CWINDASDoc: constructor registry logic, LoadModel on the shipped data, ReopenEcsPort, OnFileOpen,
// registry round trips of the previous model.
#include "app_test_support.h"
#include "app/monitor_ops.h"
#include <cstring>

using namespace windas;
using app_test::DocFixture;

namespace {

struct Loaded {
    std::string chs, std, bus;
    int ecsType;
};

Loaded LoadVia(const std::string& mdl, int ecsType) {
    DocFixture f(mdl, ecsType);
    CHECK(f.dataMessages.empty());
    CHECK(f.host.messages.empty());
    CHECK_EQ(f.doc->UpdateAllViewsCount(), 1);
    CHECK(f.doc->m_mdlFile == mdl);
    CHECK(f.doc->Ecs()->GetCommandCount() > 0);
    // Nothing is sent while loading: LoadModel only reads files.
    CHECK(f.mon->packets.empty());
    return {f.doc->m_chsFile, f.doc->m_stdFile, f.doc->m_busFile, EcsGetType()};
}

} // namespace

TEST(doc_load_3549_cr1) {
    if (!app_test::HaveOriginal()) return;
    Loaded l = LoadVia("3549.mdl", 2);
    CHECK(l.chs == "CR1.chs");
    CHECK(l.std == "CR1.std");
    CHECK(l.bus == "CR1.ec2");
    CHECK_EQ(l.ecsType, 2);
}

TEST(doc_load_9328_p1130_cr1) {
    if (!app_test::HaveOriginal()) return;
    Loaded l = LoadVia("9328.mdl", 2);
    CHECK(l.chs == "CR1.chs");
    CHECK(l.std == "CR1.std");
    CHECK(l.bus == "CR1.ec2");
    CHECK_EQ(l.ecsType, 2);
}

TEST(doc_load_9186_p1110_g1) {
    if (!app_test::HaveOriginal()) return;
    Loaded l = LoadVia("9186.mdl", 1);
    CHECK(l.chs == "G1.chs");
    CHECK(l.std == "G1.std");
    CHECK(l.bus == "G1.bus");
    CHECK_EQ(l.ecsType, 1);
}

TEST(doc_load_globals_point_into_doc) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    CHECK(g_app.pDoc == f.doc.get());
    CHECK(g_app.pEcs == f.doc->Ecs());
    CHECK(g_app.chsBlock == f.doc->Chs()->GetData());
    CHECK(g_app.chsItems == f.doc->Chs()->GetData()->items);
    CHECK(g_app.chsThunkRegs == f.doc->Chs()->GetData()->thunkRegs);
    CHECK(g_app.mdlTimings == f.doc->Mdl()->GetData()->pre);
    CHECK(g_app.stdBlock == f.doc->Std()->GetData());
    // G1 "!Key on/off" = 0x0c02
    CHECK_EQ(g_app.Item(CHS_ITEM_KEY_ON_OFF), 0x0c02);
    CHECK(AppRegName(0x0c02) == "!Key on/off");
}

TEST(doc_load_missing_mdl) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("nosuch.mdl", 2);
    CHECK_EQ((int)f.dataMessages.size(), 1);
    if (!f.dataMessages.empty()) CHECK(f.dataMessages[0] == "No mdl Files");
    CHECK(f.doc->m_mdlFile.empty());
    CHECK(f.doc->m_chsFile.empty());
    CHECK_EQ(f.doc->UpdateAllViewsCount(), 0);
}

TEST(doc_ctor_first_run_writes_defaults) {
    ResetAppGlobals();
    MemorySettings s;
    RecordingAppHost host;
    host.moduleDir = "nonexistent_dir_for_test";
    g_app.host = &host;
    g_app.settings = &s;
    std::vector<std::string> dm;
    SetDataMessageBox([&](const std::string& m) { dm.push_back(m); });
    SgState st;
    RecordingSgDriver drv;
    RecordingSgHost sh;
    int port = -1;
    DocEnv env;
    env.makeTransport = [&](int p) -> std::unique_ptr<ITransport> {
        port = p;
        return std::make_unique<app_test::FakeMonitor>();
    };
    env.sgState = &st;
    env.sgDriver = &drv;
    env.sgHost = &sh;
    {
        CWINDASDoc doc(env);
        CHECK(s.GetString("WINDAS", "INIT", "") == "INIT_OK");
        CHECK_EQ(s.GetInt("WINDAS", "ECS_TYPE", -1), 1);
        CHECK_EQ(s.GetInt("WINDAS", "ECS_PORT", -1), 1);
        CHECK_EQ(s.GetInt("WINDAS", "SG_NAME", -1), 0);
        CHECK_EQ(s.GetInt("WINDAS", "SG_PORT", -1), 0);
        CHECK_EQ(s.GetInt("WINDAS", "SG_ISANO", -1), 0);
        CHECK_EQ(port, 1);
        CHECK_EQ(EcsGetType(), 1);
        // No PREV_file yet: LoadModel("") fails at the .mdl.
        CHECK_EQ((int)dm.size(), 1);
        if (!dm.empty()) CHECK(dm[0] == "No mdl Files");
        CHECK(g_app.strMdlFile.empty());
        CHECK(g_app.strModelName.empty());
    }
    SetDataMessageBox(nullptr);
    ResetAppGlobals();
}

TEST(doc_ctor_reads_stored_settings) {
    ResetAppGlobals();
    MemorySettings s;
    RecordingAppHost host;
    host.moduleDir = "nonexistent_dir_for_test";
    g_app.host = &host;
    g_app.settings = &s;
    SetDataMessageBox([](const std::string&) {});
    s.WriteString("WINDAS", "INIT", "INIT_OK");
    s.WriteInt("WINDAS", "ECS_TYPE", 5);   // anything but 1 -> ECS2
    s.WriteInt("WINDAS", "ECS_PORT", 3);
    s.WriteInt("WINDAS", "SG_NAME", 0);
    SgState st;
    RecordingSgDriver drv;
    RecordingSgHost sh;
    int port = -1;
    DocEnv env;
    env.makeTransport = [&](int p) -> std::unique_ptr<ITransport> {
        port = p;
        return std::make_unique<app_test::FakeMonitor>();
    };
    env.sgState = &st;
    env.sgDriver = &drv;
    env.sgHost = &sh;
    {
        CWINDASDoc doc(env);
        CHECK_EQ(port, 3);
        CHECK_EQ(EcsGetType(), 2);
        CHECK_EQ(s.GetInt("WINDAS", "ECS_TYPE", -1), 5);   // not rewritten
        CHECK_EQ(st.sgType, 0);
        // ReopenEcsPort: new port, model reloaded, g_pEcs follows (DEVIATION).
        g_app.pEcs = doc.Ecs();
        doc.ReopenEcsPort(4);
        CHECK_EQ(port, 4);
        CHECK(g_app.pEcs == doc.Ecs());
        CHECK_EQ(doc.OnNewDocument(1), 1);
        CHECK_EQ(doc.OnNewDocument(0), 0);
    }
    SetDataMessageBox(nullptr);
    ResetAppGlobals();
}

TEST(doc_registry_prev_model_round_trip) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    CHECK(g_app.strModelName == "TEST");
    CHECK(g_app.strMdlFile == "9186.mdl");
    g_app.strModelName = "GDM-FW900";
    g_app.strMdlFile = "3549.mdl";
    SaveLastModelToRegistry();
    CHECK(f.doc->m_mdlFile == "3549.mdl");
    CHECK(f.settings.GetString("WINDAS", "PREV_KV", "") == "GDM-FW900");
    CHECK(f.settings.GetString("WINDAS", "PREV_file", "") == "3549.mdl");
    g_app.strModelName.clear();
    g_app.strMdlFile.clear();
    f.doc->m_mdlFile.clear();
    LoadPrevModelFromRegistry();
    CHECK(g_app.strModelName == "GDM-FW900");
    CHECK(g_app.strMdlFile == "3549.mdl");
    CHECK(f.doc->m_mdlFile == "3549.mdl");
    EcsSetType(2);
    ReloadCurrentModel();
    CHECK(f.doc->m_chsFile == "CR1.chs");
    CHECK(f.doc->m_busFile == "CR1.ec2");
}

TEST(doc_file_open_appends_mdl) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    const int before = f.doc->UpdateAllViewsCount();
    f.doc->OnFileOpen(false, "3549");
    CHECK(f.doc->m_mdlFile == "9186.mdl");
    f.doc->OnFileOpen(true, "3549");
    CHECK(f.doc->m_mdlFile == "3549.mdl");
    CHECK(f.doc->m_chsFile == "CR1.chs");
    CHECK_EQ(f.doc->UpdateAllViewsCount(), before + 1);
    CHECK(g_app.strMdlFile == "9186.mdl");   // not touched by File > Open
}
