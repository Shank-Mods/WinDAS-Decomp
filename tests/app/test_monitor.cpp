// Monitor-level operations against the fake monitor: exact packet sequences.
//
// Expected packets are written by hand from the command tables (tools/ecs_cmds.py) and the register
// records (tools/ecs_cmds.py --regs): CR1.ec2 (ECS2, 8-bit sum) and G1.bus (ECS, nibbles, 0xFF end).
// Set APP_DUMP=1 to print what was sent.
#include "app_test_support.h"
#include "app/monitor_ops.h"
#include <cstdlib>
#include <cstring>
#include <map>

using namespace windas;
using app_test::DocFixture;

namespace {

void Dump(const char* tag, const DocFixture& f) {
    if (!std::getenv("APP_DUMP")) return;
    std::printf("--- %s\n", tag);
    for (std::size_t i = 0; i < f.mon->packets.size(); ++i)
        std::printf("    \"%s\",  // cmd %d\n", app_test::Hex(f.mon->packets[i]).c_str(), f.mon->packetCmds[i]);
    for (const auto& m : f.host.messages) std::printf("    box: %s\n", m.c_str());
}

struct LogView : IDownloadTimingView {
    std::vector<int> progress;
    std::vector<std::string> log;
    std::map<int, bool> shown;
    std::vector<std::pair<int, bool>> showCalls;
    void SetProgress(int p) override { progress.push_back(p); }
    void ShowControl(int id, bool s) override { shown[id] = s; showCalls.push_back({id, s}); }
    void AddLog(const std::string& l) override { log.push_back(l); }
};

} // namespace

// ---------------------------------------------------------------- enter / exit service

TEST(enter_service_cr1_packets) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    g_app.bEcsLinkFailed = 1;
    MonitorEnterService();
    Dump("CR1 enter", f);
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        // enter list: 0x0103 = 0 -> cmd 1 "Mode Cg(FACT)" A=01 (template data literal 02)
        "F1 08 01 F0 01 01 02 EE",
        // MonitorKeyOnOffB: item 0x66 = 0x0202 "Key on/off" (no '!') -> 0. Masked field (mask 1,
        // shift 1): forced read cmd 29 A=9F, then write cmd 28 with bit 1 cleared.
        "F0 07 01 01 9F 01 99",
        "F1 07 01 01 9F 00 99",
    }));
    CHECK(f.host.messages.empty());
    CHECK_EQ(g_app.bEcsLinkFailed, 0);
    CHECK(f.host.sleeps.empty());
}

TEST(exit_service_cr1_packets) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    MonitorExitService();
    Dump("CR1 exit", f);
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        // MonitorKeyOnOffA: "Key on/off" -> 1 (bit 1 set = 02)
        "F0 07 01 01 9F 01 99",
        "F1 07 01 01 9F 02 9B",
        // MonitorUmtOnOffA: item 0x68 (A=9D, bit 0) -> 1
        "F0 07 01 01 9D 01 97",
        "F1 07 01 01 9D 01 98",
        // CR1's exit list is empty
    }));
    CHECK(f.host.messages.empty());
}

TEST(enter_service_g1_packets) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    MonitorEnterService();
    Dump("G1 enter", f);
    // G1 enter list: 0b00 = -923, 0b01 = 0, 0b04 = 1, 0c02 = 1. -923: count 2, continue at entry 3,
    // so entries 1 and 2 run only if Enter Factory gets a malformed reply.
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        "81 01 10 7E 00 10 7E 7E 01 FF",      // 0b00 cmd 1 "Enter Fact" (reply 90 50 FF)
        "09 10 FB FF",                        // 0c02 "!Key on/off" = 1: read cmd 3 A=FB ...
        "01 10 FB 00 00 00 08 FF",            // ... write cmd 2, bit 3 set, 16-bit as 4 nibbles
        "09 10 FB FF",                        // MonitorKeyOnOffB: '!' register -> 1
        "01 10 FB 00 00 00 08 FF",
    }));
    CHECK(f.host.messages.empty());
    CHECK(f.host.sleeps.empty());
}

TEST(enter_service_g1_malformed_reply_runs_recovery_entries) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    // Two malformed replies: the ECS layer's own retry fails too, WriteReg returns 0x20000002.
    f.mon->scripted.push_back({0x90, 0x51, 0xFF});
    f.mon->scripted.push_back({0x90, 0x51, 0xFF});
    MonitorEnterService();
    Dump("G1 enter recovery", f);
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        "81 01 10 7E 00 10 7E 7E 01 FF",
        "81 01 10 7E 00 10 7E 7E 01 FF",      // ECS-layer retry
        "01 7E 01 01 FF",                     // entry 1: 0b01 "Exit Factory"
        // entry 2: 0b04 "Timer" = 1 -> Sleep(100), not written
        "81 01 10 7E 00 10 7E 7E 01 FF",      // retry of entry 0
        "09 10 FB FF",
        "01 10 FB 00 00 00 08 FF",
        "09 10 FB FF",
        "01 10 FB 00 00 00 08 FF",
    }));
    CHECK_EQ((int)f.host.sleeps.size(), 1);
    if (!f.host.sleeps.empty()) CHECK_EQ((int)f.host.sleeps[0], 100);
    CHECK(f.host.messages.empty());
    CHECK_EQ(g_app.bEcsLinkFailed, 0);
}

TEST(enter_service_g1_retry_fails_shows_ng_box) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    for (int i = 0; i < 2; ++i) f.mon->scripted.push_back({0x90, 0x51, 0xFF});
    f.mon->scripted.push_back({0x50, 0xFF});   // Exit Factory ok
    for (int i = 0; i < 2; ++i) f.mon->scripted.push_back({0x90, 0x51, 0xFF});
    MonitorEnterService();
    CHECK_EQ((int)f.host.messages.size(), 1);
    if (!f.host.messages.empty()) CHECK(f.host.messages[0] == " ECS syntax Error   NG! NG! NG! ");
    CHECK_EQ(g_app.bEcsLinkFailed, 0);   // syntax errors do not set the link flag
}

TEST(enter_service_no_reply_sets_link_failed) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    for (int i = 0; i < 4; ++i) f.mon->scripted.push_back({});   // silence
    MonitorEnterService();
    Dump("CR1 enter silent", f);
    CHECK_EQ(g_app.bEcsLinkFailed, 1);
    CHECK_EQ((int)f.host.messages.size(), 1);
    if (!f.host.messages.empty())
        CHECK(f.host.messages[0] == " Can't connect the Monitor ! \n Check Bus line and condition! ");
    // stops before MonitorKeyOnOffB
    for (const auto& p : f.Sent()) CHECK(p == "F1 08 01 F0 01 01 02 EE");
}

TEST(exit_service_g1_packets) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    MonitorExitService();
    Dump("G1 exit", f);
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        "09 10 FB FF",                        // MonitorKeyOnOffA: '!' register -> 0
        "01 10 FB 00 00 00 00 FF",
        "09 10 F7 FF",                        // MonitorUmtOnOffA: item 0x68 -> 1
        "01 10 F7 00 00 00 01 FF",
        "09 10 FB FF",                        // exit list: 0c02 = 0
        "01 10 FB 00 00 00 00 FF",
        "01 70 02 74 FF",                     // 0b02 = 0 (cmd 31)
        "01 7E 01 01 FF",                     // 0b01 = 0 "Exit Factory"
        // 0b04 "Timer" = 2 -> Sleep(100) x 2 (and a group-0 no-op write)
    }));
    CHECK_EQ((int)f.host.TotalSleepMs(), 200);
    CHECK(f.host.messages.empty());
}

TEST(std_sequences_g1) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    RunStdSequenceA();
    RunStdSequenceB();
    Dump("G1 std", f);
    // seq A: 0c01 = 0, 0b04 (Timer) = 20; seq B: 0c00 = 0, Timer 20
    CHECK_EQ((int)f.host.TotalSleepMs(), 4000);
    // 0c01 / 0c00 are "Power cont" (cmd 24, A = 03 / 02) registers in G1.bus
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{"01 00 03 FF", "01 00 02 FF"}));
    CHECK(f.host.messages.empty());
}

TEST(power_and_key_g1) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    const std::string name = AppRegName(static_cast<WORD>(g_app.Item(CHS_ITEM_POWER)));
    CHECK_EQ(MonitorPowerOn(), 1);
    CHECK_EQ(MonitorPowerOff(), 1);
    CHECK(f.host.messages.empty());
    CHECK(!f.mon->packets.empty());
}

// ---------------------------------------------------------------- preset timings

TEST(download_preset_timings_cr1_3549) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    g_app.bDebug = 0;
    LogView v;
    CHECK_EQ(DownloadPresetTimings(v), 1);
    Dump("CR1 download", f);
    // 3549 has 3 PRE timings: 31.4 kHz / 59.94 Hz (+,+ sync flags 1/1), 106.2 / 85.00, 128.4 / 84.97.
    // Preset registers 0x0900..0x0904 are all in the 4-byte "Fre" block (cmds 14 read / 12 write, arg B =
    // preset): the five deferred writes of a preset are merged into one block write, sent by the next
    // access to another block. Field packing comes from the REG masks/shifts.
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{
        "F1 07 01 F1 05 01 F0",               // Erase_UMT 0x0304 (cmd 4 A=05)
        "F0 07 15 61 00 01 6E",               // preset 0: block read B=0
        "F1 0A 15 61 00 09 3A 57 6A 75",      // flushed by the next read: 0x093A, 0x576A
        "F0 07 15 61 01 01 6F",               // preset 1
        "F1 0A 15 61 01 04 26 21 34 F1",
        "F0 07 15 61 02 01 70",               // preset 2
        "F1 0A 15 61 02 05 04 21 31 CE",      // flushed by the N_FACT_PRE write
        "F1 07 01 01 A1 03 9E",               // N_FACT_PRE 0x0DA1 = 3
        "F1 07 01 F1 09 01 F4",               // Restore 0x0303 (ECS2 only)
        "F1 07 01 04 08 03 08",               // NEXT_U_MODE 0x1008 = 3
        "F1 07 01 F1 08 01 F3",               // Service Save 0x0300
    }));
    const std::vector<std::string> wantLog = {
        "E_umt?:Erase_UMT      ",
        "Mode = 0    ",
        "UMT_SYNC       :0     :   0H",
        "UMT_H Pola     :1     :   1H",
        "UMT_V Pola     :1     :   1H",
        "UMT_H Fre      :314   : 13aH",
        "UMT_V Fre      :5994  :176aH",
        "Mode = 1    ",
        "UMT_SYNC       :0     :   0H",
        "UMT_H Pola     :0     :   0H",
        "UMT_V Pola     :0     :   0H",
        "UMT_H Fre      :1062  : 426H",
        "UMT_V Fre      :8500  :2134H",
        "Mode = 2    ",
        "UMT_SYNC       :0     :   0H",
        "UMT_H Pola     :0     :   0H",
        "UMT_V Pola     :0     :   0H",
        "UMT_H Fre      :1284  : 504H",
        "UMT_V Fre      :8497  :2131H",
        "",
        "N_Fact?:N_FACT_PRE     :3    ",
        "Restore?:Service Save   ",
        "N_User ?:NEXT_U_MODE    :0    ",
        "S_save ?:Service Save   ",
    };
    CHECK_EQ(v.log.size(), wantLog.size());
    for (std::size_t i = 0; i < v.log.size() && i < wantLog.size(); ++i) CHECK(v.log[i] == wantLog[i]);
    CHECK((v.progress == std::vector<int>{0, 5, 10, 15, 90, 100}));
    CHECK(v.shown[IDC_DLT_PROGRESS] == false);
    CHECK(v.shown[IDC_DLT_LIST] == false);
    CHECK(v.shown[IDC_DLT_GO] == false);
    CHECK(v.shown[IDC_DLT_DISPLAY] == false);
    CHECK((f.host.sleeps == std::vector<unsigned>{200, 500}));
    CHECK(f.host.messages.empty());
}

TEST(upload_preset_timings_cr1) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    // NEXT_U_MODE read (cmd 35, 1 data byte) answers 2, then every Fre block read answers 0x093A 0x576A.
    // Every register read is forced (flags 1), so the block is read once per register: 5 per mode.
    f.mon->scripted.push_back({0x50, 0x04, 0x02, 0x56});
    for (int i = 0; i < 10; ++i) f.mon->scripted.push_back({0x50, 0x07, 0x09, 0x3A, 0x57, 0x6A, 0x5B});
    CHECK_EQ(UploadPresetTimings(), 2);
    Dump("CR1 upload", f);
    CHECK_EQ(g_app.nUserModes, 2);
    CHECK_EQ((int)f.mon->packets.size(), 11);
    if (f.mon->packets.size() == 11) {
        CHECK(app_test::Hex(f.mon->packets[0]) == "F0 07 01 04 08 01 05");   // NEXT_U_MODE 0x1008 read
        CHECK(app_test::Hex(f.mon->packets[1]) == "F0 07 15 61 00 01 6E");
        CHECK(app_test::Hex(f.mon->packets[10]) == "F0 07 15 61 01 01 6F");
    }
    CHECK(f.host.messages.empty());
    CHECK_EQ(g_app.presetValues[3][0], 314);
    CHECK_EQ(g_app.presetValues[4][0], 5994);
    CHECK_EQ(g_app.presetValues[1][0], 1);
    CHECK(PresetCellText(0, 0) == "EXT");
    CHECK(PresetCellText(0, 2) == "COMP");
    CHECK(PresetCellText(0, 3) == "SonG");
    CHECK(PresetCellText(0, 1) == "    1");
    CHECK(PresetCellText(1, 0) == "  +");
    CHECK(PresetCellText(2, 1) == "  -");
    CHECK(PresetCellText(3, 314) == "  314");
}

TEST(select_timing_fills_current_record) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    CMdlData& mdl = *f.doc->Mdl();
    CHECK_EQ(ModelSelectTiming(mdl, 1), 1);
    SgModelTiming t;
    std::memcpy(&t, mdl.GetData()->curTiming, sizeof t);
    CHECK_EQ(t.modeNo, 1);
    const MdlTiming& p = mdl.GetData()->pre[0];
    CHECK(std::strncmp(t.signalName, p.name, 15) == 0);
    char res[32];
    std::snprintf(res, sizeof res, "%4d x %-4d", (int)p.h[5], (int)p.v[5]);
    CHECK(std::strcmp(t.resolution, res) == 0);
    CHECK(t.f[1] == static_cast<float>(p.fhKHz * 1000.0));
    CHECK(t.v[7] == 1 && t.v[6] == 0 && t.v[8] == 0);   // syncType 0 = separate
    // 201 = default PRE timing
    CHECK_EQ(ModelSelectTiming(mdl, 0xc9), 1);
    std::memcpy(&t, mdl.GetData()->curTiming, sizeof t);
    CHECK_EQ(t.modeNo, mdl.GetData()->defaultPre);
}

// fp_audit: 0x420190 keeps us-per-pixel as a double ([ebp-0x58]) and multiplies each H count by it
// before rounding to float. Check every PRE timing of a real model, and that the old float-only formula
// (round us-per-pixel to float, multiply in float) really gives a different float for some of them.
TEST(select_timing_h_times_use_double_us_per_pixel) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    CMdlData& mdl = *f.doc->Mdl();
    const MdlBlock* b = mdl.GetData();
    int oldDiffers = 0, checked = 0;
    for (int i = 0; i < b->nPre && i < 30; ++i) {
        const MdlTiming& p = b->pre[i];
        if (p.h[0] == 0 || p.fhKHz == 0.0f) continue;
        CHECK_EQ(ModelSelectTiming(mdl, (short)(i + 1)), 1);
        SgModelTiming t;
        std::memcpy(&t, b->curTiming, sizeof t);
        volatile double u = (1000.0 / p.fhKHz) / (double)p.h[0];
        volatile float uf = (float)u;
        for (int k = 0; k < 6; ++k) {
            float expect = (float)((double)p.h[k] * u);
            CHECK(t.f[2 + k] == expect);
            volatile float old = (float)p.h[k] * uf;
            if (old != expect) ++oldDiffers;
            ++checked;
        }
    }
    CHECK(checked > 0);
    CHECK(oldDiffers > 0);
}

TEST(eti_read_ecs2_combines_words) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    const short up = g_app.Item(CHS_ITEM_ETI_UPPER), lo = g_app.Item(CHS_ITEM_ETI_LOWER);
    CHECK(up != 0 && lo != 0);
    int v = ReadEtiRaw();
    CHECK_EQ(v, 0);   // zero replies
    CHECK_EQ((int)f.mon->packets.size(), 2);
}


// ---------------------------------------------------------------- 0xCDCD thunk-table write

// What dlgpreset's CContSgPatternDlg::OnPatnN (0x40978b..) sends for a G1 table entry: WriteReg(g_pEcs,
// chs+0x81c[i], 1, 1) with the 0xCDCD junk handle. (The app area's copy of the dialog class was removed;
// the dialog tests are in tests/dlgpreset.) Not reachable from the UI (buttons hidden). Handle 0xCDCD ->
// block 0xCD, index 0xCD; the block start for 0xCD is 0 (zeroed here; uninitialised heap in the original,
// UNSURE), so REG[205] = G1 "LCC_RB" (handle 0x02C6, cmd 2 "REG write(16)" A=C6) gets 1.
TEST(cont_sg_pattern_g1_cdcd_call_writes_reg_205) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("9186.mdl", 1);
    for (int i = 0; i < 30; ++i) CHECK_EQ((unsigned short)g_app.chsThunkRegs[i], 0xCDCD);
    CHECK_EQ(g_app.pEcs->WriteReg(static_cast<WORD>(g_app.chsThunkRegs[0]), 1, 1), 1);
    CHECK_PACKETS(f.Sent(), (std::vector<std::string>{"01 10 C6 00 00 00 01 FF"}));
}

// CR1's thunk table is all 0: handle 0 is REG[0] of block 0, a group-0 entry. WriteReg returns 1 and
// sends nothing.
TEST(cont_sg_pattern_cr1_zero_table_noop) {
    if (!app_test::HaveOriginal()) return;
    DocFixture f("3549.mdl", 2);
    for (int i = 0; i < 30; ++i) CHECK_EQ(g_app.chsThunkRegs[i], 0);
    CHECK_EQ(g_app.pEcs->WriteReg(static_cast<WORD>(g_app.chsThunkRegs[4]), 1, 1), 1);
    CHECK(f.mon->packets.empty());
}
