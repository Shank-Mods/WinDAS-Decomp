// Quantum Data generators (SG types 6 QD-801 ISA, 7 QD-801 232, 10 VG-802 PCI) through QDMGEN32.dll.
// The DLL forwards text commands ("FMTN Mode1", "HRES 640", ...) to the generator; port_command's
// reply goes into a 52-byte stack buffer in the original (see ORIGINAL BUG in sg_driver.h).
//
// The QdSg_* image builders at the end of this file (wave 3) are dead code in the original: no callers
// and no pointer to them anywhere in the image. They are rebuilt for completeness.
#include "sg/sg_ctrl.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace windas {

namespace {
// Original: 0x43955f FUN_0043955f (proposed QdRoundPixels). Round half up: values in [0, 0.5)
// give 0; everything else is _ftol(v + 0.5). The disassembly has `fadd qword [0x451ea8]` (0.5)
// before the _ftol call; Ghidra's pseudo-C drops it, so an earlier rebuild truncated instead.
short QdRoundPixels(float v) {
    if (v >= 0.5f || v < 0.0f)
        return (short)SgFtol((double)v + 0.5);
    return 0;
}
} // namespace

// Original: 0x4394d9 FUN_004394d9 (proposed QdCalcHPixels): horizontal times in us -> pixels.
// out[0] active (HRES), out[1] total (HTOT), out[2] front porch (HSPD), out[3] sync width (HSPW).
void CSgCtrl::QdCalcHPixels(const SgTiming& t, short out[4]) {
    float pixUs = 1.0f / t.dotClockMHz;
    out[1] = QdRoundPixels(t.hTotalUs / pixUs);
    out[0] = QdRoundPixels(t.hActiveUs / pixUs);
    out[2] = QdRoundPixels(t.hFrontPorchUs / pixUs);
    out[3] = QdRoundPixels(t.hSyncUs / pixUs);
}

// Original: 0x438972 FUN_00438972 (proposed QdSetPattern). Returns 1 on success, otherwise the
// generator's "FMTG?" status (0x82b = H total not even).
int CSgCtrl::QdSetPattern(SgTiming& t) {
    char cmd[80];
    std::string reply;
    if (m_s.timingUnchanged == 0) {
        std::strcpy(cmd, "OUTG 0");
        m_drv.port_command(cmd, reply);
    }
    short px[4];
    QdCalcHPixels(t, px);
    m_s.qdHRes = px[0];
    m_s.qdVRes = (short)t.vActive;
    QdSelectImage();
    if (m_s.timingUnchanged == 0 || (m_s.timingUnchanged == 1 && m_s.colorUnchanged == 0))
        QdSetTiming(t);
    if (m_s.pattern.pattern != 0xd)
        m_drv.port_command("AVSC 1.0 1.0 1.0", reply);
    QdSetInverse();
    if (m_s.timingUnchanged == 0) {
        std::strcpy(cmd, "OUTG 1");
        m_drv.port_command(cmd, reply);
        m_host.Sleep(500);
    }
    std::strcpy(cmd, "FMTG?");
    m_drv.port_command(cmd, reply);
    int status = std::atoi(reply.c_str());
    if (status == 0) {
        if (m_s.timingUnchanged == 0 || (m_s.timingUnchanged == 1 && m_s.colorUnchanged == 0) ||
            m_s.pattern.pattern == 0xd) {
            std::strcpy(cmd, "ALLU ");
            m_drv.port_command(cmd, reply);
            m_host.Sleep(400);
        } else {
            std::strcpy(cmd, "IMGU ");
            m_drv.port_command(cmd, reply);
        }
        status = 1;
    }
    return status;
}

// Original: 0x438ba0 FUN_00438ba0 (proposed QdSetTiming): sends the whole format.
void CSgCtrl::QdSetTiming(SgTiming& t) {
    char cmd[80];
    std::string reply;
    // ORIGINAL BUG (likely): the polarity flags are flipped in the shared timing block itself, so every
    // call without a fresh SgLoadTimingFromModel flips them again. The flip converts "0 = positive" into
    // QD's "HSPP 1 = positive".
    t.hSyncNegative = (t.hSyncNegative == 0) ? 1 : 0;
    t.vSyncNegative = (t.vSyncNegative == 0) ? 1 : 0;
    short px[4];
    QdCalcHPixels(t, px);
    std::snprintf(cmd, sizeof cmd, "FMTN Mode%d", t.modeNo + 1);   m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "FMTB");                                       m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%6.0f", "HRAT ", (double)t.hFreqHz); m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "HRES ", (int)px[0]);     m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "HTOT ", (int)px[1]);     m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "HSPD ", (int)px[2]);     m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "HSPW ", (int)px[3]);     m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "HSPP ", t.hSyncNegative); m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "VRES ", t.vActive);      m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "VTOT ", t.vTotal);       m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "VSPD ", t.vFrontPorch);  m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "VSPW ", t.vSync);        m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "VSPP ", t.vSyncNegative); m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "%s%d", "SCAN ", t.interlace + 1); m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "AVST 2"); m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "ASCT 2"); m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "DSCT 2"); m_drv.port_command(cmd, reply);
    if (t.syncOnGreen == 0) {
        if (t.separateSync == 0) {
            if (t.compositeSync == 0) {
                std::strcpy(cmd, "SSST 1"); m_drv.port_command(cmd, reply);
                std::strcpy(cmd, "HSPP 1"); m_drv.port_command(cmd, reply);
                std::strcpy(cmd, "VSPP 1"); m_drv.port_command(cmd, reply);
            } else {
                std::strcpy(cmd, "SSST 2"); m_drv.port_command(cmd, reply);
                std::strcpy(cmd, "HSPP 0"); m_drv.port_command(cmd, reply);
                std::strcpy(cmd, "VSPP 1"); m_drv.port_command(cmd, reply);
            }
        } else {
            std::strcpy(cmd, "SSST 1"); m_drv.port_command(cmd, reply);
        }
    } else {
        std::strcpy(cmd, t.separateSync == 0 ? "SSST 3" : "SSST 5");
        m_drv.port_command(cmd, reply);
    }
    switch (m_s.pattern.color) {
    case 0: std::strcpy(cmd, "XVSG 1,0,0"); break;
    case 1: std::strcpy(cmd, "XVSG 0,1,0"); break;
    case 2: std::strcpy(cmd, "XVSG 0,0,1"); break;
    case 3: std::strcpy(cmd, "XVSG 1,1,1"); break;
    case 4: std::strcpy(cmd, "XVSG 1,0,1"); break;
    case 5: std::strcpy(cmd, "XVSG 1,1,0"); break;
    case 6: std::strcpy(cmd, "XVSG 0,1,1"); break;
    default: break;   // ORIGINAL BUG: for other values the previous command (an SSST/HSPP/VSPP) is re-sent
    }
    m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "FMTE"); m_drv.port_command(cmd, reply);
    std::strcpy(cmd, "FMTS"); m_drv.port_command(cmd, reply);
    std::snprintf(cmd, sizeof cmd, "FMTL Mode%d", t.modeNo + 1); m_drv.port_command(cmd, reply);
}

// Original: 0x439265 FUN_00439265 (proposed QdSelectImage). qdVersion comes from "VERF?" (PCI only;
// it stays 0 for ISA/232, which selects "Linearty").
void CSgCtrl::QdSelectImage() {
    std::string reply;
    switch (m_s.pattern.pattern) {
    case 0: case 7:
        m_drv.port_command(m_s.qdVersion <= 2.982 ? "IMGL Linearty" : "IMGL hatch5x4", reply);
        break;
    case 1:  m_drv.port_command("IMGL MEMEPlus", reply); break;
    case 2:  m_drv.port_command("IMGL GRAYBAR", reply); break;
    case 3:  m_drv.port_command("IMGL FLAT", reply); break;
    case 4: case 0xc: m_drv.port_command("IMGL SMPTE133", reply); break;
    case 5:  m_drv.port_command("IMGL Check_11", reply); break;
    case 6:
        m_drv.port_command(m_s.qdVersion <= 2.982 ? "IMGL Linearty" : "IMGL hatch4x3", reply);
        break;
    case 8:
        m_drv.port_command(m_s.qdVersion <= 2.982 ? "IMGL Linearty" : "IMGL hatch24s", reply);
        break;
    case 9:  m_drv.port_command("IMGL FLATGRAY", reply); break;
    case 10: m_drv.port_command("IMGL RASTER", reply); break;
    case 0xb:
        m_s.ireArea = 6;      // overwrites the IRE globals used by pattern 13
        m_s.ireLevel = 100;
        QdIreBox();
        m_drv.port_command("IMGL FREE_IRE", reply);
        break;
    case 0xd:
        QdIreBox();
        m_drv.port_command("IMGL FREE_IRE", reply);
        break;
    default:
        break;
    }
}

// Original: 0x439460 FUN_00439460 (proposed QdSetInverse).
void CSgCtrl::QdSetInverse() {
    std::string reply;
    m_drv.port_command(m_s.pattern.inverse == 0 ? "IVER 0" : "IVER 1", reply);
}

// Original: 0x4395a4 FUN_004395a4 (proposed QdIreBox): defines image "FREE_IRE" as a centred white box of
// ireArea % of the screen, scaled to ireLevel %.
void CSgCtrl::QdIreBox() {
    char rect[52], avsc[52];
    std::string reply;
    m_s.qdArea = (double)m_s.ireArea;
    m_s.qdLevel = (float)m_s.ireLevel / 100.0f;
    m_s.qdBoxOffset = (float)((10.0 - std::sqrt(m_s.qdArea)) / 20.0f);
    // sqrt; fst dword [ebp-0xac] (unused copy); fdiv dword 10.0f: the division uses the unrounded double
    // sqrt, then the quotient is stored as float. (An earlier rebuild rounded sqrt to float first, which
    // gives a different float for ireArea 2, 6, 8, 13, ...; no RECT value changes for widths <= 2048.)
    m_s.qdBoxSize = (float)(std::sqrt(m_s.qdArea) / 10.0);
    m_s.qdBoxW = (short)SgFtol((double)m_s.qdHRes * m_s.qdBoxSize);
    m_s.qdBoxH = (short)SgFtol((double)m_s.qdVRes * m_s.qdBoxSize);
    m_s.qdBoxX = (short)SgFtol((double)m_s.qdHRes * m_s.qdBoxOffset);
    m_s.qdBoxY = (short)SgFtol((double)m_s.qdVRes * m_s.qdBoxOffset);
    m_drv.port_command("IMGN", reply);
    m_drv.port_command("IMGB", reply);
    std::snprintf(rect, sizeof rect, "RECT White %4d %4d %4d %4d GrayPat100", (int)m_s.qdBoxW, (int)m_s.qdBoxH,
                  (int)m_s.qdBoxX, (int)m_s.qdBoxY);
    m_drv.port_command(rect, reply);
    std::snprintf(avsc, sizeof avsc, "AVSC %1.3f %1.3f %1.3f", (double)m_s.qdLevel, (double)m_s.qdLevel,
                  (double)m_s.qdLevel);
    m_drv.port_command(avsc, reply);
    m_drv.port_command("IMGE", reply);
    m_drv.port_command("IMGA FREE_IRE", reply);
}

// =============================================================================================
// Unused QD-801 image builders (wave 3). Each one is a free function in the original that sends a
// fixed list of commands with port_command into a 52-byte stack reply buffer (see sg_driver.h) and
// ignores every result. None of them is called anywhere in windas.exe.

namespace {
void QdSendAll(ISgDriver& drv, const char* const* cmds, std::size_t n) {
    std::string reply;
    for (std::size_t i = 0; i < n; ++i) drv.port_command(cmds[i], reply);
}
} // namespace

// Original: 0x438930 QdSg_TestImageStub: load the FLAT image and the VGA_m3 format, update, output on.
void CSgCtrl::QdSg_TestImageStub() {
    static const char* const k[] = {"IMGL FLAT", "FMTL VGA_m3", "IMGU", "OUTG 1"};
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

// Original: 0x43978e QdSg_TestImage2: defines image "xhatch" (16 x 20 white crosshatch + 480-pixel circle).
// UNSURE: the order is as the original sends it: the image editor is opened (IMGN/IMGB) before the
// format is loaded and used (FMTL/FMTU); the other builders load the format first.
void CSgCtrl::QdSg_TestImage2() {
    static const char* const k[] = {
        "IMGN xhatch", "IMGB", "FMTL vga_m3", "FMTU", "HATO White 20 16",
        "OVAL White 480 480 80 0 GrayPat0", "IMGE", "IMGA xhatch",
    };
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

// Original: 0x439808 QdSg_Image4x3Linearity: image "4x3hatch": 8 x 6 boxes of white 41-pixel lines on
// a 640 x 480 frame, a full-screen RECT and two circles.
void CSgCtrl::QdSg_Image4x3Linearity() {
    static const char* const k[] = {
        "FMTL vga_m3", "FMTU", "IMGN 4x3hatch", "IMGB",
        "RECT White 41 480 40 0 GrayPat0",  "RECT White 41 480 120 0 GrayPat0",
        "RECT White 41 480 200 0 GrayPat0", "RECT White 41 480 280 0 GrayPat0",
        "RECT White 41 480 360 0 GrayPat0", "RECT White 41 480 440 0 GrayPat0",
        "RECT White 41 480 520 0 GrayPat0", "RECT White 41 480 600 0 GrayPat0",
        "RECT White 640 41 0 40 GrayPat0",  "RECT White 640 41 0 120 GrayPat0",
        "RECT White 640 41 0 200 GrayPat0", "RECT White 640 41 0 280 GrayPat0",
        "RECT White 640 41 0 360 GrayPat0", "RECT White 640 41 0 440 GrayPat0",
        "RECT White 640 480 0 0 GrayPat0",
        "OVAL White 480 480 80 0 GrayPat0", "OVAL White 320 320 160 80 GrayPat0",
        "IMGE", "IMGA 4x3hatch",
    };
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

// Original: 0x439954 QdSg_Image5x4Linearity: image "5x4hatch" (33-pixel columns every 64, 31-pixel rows
// every 60, full-screen RECT, two circles).
void CSgCtrl::QdSg_Image5x4Linearity() {
    static const char* const k[] = {
        "FMTL vga_m3", "FMTU", "IMGN 5x4hatch", "IMGB",
        "RECT White 33 480 32 0 GrayPat0",  "RECT White 33 480 96 0 GrayPat0",
        "RECT White 33 480 160 0 GrayPat0", "RECT White 33 480 224 0 GrayPat0",
        "RECT White 33 480 288 0 GrayPat0", "RECT White 33 480 352 0 GrayPat0",
        "RECT White 33 480 416 0 GrayPat0", "RECT White 33 480 480 0 GrayPat0",
        "RECT White 33 480 544 0 GrayPat0", "RECT White 33 480 608 0 GrayPat0",
        "RECT White 640 31 0 30 GrayPat0",  "RECT White 640 31 0 90 GrayPat0",
        "RECT White 640 31 0 150 GrayPat0", "RECT White 640 31 0 210 GrayPat0",
        "RECT White 640 31 0 270 GrayPat0", "RECT White 640 31 0 330 GrayPat0",
        "RECT White 640 31 0 390 GrayPat0", "RECT White 640 31 0 450 GrayPat0",
        "RECT White 640 480 0 0 GrayPat0",
        "OVAL White 480 480 80 0 GrayPat0", "OVAL White 320 320 160 80 GrayPat0",
        "IMGE", "IMGA 5x4hatch",
    };
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

// Original: 0x439ad8 QdSg_Image6PctWhite: image "6_white", a centred 156 x 118 white box (6 % of 640x480).
void CSgCtrl::QdSg_Image6PctWhite() {
    std::string reply;
    m_drv.port_command("FMTL vga_m3", reply);
    m_drv.port_command("FMTU", reply);
    m_host.Sleep(400);
    static const char* const k[] = {
        "IMGN 6_white", "IMGB", "RECT White 156 118 242 181 GrayPat100", "IMGE", "IMGA 6_white",
    };
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

// Original: 0x439b4f QdSg_Image24x24: image "2424hatch" (full-screen RECT first, then 21-pixel columns
// every 40 and 21-pixel rows every 40).
void CSgCtrl::QdSg_Image24x24() {
    static const char* const k[] = {
        "FMTL vga_m3", "FMTU", "IMGN 2424hatch", "IMGB",
        "RECT White 640 480 0 0 GrayPat0",
        "RECT White 21 480 21 0 GrayPat0",  "RECT White 21 480 60 0 GrayPat0",
        "RECT White 21 480 100 0 GrayPat0", "RECT White 21 480 140 0 GrayPat0",
        "RECT White 21 480 180 0 GrayPat0", "RECT White 21 480 220 0 GrayPat0",
        "RECT White 21 480 260 0 GrayPat0", "RECT White 21 480 300 0 GrayPat0",
        "RECT White 21 480 340 0 GrayPat0", "RECT White 21 480 380 0 GrayPat0",
        "RECT White 21 480 420 0 GrayPat0", "RECT White 21 480 460 0 GrayPat0",
        "RECT White 21 480 500 0 GrayPat0", "RECT White 21 480 540 0 GrayPat0",
        "RECT White 21 480 580 0 GrayPat0", "RECT White 21 480 620 0 GrayPat0",
        "RECT White 640 21 0 20 GrayPat0",  "RECT White 640 21 0 60 GrayPat0",
        "RECT White 640 21 0 100 GrayPat0", "RECT White 640 21 0 140 GrayPat0",
        "RECT White 640 21 0 180 GrayPat0", "RECT White 640 21 0 220 GrayPat0",
        "RECT White 640 21 0 260 GrayPat0", "RECT White 640 21 0 300 GrayPat0",
        "RECT White 640 21 0 340 GrayPat0", "RECT White 640 21 0 380 GrayPat0",
        "RECT White 640 21 0 420 GrayPat0", "RECT White 640 21 0 460 GrayPat0",
        "IMGE", "IMGA 2424hatch",
    };
    QdSendAll(m_drv, k, sizeof k / sizeof k[0]);
}

} // namespace windas
