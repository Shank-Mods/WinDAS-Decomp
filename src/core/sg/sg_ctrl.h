// Pattern-generator ("SG") control layer: CSgCtrl and the SG_* globals of windas.exe.
//
// In the original, CSgCtrl (0x43eb40) is an empty stack object (vtable only) whose methods read and
// write globals in .data/.bss; every SG function constructs one on entry and destroys it on exit.
// DEVIATION: the globals live in SgState, and CSgCtrl holds references to that state, the driver
// (the generator DLLs) and the host (message boxes, Sleep, program folder). Function bodies follow the
// original one to one; each carries its address.
//
// Generator back ends, selected by SG_NAME (CSgCtrl::GetSgType, global 0x4606b8):
//   0 VG-819, 1 VG-819S, 2 VG-823, 3 VG-823DAS  -> Astro/Sony VG box over RS-232 (TRANSDLL.DLL)
//   4 VG-516, 5 VG-530                          -> VTG ISA card, pattern files in <exe>\SG (VTG32.DLL)
//   6 QD-801 ISA, 7 QD-801 232, 10 VG-802 PCI   -> Quantum Data (QDMGEN32.dll text commands)
//   8 MANUAL (operator sets the generator by hand), 9 eVilla (nothing is sent)
// Names: g_sgNames 0x45f888 (sg_names.h), static init 0x405b4f. Entry 11 is "END", 12..14 are empty.
#pragma once
#include "common/types.h"
#include "sg/sg_driver.h"
#include <string>

namespace windas {

// Timing block at 0x45e4f8 (0x80 bytes), filled from the current model timing by SgLoadTimingFromModel
// (0x43e95b) or with VGA 640x480 defaults by SgSetDefaultTiming (0x43f224). Field meanings are
// "likely": inferred from the default values and from how the three back ends format them.
struct SgTiming {
    char  signalName[16];  // +0x00 e.g. "VGA Graphics" (also passed to AstroSetPattern/QdSetPattern)
    char  resolution[16];  // +0x10 e.g. "640 x 480"
    int   modeNo;          // +0x20 QD "FMTN Mode%d" uses modeNo+1
    float dotClockMHz;     // +0x24 25.175
    float hFreqHz;         // +0x28 31469
    float hTotalUs;        // +0x2c 31.778
    float hBlankUs;        // +0x30 6.356
    float hFrontPorchUs;   // +0x34 0.636
    float hSyncUs;         // +0x38 3.813
    float hBackPorchUs;    // +0x3c 1.907
    float hActiveUs;       // +0x40 25.422
    float vFreqHz;         // +0x44 59.94
    int   vTotal;          // +0x48 525 lines
    int   vBlank;          // +0x4c 45
    int   vFrontPorch;     // +0x50 10
    int   vSync;           // +0x54 2
    int   vBackPorch;      // +0x58 33
    int   vActive;         // +0x5c 480
    int   syncOnGreen;     // +0x60 VTG file writes "G"; QD "SSST 3/5"
    int   separateSync;    // +0x64 VTG file writes "T" and both polarities
    int   compositeSync;   // +0x68 VTG file writes "C"; QD "SSST 2"
    int   hSyncNegative;   // +0x6c 0 = '+' in the VTG file
    int   vSyncNegative;   // +0x70
    int   unused74;        // +0x74 only SgSetDefaultTiming writes it (0); no reader found
    int   unused78;        // +0x78 only SgSetDefaultTiming writes it (0); no reader found
    int   interlace;       // +0x7c
};

// The model's timing record as SgLoadTimingFromModel reads it (CWINDASDoc model data + 0xfb8).
// Integers are 16-bit there; the copy widens them.
struct SgModelTiming {
    char  signalName[16];  // +0x00
    char  resolution[16];  // +0x10
    short modeNo;          // +0x20
    short pad22;           // +0x22 not copied
    float f[9];            // +0x24..+0x44, same order as SgTiming
    short v[12];           // +0x48..+0x5e: vTotal..vSyncNegative (11 values) then interlace
};

// Pattern selection at 0x45e5e8 (CSgCtrl::GetSgPatternState 0x43ec0a). Initial value {0, 3, 0}.
struct SgPatternState {
    int pattern = 0;   // +0 0..13 (SgPattern below); VTG also knows 15, 16
    int color = 3;     // +4 0 R, 1 G, 2 B, 3 RGB, 4 R+B, 5 R+G, 6 G+B
    int inverse = 0;   // +8 1 = inverted (Astro key 0x62, QD "IVER 1", VTG "DAS_I*.vtc")
};

// Pattern numbers. UNSURE: names are inferred from what each back end sends for the number
// (Astro function in AstroSetPattern 0x401000, QD image in QdSelectImage 0x439265, VTG DAS_P<n+1>.vtp).
// The back ends do not always agree (e.g. 4 is an Astro dot pattern but QD SMPTE133 colour bars).
enum SgPattern : int {
    SG_PTN_CROSSHATCH = 0,   // Astro crosshatch 0x40 x 0x40 ; QD hatch5x4 (Linearty if QD fw <= 2.982)
    SG_PTN_ME_CHAR = 1,      // Astro user character 0xE0 (18x18 glyph) ; QD MEMEPlus
    SG_PTN_GRAYSCALE = 2,    // Astro gray scale ; QD GRAYBAR
    SG_PTN_FLAT = 3,         // Astro character 0x7F (probably a solid block) ; QD FLAT
    SG_PTN_DOT = 4,          // Astro dot 0x19 x 0x19 ; QD SMPTE133
    SG_PTN_CHARACTER80 = 5,  // Astro character 0x80 ; QD Check_11
    SG_PTN_HATCH_30x24 = 6,  // Astro crosshatch 0x30 x 0x24 ; QD hatch4x3
    SG_PTN_HATCH_3Cx30 = 7,  // Astro crosshatch 0x3C x 0x30 ; QD hatch5x4
    SG_PTN_HATCH_10 = 8,     // Astro crosshatch 0x10 x 0x10 ; QD hatch24s
    SG_PTN_GRAY_WINDOW = 9,  // Astro window 100% level 0x55 ; QD FLATGRAY
    SG_PTN_RASTER = 10,      // Astro sign-on keys only ; QD RASTER
    SG_PTN_WHITE_WINDOW = 11,// Astro window 25% level 0xFF ; QD FREE_IRE with area 6 %, level 100 %
    SG_PTN_COLORBAR = 12,    // Astro colour bar ; QD SMPTE133
    SG_PTN_IRE_WINDOW = 13,  // window of ireArea % at ireLevel % (all back ends)
};

// Everything the original keeps in globals for the SG layer.
struct SgState {
    int sgType = 0;            // 0x4606b8 registry SG_NAME
    int sgPort = 0;            // 0x4606b4 registry SG_PORT (1..4 = COM1..4)
    int sgIsaNo = 0;           // 0x4606bc registry SG_ISANO (1..4 = ISA1..4)
    SgTiming timing{};         // 0x45e4f8 (initial .data value: "VGA Graphics", rest of defaults set at startup)
    SgPatternState pattern;    // 0x45e5e8
    int vtgCard = 1;           // 0x45e4f0 VTG card handle (.data initial value 1)
    short limitMsg = 0;        // 0x4606c0 show the "divided by 2" messages (set by OnDeb via 0x43f626)
    double qdVersion = 0.0;    // 0x4606c8 QD firmware version from "VERF?" (PCI only)
    int timingUnchanged = 0;   // 0x4606d0 1 = skip the timing upload, only change the pattern
    int colorUnchanged = 0;    // 0x4606d4 1 = colour/inverse unchanged
    short ireLevel = 0;        // 0x4606b0 IRE window level, percent
    short ireArea = 0;         // 0x4606b2 IRE window area, percent of the screen
    // QD IRE box scratch (written by QdSetPattern / QdIreBox)
    short qdHRes = 0;          // 0x460546 active pixels (QdCalcHPixels)
    short qdVRes = 0;          // 0x460544 active lines (timing.vActive)
    short qdBoxW = 0, qdBoxH = 0, qdBoxX = 0, qdBoxY = 0;  // 0x460536 0x46053a 0x460534 0x460538
    float qdBoxOffset = 0, qdBoxSize = 0;                  // 0x46053c 0x460540
    double qdArea = 0; float qdLevel = 0;                  // 0x4606a8 0x4606a0
};

// What the SG layer needs from the program around it.
class ISgHost {
public:
    virtual ~ISgHost() = default;
    virtual void MessageBox(const std::string& text) = 0;   // AfxMessageBox(text, 0, 0)
    virtual void Sleep(unsigned ms) = 0;                    // Win32 Sleep
    // Folder of windas.exe (GetModuleFileNameA up to the last '\'); VTG files go to <dir>\SG\.
    virtual std::string ModuleDir() = 0;
};

// Host that records messages and sleeps instead of showing/doing them (tests, headless use).
class RecordingSgHost : public ISgHost {
public:
    std::vector<std::string> messages;
    unsigned totalSleepMs = 0;
    std::string moduleDir = ".";
    void MessageBox(const std::string& text) override { messages.push_back(text); }
    void Sleep(unsigned ms) override { totalSleepMs += ms; }
    std::string ModuleDir() override { return moduleDir; }
};

class CSgCtrl {
public:
    // The original CSgCtrl (vtable 0x451ffc) is an empty object over the SG globals: its ctor/dtor only
    // store the vtable. Here it binds the state, driver and host that stand in for those globals.
    // Original: 0x43eb40 CSgCtrl::CSgCtrl
    CSgCtrl(SgState& state, ISgDriver& driver, ISgHost& host) : m_s(state), m_drv(driver), m_host(host) {}
    CSgCtrl(const CSgCtrl&) = default;
    // Original: 0x43eb57 CSgCtrl::~CSgCtrl
    // Original: 0x43f640 (compiler-generated: scalar deleting destructor, vtable 0x451ffc slot 0: call ~CSgCtrl; if (flags & 1) operator delete)
    ~CSgCtrl() = default;

    // ---- accessors (0x43eb6b..0x43ec0a, 0x43f626) ----
    short GetSgType() const;                 // 0x43eb6b
    void SetSgName(int sgType);              // 0x43eb7c (registry SG_NAME)
    void SetSgPort(int port);                // 0x43eb91 (registry SG_PORT)
    void SetSgIsaNo(int isaNo);              // 0x43eba6 (registry SG_ISANO)
    void SetSgInverse(int inverse);          // 0x43ebbb
    void SetSgColor(int color);              // 0x43ebd0
    void SetSgPattern(int pattern);          // 0x43ebe5
    SgTiming& GetSgTiming();                 // 0x43ebfa
    SgPatternState& GetSgPatternState();     // 0x43ec0a
    void SetSgLimitMsg(short on);            // 0x43f626

    // ---- generator session ----
    int SgOpen();                            // 0x43ec1a
    int SgClose();                           // 0x43ef24
    void SgOutput();                         // 0x43efa8: send timing (if changed) + pattern
    void SgInit();                           // 0x43f198: default timing + pattern, then SgOutput
    void SgSetDefaultTiming();               // 0x43f224
    int SgCheckTiming();                     // 0x43f343
    int SgLoadTimingFromModel(const SgModelTiming& model);  // 0x43e95b

    // ---- Astro / Sony VG (TRANSDLL.DLL), sg_astro.cpp ----
    int AstroSetPattern(const SgTiming& t);  // 0x401000
    int AstroSetTiming(const SgTiming& t);   // 0x401156
    void AstroPtnCrossHatch40();             // 0x4019d1
    void AstroPtnCharacter7F();              // 0x401c5a
    void AstroPtnGrayScale();                // 0x401ee3
    void AstroPtnRaster();                   // 0x4021c3
    void AstroPtnGrayWindow();               // 0x4023cf
    void AstroPtnIreWindow();                // 0x40267e
    void AstroPtnWhiteWindow();              // 0x402978
    void AstroPtnCharacter80();              // 0x402c27
    void AstroPtnCrossHatch30x24();          // 0x402eb0
    void AstroPtnCrossHatch3Cx30();          // 0x403139
    void AstroPtnCrossHatch10();             // 0x4033c2
    void AstroPtnDot();                      // 0x40364b
    void AstroPtnColorBar();                 // 0x4038c2
    void AstroPtnUserChar();                 // 0x403cc1
    void AstroSg_SelectProgram();            // 0x403b7f (dead code in the original)

    // ---- Quantum Data (QDMGEN32.dll), sg_qd.cpp ----
    int QdSetPattern(SgTiming& t);           // 0x438972 (returns 1 or the QD "FMTG?" status)
    void QdSetTiming(SgTiming& t);           // 0x438ba0
    void QdSelectImage();                    // 0x439265
    void QdSetInverse();                     // 0x439460
    void QdCalcHPixels(const SgTiming& t, short out[4]);  // 0x4394d9
    void QdIreBox();                         // 0x4395a4
    // Unused image builders (dead code in the original; wave 3)
    void QdSg_TestImageStub();               // 0x438930
    void QdSg_TestImage2();                  // 0x43978e
    void QdSg_Image4x3Linearity();           // 0x439808
    void QdSg_Image5x4Linearity();           // 0x439954
    void QdSg_Image6PctWhite();              // 0x439ad8
    void QdSg_Image24x24();                  // 0x439b4f

    // ---- VTG card (VTG32.DLL + pattern files), sg_vtg.cpp ----
    int VtgSetPattern();                     // 0x440480 (returns 1 on failure)
    void VtgWriteTimingFile();               // 0x44174a <dir>\SG\DAS_VTG.vtt
    void VtgWriteBoxFile();                  // 0x44102a <dir>\SG\DAS_BOX.vtp
    void VtgWriteIreColorFile();             // 0x4413b9 <dir>\SG\DAS_IRE.vtc

private:
    // DEVIATION: the original repeats this block inline in every Astro pattern function.
    int AstroBuildSignOn(BYTE keys[12], const BYTE* ptnKeys, int nPtnKeys) const;
    void AstroRunPattern(const char* what, int (ISgDriver::*setPtn)(int, const void*, std::size_t),
                         const void* data, std::size_t size, const BYTE* ptnKeys, int nPtnKeys,
                         bool checkSetPtn, const char* openFailMsg);
    std::string SgDir() const;

    SgState& m_s;
    ISgDriver& m_drv;
    ISgHost& m_host;
};

// MSVC6 _ftol: truncation toward zero (the x87 control word is switched to chop).
inline int SgFtol(double v) { return (int)v; }

} // namespace windas
