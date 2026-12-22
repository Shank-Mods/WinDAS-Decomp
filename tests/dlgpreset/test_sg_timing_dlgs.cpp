// CControlSgDlg, CContSgPatternDlg, CManualSgDlg, CDownloadTimingDlg, CUmtInitDlg, CDcnvPointDlg.
#include "fakes.h"
#include <memory>
using namespace dlgtest;

namespace {
Rig* Cr1() { return new Rig("3549.mdl", "CR1.chs", "CR1.std", "CR1.ec2"); }
Rig* G1() { return new Rig("9186.mdl", "G1.chs", "G1.std", "G1.bus"); }
#define CHECK_STR(a, b) do { std::string _a = (a), _b = (b); if (_a != _b) { \
    std::printf("  FAIL %s:%d: '%s' != '%s'\n", __FILE__, __LINE__, _a.c_str(), _b.c_str()); \
    ++minitest::Failures(); } } while (0)
} // namespace

TEST(control_sg_open_select_pattern_ok) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(G1());
    FakeControlSgView v(r->log);
    CControlSgDlg dlg(r->Env(), v);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    const Log& L = r->log;
    CHECK(L.Has("MdlEnterSgMode 1"));
    CHECK_EQ((int)v.st.lists[0x3e9].size(), 5);
    CHECK_STR(v.st.lists[0x3e9][0], " 1 : VGA_Graphics   ");
    CHECK(L.Has("Check 0x0427 1") && L.Has("Check 0x0433 1") && L.Has("Check 0x043a 1"));
    CHECK(L.Regs().empty());

    // Digit 3 selects timing 3.
    r->sgState.timingUnchanged = 1;
    CHECK_EQ(dlg.PreTranslateMessage(kWM_KEYDOWN, '3'), 1);
    CHECK(L.Has("SetCurSel 0x03e9 2"));
    CHECK(L.Has("SelectTiming 3"));
    CHECK_STR(v.st.text[0x405], "3 ");
    CHECK_EQ(r->sgState.timingUnchanged, 0);
    CHECK_EQ(dlg.SelectedTiming(), 2);
    // Same timing again: nothing.
    r->log.Clear();
    dlg.OnDblclkTiming();
    CHECK(r->log.ev.empty());
    // A timing renamed "Can not use" (MdlEnterSgMode does that) is refused.
    std::strcpy(r->mdl.GetData()->pre[0].name, "Can not use");
    v.st.curSel[0x3e9] = 0;
    dlg.OnDblclkTiming();
    CHECK_EQ(dlg.SelectedTiming(), 2);

    // Pattern / colour / inverse radios.
    dlg.OnCommand(0x429, 0);   // grayscale
    CHECK_EQ(r->sgState.pattern.pattern, 2);
    CHECK(r->sgState.timingUnchanged == 1 && r->sgState.colorUnchanged == 1);
    dlg.OnCommand(0x434, 0);   // R
    CHECK_EQ(r->sgState.pattern.color, 0);
    CHECK_EQ(r->sgState.colorUnchanged, 0);
    dlg.OnCommand(0x43b, 0);   // invert
    CHECK_EQ(r->sgState.pattern.inverse, 1);
    dlg.OnCommand(0x432, 0);   // 6% white
    CHECK_EQ(r->sgState.pattern.pattern, 11);
    CHECK(dlg.OnCtlColor(0, kCTLCOLOR_LISTBOX).brushColor == 0xffffc8);
    CHECK(!dlg.OnCtlColor(0, kCTLCOLOR_BTN).custom);

    // Enter with focus on OK, then Esc.
    r->log.Clear();
    v.st.focus = 1;
    dlg.PreTranslateMessage(kWM_KEYDOWN, kVK_RETURN);
    CHECK(L.Has("MdlExitSgMode 1"));
    CHECK_EQ(v.st.ended, kIDOK);
    // SgInit restored the default pattern state.
    CHECK_EQ(r->sgState.pattern.pattern, 0);
}

TEST(cont_sg_pattern_buttons) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(G1());   // thunk table is 0xCDCD junk in G1 -> all hidden
    FakePlainView v(r->log);
    CContSgPatternDlg dlg(r->Env(), v);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    for (int i = 0; i < 30; ++i) CHECK_EQ(v.st.shown[0x81 + i], kSW_HIDE);
    // With two real registers.
    r->chs.GetData()->thunkRegs[0] = 0x0301;
    r->chs.GetData()->thunkRegs[29] = 0x0103;
    r->log.Clear();
    v.st.shown.clear();
    dlg.OnInitDialog();
    CHECK_STR(v.st.text[0x81], r->bus.GetRegName(0x0301));
    CHECK_STR(v.st.text[0x9e], r->bus.GetRegName(0x0103));
    CHECK_EQ(v.st.shown[0x82], kSW_HIDE);
    CHECK(r->log.Regs().empty());
    CHECK(dlg.OnCommand(0x81, 0));
    dlg.OnPatn30();
    CHECK(r->log.Regs() == std::vector<std::string>({"W 0x0301=1 f1", "W 0x0103=1 f1"}));
    CHECK_EQ((int)CContSgPatternDlg::DoDataExchange().size(), 30);
}

// Moved from tests/app (the app area's duplicate CContSgPatternDlg was removed in ui wave 4).
TEST(cont_sg_pattern_g1_table_is_cdcd_all_hidden) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(G1());
    for (int i = 0; i < 30; ++i) CHECK_EQ((unsigned short)r->chs.GetData()->thunkRegs[i], 0xCDCD);
    FakePlainView v(r->log);
    CContSgPatternDlg dlg(r->Env(), v);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    CHECK_EQ((int)v.st.shown.size(), 30);   // (short)0xCDCD = -12851 < 1: every button hidden
    CHECK(v.st.text.empty());
    CHECK(r->log.Regs().empty());
}

TEST(cont_sg_pattern_g1_cdcd_call_writes_handle_cdcd) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(G1());
    FakePlainView v(r->log);
    CContSgPatternDlg dlg(r->Env(), v);
    // Not reachable from the UI (buttons hidden). Called anyway, handle 0xCDCD -> block 0xCD, index 0xCD.
    // With the block start for 0xCD at 0 this is REG[205] = G1 "LCC_RB" (handle 0x02C6); on the wire the
    // app tests saw "01 10 C6 00 00 00 01 FF" (cmd 2 "REG write(16)" A=C6). Block start: UNSURE
    // (uninitialised heap in the original), see docs/rebuild_app.md "0xCDCD".
    dlg.OnPatn1();
    CHECK(dlg.OnCommand(0x9e, 0));   // Patn30: same entry value
    CHECK(r->log.Regs() == std::vector<std::string>({"W 0xcdcd=1 f1", "W 0xcdcd=1 f1"}));
    CHECK(!dlg.OnCommand(0x80, 0));
}

TEST(cont_sg_pattern_cr1_zero_table_hidden) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    FakePlainView v(r->log);
    CContSgPatternDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    for (int i = 0; i < 30; ++i) CHECK_EQ(v.st.shown[0x81 + i], kSW_HIDE);
    // Handle 0 is REG[0] of block 0 (a group-0 entry: the bus returns 1 and sends nothing).
    dlg.OnPatn5();
    CHECK(r->log.Regs() == std::vector<std::string>({"W 0x0000=1 f1"}));
}

TEST(manual_sg_grid) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    ManualSgTable table;
    SgTiming& t = r->sg.GetSgTiming();
    std::memset(&t, 0, sizeof t);
    std::strcpy(t.signalName, "VGA_60Hz");
    std::strcpy(t.resolution, " 640 x 480 ");
    t.modeNo = 105;
    t.dotClockMHz = 25.175f;
    t.hFreqHz = 31469.0f;
    t.hTotalUs = 31.778f;
    t.vFreqHz = 59.94f;
    t.vTotal = 525;
    t.vActive = 480;
    t.compositeSync = 1;
    t.hSyncNegative = 1;
    r->sgState.pattern.pattern = 9;
    r->sgState.pattern.color = 6;
    FakeManualSgView v(r->log);
    CManualSgDlg dlg(r->Env(), v, table);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    CHECK_STR(v.Cell(0, 1), "    ITEM");
    CHECK_STR(v.Cell(1, 0), "1");
    CHECK_STR(v.Cell(1, 1), "Mode");
    CHECK_STR(v.Cell(1, 2), "ADJ_5 ");
    CHECK_STR(v.Cell(2, 2), "VGA_60Hz");
    CHECK_STR(v.Cell(4, 2), "NON Interlace");
    CHECK_STR(v.Cell(5, 2), "25.175");
    CHECK_STR(v.Cell(5, 3), "[MHz]");
    CHECK_STR(v.Cell(6, 2), "31.469");
    CHECK_STR(v.Cell(7, 2), "31.778");
    CHECK_STR(v.Cell(8, 2), " 0.000");
    CHECK_STR(v.Cell(14, 2), "525");
    CHECK_STR(v.Cell(20, 2), " Composite");
    CHECK_STR(v.Cell(21, 2), " -");
    CHECK_STR(v.Cell(22, 2), " +");
    CHECK_STR(v.Cell(23, 2), "GRAY(30IRE)");
    CHECK_STR(v.Cell(24, 2), "GUN_BG");
    CHECK(r->log.Has("Grid Rows 25"));
    CHECK(r->log.Has("Grid ColWidth 1 2000"));
    // Information row from the procedure interpreter; prime mode.
    table.infoFlag = 1;
    table.infoText = "Check focus";
    t.modeNo = 201;
    t.compositeSync = 0;   // sync type keeps " Composite" (ORIGINAL BUG: else-branch writes row 21)
    r->log.Clear();
    dlg.OnInitDialog();
    CHECK_STR(v.Cell(1, 2), "Prime Mode");
    CHECK_STR(v.Cell(20, 2), " Composite");
    CHECK_STR(v.Cell(25, 1), "Information");
    CHECK_STR(v.Cell(25, 2), "Check focus");
    CHECK(r->log.Has("Grid Rows 26"));
    // fp_audit 0x41e217: H freq / 1000 is passed to Format as the unrounded double. 15000.5 Hz gives
    // 15.0005 -> "15.001"; a float division would give 15.000499... -> "15.000".
    t.hFreqHz = 15000.5f;
    dlg.OnInitDialog();
    CHECK_STR(v.Cell(6, 2), "15.001");
}

TEST(download_timing_dialog) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    FakeDownloadView v(r->log);
    CDownloadTimingDlg dlg(r->Env(), v);
    dlg.OnInitDialog();
    const Log& L = r->log;
    CHECK(L.Has("ProgressRange 0x043e 0..100"));
    CHECK_EQ(v.st.shown[0x40e], kSW_HIDE);
    CHECK_EQ(v.st.shown[0x410], kSW_HIDE);
    CHECK(v.st.lists[0x40e] == std::vector<std::string>({" === Down Timing Data List ==="}));
    CHECK(dlg.OnCommand(0x40f, 0));
    CHECK(L.Has("DownloadPresetTimings"));
    dlg.OnCommand(0x410, 0);
    CHECK_EQ(v.st.shown[0x40e], kSW_SHOW);
    CHECK_EQ(dlg.DisplayFlag(), 1);
    dlg.OnDisplayData();
    CHECK_EQ(v.st.shown[0x40e], kSW_HIDE);
    dlg.OnOK();
    CHECK_EQ(v.st.ended, kIDOK);
}

TEST(umt_init_cr1) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    const MdlBlock* m = r->mdl.GetData();
    const StdMpuBlock& umt = r->stdData.GetData()->blocks[2];   // "UMT", MPU_MODE block 3 = umtNo
    FakeUmtView v(r->log);
    CUmtInitDlg dlg(r->Env(), v);
    CHECK(dlg.OnCommand(0x81, 0));
    const Log& L = r->log;
    std::vector<std::string> regs = L.Regs();
    // Erase_UMT, 3 presets x 17 deferred writes, Restore (ECS2), post register 0x0303, handle 1, counts.
    CHECK_EQ((int)regs.size(), 1 + 3 * 17 + 1 + 1 + 1 + 2);
    CHECK_STR(regs[0], "W 0x0304=0 f1");
    const int g = m->mpuMode[2].grid[0][0];
    CHECK_STR(regs[1], "W " + Hex((umt.block << 8) | umt.idx[0]) + "=" + std::to_string(g) + " f0");
    const int last = m->mpuMode[2].grid[2][16];
    CHECK_STR(regs[51], "W " + Hex((umt.block << 8) | umt.idx[16]) + "=" + std::to_string(last) + " f0");
    CHECK_STR(regs[52], "W 0x0303=0 f1");   // Restore (ECS2)
    CHECK_STR(regs[53], "W 0x0303=0 f1");   // UMT post register (also Restore in CR1)
    CHECK_STR(regs[54], "W 0x0001=" + std::to_string(last) + " f1");
    CHECK_STR(regs[55], "W 0x0da1=3 f1");
    CHECK_STR(regs[56], "W 0x1008=3 f1");
    CHECK(L.Index("StdSeqA") < L.Index("W 0x0304=0 f1"));
    CHECK(L.Index("Sleep 2000") > L.Index("W 0x0303=0 f1"));
    CHECK(L.Index("StdSeqB") > L.Index("Progress 0x0457 100"));
    CHECK(L.Has("Progress 0x0457 12"));   // 4 per std block up to the UMT block (3rd)
    CHECK_EQ(v.st.shown[0x457], kSW_HIDE);
    CHECK_EQ(v.st.shown[0x81], kSW_HIDE);
    // Arg B of the groups with a nonzero source is left at the last preset index.
    int n = 0;
    for (int i = 0; i < r->bus.GetGroupCount(); ++i) {
        EcsGroup gr = r->bus.GetGroup(i);
        if (gr.ArgBSource() != 0) { CHECK_EQ((int)gr.ArgB(), 2); ++n; }
    }
    CHECK_EQ(n, 2);
}

TEST(umt_init_line_error_and_g1) {
    if (!HaveOriginal()) return;
    {
        std::unique_ptr<Rig> r(Cr1());
        const StdMpuBlock& umt = r->stdData.GetData()->blocks[2];
        r->io.writeRc[(umt.block << 8) | umt.idx[1]] = kECS_ERR_LINE;
        FakeUmtView v(r->log);
        CUmtInitDlg dlg(r->Env(), v);
        dlg.OnGo();
        CHECK(r->log.Has("AfxMsg Check RS232C line"));
        CHECK_EQ((int)r->log.Regs().size(), 3);
        CHECK(!r->log.Has("StdSeqB"));
    }
    {
        std::unique_ptr<Rig> r(G1());
        r->host.ecsType = 1;
        FakeUmtView v(r->log);
        CUmtInitDlg dlg(r->Env(), v);
        dlg.OnGo();
        std::vector<std::string> regs = r->log.Regs();
        CHECK_EQ((int)regs.size(), 1 + 5 * 16 + 3);   // no Restore (ECS), no post register
        CHECK_STR(regs[0], "W 0x0104=0 f1");
        CHECK_STR(regs[regs.size() - 2], "W 0x02f3=5 f1");
        CHECK(!r->log.Has("Sleep 2000"));
    }
}

TEST(dcnv_point_grid_click_save) {
    if (!HaveOriginal()) return;
    std::unique_ptr<Rig> r(Cr1());
    DcnvShared sh;
    sh.cols = 5;
    sh.rows = 3;
    sh.saveReg = 0x0301;
    FakeDcnvView v(r->log);
    CDcnvPointDlg dlg(r->Env(), v, sh);
    CHECK_EQ(dlg.OnInitDialog(), 1);
    const Log& L = r->log;
    CHECK_EQ(v.st.shown[0x402], kSW_HIDE);
    CHECK(L.Has("Move 400,100,400,350"));
    CHECK_EQ(dlg.CellW(), 0x12c0 / 6);
    CHECK_EQ(dlg.CellH(), 0xe10 / 4);
    CHECK(L.Has("Grid Cols 6") && L.Has("Grid Rows 4"));
    CHECK_STR(v.Cell(0, 5), "05");
    CHECK_STR(v.Cell(3, 0), "C");
    dlg.MarkPoint(2, 1);
    CHECK_STR(v.Cell(1, 2), "**");
    dlg.MarkPoint(3, 2);
    CHECK_STR(v.Cell(1, 2), "  ");
    CHECK_STR(v.Cell(2, 3), "**");
    v.row = 2; v.col = 4; v.cols = 6;
    dlg.OnClickGrid();
    CHECK(sh.clickRow == 2 && sh.clickCol == 4 && sh.colsMinus1 == 5);
    CHECK(L.Has("Notify 0x0464"));
    r->log.Clear();
    r->host.debug = true;
    CHECK(dlg.OnCommand(0x402, 0));
    CHECK(L.Has("AfxMsg Dcnv Save ? -> User Save  done"));
    CHECK(L.Regs() == std::vector<std::string>({"W 0x0301=0 f1"}));
    CHECK(CDcnvPointDlg::GetEventSinkMap()->entries[0].handler == 0x40ac6a);
}
