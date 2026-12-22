// Tests for the SG (pattern generator) layer. No hardware: everything goes to RecordingSgDriver.
#include "minitest.h"
#include "sg/sg_ctrl.h"
#include "sg/sg_driver.h"
#include "sg/sg_pattern_generator.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace windas;

namespace {
bool Has(const std::vector<std::string>& v, const std::string& s) {
    for (auto& x : v) if (x == s) return true;
    return false;
}
int IndexOf(const std::vector<std::string>& v, const std::string& prefix, int from = 0) {
    for (int i = from; i < (int)v.size(); ++i) if (v[i].compare(0, prefix.size(), prefix) == 0) return i;
    return -1;
}
// Little-endian dword i of a "[AA BB ...]" dump
long DumpDword(const std::string& call, int i) {
    size_t p = call.find('[');
    if (p == std::string::npos) return -1;
    std::istringstream in(call.substr(p + 1));
    std::vector<int> b;
    std::string tok;
    while (in >> tok && tok != "]") { if (tok.back() == ']') tok.pop_back(); if (!tok.empty()) b.push_back(std::stoi(tok, nullptr, 16)); }
    if ((int)b.size() < i * 4 + 4) return -1;
    return b[i * 4] | (b[i * 4 + 1] << 8) | (b[i * 4 + 2] << 16) | ((long)b[i * 4 + 3] << 24);
}
std::string ReadText(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    std::stringstream ss; ss << f.rdbuf();
    std::string s = ss.str(), out;
    for (char c : s) if (c != '\r') out += c;   // text-mode files on Windows have CRLF
    return out;
}

struct FailingDriver : RecordingSgDriver {
    bool failExe = false, failOpen = false;
    int VG_ExeBufRAM() override { RecordingSgDriver::VG_ExeBufRAM(); return failExe ? 0x3c : 0; }
    int VG_Open() override { RecordingSgDriver::VG_Open(); return failOpen ? 0xff : 0; }
};
} // namespace

TEST(sg_astro_open_sequence) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(2); c.SetSgPort(3);
    CHECK_EQ(c.SgOpen(), 1);
    CHECK_EQ(drv.calls.size(), (size_t)5);
    CHECK(drv.calls[0] == "VG_SelectTransWay(0)");
    CHECK(drv.calls[1] == "VG_SelectSeriConfig(9600, 7, 0, 0, 3)");
    CHECK(drv.calls[2] == "VG_SelectDevice(1, 3)");
    CHECK(drv.calls[3] == "VG_Open()");
    CHECK(drv.calls[4] == "VG_Close()");
    CHECK(host.messages.empty());
}

TEST(sg_astro_open_without_port_warns) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0); c.SetSgPort(0);
    c.SgOpen();
    CHECK(drv.calls.empty());
    CHECK_EQ(host.messages.size(), (size_t)1);
    CHECK(host.messages[0] == " Astro SG is not used. Please check configuration ! ");
}

TEST(sg_astro_init_sends_vga_timing_and_crosshatch) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0); c.SetSgPort(1);
    c.SgInit();
    const auto& k = drv.calls;
    // timing upload
    int p = IndexOf(k, "VG2_SetProgram(0, [");
    CHECK(p == 1);
    CHECK(k[0] == "VG_Open()");
    CHECK_EQ(DumpDword(k[p], 0), 0);
    CHECK_EQ(DumpDword(k[p], 1), 2517);   // 25.175 MHz * 100, truncated
    CHECK_EQ(DumpDword(k[p], 2), 3177);   // 31.778 us * 100
    CHECK_EQ(DumpDword(k[p], 3), 2542);   // 25.422 us
    CHECK_EQ(DumpDword(k[p], 4), 381);    // 3.813 us
    CHECK_EQ(DumpDword(k[p], 5), 190);    // 1.907 us
    CHECK_EQ(DumpDword(k[p], 8), 0);      // not interlaced
    CHECK_EQ(DumpDword(k[p], 11), 5250);  // 525 lines * 10
    CHECK_EQ(DumpDword(k[p], 12), 20);
    CHECK_EQ(DumpDword(k[p], 15), 330);
    CHECK_EQ(DumpDword(k[p], 16), 4800);
    CHECK_EQ(DumpDword(k[p], 20), 1);     // separate sync, positive H
    CHECK_EQ(DumpDword(k[p], 21), 1);
    CHECK_EQ(DumpDword(k[p], 22), 2);
    CHECK_EQ(DumpDword(k[p], 25), 1);
    CHECK_EQ(DumpDword(k[p], 30), 70);
    CHECK_EQ(DumpDword(k[p], 53), 500);
    CHECK_EQ(DumpDword(k[p], 100), 255);
    CHECK(k[2] == "VG_ExeBufRAM()");
    CHECK(k[3].compare(0, 19, "VG2_SetExeProgram([") == 0);
    CHECK(k[4].compare(0, 20, "VG_SetPtnSelect(0, [") == 0);
    CHECK_EQ(DumpDword(k[4], 13), 1);
    CHECK(k[5] == "VG_Close()");
    // pattern 0, colour 3 (RGB), not inverted
    CHECK(k[6] == "VG_Open()");
    CHECK(k[7] == "VG_SetPtnCrossHatch(0, [40 00 00 00 40 00 00 00])");
    CHECK(k[8] == "VG_ExeBufRAM()");
    CHECK(k[9] == "VG_SetPtnSignOn([5E 5F 60 51 55], 5)");
    CHECK(k[10] == "VG_Close()");
    CHECK_EQ(k.size(), (size_t)11);
    CHECK_EQ(host.totalSleepMs, 500u);
    CHECK(host.messages.empty());
}

TEST(sg_astro_exebufram_failure_skips_close) {
    SgState st; FailingDriver drv; RecordingSgHost host;
    drv.failExe = true;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0); c.SetSgPort(1);
    st.timingUnchanged = 1;          // pattern only
    st.pattern.pattern = 4;          // dot
    c.AstroSetPattern(st.timing);
    CHECK(drv.calls.size() == 3);
    CHECK(drv.calls[1] == "VG_SetPtnDot(0, [19 00 00 00 19 00 00 00])");
    CHECK(!Has(drv.calls, "VG_Close()"));
    CHECK(host.messages.size() == 1 && host.messages[0] == "ASTRO SG  ERROR");
}

TEST(sg_astro_open_failure_on_timing) {
    SgState st; FailingDriver drv; RecordingSgHost host;
    drv.failOpen = true;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0); c.SetSgPort(1);
    c.SgSetDefaultTiming();
    CHECK_EQ(c.AstroSetPattern(st.timing), 1);
    CHECK(host.messages.size() == 2);
    CHECK(host.messages[0] == "ASTRO SG COMMUNICATION ERROR");
    CHECK(host.messages[1] == "ASTRO SG TIMING SETUP ERROR");
}

TEST(sg_astro_ire_window_and_inverse) {
    RecordingSgDriver drv; RecordingSgHost host;
    SgPatternGenerator gen(drv, host);
    gen.Open(1, 2, 0);
    drv.calls.clear();
    gen.SetSignalPatternRgb(0xff, 14, 0xff);        // pattern 14 -> IRE window 50 % at 100 %
    // sqrt(50) * 100 = 707.1 -> 707 ; level 100 % -> 255
    CHECK(Has(drv.calls, "VG_SetPtnWindow(0, [00 00 00 00 C3 02 00 00 C3 02 00 00 FF 00 00 00 FF 00 00 00 FF 00 00 00 07 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00])"));
    CHECK(Has(drv.calls, "VG_SetPtnSignOn([5E 5F 60 5A], 4)"));
    CHECK(IndexOf(drv.calls, "VG2_SetProgram") < 0);   // timing unchanged: no upload
    drv.calls.clear();
    gen.SetColor(10);                                // inverted red
    CHECK(Has(drv.calls, "VG_SetPtnSignOn([5E 5A 62], 3)"));
    CHECK_EQ(gen.State().pattern.inverse, 1);
    CHECK_EQ(gen.State().pattern.color, 0);
}

TEST(sg_astro_user_char) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    st.pattern.color = 1;
    c.AstroPtnUserChar();
    CHECK(drv.calls.size() == 6);
    CHECK(drv.calls[1].compare(0, 28, "VG_SetUserCharacter(224, [00") == 0);
    CHECK(drv.calls[2] == "VG_SetPtnCharacter(0, [01 00 00 00 02 00 00 00 E0 00 00 00 12 00 00 00 12 00 00 00])");
    CHECK(drv.calls[4] == "VG_SetPtnSignOn([5F 50], 2)");
}

TEST(sg_qd232_open_and_init) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(7); c.SetSgPort(2);
    c.SgOpen();
    CHECK(drv.calls.size() == 1 && drv.calls[0] == "port_open(\"COM2\")");
    drv.calls.clear();
    c.SgInit();
    const auto& k = drv.calls;
    const char* expect[] = {
        "port_command(\"OUTG 0\")", "port_command(\"IMGL Linearty\")", "port_command(\"FMTN Mode2\")",
        "port_command(\"FMTB\")", "port_command(\"HRAT  31469\")",
        "port_command(\"HRES 640\")",   // 25.422 us * 25.175 MHz = 639.9989, rounded half up (0x43955f adds 0.5)
        "port_command(\"HTOT 800\")", "port_command(\"HSPD 16\")",
        "port_command(\"HSPW 96\")",    // 3.813 * 25.175 = 95.99, rounded half up
        "port_command(\"HSPP 1\")", "port_command(\"VRES 480\")", "port_command(\"VTOT 525\")",
        "port_command(\"VSPD 10\")", "port_command(\"VSPW 2\")", "port_command(\"VSPP 1\")",
        "port_command(\"SCAN 1\")", "port_command(\"AVST 2\")", "port_command(\"ASCT 2\")",
        "port_command(\"DSCT 2\")", "port_command(\"SSST 1\")", "port_command(\"XVSG 1,1,1\")",
        "port_command(\"FMTE\")", "port_command(\"FMTS\")", "port_command(\"FMTL Mode2\")",
        "port_command(\"AVSC 1.0 1.0 1.0\")", "port_command(\"IVER 0\")", "port_command(\"OUTG 1\")",
        "port_command(\"FMTG?\")", "port_command(\"ALLU \")"};
    CHECK_EQ(k.size(), sizeof expect / sizeof expect[0]);
    for (size_t i = 0; i < k.size() && i < sizeof expect / sizeof expect[0]; ++i) {
        if (k[i] != expect[i]) std::printf("  call %d: got %s want %s\n", (int)i, k[i].c_str(), expect[i]);
        CHECK(k[i] == expect[i]);
    }
    CHECK_EQ(host.totalSleepMs, 500u + 400u + 500u);
    // the polarity flip is applied to the shared timing block (ORIGINAL BUG, kept)
    CHECK_EQ(st.timing.hSyncNegative, 1);
}

TEST(sg_qd_status_error_message) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    drv.qdReply = "2091";            // 0x82b
    CSgCtrl c(st, drv, host);
    c.SetSgName(6); c.SetSgIsaNo(1);
    c.SgInit();
    CHECK(host.messages.size() == 1);
    CHECK(host.messages[0] == " Quntum SG can't set the timing ! \nHtot is not even.");
    drv.qdReply = "7";
    host.messages.clear();
    c.SgOutput();
    CHECK(host.messages.size() == 1 && host.messages[0] == " Quntum SG can't set the timing ! \nStatus =    7");
}

TEST(sg_qd_ire_box) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(10);
    c.SgSetDefaultTiming();
    st.timingUnchanged = 1; st.colorUnchanged = 1;
    st.pattern.pattern = 13; st.ireArea = 25; st.ireLevel = 50;
    c.SgOutput();
    // hres 640 * 0.5 = 320, vres 480 * 0.5 = 240, offset 0.25 (hres rounded half up by 0x43955f)
    CHECK(Has(drv.calls, "port_command(\"RECT White  320  240  160  120 GrayPat100\")"));
    CHECK(Has(drv.calls, "port_command(\"AVSC 0.500 0.500 0.500\")"));
    CHECK(Has(drv.calls, "port_command(\"IMGA FREE_IRE\")"));
    CHECK(!Has(drv.calls, "port_command(\"AVSC 1.0 1.0 1.0\")"));   // pattern 13 skips it
    CHECK(Has(drv.calls, "port_command(\"ALLU \")"));               // pattern 13 always ALLU
}

// fp_audit 0x4395a4: box size = (float)(sqrt(area) / 10.0) with the unrounded sqrt. For area 6 that
// float differs from (float)sqrt(6) / 10.0f.
TEST(sg_qd_ire_box_size_uses_unrounded_sqrt) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(10);
    c.SgSetDefaultTiming();
    st.timingUnchanged = 1; st.colorUnchanged = 1;
    st.pattern.pattern = 11;   // 0xb: forces ireArea 6, level 100
    c.SgOutput();
    volatile double s6 = std::sqrt(6.0);
    volatile float oldWay = (float)s6 / 10.0f;
    CHECK(st.qdBoxSize == (float)(s6 / 10.0));
    CHECK(st.qdBoxSize != oldWay);
    CHECK(st.qdBoxOffset == (float)((10.0 - s6) / 20.0));
    // 640 * 0.24494897 = 156.77, 480 * ... = 117.58; offset 0.37755 -> 241.6, 181.2
    CHECK(Has(drv.calls, "port_command(\"RECT White  156  117  241  181 GrayPat100\")"));
}

// fp_audit 0x44174a: the H frequency line of DAS_VTG.vtt is hFreq / 1000 in double (not a float
// division): 15000.5 Hz -> "15.001" (a float quotient prints "15.000").
TEST(sg_vtg_timing_file_hfreq_double_quotient) {
    namespace fs = std::filesystem;
    fs::path dir = fs::path("build") / "sg_test_vtg_hfreq";
    fs::create_directories(dir / "SG");
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    host.moduleDir = dir.string();
    CSgCtrl c(st, drv, host);
    c.SetSgName(4);
    c.SgOpen();
    c.SgSetDefaultTiming();
    st.timing.hFreqHz = 15000.5f;
    st.timingUnchanged = 0; st.pattern.color = 3;
    c.SgOutput();   // (SgInit would reload the default timing)
    std::string vtt = ReadText((dir / "SG" / "DAS_VTG.vtt").string());
    CHECK(vtt.find("DAS VTG File \n15.001\n") != std::string::npos);
    c.SgClose();
}

TEST(sg_qd_pci_reads_version) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    drv.qdReply = "3.10";
    CSgCtrl c(st, drv, host);
    c.SetSgName(10);
    c.SgOpen();
    CHECK(drv.calls.size() == 2 && drv.calls[1] == "port_command(\"VERF?\")");
    CHECK(st.qdVersion > 3.09 && st.qdVersion < 3.11);
    drv.calls.clear();
    st.pattern.pattern = 0;
    c.QdSelectImage();
    CHECK(drv.calls[0] == "port_command(\"IMGL hatch5x4\")");
    c.SgClose();
    CHECK(drv.calls.back() == "port_close()");
    CHECK_EQ(host.totalSleepMs, 1000u);
}

TEST(sg_vtg_files) {
    namespace fs = std::filesystem;
    fs::path dir = fs::path("build") / "sg_test_vtg";
    fs::create_directories(dir / "SG");
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    host.moduleDir = dir.string();
    CSgCtrl c(st, drv, host);
    c.SetSgName(4);
    c.SgOpen();
    CHECK(drv.calls[0] == "VTG_OpenCard(1)");
    CHECK_EQ(st.vtgCard, 1);
    drv.calls.clear();
    c.SgInit();   // writes DAS_VTG.vtt, loads tim/pic/col
    std::string base = host.moduleDir;
    CHECK(drv.calls.size() == 3);
    CHECK(drv.calls[0] == "VTGFile_tim(1, \"" + base + "\\SG\\DAS_VTG.vtt\")");
    CHECK(drv.calls[1] == "VTGFile_pic(1, \"" + base + "\\SG\\DAS_P1.vtp\")");
    CHECK(drv.calls[2] == "VTGFile_col(1, \"" + base + "\\SG\\DAS_RGB.vtc\")");
    std::string vtt = ReadText((dir / "SG" / "DAS_VTG.vtt").string());
    const char* expect =
        "VTG-Ver 5.0.4 HTIM VLIN HW=VTG-3A/300_10_2.0.7\nDAS VTG File \n31.469\n31.778\n25.422\n  640\n"
        "3.813\n1.907\n  525\n  480\n    2\n   33\n+\n+\nT\n-\n0.636\n   10\n25.175\nno\n0\n0\n0\n0\nH+V\nAct\n";
    if (vtt != expect) std::printf("  vtt was:\n%s\n", vtt.c_str());
    CHECK(vtt == expect);

    // IRE window: box picture + colour table are generated
    drv.calls.clear();
    st.pattern.pattern = 13; st.ireArea = 16; st.ireLevel = 40; st.pattern.color = 0;
    CHECK_EQ(c.VtgSetPattern(), 0);
    CHECK(drv.calls[1] == "VTGFile_pic(1, \"" + base + "\\SG\\DAS_BOX.vtp\")");
    CHECK(drv.calls[2] == "VTGFile_col(1, \"" + base + "\\SG\\DAS_IRE.vtc\")");
    std::string box = ReadText((dir / "SG" / "DAS_BOX.vtp").string());
    CHECK(box.find("VTG-Ver 5.2.0\nBOX\nABSOLUTE \n\nSET A 30 \nSET B 40 \nSET M 1 ; ACTIVE COLOR\n") == 0);
    CHECK(box.find("BOX J K  W H\n") != std::string::npos);
    std::string vtc = ReadText((dir / "SG" / "DAS_IRE.vtc").string());
    CHECK(vtc.find("VTG-Ver 5.2.0 HW=VTG-3A/135_08_3.1.5\n\n0 0 0 \n102   0   0\n  2   2   2\n") == 0);
    CHECK(vtc.size() > 10 && vtc.substr(vtc.size() - 22) == "255 255 255\n 700\n 300\n");
    c.SgClose();
    CHECK(drv.calls.back() == "VTG_CloseCard(1)");
}

TEST(sg_check_timing_odd_total_made_even) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0);
    c.SgSetDefaultTiming();
    st.timing.dotClockMHz = 25.2063f;   // 25.2063 / 31.469 kHz = 801 pixels: odd
    CHECK_EQ(c.SgCheckTiming(), 1);
    short n = (short)SgFtol((double)st.timing.dotClockMHz / (st.timing.hFreqHz / 1000.0) * 1000.0 + 0.5);
    CHECK_EQ(n, 800);
    CHECK(st.timing.hTotalUs > 25.0f && st.timing.hTotalUs < 32.0f);
}

TEST(sg_check_timing_limits) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.SetSgName(0);                     // VG-819: 300 MHz, 130 kHz
    c.SgSetDefaultTiming();
    st.timing.hFreqHz = 140000.0f;
    CHECK_EQ(c.SgCheckTiming(), 0);
    CHECK(host.messages.size() == 1 && host.messages[0] == "SG can't set this Timing. >> [HFre]");
    host.messages.clear();
    c.SgSetDefaultTiming();
    st.timing.dotClockMHz = 400.0f;     // halved once, silently (limitMsg off)
    CHECK_EQ(c.SgCheckTiming(), 1);
    CHECK(st.timing.dotClockMHz < 201.0f && host.messages.empty());
    // nothing at all for eVilla / MANUAL
    drv.calls.clear();
    c.SetSgName(9); c.SgOutput();
    c.SetSgName(8); c.SgOutput();
    CHECK(drv.calls.empty());
}

TEST(sg_load_timing_from_model) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    SgModelTiming m{};
    std::strcpy(m.signalName, "VESA_1024_75Hz");
    std::strcpy(m.resolution, "1024 x 768");
    m.modeNo = 7;
    for (int i = 0; i < 9; ++i) m.f[i] = (float)(i + 1);
    for (int i = 0; i < 12; ++i) m.v[i] = (short)(100 + i);
    c.SgLoadTimingFromModel(m);
    CHECK(std::strcmp(st.timing.signalName, "VESA_1024_75Hz") == 0);
    CHECK_EQ(st.timing.modeNo, 7);
    CHECK(st.timing.dotClockMHz == 1.0f && st.timing.vFreqHz == 9.0f);
    CHECK_EQ(st.timing.vTotal, 100);
    CHECK_EQ(st.timing.vActive, 105);
    CHECK_EQ(st.timing.vSyncNegative, 110);
    CHECK_EQ(st.timing.interlace, 111);
}

TEST(sg_logging_generator) {
    LoggingPatternGenerator g;
    IPatternGenerator& ig = g;
    ig.SetSignal(5); ig.SetPattern(13); ig.SetColor(3);
    CHECK(g.log.size() == 3 && g.log[0] == "SetSignal(5)" && g.log[1] == "SetPattern(13)" && g.log[2] == "SetColor(3)");
}

TEST(sg_generator_signal_uses_provider) {
    RecordingSgDriver drv; RecordingSgHost host;
    SgPatternGenerator gen(drv, host);
    gen.Open(0, 1, 0);
    int asked = -1;
    gen.SetTimingProvider([&](int sig, SgModelTiming& m) {
        asked = sig;
        std::memset(&m, 0, sizeof m);
        std::strcpy(m.signalName, "TEST");
        m.f[0] = 65.0f; m.f[1] = 48363.0f; m.f[2] = 20.677f; m.f[6] = 15.754f; m.f[4] = 2.092f; m.f[5] = 2.462f;
        m.v[0] = 806; m.v[5] = 768; m.v[3] = 6; m.v[4] = 29; m.v[9] = 1; m.v[10] = 1; m.v[7] = 1;
        return true;
    });
    drv.calls.clear();
    gen.SetSignal(12);
    CHECK_EQ(asked, 12);
    int p = IndexOf(drv.calls, "VG2_SetProgram(0, [");
    CHECK(p >= 0);
    if (p >= 0) {
        CHECK_EQ(DumpDword(drv.calls[p], 1), 6500);
        CHECK_EQ(DumpDword(drv.calls[p], 16), 7680);
        CHECK_EQ(DumpDword(drv.calls[p], 20), 0);   // separate sync, H negative -> 0
    }
    drv.calls.clear();
    gen.SetSignal(12);                              // unchanged: nothing sent
    CHECK(drv.calls.empty());
}

// Final sweep: CSgCtrl ctor 0x43eb40 / dtor 0x43eb57 / scalar deleting dtor 0x43f640. The original
// object is empty (vtable only) and works on the SG globals, so every CSgCtrl, stack, copy or heap,
// sees and changes the same state.
TEST(sg_ctrl_ctor_dtor_share_global_state) {
    SgState s;
    RecordingSgDriver drv;
    RecordingSgHost host;
    CSgCtrl* heap = new CSgCtrl(s, drv, host);
    heap->SetSgName(8);
    {
        CSgCtrl copy(*heap);
        CHECK_EQ(copy.GetSgType(), (short)8);
        copy.SetSgPort(3);
    }
    delete heap;
    CSgCtrl again(s, drv, host);
    CHECK_EQ(again.GetSgType(), (short)8);
    CHECK_EQ(s.sgPort, 3);
}
