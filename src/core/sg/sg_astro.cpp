// Astro / Sony VG pattern generators (SG types 0..3) through TRANSDLL.DLL.
//
// Every pattern function has the same shape in the original:
//   build sign-on keys (colour keys, pattern keys, 0x62 if inverted)
//   VG_Open -> VG_SetPtn<kind>(0, &params) -> VG_ExeBufRAM -> VG_SetPtnSignOn(keys, n) -> VG_Close
// Key codes (likely, from the colour switch): 0x5E red, 0x5F green, 0x60 blue, 0x62 inverse;
// pattern keys 0x50 character, 0x51+0x55 crosshatch, 0x52 dot, 0x57 colour bar, 0x58 gray scale, 0x5A window.
//
// Shared quirks of all pattern functions (each is noted once here instead of 15 times):
//  - ORIGINAL BUG: the VG_SetPtn<kind> result is never checked (it is overwritten by the next call, or not
//    stored at all for VG_SetPtnCharacter).
//  - ORIGINAL BUG: after an ExeBufRAM or SignOn failure the function returns without VG_Close.
//  - Parameter structs: the sizes below are the stack areas windas.exe fills; the DLL gets only a pointer.
#include "sg/sg_ctrl.h"
#include <cmath>
#include <cstring>

namespace windas {

namespace {
bool VgFailed(int r) { return (signed char)r != 0; }
const char* const kAstroError = "ASTRO SG  ERROR";        // two spaces, as in the exe
const char* const kAstroComm = "ASTRO SG COMMUNICATION ERROR";
} // namespace

// DEVIATION: inline in each original pattern function. Returns the key count.
int CSgCtrl::AstroBuildSignOn(BYTE keys[12], const BYTE* ptnKeys, int nPtnKeys) const {
    int n = 0;
    switch (m_s.pattern.color) {
    case 0: keys[n++] = 0x5e; break;
    case 1: keys[n++] = 0x5f; break;
    case 2: keys[n++] = 0x60; break;
    case 3: keys[n++] = 0x5e; keys[n++] = 0x5f; keys[n++] = 0x60; break;
    case 4: keys[n++] = 0x5e; keys[n++] = 0x60; break;
    case 5: keys[n++] = 0x5e; keys[n++] = 0x5f; break;
    case 6: keys[n++] = 0x5f; keys[n++] = 0x60; break;
    default: break;
    }
    for (int i = 0; i < nPtnKeys; ++i) keys[n++] = ptnKeys[i];
    if (m_s.pattern.inverse == 1) keys[n++] = 0x62;
    return n;
}

// DEVIATION: the common body of the original pattern functions.
void CSgCtrl::AstroRunPattern(const char* /*what*/, int (ISgDriver::*setPtn)(int, const void*, std::size_t),
                              const void* data, std::size_t size, const BYTE* ptnKeys, int nPtnKeys,
                              bool /*checkSetPtn*/, const char* openFailMsg) {
    BYTE keys[12];
    int n = AstroBuildSignOn(keys, ptnKeys, nPtnKeys);
    if (VgFailed(m_drv.VG_Open())) { m_host.MessageBox(openFailMsg); return; }
    (m_drv.*setPtn)(0, data, size);
    if (VgFailed(m_drv.VG_ExeBufRAM())) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetPtnSignOn(keys, n))) { m_host.MessageBox(kAstroError); return; }
    m_drv.VG_Close();
}

// Original: 0x401000 FUN_00401000 (proposed AstroSetPattern). Called by SgOutput with the timing block.
int CSgCtrl::AstroSetPattern(const SgTiming& t) {
    if (m_s.timingUnchanged == 0 && AstroSetTiming(t) != 0) {
        m_host.MessageBox("ASTRO SG TIMING SETUP ERROR");
        return 1;
    }
    switch (m_s.pattern.pattern) {
    case 0:  AstroPtnCrossHatch40(); break;
    case 1:  AstroPtnUserChar(); break;
    case 2:  AstroPtnGrayScale(); break;
    case 3:  AstroPtnCharacter7F(); break;
    case 4:  AstroPtnDot(); break;
    case 5:  AstroPtnCharacter80(); break;
    case 6:  AstroPtnCrossHatch30x24(); break;
    case 7:  AstroPtnCrossHatch3Cx30(); break;
    case 8:  AstroPtnCrossHatch10(); break;
    case 9:  AstroPtnGrayWindow(); break;
    case 10: AstroPtnRaster(); break;
    case 11: AstroPtnWhiteWindow(); break;
    case 12: AstroPtnColorBar(); break;
    case 13: AstroPtnIreWindow(); break;
    default: break;
    }
    return 0;
}

// Original: 0x401156 FUN_00401156 (proposed AstroSetTiming). Uploads the timing as a 118-dword VG2
// "program" and selects it. Returns 0 on success, 1 on failure (message already shown).
// UNSURE: the meaning of most program fields; values are copied exactly. Times are in 1/100 us, line
// counts in 1/10 line.
int CSgCtrl::AstroSetTiming(const SgTiming& t) {
    DWORD prog[118] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // 0
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // 10
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // 20 (20..27 set below)
        70, 0, 30, 255, 255, 255, 0, 0, 0, 1,  // 30
        2, 128, 16, 16, 64, 64, 25, 25, 0, 0,  // 40
        5, 1, 0, 500, 500, 255, 255, 255, 7, 0,  // 50
        0, 0, 0, 37, 0, 63, 63, 0, 0, 1,  // 60
        2, 3, 4, 5, 6, 7, 0, 1, 2, 3,  // 70
        4, 5, 6, 7, 0, 0, 17, 34, 51, 68,  // 80
        85, 102, 119, 136, 153, 170, 187, 204, 221, 238,  // 90
        255, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // 100
        0, 0, 0, 0, 0, 0, 0, 0,  // 110
    };
    prog[1] = (DWORD)SgFtol((double)t.dotClockMHz * 100.0f);
    prog[2] = (DWORD)SgFtol((double)t.hTotalUs * 100.0f);
    prog[3] = (DWORD)SgFtol((double)t.hActiveUs * 100.0f);
    prog[4] = (DWORD)SgFtol((double)t.hSyncUs * 100.0f);
    prog[5] = (DWORD)SgFtol((double)t.hBackPorchUs * 100.0f);
    prog[8] = (t.interlace == 0) ? 0 : 2;
    prog[11] = (DWORD)(t.vTotal * 10);
    prog[12] = (DWORD)(t.vSync * 10);
    prog[15] = (DWORD)(t.vBackPorch * 10);
    prog[16] = (DWORD)(t.vActive * 10);
    // Sync block (dwords 20..27). DEVIATION: if no sync flag is set, the original leaves these 8 dwords
    // as uninitialised stack; here they stay 0.
    if (t.syncOnGreen == 1) {
        const DWORD s[8] = {2, 2, 2, 0, 0, 1, 0, 2};
        std::memcpy(&prog[20], s, sizeof s);
    }
    if (t.separateSync == 1) {
        const DWORD s[8] = {(DWORD)(t.hSyncNegative == 0), (DWORD)(t.vSyncNegative == 0), 2, 0, 0, 1, 0, 0};
        std::memcpy(&prog[20], s, sizeof s);
    }
    if (t.compositeSync == 1) {
        const DWORD s[8] = {2, 2, (DWORD)(t.hSyncNegative == 0), 0, 0, 1, 0, 0};
        std::memcpy(&prog[20], s, sizeof s);
    }
    // Pattern-select record: 0x58 bytes in the original frame. DEVIATION: dwords 16 and 18..21 are never
    // written there (uninitialised stack); 0 here.
    DWORD sel[22] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0};

    if (VgFailed(m_drv.VG_Open())) {
        m_host.MessageBox(kAstroComm);
        return 1;
    }
    if (VgFailed(m_drv.VG2_SetProgram(0, prog, sizeof prog))) {
        if (VgFailed(m_drv.VG_SelectDevice(1, 0))) {
            m_host.MessageBox(kAstroComm);   // ORIGINAL BUG: returns without VG_Close
            return 1;
        }
        if (VgFailed(m_drv.VG2_SetProgram(0, prog, sizeof prog))) {
            m_host.MessageBox(kAstroComm);
            m_drv.VG_Close();
            return 1;
        }
    }
    if (VgFailed(m_drv.VG_ExeBufRAM())) {
        m_host.MessageBox(kAstroComm);       // ORIGINAL BUG: no VG_Close
        return 1;
    }
    if (VgFailed(m_drv.VG2_SetExeProgram(prog, sizeof prog))) {
        m_host.MessageBox(kAstroComm);       // ORIGINAL BUG: no VG_Close
        return 1;
    }
    signed char r = (signed char)m_drv.VG_SetPtnSelect(0, sel, sizeof sel);
    if (r == -0x30) {                        // UNSURE: -0x30 is the DLL's "device error" code (TransDll compares with -0x30 too)
        m_host.MessageBox(kAstroError);
        m_drv.VG_Close();
        return 1;
    }
    if (r == 0) {                            // the original tests r == 0 twice here
        m_drv.VG_Close();
        return 0;
    }
    m_host.MessageBox(kAstroError);
    m_drv.VG_Close();
    return 1;
}

// Original: 0x4019d1 FUN_004019d1 (proposed AstroPtnCrossHatch40): crosshatch 0x40 x 0x40.
void CSgCtrl::AstroPtnCrossHatch40() {
    const DWORD p[2] = {0x40, 0x40};
    const BYTE k[2] = {0x51, 0x55};
    AstroRunPattern("crosshatch", &ISgDriver::VG_SetPtnCrossHatch, p, sizeof p, k, 2, false, kAstroError);
}

// Original: 0x401c5a FUN_00401c5a (proposed AstroPtnCharacter7F): character 0x7F, size 0x0E x 0x10.
// UNSURE: field meaning {1, 2, code, width, height}.
void CSgCtrl::AstroPtnCharacter7F() {
    const DWORD p[5] = {1, 2, 0x7f, 0x0e, 0x10};
    const BYTE k[1] = {0x50};
    AstroRunPattern("character", &ISgDriver::VG_SetPtnCharacter, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x401ee3 FUN_00401ee3 (proposed AstroPtnGrayScale): 17 dwords, steps 0x00..0xFF.
void CSgCtrl::AstroPtnGrayScale() {
    const DWORD p[17] = {0, 0, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc,
                         0xdd, 0xee, 0xff};
    const BYTE k[1] = {0x58};
    AstroRunPattern("grayscale", &ISgDriver::VG_SetPtnGrayScale, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x4021c3 FUN_004021c3 (proposed AstroPtnRaster): colour/inverse keys only, no ExeBufRAM.
void CSgCtrl::AstroPtnRaster() {
    BYTE keys[12];
    int n = AstroBuildSignOn(keys, nullptr, 0);
    if (VgFailed(m_drv.VG_Open())) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetPtnSignOn(keys, n))) { m_host.MessageBox(kAstroError); return; }
    m_drv.VG_Close();
}

// Original: 0x4023cf FUN_004023cf (proposed AstroPtnGrayWindow): window 1000 x 1000 (likely 0.1 % units
// = full screen), level 0x55 on R, G, B. UNSURE: field meaning {0, w, h, r, g, b, 7, 0, 0, 0}.
void CSgCtrl::AstroPtnGrayWindow() {
    const DWORD p[10] = {0, 1000, 1000, 0x55, 0x55, 0x55, 7, 0, 0, 0};
    const BYTE k[1] = {0x5a};
    AstroRunPattern("window", &ISgDriver::VG_SetPtnWindow, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x40267e FUN_0040267e (proposed AstroPtnIreWindow): window of ireArea % at ireLevel %.
void CSgCtrl::AstroPtnIreWindow() {
    int level = (m_s.ireLevel * 0xff) / 100;
    int size = SgFtol(std::sqrt((double)m_s.ireArea) * 100.0);   // side in 0.1 % so that w*h = area %
    const DWORD p[10] = {0, (DWORD)size, (DWORD)size, (DWORD)level, (DWORD)level, (DWORD)level, 7, 0, 0, 0};
    const BYTE k[1] = {0x5a};
    AstroRunPattern("window", &ISgDriver::VG_SetPtnWindow, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x402978 FUN_00402978 (proposed AstroPtnWhiteWindow): window 250 x 250 at level 0xFF.
// The Open-failure message differs from the other pattern functions.
void CSgCtrl::AstroPtnWhiteWindow() {
    const DWORD p[10] = {0, 0xfa, 0xfa, 0xff, 0xff, 0xff, 7, 0, 0, 0};
    const BYTE k[1] = {0x5a};
    AstroRunPattern("window", &ISgDriver::VG_SetPtnWindow, p, sizeof p, k, 1, false, "SG COMMUNICATION ERROR");
}

// Original: 0x402c27 FUN_00402c27 (proposed AstroPtnCharacter80): character 0x80, size 0x10 x 0x10.
void CSgCtrl::AstroPtnCharacter80() {
    const DWORD p[5] = {1, 2, 0x80, 0x10, 0x10};
    const BYTE k[1] = {0x50};
    AstroRunPattern("character", &ISgDriver::VG_SetPtnCharacter, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x402eb0 FUN_00402eb0 (proposed AstroPtnCrossHatch30x24).
void CSgCtrl::AstroPtnCrossHatch30x24() {
    const DWORD p[2] = {0x30, 0x24};
    const BYTE k[2] = {0x51, 0x55};
    AstroRunPattern("crosshatch", &ISgDriver::VG_SetPtnCrossHatch, p, sizeof p, k, 2, false, kAstroError);
}

// Original: 0x403139 FUN_00403139 (proposed AstroPtnCrossHatch3Cx30).
void CSgCtrl::AstroPtnCrossHatch3Cx30() {
    const DWORD p[2] = {0x3c, 0x30};
    const BYTE k[2] = {0x51, 0x55};
    AstroRunPattern("crosshatch", &ISgDriver::VG_SetPtnCrossHatch, p, sizeof p, k, 2, false, kAstroError);
}

// Original: 0x4033c2 FUN_004033c2 (proposed AstroPtnCrossHatch10).
void CSgCtrl::AstroPtnCrossHatch10() {
    const DWORD p[2] = {0x10, 0x10};
    const BYTE k[2] = {0x51, 0x55};
    AstroRunPattern("crosshatch", &ISgDriver::VG_SetPtnCrossHatch, p, sizeof p, k, 2, false, kAstroError);
}

// Original: 0x40364b FUN_0040364b (proposed AstroPtnDot): dot pitch 0x19 x 0x19.
void CSgCtrl::AstroPtnDot() {
    const DWORD p[2] = {0x19, 0x19};
    const BYTE k[1] = {0x52};
    AstroRunPattern("dot", &ISgDriver::VG_SetPtnDot, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x4038c2 FUN_004038c2 (proposed AstroPtnColorBar): 12 of the record's 20 dwords are
// written (the rest is uninitialised stack in the original, 0 here); bars in order 7 3 6 2 5 1 4 0
// (white yellow cyan green magenta red blue black as RGB bit masks, likely).
void CSgCtrl::AstroPtnColorBar() {
    const DWORD p[20] = {0, 0x7d, 0x7d, 0, 7, 3, 6, 2, 5, 1, 4, 0};
    const BYTE k[1] = {0x57};
    AstroRunPattern("colorbar", &ISgDriver::VG_SetPtnColorBar, p, sizeof p, k, 1, false, kAstroError);
}

// Original: 0x403cc1 FUN_00403cc1 (proposed AstroPtnUserChar): loads an 18x18 glyph as user character
// 0xE0, then shows it as a character pattern.
// The glyph is 18 rows of 16 bytes, one byte per 4-pixel nibble column (UNSURE: exact bitmap format).
// DEVIATION: the original buffer is 0x400 bytes of which only the bytes below are written (the rest,
// and bytes 7..15 of most rows, are uninitialised stack); here unwritten bytes are 0.
void CSgCtrl::AstroPtnUserChar() {
    static const BYTE kRows[18][8] = {
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
        {0x03, 0x0f, 0x01, 0x0f, 0x00, 0x00, 0x00, 0x00},
        {0x04, 0x00, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x00, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x07, 0x0f, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x00, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x00, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x03, 0x0f, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x03, 0x0f, 0x00, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x03, 0x0f, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00},
        {0x04, 0x09, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00},
        {0x03, 0x0e, 0x03, 0x0f, 0x00, 0x00, 0x00, 0x00},
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    };
    BYTE bitmap[0x400] = {};
    for (int r = 0; r < 18; ++r) std::memcpy(&bitmap[r * 16], kRows[r], 8);

    if (VgFailed(m_drv.VG_Open())) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetUserCharacter(0xe0, bitmap, sizeof bitmap))) {
        m_host.MessageBox(kAstroError);   // ORIGINAL BUG: no VG_Close
        return;
    }
    BYTE keys[12];
    const BYTE k[1] = {0x50};
    int n = AstroBuildSignOn(keys, k, 1);
    const DWORD p[5] = {1, 2, 0xe0, 0x12, 0x12};
    m_drv.VG_SetPtnCharacter(0, p, sizeof p);
    if (VgFailed(m_drv.VG_ExeBufRAM())) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetPtnSignOn(keys, n))) { m_host.MessageBox(kAstroError); return; }
    m_drv.VG_Close();
}

// Original: 0x403b7f AstroSg_SelectProgram (wave 3). Dead code: no callers, no pointer to it in the image.
// Sends one 22-dword (18 written) pattern-select record as select 0 and select 1, then ExeBufRAM. Each failure shows
// "ASTRO SG  ERROR" (four separate copies of the text in the exe) and returns.
// ORIGINAL BUG: after a failure VG_Close is not called (same as the pattern functions).
void CSgCtrl::AstroSg_SelectProgram() {
    // Stack record ebp-0x60..-0x18. DEVIATION: dword 16 (ebp-0x20) is never written in the original
    // (uninitialised stack); 0 here.
    const DWORD sel[22] = {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0};
    if (VgFailed(m_drv.VG_Open())) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetPtnSelect(0, sel, sizeof sel))) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_SetPtnSelect(1, sel, sizeof sel))) { m_host.MessageBox(kAstroError); return; }
    if (VgFailed(m_drv.VG_ExeBufRAM())) { m_host.MessageBox(kAstroError); return; }
    m_drv.VG_Close();
}

} // namespace windas
