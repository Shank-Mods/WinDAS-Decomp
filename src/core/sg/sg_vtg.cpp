// VTG card generators (SG types 4 VG-516, 5 VG-530) through VTG32.DLL. The card loads three files:
// timing (.vtt), picture (.vtp) and colour table (.vtc). Fixed pictures/colours ship in <exe>\SG\; the
// timing file, and for the IRE window the picture and colour files, are written on the fly.
//
// Paths use '\' exactly as the original builds them. DEVIATION: the folder comes from ISgHost::ModuleDir()
// instead of GetModuleFileNameA(NULL) cut at the last '\'.
#include "sg/sg_ctrl.h"
#include <cmath>
#include <cstdio>

namespace windas {

namespace {
// strncpy(dir) + strcat(name) as in the original
std::string SgPath(const std::string& dir, const char* name) { return dir + name; }
} // namespace

// Original: 0x440480 FUN_00440480 (proposed VtgSetPattern). Returns 1 if any VTGFile_* call fails, else 0.
int CSgCtrl::VtgSetPattern() {
    const std::string dir = SgDir();
    std::string tim = SgPath(dir, "\\SG\\DAS_VTG.vtt");
    std::string pic = SgPath(dir, "\\SG\\Grid.vtp");
    std::string col = SgPath(dir, "\\SG\\color.vtc");
    short inv = (short)m_s.pattern.inverse;
    if (m_drv.VTGFile_tim(m_s.vtgCard, tim.c_str()) == 1)
        return 1;
    static const char* const kPic[13] = {
        "\\SG\\DAS_P1.vtp", "\\SG\\DAS_P2.vtp", "\\SG\\DAS_P3.vtp", "\\SG\\DAS_P4.vtp", "\\SG\\DAS_P5.vtp",
        "\\SG\\DAS_P6.vtp", "\\SG\\DAS_P7.vtp", "\\SG\\DAS_P8.vtp", "\\SG\\DAS_P9.vtp", "\\SG\\DAS_P10.vtp",
        "\\SG\\DAS_P11.vtp", "\\SG\\DAS_P12.vtp", "\\SG\\DAS_P13.vtp"};
    int p = m_s.pattern.pattern;
    if (p >= 0 && p <= 12) {
        pic = SgPath(dir, kPic[p]);
    } else if (p == 0xd) {
        VtgWriteBoxFile();
        pic = SgPath(dir, "\\SG\\DAS_BOX.vtp");
        if (m_drv.VTGFile_pic(m_s.vtgCard, pic.c_str()) == 1)
            return 1;
        VtgWriteIreColorFile();
        col = SgPath(dir, "\\SG\\DAS_IRE.vtc");
        if (m_drv.VTGFile_col(m_s.vtgCard, col.c_str()) == 1)
            return 1;
        return 0;
    } else if (p == 0xf) {
        pic = SgPath(dir, "\\SG\\DAS_P13.vtp");
    } else if (p == 0x10) {
        pic = SgPath(dir, "\\SG\\DAS_P13_75.vtp");
    }   // 14 and anything else: Grid.vtp
    if (m_drv.VTGFile_pic(m_s.vtgCard, pic.c_str()) == 1)
        return 1;
    static const char* const kCol[7][2] = {
        {"\\SG\\DAS_R.vtc", "\\SG\\DAS_IR.vtc"},   {"\\SG\\DAS_G.vtc", "\\SG\\DAS_IG.vtc"},
        {"\\SG\\DAS_B.vtc", "\\SG\\DAS_IB.vtc"},   {"\\SG\\DAS_RGB.vtc", "\\SG\\DAS_IRGB.vtc"},
        {"\\SG\\DAS_RB.vtc", "\\SG\\DAS_IRB.vtc"}, {"\\SG\\DAS_RG.vtc", "\\SG\\DAS_IRG.vtc"},
        {"\\SG\\DAS_GB.vtc", "\\SG\\DAS_IGB.vtc"}};
    int c = m_s.pattern.color;
    if (c >= 0 && c <= 6)
        col = SgPath(dir, kCol[c][inv == 0 ? 0 : 1]);   // anything else: color.vtc
    if (m_drv.VTGFile_col(m_s.vtgCard, col.c_str()) == 1)
        return 1;
    return 0;
}

// Original: 0x44174a FUN_0044174a (proposed VtgWriteTimingFile): <dir>\SG\DAS_VTG.vtt, one value per line.
void CSgCtrl::VtgWriteTimingFile() {
    const SgTiming& t = m_s.timing;
    std::string path = SgPath(SgDir(), "\\SG\\DAS_VTG.vtt");
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;   // ORIGINAL BUG: the original does not check fopen and would crash on a missing SG folder
    char s[52];
    auto line = [&](const char* text) { std::fprintf(f, "%s\n", text); };
    line("VTG-Ver 5.0.4 HTIM VLIN HW=VTG-3A/300_10_2.0.7");
    line("DAS VTG File ");
    // Unrounded double quotient (fld; fdiv dword 1000.0f; fstp qword at 0x44188f), not a float division.
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hFreqHz / 1000.0); line(s);
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hTotalUs); line(s);
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hActiveUs); line(s);
    std::snprintf(s, sizeof s, "%5.0f",
                  (double)t.dotClockMHz / (double)t.hFreqHz * 1000000.0 * (double)t.hActiveUs / (double)t.hTotalUs);
    line(s);
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hSyncUs); line(s);
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hBackPorchUs); line(s);
    std::snprintf(s, sizeof s, "%5d", t.vTotal); line(s);
    std::snprintf(s, sizeof s, "%5d", t.vActive);
    if (t.interlace != 0) std::snprintf(s, sizeof s, "%5d", t.vActive * 2);
    line(s);
    std::snprintf(s, sizeof s, "%5d", t.vSync); line(s);
    std::snprintf(s, sizeof s, "%5d", t.vBackPorch); line(s);
    if (t.separateSync != 0) {
        line(t.hSyncNegative == 0 ? "+" : "-");
        line(t.vSyncNegative == 0 ? "+" : "-");
        line("T");
        line("-");
    }
    if (t.syncOnGreen != 0) {
        line("+Off");
        line("+Off");   // the original prints the same buffer twice
        line("G");
        line("-");
    }
    if (t.compositeSync != 0) {
        line("C");
        line("+Off");
        line("T");
        line(t.hSyncNegative == 0 ? "+" : "-");
    }
    std::snprintf(s, sizeof s, "%3.3f", (double)t.hFrontPorchUs); line(s);
    std::snprintf(s, sizeof s, "%5d", t.vFrontPorch); line(s);
    std::snprintf(s, sizeof s, "%3.3f", (double)t.dotClockMHz); line(s);
    line(t.interlace == 0 ? "no" : "yes");
    line("0"); line("0"); line("0"); line("0");   // one strcpy("0"), four fprintf
    line("H+V");
    line("Act");
    std::fclose(f);
}

// Original: 0x44102a FUN_0044102a (proposed VtgWriteBoxFile): <dir>\SG\DAS_BOX.vtp, a VTG picture script
// drawing a centred box of ireArea %. A = offset %, B = size % of each side.
void CSgCtrl::VtgWriteBoxFile() {
    float a = (float)((10.0 - std::sqrt((double)m_s.ireArea)) * 5.0f);
    float b = (float)(std::sqrt((double)m_s.ireArea) * 10.0f);
    std::string path = SgPath(SgDir(), "\\SG\\DAS_BOX.vtp");
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;   // ORIGINAL BUG: unchecked fopen in the original
    std::fprintf(f, "%s\n", "VTG-Ver 5.2.0");
    std::fprintf(f, "%s\n", "BOX");
    std::fprintf(f, "%s\n\n", "ABSOLUTE ");
    std::fprintf(f, "%s %-3d\n", "SET A", (int)(short)SgFtol(a));
    std::fprintf(f, "%s %-3d\n", "SET B", (int)(short)SgFtol(b));
    static const char* const kLines[] = {
        "SET M 1 ; ACTIVE COLOR", "SET E 0 ; BACKGROUND COLOR", "COLOR E", "BOX 0 0 MAXX MAXY", "COLOR M ",
        "SET W MAXX", "SET H MAXY", "SET J W*A", "SET J J/100", "SET K H*A", "SET K K/100", "SET X W*B",
        "SET X X/100", "SET Y H*B", "SET Y Y/100", "SET W J+X", "SET H K+Y", "BOX J K  W H"};
    for (const char* l : kLines) std::fprintf(f, "%s\n", l);
    std::fclose(f);
}

// Original: 0x4413b9 FUN_004413b9 (proposed VtgWriteIreColorFile): <dir>\SG\DAS_IRE.vtc, colour 1 = the
// IRE level on the selected guns, colours 2..255 = gray ramp.
void CSgCtrl::VtgWriteIreColorFile() {
    std::string path = SgPath(SgDir(), "\\SG\\DAS_IRE.vtc");
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;   // ORIGINAL BUG: unchecked fopen in the original
    char s[52];
    std::fprintf(f, "%s\n\n", "VTG-Ver 5.2.0 HW=VTG-3A/135_08_3.1.5");
    std::fprintf(f, "%s\n", "0 0 0 ");
    int lv = (short)((m_s.ireLevel * 0xff) / 100);
    switch (m_s.pattern.color) {
    case 0: std::snprintf(s, sizeof s, "%3d %3d %3d", lv, 0, 0); break;
    case 1: std::snprintf(s, sizeof s, "%3d %3d %3d", 0, lv, 0); break;
    case 2: std::snprintf(s, sizeof s, "%3d %3d %3d", 0, 0, lv); break;
    case 4: std::snprintf(s, sizeof s, "%3d %3d %3d", lv, 0, lv); break;
    case 5: std::snprintf(s, sizeof s, "%3d %3d %3d", lv, lv, 0); break;
    case 6: std::snprintf(s, sizeof s, "%3d %3d %3d", 0, lv, lv); break;
    default: std::snprintf(s, sizeof s, "%3d %3d %3d", lv, lv, lv); break;   // 3 and anything else
    }
    std::fprintf(f, "%s\n", s);
    for (short i = 2; i < 0x100; ++i) {
        std::snprintf(s, sizeof s, "%3d %3d %3d", (int)i, (int)i, (int)i);
        std::fprintf(f, "%s\n", s);
    }
    std::fprintf(f, " 700\n 300\n");
    std::fclose(f);
}

} // namespace windas
