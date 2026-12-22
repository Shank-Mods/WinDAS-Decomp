// CProcSelLogic (src/ui/procsel_logic.cpp, portable, no MFC) compiled into the app test exe: the
// re-list after a touch-up / DCnv run (0x42b8f2 CProcSelDlg::RunSelectedProcedure).
// Files are written only under build/test_app_tmp.
#include "../../src/ui/procsel_logic.cpp"
#include "minitest.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>
#include <vector>

namespace fs = std::filesystem;

namespace {

struct ProcSelView : IProcSelView {
    std::vector<std::string> lines;
    std::vector<std::string> boxes;
    int curSel = 0;
    int steps = 0;
    void ResetContent() override { lines.clear(); }
    void AddLine(const std::string& t) override { lines.push_back(t); }
    void SetCurSel(int i) override { curSel = i; }
    int GetCurSel() override { return curSel; }
    void MessageBox(const std::string& t) override { boxes.push_back(t); }
    void Cancel() override {}
    void BeginWaitCursor() override {}
    void EndWaitCursor() override {}
    void RunStepDialog() override { ++steps; }
};

// A .PRC header: the title is the string at +0x0c.
void WritePrc(const fs::path& dir, const std::string& name, const char* title) {
    char hdr[0x80] = {};
    std::strncpy(hdr + 0x0c, title, 0x40);
    FILE* f = std::fopen((dir / (name + ".PRC")).string().c_str(), "wb");
    if (!f) return;
    std::fwrite(hdr, 1, sizeof hdr, f);
    std::fclose(f);
}

struct Fixture {
    std::unique_ptr<windas::MdlBlock> mdl{new windas::MdlBlock()};
    fs::path dir = fs::path("build") / "test_app_tmp" / "procsel";
    explicit Fixture(std::vector<std::string> tups) {
        fs::create_directories(dir);
        std::memset(mdl.get(), 0, sizeof(windas::MdlBlock));
        mdl->nTup = static_cast<int>(tups.size());
        for (std::size_t i = 0; i < tups.size(); ++i) {
            std::strncpy(mdl->tup[i], tups[i].c_str(), 15);
            WritePrc(dir, tups[i], ("T" + tups[i]).c_str());
        }
        windas::g_app.mdlBlock = mdl.get();
        g_strPrcDir = dir.string();
    }
    ~Fixture() { windas::g_app.mdlBlock = nullptr; }
};

std::string Row(int no, const std::string& name) {
    char head[64];
    std::snprintf(head, sizeof head, "%2d:%-12s:", no, name.c_str());
    char title[64];
    std::snprintf(title, sizeof title, "%-30s", ("T" + name).c_str());
    return std::string(head) + title;
}

const char* const kSepLine = "----------------------------------------------";

} // namespace

// 0x42ca94 / 0x42ce72: the status test comes before the "dcnv.PRC" test and the loop stops at the first
// entry that passes both. With two dcnv files, after running the first, the second is still listed.
TEST(procsel_dcnv_second_file_listed_after_first_adjusted) {
    Fixture fx({"tupA", "Xdcnv", "Ydcnv"});
    g_procMode = 3;
    ProcSelView view;
    CProcSelLogic logic(view);
    for (int i = 0; i < CProcSelLogic::kSlots; ++i) { logic.index[i] = -1; logic.status[i] = 0; }
    logic.index[0] = 1;   // the row shown by OnInitDialog: the first dcnv file
    view.curSel = 0;
    logic.RunSelectedProcedure();
    CHECK_EQ(view.steps, 1);
    CHECK_EQ(logic.status[1], 1);
    const std::vector<std::string> want = {
        Row(1, "Ydcnv"), "", kSepLine, "             Adjusted DCnv                ", kSepLine, Row(1, "Xdcnv")};
    CHECK_EQ(view.lines.size(), want.size());
    for (std::size_t i = 0; i < want.size() && i < view.lines.size(); ++i) CHECK(view.lines[i] == want[i]);
    CHECK_EQ(logic.index[0], 2);
    CHECK_EQ(logic.index[1], -1);
    CHECK_EQ(logic.index[4], -1);
    CHECK_EQ(logic.index[5], 1);
    g_procMode = 0;
}

// Touch-up rows are numbered i + 1 in both parts (0x42c49f, 0x42c876); dcnv files are left out.
TEST(procsel_touchup_rows_numbered_by_table_index) {
    Fixture fx({"tupA", "Xdcnv", "tupB"});
    g_procMode = 2;
    ProcSelView view;
    CProcSelLogic logic(view);
    for (int i = 0; i < CProcSelLogic::kSlots; ++i) { logic.index[i] = -1; logic.status[i] = 0; }
    logic.index[0] = 0;
    logic.index[1] = 2;
    view.curSel = 1;   // tupB
    logic.RunSelectedProcedure();
    const std::vector<std::string> want = {
        Row(1, "tupA"), "", kSepLine, "             Adjusted touch up                ", kSepLine, Row(3, "tupB")};
    CHECK_EQ(view.lines.size(), want.size());
    for (std::size_t i = 0; i < want.size() && i < view.lines.size(); ++i) CHECK(view.lines[i] == want[i]);
    CHECK_EQ(logic.index[0], 0);
    CHECK_EQ(logic.index[5], 2);
    g_procMode = 0;
}
