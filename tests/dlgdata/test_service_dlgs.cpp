// About (hidden Debug/Log switches), Config (expert unlock, ports) and Expert (preset register edit) tests.
#include "fakes.h"
#include "dlgdata/service_dlgs.h"
#include "ecs/ecs_port.h"

using namespace windas;
using namespace dlgtest;

namespace {

class AboutView : public FakeViewT<IAboutView> {
public:
    std::map<int, DlgRect> rects;
    bool passwordOk = false;
    std::vector<float> eti;
    DlgRect GetControlRect(int id) override { return rects[id]; }
    bool RunPasswordDlg() override { calls.push_back("Password"); return passwordOk; }
    void RunEtiDlg(float h) override { eti.push_back(h); }
};

struct Rel : IReleaseInfo {
    std::string LastReleaseText() override { return "1.48"; }
};

class ConfigView : public FakeViewT<IConfigView> {
public:
    std::map<int, std::vector<std::string>> combos;
    std::map<int, int> sel;
    void ComboReset(int id) override { combos[id].clear(); }
    void ComboAdd(int id, const std::string& s) override { combos[id].push_back(s); }
    int ComboGetSel(int id) override { return sel[id]; }
};

struct ConfigOps : IConfigOps {
    std::vector<std::string> calls;
    void SgReopen(int n, int p, int i) override { calls.push_back(StrFormat("Sg %d %d %d", n, p, i)); }
    void ReopenEcsPort(int p) override { calls.push_back(StrFormat("Ecs %d", p)); }
};

class ExpertView : public FakeViewT<IExpertView> {
public:
    int row = 0, col = 0, gridRow = 0;
    std::map<std::pair<int, int>, std::string> cells;
    void GridSetRow(int r) override { row = r; }
    int GridGetRow() override { return gridRow; }
    void GridSetCol(int c) override { col = c; }
    void GridSetText(const std::string& s) override { cells[{row, col}] = s; }
    void GridSetRows(int) override {}
    void GridSetColWidth(int, int) override {}
    void GridSetRowHeight(int, int) override {}
    void RunViewerDlg() override { calls.push_back("Viewer"); }
    void RunDownloadTimingDlg() override { calls.push_back("DownTiming"); }
};

} // namespace

TEST(about_switch_sequence_enables_logging)
{
    DlgGlobals g;
    AboutView v;
    Rel rel;
    v.rects[CAboutDlg::IDC_SW1] = {10, 10, 20, 20};
    v.rects[CAboutDlg::IDC_SW2] = {100, 10, 110, 20};
    v.rects[CAboutDlg::IDC_ICON] = {200, 200, 240, 240};
    std::string logSink;
    EcsSetLogCapture(&logSink);
    EcsSetLogging(0);
    CAboutDlg dlg(g, v, rel);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    CHECK_STR(v.texts[CAboutDlg::IDC_VERSION], "WinDAS Version 1.48");
    CHECK_EQ(v.shown[CAboutDlg::IDC_LOG_BTN], kSW_HIDE);

    // Log button before the unlock: nothing happens.
    dlg.OnLog();
    CHECK_EQ(EcsIsLogging(), 0);
    // Left click and clicks elsewhere are not handled.
    CHECK_EQ(dlg.PreTranslateMessage(0x201, 15, 15), 0);
    CHECK_EQ(dlg.PreTranslateMessage(kWM_RBUTTONDOWN, 50, 50), 0);
    // Right-click SW1 (edge inclusive): bit 1, switch hidden, panel still hidden.
    CHECK_EQ(dlg.PreTranslateMessage(kWM_RBUTTONDOWN, 20, 20), 1);
    CHECK_EQ(g.aboutSwitchBits, 1);
    CHECK_EQ(v.shown[CAboutDlg::IDC_SW1], kSW_HIDE);
    CHECK_EQ(v.shown[CAboutDlg::IDC_LOG_BTN], kSW_HIDE);
    // Right-click SW2: bits 3, panel shown with the current states.
    CHECK_EQ(dlg.PreTranslateMessage(kWM_RBUTTONDOWN, 105, 15), 1);
    CHECK_EQ(g.aboutSwitchBits, 3);
    CHECK_EQ(v.shown[CAboutDlg::IDC_LOG_BTN], kSW_SHOW);
    CHECK_EQ(v.shown[CAboutDlg::IDC_DEB_BTN], kSW_SHOW);
    CHECK_STR(v.texts[CAboutDlg::IDC_DEB_STATUS], "Debug OFF");
    CHECK_STR(v.texts[CAboutDlg::IDC_LOG_STATUS], "Log close ");
    // Log button now opens the ECS log, then closes it.
    dlg.OnLog();
    CHECK_EQ(EcsIsLogging(), 1);
    CHECK_STR(v.texts[CAboutDlg::IDC_LOG_STATUS], "Log open ");
    dlg.OnDeb();
    CHECK_EQ(g.bDebug, 1);
    CHECK_STR(v.texts[CAboutDlg::IDC_DEB_STATUS], "Debug ON");
    dlg.OnLog();
    CHECK_EQ(EcsIsLogging(), 0);
    CHECK_STR(v.texts[CAboutDlg::IDC_LOG_STATUS], "Log close");
    // OnOK keeps a full unlock; a partial one is reset.
    dlg.OnOK();
    CHECK_EQ(g.aboutSwitchBits, 3);
    g.aboutSwitchBits = 1;
    dlg.OnOK();
    CHECK_EQ(g.aboutSwitchBits, 0);
    EcsSetLogCapture(nullptr);
    EcsSetLogging(0);
}

TEST(about_icon_password_reads_eti)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    AboutView v;
    Rel rel;
    v.rects[CAboutDlg::IDC_ICON] = {200, 200, 240, 240};
    CAboutDlg dlg(c.g, v, rel);
    WORD hiReg = (WORD)c.chs.GetData()->items[CHS_ITEM_ETI_UPPER / 2];
    WORD loReg = (WORD)c.chs.GetData()->items[CHS_ITEM_ETI_LOWER / 2];
    c.bus->mem[FakeBus::Key(hiReg, c.bus->RowOf(hiReg))] = 0x12;
    c.bus->mem[FakeBus::Key(loReg, c.bus->RowOf(loReg))] = 0x34;
    v.passwordOk = false;
    CHECK_EQ(dlg.PreTranslateMessage(kWM_RBUTTONDOWN, 210, 210), 1);
    CHECK(v.eti.empty());
    CHECK(c.bus->ops.empty());
    v.passwordOk = true;
    CHECK_EQ(dlg.PreTranslateMessage(kWM_RBUTTONDOWN, 210, 210), 1);
    // ECS type 1 (default): service mode around the reads, hi << 8 | lo, hours = v / 2.
    CHECK_EQ(v.eti.size(), 1u);
    if (!v.eti.empty()) CHECK(v.eti[0] == (float)0x1234 / 2.0f);
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService", "ExitService"}));
    CHECK_EQ(c.bus->ops.size(), 2u);
}

TEST(config_cancel_expert_unlock)
{
    DlgGlobals g;
    MemorySettings settings;
    g.settings = &settings;
    ConfigGlobals cfg;
    ConfigView v;
    ConfigOps ops;
    CConfigDlg dlg(g, cfg, v, ops);
    dlg.OnInitDialog();
    // First run: defaults written.
    CHECK_STR(settings.GetString("WINDAS", "INIT", ""), "INIT_OK");
    CHECK_EQ(settings.GetInt("WINDAS", "ECS_PORT", -1), 1);
    CHECK_EQ(v.combos[CConfigDlg::IDC_SG_NAME].size(), 11u);
    CHECK_EQ(v.combos[CConfigDlg::IDC_ECS_PORT].size(), 6u);
    CHECK_EQ(v.combos[CConfigDlg::IDC_SG_ISANO].size(), 5u);
    // Not the secret combination: Cancel leaves expert off.
    v.sel[CConfigDlg::IDC_ECS_PORT] = 1; dlg.OnSelchangeEcsPort();
    v.sel[CConfigDlg::IDC_SG_NAME] = 7; dlg.OnSelchangeSgName();
    dlg.OnCancel();
    CHECK_EQ(g.bExpert, 0);
    CHECK_EQ(v.endResult, kIDCANCEL);
    // ECS NON + SG QD-801_232 (7) + SG port NON, then Cancel: expert unlocked, nothing saved.
    v.sel[CConfigDlg::IDC_ECS_PORT] = 0; dlg.OnSelchangeEcsPort();
    v.sel[CConfigDlg::IDC_SG_PORT] = 0; dlg.OnSelchangeSgPort();
    dlg.OnCancel();
    CHECK_EQ(g.bExpert, 1);
    CHECK_EQ(settings.GetInt("WINDAS", "SG_NAME", -1), 0);
    CHECK(ops.calls.empty());
}

TEST(config_ports_clash_and_ok_saves)
{
    DlgGlobals g;
    MemorySettings settings;
    settings.WriteString("WINDAS", "INIT", "INIT_OK");
    settings.WriteInt("WINDAS", "ECS_PORT", 1);
    settings.WriteInt("WINDAS", "SG_NAME", 6);
    settings.WriteInt("WINDAS", "SG_PORT", 0);
    settings.WriteInt("WINDAS", "SG_ISANO", 2);
    g.settings = &settings;
    ConfigGlobals cfg;
    ConfigView v;
    ConfigOps ops;
    CConfigDlg dlg(g, cfg, v, ops);
    dlg.OnInitDialog();
    CHECK_STR(v.texts[CConfigDlg::IDC_ECS_PORT], "COM1");
    CHECK_STR(v.texts[CConfigDlg::IDC_SG_NAME], "QD-801_ISA");
    CHECK_STR(v.texts[CConfigDlg::IDC_SG_ISANO], "Default");
    CHECK_EQ(v.enabled[CConfigDlg::IDC_SG_PORT], false);
    CHECK_EQ(v.enabled[CConfigDlg::IDC_SG_ISANO], true);
    // SG port = COM1 = ECS port: refused, back to the saved SG port.
    v.sel[CConfigDlg::IDC_SG_PORT] = 1;
    dlg.OnSelchangeSgPort();
    CHECK_EQ(cfg.sgPortCur, 0);
    CHECK(v.boxes == std::vector<std::string>({"SG Port is same as Ecs Port -> Change Port No."}));
    v.sel[CConfigDlg::IDC_SG_PORT] = 2; dlg.OnSelchangeSgPort();
    v.sel[CConfigDlg::IDC_SG_NAME] = 10; dlg.OnSelchangeSgName();   // VG-802_PCI: both off (case 10)
    CHECK_EQ(v.enabled[CConfigDlg::IDC_SG_PORT], false);
    CHECK_EQ(v.enabled[CConfigDlg::IDC_SG_ISANO], false);
    dlg.OnOK();
    CHECK_EQ(settings.GetInt("WINDAS", "SG_PORT", -1), 2);
    CHECK_EQ(settings.GetInt("WINDAS", "SG_NAME", -1), 10);
    CHECK(ops.calls == std::vector<std::string>({"Sg 10 2 2", "Ecs 1"}));
    CHECK_EQ(v.endResult, kIDOK);
}

TEST(expert_register_edit_writes_right_registers)
{
    if (!HaveOriginal()) return;
    Chassis c("CR1.std", "CR1.chs", "CR1.ec2");
    ExpertGlobals ex;
    ExpertView v;
    const short* regs = c.chs.GetData()->timing.presetRegs;
    WORD nReg = (WORD)c.chs.GetData()->items[CHS_ITEM_NEXT_U_MODE / 2];
    c.bus->mem[FakeBus::Key(nReg, c.bus->RowOf(nReg))] = 3;   // 3 user modes
    // Preset values for mode 1 in the monitor.
    for (int i = 0; i < 5; ++i) c.bus->mem[FakeBus::Key((WORD)regs[i], 1)] = 10 + i;
    c.bus->mem[FakeBus::Key((WORD)regs[0], 1)] = 2;   // sync COMP
    CExpertDlg dlg(c.g, ex, v, 1);
    dlg.OnInitDialog();
    dlg.OnWrite();   // nothing selected
    CHECK(v.boxes == std::vector<std::string>({"Select Mode !"}));
    dlg.OnTimingEdit();
    CHECK_EQ(c.g.rowCount, 3);
    CHECK_EQ(ex.table[0][1], 2);
    CHECK_STR(v.cells[std::make_pair(2, 1)], "COMP");
    CHECK_STR(v.cells[std::make_pair(2, 2)], "  -");     // Hp value 11 != 0
    CHECK_STR(v.cells[std::make_pair(2, 4)], "   13");
    CHECK_EQ(ex.selMode, -1);
    // Click row 2 (= mode 1), edit the table, write.
    v.gridRow = v.row = 2;   // a click moves the grid's current row
    dlg.OnClickGrid();
    CHECK_EQ(ex.selMode, 1);
    CHECK_STR(v.texts[CExpertDlg::IDC_MODE], "Mode :  1");
    for (int i = 0; i < 5; ++i) ex.table[i][1] = 100 + i;
    c.bus->ops.clear();
    dlg.OnWrite();
    CHECK_EQ(c.bus->ops.size(), 5u);
    for (int i = 0; i < 5 && i < (int)c.bus->ops.size(); ++i) {
        CHECK_EQ(c.bus->ops[i].kind, 'W');
        CHECK_EQ(c.bus->ops[i].handle, (WORD)regs[i]);
        CHECK_EQ(c.bus->ops[i].value, 100 + i);
        CHECK_EQ(c.bus->ops[i].flags, 1);
        CHECK_EQ(c.bus->ops[i].row, 1);
    }
    CHECK_STR(v.cells[std::make_pair(2, 6)], " wrt");
    // ECS2 also writes Restore = 0.
    CExpertDlg dlg2(c.g, ex, v, 2);
    c.bus->ops.clear();
    dlg2.OnWrite();
    CHECK_EQ(c.bus->ops.size(), 6u);
    if (c.bus->ops.size() == 6) {
        CHECK_EQ(c.bus->ops[5].handle, (WORD)c.chs.GetData()->items[CHS_ITEM_RESTORE / 2]);
        CHECK_EQ(c.bus->ops[5].value, 0);
    }
    // Click outside the mode rows: deselect.
    v.gridRow = 7;
    dlg.OnClickGrid();
    CHECK_EQ(ex.selMode, -1);
    dlg.OnOK();
    CHECK(c.monitor.calls == std::vector<std::string>({"EnterService", "ExitService"}));
}
