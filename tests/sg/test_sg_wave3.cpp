// Wave 3 leftovers of the SG area: the unused QD image builders, AstroSg_SelectProgram and the name tables.
#include "minitest.h"
#include "sg/sg_ctrl.h"
#include "sg/sg_driver.h"
#include "sg/sg_names.h"
#include <string>

using namespace windas;

namespace {
std::string Q(const char* cmd) { return std::string("port_command(\"") + cmd + "\")"; }

struct FailAt : RecordingSgDriver {
    int failSelect = -1;      // VG_SetPtnSelect number that fails
    bool failExe = false;
    int VG_SetPtnSelect(int no, const void* d, std::size_t n) override {
        RecordingSgDriver::VG_SetPtnSelect(no, d, n);
        return no == failSelect ? 0x3c : 0;
    }
    int VG_ExeBufRAM() override { RecordingSgDriver::VG_ExeBufRAM(); return failExe ? 0x3c : 0; }
};
} // namespace

TEST(sg_wave3_qd_test_image_stub) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.QdSg_TestImageStub();
    CHECK_EQ(drv.calls.size(), (size_t)4);
    CHECK(drv.calls[0] == Q("IMGL FLAT"));
    CHECK(drv.calls[1] == Q("FMTL VGA_m3"));
    CHECK(drv.calls[2] == Q("IMGU"));
    CHECK(drv.calls[3] == Q("OUTG 1"));
}

TEST(sg_wave3_qd_test_image2_order) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.QdSg_TestImage2();
    CHECK_EQ(drv.calls.size(), (size_t)8);
    CHECK(drv.calls[0] == Q("IMGN xhatch"));
    CHECK(drv.calls[1] == Q("IMGB"));
    CHECK(drv.calls[2] == Q("FMTL vga_m3"));
    CHECK(drv.calls[4] == Q("HATO White 20 16"));
    CHECK(drv.calls[7] == Q("IMGA xhatch"));
}

TEST(sg_wave3_qd_linearity_images) {
    SgState st; RecordingSgHost host;
    {
        RecordingSgDriver drv; CSgCtrl c(st, drv, host);
        c.QdSg_Image4x3Linearity();
        CHECK_EQ(drv.calls.size(), (size_t)23);
        CHECK(drv.calls[2] == Q("IMGN 4x3hatch"));
        CHECK(drv.calls[4] == Q("RECT White 41 480 40 0 GrayPat0"));
        CHECK(drv.calls[19] == Q("OVAL White 480 480 80 0 GrayPat0"));
        CHECK(drv.calls[20] == Q("OVAL White 320 320 160 80 GrayPat0"));
        CHECK(drv.calls[22] == Q("IMGA 4x3hatch"));
    }
    {
        RecordingSgDriver drv; CSgCtrl c(st, drv, host);
        c.QdSg_Image5x4Linearity();
        CHECK_EQ(drv.calls.size(), (size_t)27);
        CHECK(drv.calls[13] == Q("RECT White 33 480 608 0 GrayPat0"));
        CHECK(drv.calls[14] == Q("RECT White 640 31 0 30 GrayPat0"));
        CHECK(drv.calls[26] == Q("IMGA 5x4hatch"));
    }
    {
        RecordingSgDriver drv; CSgCtrl c(st, drv, host);
        c.QdSg_Image24x24();
        CHECK_EQ(drv.calls.size(), (size_t)35);
        CHECK(drv.calls[4] == Q("RECT White 640 480 0 0 GrayPat0"));   // the full-screen box comes first here
        CHECK(drv.calls[5] == Q("RECT White 21 480 21 0 GrayPat0"));
        CHECK(drv.calls[32] == Q("RECT White 640 21 0 460 GrayPat0"));
        CHECK(drv.calls[34] == Q("IMGA 2424hatch"));
    }
    CHECK_EQ(host.totalSleepMs, 0u);
}

TEST(sg_wave3_qd_6pct_white_sleeps_after_format) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.QdSg_Image6PctWhite();
    CHECK_EQ(drv.calls.size(), (size_t)7);
    CHECK(drv.calls[1] == Q("FMTU"));
    CHECK(drv.calls[4] == Q("RECT White 156 118 242 181 GrayPat100"));
    CHECK(drv.calls[6] == Q("IMGA 6_white"));
    CHECK_EQ(host.totalSleepMs, 400u);
}

TEST(sg_wave3_astro_select_program) {
    SgState st; RecordingSgDriver drv; RecordingSgHost host;
    CSgCtrl c(st, drv, host);
    c.AstroSg_SelectProgram();
    CHECK_EQ(drv.calls.size(), (size_t)5);
    CHECK(drv.calls[0] == "VG_Open()");
    // 22 dwords (0x58 bytes in the original frame 0x403b7f): 0, 1, 11 x 0, 1, 1, 1, then 0s; dwords 16
    // and 18..21 are uninitialised in the original
    const std::string rec = "[00 00 00 00 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 "
                            "00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 "
                            "00 00 00 00 01 00 00 00 01 00 00 00 01 00 00 00 00 00 00 00 00 00 00 00 "
                            "00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00]";
    CHECK(drv.calls[1] == "VG_SetPtnSelect(0, " + rec + ")");
    CHECK(drv.calls[2] == "VG_SetPtnSelect(1, " + rec + ")");
    CHECK(drv.calls[3] == "VG_ExeBufRAM()");
    CHECK(drv.calls[4] == "VG_Close()");
    CHECK(host.messages.empty());
}

TEST(sg_wave3_astro_select_program_failures_skip_close) {
    SgState st; RecordingSgHost host;
    {
        FailAt drv; drv.failSelect = 1; CSgCtrl c(st, drv, host);
        c.AstroSg_SelectProgram();
        CHECK_EQ(drv.calls.size(), (size_t)3);   // Open, Select 0, Select 1 -> message, no ExeBufRAM, no Close
        CHECK_EQ(host.messages.size(), (size_t)1);
        CHECK(host.messages[0] == "ASTRO SG  ERROR");
    }
    {
        FailAt drv; drv.failExe = true; CSgCtrl c(st, drv, host);
        c.AstroSg_SelectProgram();
        CHECK_EQ(drv.calls.size(), (size_t)4);
        CHECK(drv.calls.back() == "VG_ExeBufRAM()");
        CHECK_EQ(host.messages.size(), (size_t)2);
    }
}

TEST(sg_wave3_name_tables) {
    CHECK(g_sgNames.name[0] == "VG-819");
    CHECK(g_sgNames.name[6] == "QD-801_ISA");
    CHECK(g_sgNames.name[10] == "VG-802_PCI");
    CHECK(g_sgNames.name[11] == "END");
    CHECK(g_sgNames.name[14].empty());
    CHECK(g_sgPortNames.name[0] == "NON");
    CHECK(g_sgPortNames.name[5] == "COM5");
    CHECK(g_sgPortNames.name[6] == "END");
    CHECK(g_sgIsaNames.name[2] == "Default");
    CHECK(g_sgIsaNames.name[5] == "END");
    CHECK(g_sgIsaNames.name[9].empty());
}
