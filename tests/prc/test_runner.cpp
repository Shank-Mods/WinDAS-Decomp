// CProcedureRunner tests: real CR1 procedures against FakeRegisterIO / FakeUI, checking the
// exact order of register traffic and UI calls.
#include "minitest.h"
#include "prc_fakes.h"
#include <cstdio>
#include <filesystem>

using namespace prctest;

namespace {

const std::vector<std::string> kTraffic = {"R ", "W ", "SG ", "HOST ", "LOG ", "BOX ", "BTN ",
                                           "SLIDER ", "SLEEP", "UI close", "RB", "DLG", "DCNV"};

// Traffic events from index `from`, without the four ShowSignalStatus reads of every step
// (05:04/05:00/05:01/05:05 on CR1).
std::vector<std::string> Traffic(const EventLog& log, size_t from = 0) {
    std::vector<std::string> out;
    for (const std::string& e : log.Filter(kTraffic, from))
        if (e.compare(0, 6, "R 05:0") != 0) out.push_back(e);
    return out;
}

bool SameSeq(const std::vector<std::string>& got, const std::vector<std::string>& want) {
    bool same = got == want;
    if (!same) {
        std::printf("  sequence mismatch (got %d, want %d):\n", (int)got.size(), (int)want.size());
        size_t n = got.size() > want.size() ? got.size() : want.size();
        for (size_t i = 0; i < n; ++i) {
            const char* g = i < got.size() ? got[i].c_str() : "<none>";
            const char* w = i < want.size() ? want[i].c_str() : "<none>";
            std::printf("   %s [%s]%s[%s]\n", (i < got.size() && i < want.size() && got[i] == want[i]) ? "  " : "!!",
                        g, "  want ", w);
        }
    }
    return same;
}

std::string Cr1(const char* name) { return std::string(WINDAS_ORIGINAL) + "/WinDAS/CR1/" + name; }
std::string MsgDir() { return std::string(WINDAS_ORIGINAL) + "/WinDAS/Msg"; }
bool HaveOriginal() {
    std::error_code ec;
    return std::filesystem::exists(Cr1("cr1_19wb.prc"), ec) && std::filesystem::exists(MsgDir(), ec);
}

} // namespace

// Complete run of a short CR1 procedure: MESSAGE, JOB_REG_WRITE, JOB_SERVICE_SAVE, MESSAGE, END.
TEST(runner_cr1_fin_ibm_full_run) {
    if (!HaveOriginal()) { std::printf("  (skipped: originals missing)\n"); return; }
    Rig rig;
    rig.msgs.SetDir(MsgDir());
    rig.regs.values[0x0504] = 0x0d;   // polarity H=1 V=0, sync bits 3 -> Sync_G
    rig.regs.values[0x0500] = 685;    // 68.5 kHz
    rig.regs.values[0x0501] = 8500;   // 85 Hz
    rig.regs.values[0x0505] = 4;      // mode 5
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    CHECK(run.OnInitDialog(Cr1("cr1_fin_ibm.prc")));
    CHECK(rig.ui.title.find(":Final setting") != std::string::npos);
    CHECK(SameSeq(Traffic(rig.log), {
        "LOG  === SKIP done ===",
        "SG signal 101", "SG pattern 0", "SG color 3", "HOST sgcopy", "HOST sgsend",
        "SLEEP 2000",
        "BTN 0 OK", "BTN 1 CANCEL",
        "LOG Do you set the final values ?",
    }));
    CHECK(SameSeq(rig.log.Filter({"UI status "}), {
        "UI status Mode :5  \r\nHFre :+68.50[KHz]\r\nVFre :-85.00[Hz]\r\nSync :Sync_G"}));
    CHECK_EQ(rig.g.cur, 2);
    CHECK(rig.ui.logLines.size() == 1);

    size_t mark = rig.log.ev.size();
    run.PreTranslateMessage(true, 0x70);   // F1 = OK
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "LOG  === JOB_REG_WRITE done ===",
        "W 0D:9D = 15",  "LOG 01:0D:9D      :Write Value = 15    ",
        "W 10:01 = 0",   "LOG 02:10:01      :Write Value = 0     ",
        "W 10:02 = 0",   "LOG 03:10:02      :Write Value = 0     ",
        "W 10:03 = 0",   "LOG 04:10:03      :Write Value = 0     ",
        "W 10:04 = 0",   "LOG 05:10:04      :Write Value = 0     ",
        "W 10:05 = 0",   "LOG 06:10:05      :Write Value = 0     ",
        "W 10:06 = 0",   "LOG 07:10:06      :Write Value = 0     ",
        "W 10:07 = 0",   "LOG 08:10:07      :Write Value = 0     ",
        "W 10:09 = 0",   "LOG 09:10:09      :Write Value = 0     ",
        "W 11:28 = 217", "LOG 10:11:28      :Write Value = 217   ",
        "W 11:29 = 128", "LOG 11:11:29      :Write Value = 128   ",
        "W 0D:9C = 127", "LOG 12:0D:9C      :Write Value = 127   ",
        "W 0D:9E = 143", "LOG 13:0D:9E      :Write Value = 143   ",
        "W 0D:9F = 34",  "LOG 14:0D:9F      :Write Value = 34    ",
        "W 11:37 = 0",   "LOG 15:11:37      :Write Value = 0     ",
        "W 11:38 = 2",   "LOG 16:11:38      :Write Value = 2     ",
        "W 11:39 = 0",   "LOG 17:11:39      :Write Value = 0     ",
        // save step: done line first, then the write of 0 to the chassis' save register
        "LOG  === JOB_SERVICE_SAVE done ===",
        "W 03:00 = 0",
        "BTN 0 OK", "BTN 1 CANCEL",
        "LOG Final setting is complete.",
    }));
    CHECK_EQ(rig.g.cur, 5);
    CHECK(!rig.ui.closed);
    mark = rig.log.ev.size();
    run.OnStepButton(1);
    CHECK(SameSeq(Traffic(rig.log, mark), {"UI close"}));
    CHECK(rig.ui.closed);
}

// White balance: two save steps, ADJUST interaction (Tab/keys), JOB_RGB_MIN_JMP, JOB_READ,
// JOB_MATH, JOB_WRITE, and the CANCEL re-run quirk.
TEST(runner_cr1_19wb_adjust_rgbjump_read_math_write) {
    if (!HaveOriginal()) { std::printf("  (skipped: originals missing)\n"); return; }
    Rig rig;
    rig.msgs.SetDir(MsgDir());
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    CHECK(run.OnInitDialog(Cr1("cr1_19wb.prc")));
    CHECK_EQ(rig.g.cur, 2);                       // ADJUST "Screen Size"
    CHECK_EQ(rig.g.slidersShown, 4);
    size_t mark = rig.log.ev.size();
    run.OnStepButton(1);                          // -> 3 SERVICE_SAVE, 4 USER_SAVE, 5 MESSAGE
    {
        std::vector<std::string> w = rig.log.Filter({"W "}, mark);
        CHECK(SameSeq(w, {"W 03:00 = 0", "W 03:01 = 0"}));
    }
    CHECK_EQ(rig.g.cur, 5);
    run.OnStepButton(1);                          // -> 6 White Balance Test (TEST/BYPASS/CANCEL)
    CHECK_EQ(rig.g.cur, 6);
    CHECK_EQ(rig.g.jumps[1], 21);
    run.OnStepButton(2);                          // BYPASS -> 21
    CHECK_EQ(rig.g.cur, 21);
    for (int s = 21; s < 24; ++s) run.OnStepButton(1);
    CHECK_EQ(rig.g.cur, 24);
    mark = rig.log.ev.size();
    run.OnStepButton(1);                          // 25..29 run automatically, stop at 30 (ADJUST G2)
    CHECK_EQ(rig.g.cur, 30);
    CHECK(rig.log.Filter({"W 03:02 = 0"}, mark).size() == 1);   // 28 JOB_COLOR_SAVE
    run.OnStepButton(1);                          // 31 save, 32, 33, stop at 34 ADJUST Cutoff Max
    CHECK_EQ(rig.g.cur, 34);
    CHECK_EQ(rig.g.slidersShown, 3);
    CHECK_EQ(rig.g.sliderPos[0], 100);

    // Step 27 (JOB_REG_WRITE) set 11:04/11:06/11:08 to 100 on the way here.
    // ADJUST interaction: Tab twice reaches slider 0 (re-writes its value), Down subtracts 1,
    // 'W' jumps to slider 1 (re-write), PgUp adds 20.
    mark = rig.log.ev.size();
    run.PreTranslateMessage(true, 0x09);
    run.PreTranslateMessage(true, 0x09);
    run.PreTranslateMessage(true, 0x28);
    run.PreTranslateMessage(true, 'W');
    run.PreTranslateMessage(true, 0x21);
    CHECK(SameSeq(rig.log.Filter({"R ", "W ", "UI focus", "UI sliderpos 0", "UI sliderpos 1"}, mark), {
        "UI focus 1 2",
        "UI focus 2 0", "W 11:04 = 100", "UI sliderpos 0 100", "UI sliderpos 1 100",
        "W 11:04 = 99", "UI sliderpos 0 99", "UI sliderpos 1 100",
        "UI focus 2 1", "W 11:06 = 100", "UI sliderpos 0 99", "UI sliderpos 1 100",
        "W 11:06 = 120", "UI sliderpos 0 99", "UI sliderpos 1 120",
    }));
    CHECK_EQ(rig.g.focus, 7);
    // Enter in the slider-1 edit ("120  "): value applied, then focus moves back onto the same
    // slider, which writes it a second time.
    mark = rig.log.ev.size();
    run.PreTranslateMessage(true, 0x0D);
    CHECK(SameSeq(rig.log.Filter({"W "}, mark), {"W 11:06 = 120", "W 11:06 = 120"}));

    // OK -> 35 RGB_MIN_JMP (min is 11:04 = 99 -> #36), 36 JOB_READ, 37 JOB_MATH, 38 JOB_WRITE,
    // 39 JOB_REG_WRITE, stop at 40 ADJUST.
    mark = rig.log.ev.size();
    run.PreTranslateMessage(true, 'K');    // K = press the OK button
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "LOG  === JOB_RGB_MIN_JMP done ===",
        "R 11:04 -> 99",  "LOG 1 : 11:04      :Read Value = 99     :Jump no = 36 ",
        "R 11:06 -> 120", "LOG 2 : 11:06      :Read Value = 120    :Jump no = 100",
        "R 11:08 -> 100", "LOG 3 : 11:08      :Read Value = 100    :Jump no = 164",
        "LOG MIN = 11:04      :Value = 99     :Jump no = 36 ",
        "LOG  === JOB_READ done ===",
        "LOG 01:Read 11:04      -> V1  ",
        "R 11:04 -> 99",
        "LOG 01:V1   = 99    ",
        "LOG  === JOB_MATH done ===",
        "LOG V2=(V1*10+110*127)/137                   ",
        "LOG V1  :Value = 99    ",
        "LOG V2  :Value = 109   ",                 // (990 + 13970) / 137 = 109.2
        "LOG  === JOB_WRITE done ===",
        "LOG 01:V2   = 109    -> 11:03      ",
        "W 11:03 = 109",
        "LOG 01:11:03      :Write Value = 109   ",
        "LOG  === JOB_REG_WRITE done ===",
        "W 11:28 = 255", "LOG 01:11:28      :Write Value = 255   ",
        "W 11:29 = 255", "LOG 02:11:29      :Write Value = 255   ",
        // 40 ADJUST "Drive (9300K)": pattern 3, buttons, sliders, messages
        "SG pattern 3", "HOST sgcopy", "HOST sgsend",
        "BTN 0 OK", "BTN 1 CANCEL",
        "R 11:01 -> 200", "SLIDER 0 [11:01 ] 0..255 pos 200 [200  ]",
        "R 11:02 -> 200", "SLIDER 1 [11:02 ] 0..255 pos 200 [200  ]",
        "R 11:0B -> 100", "SLIDER 2 [11:0B ] 0..255 pos 100 [100  ]",
        "LOG Adjust for:",
        "LOG x=0.283 +/-0.005", "LOG y=0.298 +/-0.005",
        "LOG Y=112 +/-2 cd/m^2",
        "LOG by:",
        "LOG Adjust y with Green.",
        "LOG Adjust x with Blue.",
        "LOG Adjust Y with CMaxBMax.",
    }));
    CHECK_EQ(rig.g.cur, 40);
    CHECK_EQ(rig.g.vars.V[2], 109);

    // CANCEL: OnOK, then (original bug) the same step runs again before the dialog closes.
    mark = rig.log.ev.size();
    run.OnStepButton(2);
    std::vector<std::string> t = Traffic(rig.log, mark);
    CHECK(!t.empty() && t[0] == "UI close");
    CHECK(rig.log.Filter({"R 11:01"}, mark).size() == 1);
    CHECK_EQ(rig.g.cur, 40);
}

// RGB_MIN_JMP picks the second register on a tie and the third when it is strictly smaller;
// RGB_MAX_JMP picks the second on a tie.
TEST(runner_rgb_min_max_jump_rules) {
    auto runJump = [](BYTE code, int a, int b, int c) {
        Rig rig;
        PrcBuilder pb;
        int s = pb.Add(code);
        pb.U16(s, 0x1A, 0x0101); pb.U16(s, 0x1C, 0x0102); pb.U16(s, 0x1E, 0x0103);
        pb.U8(s, 0x20, 2); pb.U8(s, 0x21, 3); pb.U8(s, 0x22, 4);
        for (int k = 0; k < 3; ++k) { int m = pb.Add(STEP_MESSAGE); pb.Screen(m, {}, {1, 2}, {}); }
        rig.regs.values[0x0101] = a;
        rig.regs.values[0x0102] = b;
        rig.regs.values[0x0103] = c;
        CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
        run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
        return (int)rig.g.cur;
    };
    // jumps: reg1 -> 2, reg2 -> 3, reg3 -> 4
    CHECK_EQ(runJump(JOB_RGB_MIN_JMP, 5, 5, 9), 3);
    CHECK_EQ(runJump(JOB_RGB_MIN_JMP, 5, 6, 9), 2);
    CHECK_EQ(runJump(JOB_RGB_MIN_JMP, 5, 6, 4), 4);
    CHECK_EQ(runJump(JOB_RGB_MIN_JMP, 5, 5, 5), 3);
    CHECK_EQ(runJump(JOB_RGB_MAX_JMP, 5, 5, 1), 3);
    CHECK_EQ(runJump(JOB_RGB_MAX_JMP, 9, 5, 1), 2);
    CHECK_EQ(runJump(JOB_RGB_MAX_JMP, 9, 5, 9), 2);
    CHECK_EQ(runJump(JOB_RGB_MAX_JMP, 9, 5, 10), 4);
}

TEST(runner_rgb_jump_errors_continue) {
    Rig rig;
    PrcBuilder pb;
    int s = pb.Add(JOB_RGB_MIN_JMP);
    pb.U16(s, 0x1A, 0x0101); pb.U16(s, 0x1C, 0x0102); pb.U16(s, 0x1E, 0x0103);
    pb.U8(s, 0x20, 3); pb.U8(s, 0x21, 9); pb.U8(s, 0x22, 3);   // 9 >= step count
    int m = pb.Add(STEP_MESSAGE);
    pb.Screen(m, {}, {1}, {});
    pb.Add(STEP_MESSAGE);
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK(SameSeq(Traffic(rig.log), {
        "LOG  === JOB_RGB_MIN_JMP done ===",
        "R 01:01 -> 0", "LOG 1 : 01:01      :Read Value = 0      :Jump no = 3  ",
        "LOG Jump2 is NG : 9   ",
        "BOX 0  JOB_RGB_MIN_JMP is NG -> data is wrong !\n Check DasEdit data! ",
        "BTN 0 OK",
    }));
    CHECK_EQ(rig.g.cur, 2);   // falls through to the next step
}

TEST(runner_read_write_errors_and_vset) {
    Rig rig;
    PrcBuilder pb;
    int r = pb.Add(JOB_READ);
    pb.FillU16(r, 0x1A, 25, 0xFFFF);
    pb.U16(r, 0x1A, 0x0201); pb.U8(r, 0x4C, 5);
    pb.U16(r, 0x1C, 0x0202); pb.U8(r, 0x4D, 0);     // bad V index
    pb.U16(r, 0x1E, 0x0203); pb.U8(r, 0x4E, 6);     // read fails
    int w = pb.Add(JOB_WRITE);
    pb.FillU16(w, 0x1A, 25, 0xFFFF);
    pb.U16(w, 0x1A, 0x0301); pb.U8(w, 0x4C, 5);
    pb.U16(w, 0x1C, 0x0302); pb.U8(w, 0x4D, 6);     // V6 not set
    int m = pb.Add(STEP_MESSAGE);
    pb.Screen(m, {}, {1}, {});
    rig.regs.values[0x0201] = -3;
    rig.regs.failRead.insert(0x0203);
    rig.g.vars.V[6] = 77;
    rig.g.vars.Vset[6] = 1;    // cleared by OnInitDialog
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK(SameSeq(Traffic(rig.log), {
        "LOG  === JOB_READ done ===",
        "LOG 01:Read 02:01      -> V5  ",
        "R 02:01 -> -3",
        "LOG 01:V5   = -3    ",
        "LOG 02:Read 02:02      -> V0  ",
        "BOX 0  V_XX data is NG  -> can't read .\n Set DasEdit data V_(1-100)",
        "LOG 03:Read 02:03      -> V6  ",
        "R 02:03 FAIL",
        "LOG 03:02:03      :Read access NG !",
        "BOX 0  REG read is NG -> can't access .\n Check condition ! ",
        "LOG  === JOB_WRITE done ===",
        "LOG 01:V5   = -3     -> 03:01      ",
        "W 03:01 = -3",
        "LOG 01:03:01      :Write Value = -3    ",
        "LOG 02:V6   = 77     -> 03:02      ",
        "LOG V6   does not set the value",
        "BOX 0 V6   does not set the value\n Check DasEdit data ! ",
        "BTN 0 OK",
    }));
}

TEST(runner_max_min_rsv_abl) {
    Rig rig;
    PrcBuilder pb;
    int a = pb.Add(JOB_ABL);
    pb.U8(a, 0x1A, 100);
    int mm = pb.Add(JOB_MAX_MIN);
    pb.U16(mm, 0x1A, 2);
    pb.U8(mm, 0x1C, 100); pb.U8(mm, 0x1D, 7); pb.U8(mm, 0x1E, 8);
    pb.U8(mm, 0x35, 9);
    int rs = pb.Add(JOB_RSV_SET);
    pb.FillU16(rs, 0x1A, 25, 0xFFFF);
    pb.U16(rs, 0x1A, 0x0401); pb.U16(rs, 0x1C, 0x0402);
    int rr = pb.Add(JOB_RSV_READ);
    int rw = pb.Add(JOB_RSV_WRITE);
    int m = pb.Add(STEP_MESSAGE);
    pb.Screen(m, {}, {1}, {});
    (void)rr; (void)rw;
    rig.regs.values[0x0507] = 40;   // ABL
    rig.regs.values[0x0401] = 11;
    rig.regs.values[0x0402] = 12;
    rig.g.vars.V[7] = 50; rig.g.vars.V[8] = 30;
    rig.g.vars.Vset[7] = rig.g.vars.Vset[8] = 1;   // cleared again by OnInitDialog
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    std::vector<std::string> t = Traffic(rig.log);
    // V7 is not set -> box, and the list is cut after V7 (DEVIATION; the original goes on into
    // uninitialised stack). V7 still takes part in the min/max with its stale value 50.
    CHECK(SameSeq(t, {
        "LOG  === JOB_ABL done ===",
        "LOG Read REG = 05:07      -> V100",   // the 05:07 read itself is filtered with the status reads
        "LOG V100 = 40    ",
        "LOG  === JOB_MAX_MIN done ===",
        "LOG V[100] = 40    ",
        "LOG V[7  ] is NG -> not set value data .",
        "BOX 0 V[7  ] is NG -> not set value data .\n Check DasEdit data! ",
        "LOG ===== MAX MIN Data =====",
        "LOG Max :V[7  ] = 50    ",
        "LOG Min :V[100] = 40    ",
        "LOG ===== Result MIN Data set =====",
        "LOG Result V[9  ] = 40    ",
        "LOG  === JOB_RSV_SET done ===",
        "LOG RsvREG1  = 04:01      ",
        "LOG RsvREG2  = 04:02      ",
        "LOG  === JOB_RSV_READ done ===",
        "R 04:01 -> 11", "LOG RsvREG1  = 04:01      :Read Value = 11    ",
        "R 04:02 -> 12", "LOG RsvREG2  = 04:02      :Read Value = 12    ",
        "LOG  === JOB_RSV_WRITE done ===",
        "W 04:01 = 11", "LOG RsvREG1  = 04:01      :Write Value = 11    ",
        "W 04:02 = 12", "LOG RsvREG2  = 04:02      :Write Value = 12    ",
        "BTN 0 OK",
    }));
    CHECK_EQ(rig.g.vars.V[9], 40);
    CHECK_EQ(rig.g.vars.Vset[9], 1);
    CHECK(rig.log.Filter({"R 05:07 -> 40"}).size() == 1);
}

TEST(runner_end_and_bad_jump) {
    Rig rig;
    PrcBuilder pb;
    int m = pb.Add(STEP_MESSAGE);
    pb.Screen(m, {}, {1, 6}, {0, 40});    // BYPASS jumps past the end
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    size_t mark = rig.log.ev.size();
    run.OnStepButton(2);
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "BOX 36 JUMP NO is NG \nPRC JMP NO =  40 \nPRC END NO =   2", "UI close"}));
    mark = rig.log.ev.size();
    run.OnStepButton(3);                    // no button in F3
    CHECK(SameSeq(Traffic(rig.log, mark), {"BOX 0 Can't use F-X key! "}));
}

TEST(runner_debug_mode_buttons) {
    Rig rig;
    rig.chs.debug = true;
    PrcBuilder pb;
    int s = pb.Add(JOB_REG_WRITE);
    pb.FillU16(s, 0x1A, 25, 0xFFFF);
    pb.U16(s, 0x1A, 0x0102); pb.U16(s, 0x4C, 9);
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    // debug: every non-waiting step stops with OK/CANCEL; OK's jump is fixed up to cur + 1
    CHECK_EQ(rig.g.cur, 1);
    CHECK(SameSeq(rig.log.Filter({"BTN", "UI dbglabel", "W "}), {
        "BTN 0 OK", "UI dbglabel 0 2    ", "BTN 1 CANCEL", "UI dbglabel 1 0    ", "W 01:02 = 9"}));
    size_t mark = rig.log.ev.size();
    run.OnStepButton(1);
    CHECK(SameSeq(Traffic(rig.log, mark), {"BOX 0  Debug Mode : Prodedure END ! ", "UI close"}));
}

TEST(runner_ire_sg_dcnv_product) {
    Rig rig;
    rig.host.sgType = 8;
    PrcBuilder pb;
    int ire = pb.Add(JOB_IRE_SET);
    pb.U16(ire, 0x1A, 30); pb.U16(ire, 0x1C, 120);
    int sg = pb.Add(JOB_SG_SET);
    pb.U16(sg, 0x1A, 0x0601); pb.U16(sg, 0x1C, 0x0602); pb.U16(sg, 0x1E, 0xFFFF); pb.U16(sg, 0x20, 0x0603);
    int dc = pb.Add(JOB_DCNV_COND);
    pb.U8(dc, 0x1A, 5); pb.U8(dc, 0x1B, 3); pb.U8(dc, 0x1C, 7); pb.U8(dc, 0x1D, 8); pb.U16(dc, 0x36, 0x0700);
    int rst = pb.Add(JOB_DCNV_RST);
    pb.U16(rst, 0x1A, 0x0710); pb.U16(rst, 0x30, 64); pb.U8(rst, 0x46, 2);
    int pi = pb.Add(STEP_PRODUCT_INFO);
    pb.Screen(pi, {}, {1}, {});
    pb.U16(pi, 0x34, 0x0801); pb.U16(pi, 0x36, 0x0802);
    pb.U16(pi, 0x38, 0x0803); pb.U16(pi, 0x3A, 0x0804); pb.U16(pi, 0x3C, 0x0805); pb.U16(pi, 0x3E, 0x0806);
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK(SameSeq(Traffic(rig.log), {
        "LOG  === JOB_IRE_SET done ===", "LOG Set IRE =  30", "LOG Set BOX = 120",
        "BOX 0  IRE data is NG  -> can't set .\n Set DasEdit data [IRE]",
        "HOST ire 30 120", "SG pattern 13", "HOST sgsend", "DLG manualsg 1  30[IRE],120[%]",
        "LOG  === JOB_SG_SET done ===", "W 06:01 = 1",
        "LOG  === JOB_DCNV_COND done ===", "DCNV show 5 3 1792", "DCNV point 0 0",
        "LOG  === JOB_DCNV_RST done ===",
        "W 07:10 = 64", "LOG INIT REG = 07:10      :Value = 64     ",
        "W 07:11 = 64", "LOG INIT REG = 07:11      :Value = 64     ",
        "BTN 0 OK",
    }));
    CHECK_EQ(rig.g.rowJumps[0], 7);
    CHECK_EQ(run.ProductMode(), 1);
    rig.ui.productText[0] = "2002";
    rig.ui.productText[1] = "60";
    rig.ui.productText[2] = "16909060";   // 0x01020304
    size_t mark = rig.log.ev.size();
    run.OnStepButton(1);
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "HOST clearcache", "W 08:01 = 12",
        "BOX 0 Product Week Err!",
        "HOST clearcache", "W 08:02 = 0",
        "HOST clearcache", "W 08:03 = 4",
        "HOST clearcache", "W 08:04 = 3",
        "HOST clearcache", "W 08:05 = 2",
        "HOST clearcache", "W 08:06 = 1",
        "UI close",
    }));
    CHECK_EQ(run.ProductMode(), 0);
}

TEST(runner_sg_validation_and_settle) {
    Rig rig;
    rig.chs.sgSettleCount = 3;
    PrcBuilder pb;
    int a = pb.Add(STEP_MESSAGE);
    pb.Screen(a, {}, {1}, {});
    pb.U8(a, REC_SIGNAL, 50);            // 20 presets: 21..100 invalid
    int b = pb.Add(STEP_MESSAGE);
    pb.Screen(b, {}, {1}, {});
    pb.U8(b, REC_SIGNAL, 5); pb.U8(b, REC_PATTERN, 14); pb.U8(b, REC_RGB, 12); pb.U8(b, REC_WAIT, 13);
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK(SameSeq(Traffic(rig.log), {
        "BOX 0 SIGNAL No.[ 50] is not allowed ! \n Check the data. ",
        "BOX 0  SG set is NG -> can't set .\n Check DasEdit data ",
        "BTN 0 OK"}));
    size_t mark = rig.log.ev.size();
    run.OnStepButton(1);
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "SG signal 5", "HOST ire 100 50", "SG pattern 13", "SG color 12", "HOST sgcopy", "HOST sgsend",
        "SLEEP 100", "SLEEP 100", "SLEEP 100", "SLEEP 250", "BTN 0 OK"}));
    CHECK_EQ(rig.g.sgColor, 2);
    CHECK_EQ(rig.g.sgColorFlag, 1);
}

TEST(runner_adjust_result_readback) {
    Rig rig;
    PrcBuilder pb;
    int s = pb.Add(STEP_ADJUST_RESULT);
    pb.Screen(s, {}, {1, 2}, {});
    pb.FillU16(s, 0x34, 8, 0xFFFF);
    pb.U16(s, 0x34, 0x0901);
    pb.U16(s, 0x46, 0x0911); pb.U16(s, 0x48, 0x0912);
    pb.U16(s, 0x4A, 0x0920); pb.U16(s, 0x4C, 1);
    rig.regs.values[0x0901] = 10;
    rig.regs.values[0x0911] = 7;
    rig.regs.values[0x0912] = -2;
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK(SameSeq(Traffic(rig.log), {
        "BTN 0 OK", "BTN 1 CANCEL",
        "R 09:01 -> 10", "SLIDER 0 [09:01 ] 0..255 pos 10 [10   ]",
        "RBVAL 2 ",
        "RBNAME 0 09:11 ", "W 09:20 = 1", "R 09:11 -> 7", "RBVAL 0 7    ",
        "RBNAME 1 09:12 ", "W 09:20 = 1", "R 09:12 -> -2", "RBVAL 1 -2   ",
        "RBVAL 2 2    ",                         // (7 + -2) / 2, C division
        "RBNAME 2 Result",
    }));
    // slider change: write, then per read-back: Sleep(300), trigger, Sleep(300), read
    rig.g.sel = 0;
    size_t mark = rig.log.ev.size();
    run.PreTranslateMessage(true, 0x21);   // PgUp +20
    CHECK(SameSeq(Traffic(rig.log, mark), {
        "W 09:01 = 30",
        "SLEEP 300", "W 09:20 = 1", "SLEEP 300", "R 09:11 -> 7", "RBVAL 0 7    ",
        "SLEEP 300", "W 09:20 = 1", "SLEEP 300", "R 09:12 -> -2", "RBVAL 1 -2   ",
        "RBVAL 2 2    ",
    }));
}

TEST(runner_set_internal_color_quirk) {
    Rig rig;
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    short flags[3] = {1, 0, 1}, regs[3] = {0x0A01, 0x0A02, 0x0A03};
    run.SetSgToggleState(flags, regs);
    run.SetInternalColor(0);
    // ORIGINAL BUG: toggles B and C from (1,0,1)
    CHECK(SameSeq(rig.log.Filter({"W "}), {"W 0A:02 = 1", "W 0A:03 = 1"}));
    size_t mark = rig.log.ev.size();
    run.SetInternalColor(3);   // state now recorded as (1,0,0): toggles B and C
    CHECK(SameSeq(rig.log.Filter({"W "}, mark), {"W 0A:02 = 1", "W 0A:03 = 1"}));
}

TEST(runner_polarity_jobs) {
    Rig rig;
    PrcStdModeEntry e0, e1;
    e0.enabled = false;
    e1.enabled = true; e1.block = 0x0B; e1.indices = {0x01, 0x02}; e1.resetReg = 0x0B10;
    rig.chs.stdModes = {e0, e1};
    rig.chs.umtNo = 1;
    rig.regs.values[0x1008] = 2;       // two modes
    rig.regs.values[0x0B02] = 1;
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.JobPolaritySweep();
    CHECK(SameSeq(rig.log.Filter({"R ", "W ", "HOST", "SLEEP"}), {
        "HOST clearcache", "HOST seqA", "R 10:08 -> 2",
        "HOST groupmode 0",
        "HOST clearcache", "R 0B:01 -> 0", "HOST clearcache", "R 0B:02 -> 1", "W 0B:02 = 0",
        "HOST groupmode 1",
        "HOST clearcache", "R 0B:01 -> 0", "HOST clearcache", "R 0B:02 -> 0", "W 0B:02 = 1",
        "W 0B:10 = 0", "SLEEP 2000", "W 00:01 = 1", "HOST clearcache", "HOST seqB"}));
    size_t mark = rig.log.ev.size();
    run.JobPolarityShow();
    CHECK(SameSeq(rig.log.Filter({"LOG"}, mark), {"LOG Mode1 Polality(H) : 1    "}));
    rig.regs.failRead.insert(0x0B01);
    mark = rig.log.ev.size();
    run.JobPolarityShow();
    CHECK(SameSeq(rig.log.Filter({"BOX", "HOST seq"}, mark), {"HOST seqA", "BOX 0 Check RS232C line"}));
}

TEST(runner_dcnv_adjust_and_goto) {
    Rig rig;
    PrcBuilder pb;
    int cond = pb.Add(JOB_DCNV_COND);
    pb.U8(cond, 0x1A, 2); pb.U8(cond, 0x1B, 2); pb.U8(cond, 0x1C, 6); pb.U8(cond, 0x1D, 6);
    int tab = pb.Add(STEP_DCNV_TABLE);
    pb.U16(tab, 0x1A, 1);
    for (int i = 0; i < 48; ++i) pb.U16(tab, 0x1C + 2 * i, 0x0C00 + i);
    int a1 = pb.Add(STEP_DCNV_ADJUST);   // point (1,1), reg 0C00
    pb.U8(a1, 0x1A, 1); pb.U8(a1, 0x1B, 1);
    pb.FillU16(a1, 0x1C, 8, 0xFFFF);
    pb.U16(a1, 0x1C, 0x0C00);
    pb.U8(a1, 0x2C, 1); pb.U8(a1, 0x2D, 2); pb.U8(a1, 0x2E, 17); pb.U8(a1, 0x2F, 6); pb.U8(a1, 0x30, 14);
    pb.FillU16(a1, 0x36, 5, 0xFFFF);
    int other = pb.Add(STEP_MESSAGE);
    pb.Screen(other, {}, {1}, {});
    int a2 = pb.Add(STEP_DCNV_ADJUST);   // reg 0C03 -> point 4
    pb.U8(a2, 0x1A, 2); pb.U8(a2, 0x1B, 2);
    pb.FillU16(a2, 0x1C, 8, 0xFFFF);
    pb.U16(a2, 0x1C, 0x0C03);
    pb.U8(a2, 0x2C, 1);
    pb.FillU16(a2, 0x36, 5, 0xFFFF);
    CProcedureRunner run(rig.regs, rig.pg, rig.host, rig.ui, rig.msgs, rig.g, rig.chs);
    run.OnInitDialogFromBytes(pb.Build(), "X:test.prc");
    CHECK_EQ(rig.g.cur, a1);
    CHECK_EQ(rig.g.dcnvTable[3][0], 0x0C03);
    CHECK_EQ(rig.g.buttonsShown, 4);           // F5 (TILT) dropped: btnIds[4] = 0
    CHECK_EQ(rig.g.jumps[2], a1);              // PREVIOUS at x == 1 stays on this step
    CHECK_EQ(rig.g.jumps[3], 6);               // BYPASS -> row 1 jump
    CHECK(SameSeq(rig.log.Filter({"BTN"}), {"BTN 0 OK", "BTN 1 CANCEL", "BTN 2 PREVIOUS", "BTN 3 BYPASS"}));
    run.OnGotoStep(2, 2, 2);                   // point 4 -> register 0C03 -> step a2
    CHECK_EQ(rig.g.cur, a2);
}
