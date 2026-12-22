// CSgCtrl: SG accessors, open/close, output dispatcher, timing defaults and limit check.
#include "sg/sg_ctrl.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace windas {

static_assert(sizeof(SgTiming) == 0x80, "SgTiming must match the 0x80-byte block at 0x45e4f8");
static_assert(sizeof(SgModelTiming) == 0x60, "SgModelTiming covers model data +0xfb8..+0x1017");

namespace {
// SG limit table at 0x45e578, 10 bytes per SG type (index = SG_NAME). Read by SgCheckTiming:
// [0] max dot clock MHz, [1] max H frequency kHz, [2] max V frequency (see ORIGINAL BUG in
// SgCheckTiming). [3] and [4] (2048/4096, 9000/9000) are not read by any function found. UNSURE: their meaning.
const short kSgLimits[12][5] = {
    {300, 130, 200, 2048, 4096}, {240, 130, 200, 2048, 4096}, {250, 130, 200, 2048, 4096},
    {250, 130, 200, 2048, 4096}, {155, 250, 200, 2048, 4096}, {300, 250, 200, 2048, 4096},
    {250, 130, 200, 2048, 4096}, {250, 130, 200, 2048, 4096}, {500, 800, 800, 9000, 9000},
    {500, 800, 800, 9000, 9000}, {250, 130, 200, 2048, 4096}, {0, 0, 0, 3, 0},
};

float FloatFromBits(DWORD bits) { float f; std::memcpy(&f, &bits, 4); return f; }

bool VgFailed(int r) { return (signed char)r != 0; }   // callers test only the low byte
} // namespace

// Original: 0x43eb6b CSgCtrl::GetSgType
short CSgCtrl::GetSgType() const { return (short)m_s.sgType; }
// Original: 0x43eb7c CSgCtrl::SetSgName
void CSgCtrl::SetSgName(int sgType) { m_s.sgType = sgType; }
// Original: 0x43eb91 CSgCtrl::SetSgPort
void CSgCtrl::SetSgPort(int port) { m_s.sgPort = port; }
// Original: 0x43eba6 CSgCtrl::SetSgIsaNo
void CSgCtrl::SetSgIsaNo(int isaNo) { m_s.sgIsaNo = isaNo; }
// Original: 0x43ebbb FUN_0043ebbb (proposed CSgCtrl::SetSgInverse; writes 0x45e5f0)
void CSgCtrl::SetSgInverse(int inverse) { m_s.pattern.inverse = inverse; }
// Original: 0x43ebd0 FUN_0043ebd0 (proposed CSgCtrl::SetSgColor; writes 0x45e5ec)
void CSgCtrl::SetSgColor(int color) { m_s.pattern.color = color; }
// Original: 0x43ebe5 FUN_0043ebe5 (proposed CSgCtrl::SetSgPattern; writes 0x45e5e8)
void CSgCtrl::SetSgPattern(int pattern) { m_s.pattern.pattern = pattern; }
// Original: 0x43ebfa FUN_0043ebfa (proposed CSgCtrl::GetSgTiming; returns 0x45e4f8)
SgTiming& CSgCtrl::GetSgTiming() { return m_s.timing; }
// Original: 0x43ec0a FUN_0043ec0a (proposed CSgCtrl::GetSgPatternState; returns 0x45e5e8)
SgPatternState& CSgCtrl::GetSgPatternState() { return m_s.pattern; }
// Original: 0x43f626 FUN_0043f626 (proposed SgSetLimitMsg; only caller is the Debug ON/OFF button 0x444487)
void CSgCtrl::SetSgLimitMsg(short on) { m_s.limitMsg = on; }

// Original: 0x43ec1a FUN_0043ec1a (proposed SgOpen). Called at startup (CWINDASDoc ctor 0x444d08) and
// after the configuration dialog's OK (0x406b22). Always returns 1, even after an error message.
int CSgCtrl::SgOpen() {
    int status;
    switch (m_s.sgType) {
    case 0: case 1: case 2: case 3:
        if (m_s.sgPort == 0) {
            m_host.MessageBox(" Astro SG is not used. Please check configuration ! ");
        } else {
            if (VgFailed(m_drv.VG_SelectTransWay(0))) {
                m_host.MessageBox("ASTRO SG PORT SETUP ERROR");
                return 1;
            }
            // UNSURE: argument meaning. 0x2580 = 9600 baud; 7 is probably the data-bit count; port = SG_PORT.
            if (VgFailed(m_drv.VG_SelectSeriConfig(0x2580, 7, 0, 0, m_s.sgPort))) {
                m_host.MessageBox("ASTRO SG PORT SETUP ERROR");
                return 1;
            }
            if (VgFailed(m_drv.VG_SelectDevice(1, 3))) {
                m_host.MessageBox("ASTRO SG PANEL ROM SETUP ERROR");
                return 1;
            }
            if (VgFailed(m_drv.VG_Open())) {
                m_host.MessageBox("ASTRO SG PORT SETUP ERROR");
                return 1;
            }
            m_drv.VG_Close();
        }
        break;
    case 4: case 5:
        m_s.vtgCard = (signed char)m_drv.VTG_OpenCard(m_s.vtgCard);
        if (m_s.vtgCard == -1)
            m_host.MessageBox(" VG516.530 is NG. Please check condition ! ");
        break;
    case 6: {
        static const char* const kIsa[] = {"ISA1", "ISA2", "ISA3", "ISA4"};
        if (m_s.sgIsaNo == 0) {
            m_host.MessageBox(" QD801GF-ISA is not used. Please check configuration ! ");
            // ORIGINAL BUG: the status local is never set on this path but is tested below, so the
            // original may also show the "is NG" box depending on stack garbage. DEVIATION: treated as 0.
            status = 0;
        } else if (m_s.sgIsaNo >= 1 && m_s.sgIsaNo <= 4) {
            status = m_drv.port_open(kIsa[m_s.sgIsaNo - 1]);
        } else {
            status = 0;
        }
        if (status != 0)
            m_host.MessageBox(" QD801GF-ISA is NG. Please check condition ! ");
        break;
    }
    case 7: {
        static const char* const kCom[] = {"COM1", "COM2", "COM3", "COM4"};
        if (m_s.sgPort == 0) {
            m_host.MessageBox(" QD801GF-232 is not used. Please check configuration ! ");
            status = 0;   // ORIGINAL BUG: uninitialised, as in case 6. DEVIATION: treated as 0.
        } else if (m_s.sgPort >= 1 && m_s.sgPort <= 4) {
            status = m_drv.port_open(kCom[m_s.sgPort - 1]);
        } else {
            status = 0;
        }
        if (status != 0)
            m_host.MessageBox(" QD801GF-232 is NG. Please check condition ! ");
        break;
    }
    case 10:
        if (m_drv.port_open("PCI1") < 1) {
            std::string reply;
            m_drv.port_command("VERF?", reply);
            m_s.qdVersion = std::atof(reply.c_str());
        } else {
            m_host.MessageBox(" QD PCI Cards will be inaccessable ");
        }
        break;
    default:
        break;
    }
    return 1;
}

// Original: 0x43ef24 FUN_0043ef24 (proposed SgClose). Called before re-opening (0x406b22) and at exit (0x4451ad).
// Astro boxes are opened and closed around every command, so there is nothing to close for types 0..3.
int CSgCtrl::SgClose() {
    switch (m_s.sgType - 4) {
    case 0: case 1:                       // VG-516/530
        m_s.vtgCard = m_drv.VTG_CloseCard(m_s.vtgCard);
        break;
    case 2: case 3:                       // QD-801 ISA / 232
        m_drv.port_close();
        m_host.Sleep(1000);
        break;
    case 6:                               // VG-802 PCI (QD)
        m_drv.port_close();
        m_host.Sleep(1000);
        break;
    default:
        break;
    }
    return 1;
}

// Original: 0x43efa8 FUN_0043efa8 (proposed SgOutput). Sends the current timing (unless timingUnchanged)
// and pattern to the configured generator. Callers: SgSetSignalPatternRgb 0x435381, ExecStep 0x4302e2,
// the SG control dialogs (0x40754d..0x40808d), SgInit and others (see docs/rebuild_sg.md).
void CSgCtrl::SgOutput() {
    if (m_s.sgType == 9)
        return;
    if (SgCheckTiming() == 0)
        return;
    switch (m_s.sgType) {
    case 0: case 1: case 2: case 3:
        AstroSetPattern(m_s.timing);
        break;
    case 4: case 5:
        VtgWriteTimingFile();
        if ((short)VtgSetPattern() == 1)
            m_host.MessageBox(" VTG File is nothing ! ");
        break;
    case 6: case 7: case 10: {
        // The original has two identical copies of this block (cases 6/7 and case 10).
        short r = (short)QdSetPattern(m_s.timing);
        if (r != 1) {
            char msg[96];
            if (r == 0x82b)
                std::snprintf(msg, sizeof msg, " Quntum SG can't set the timing ! \nHtot is not even.");
            else
                std::snprintf(msg, sizeof msg, " Quntum SG can't set the timing ! \nStatus = %4d", (int)r);
            m_host.MessageBox(msg);
        }
        break;
    }
    case 8:
        return;                           // MANUAL: no Sleep
    default:
        break;
    }
    m_host.Sleep(500);
}

// Original: 0x43f198 FUN_0043f198 (proposed SgInit). Callers: CWINDASDoc ctor, config OK 0x406b22,
// 0x408257, 0x413e63, 0x42d1bc.
void CSgCtrl::SgInit() {
    m_s.timingUnchanged = 0;
    m_s.colorUnchanged = 0;
    m_s.pattern.pattern = 0;
    m_s.pattern.color = 3;
    m_s.pattern.inverse = 0;
    SgSetDefaultTiming();
    SgOutput();
}

// Original: 0x43f224 FUN_0043f224 (proposed SgSetDefaultTiming): VGA 640x480 @ 59.94 Hz.
void CSgCtrl::SgSetDefaultTiming() {
    SgTiming& t = m_s.timing;
    std::strcpy(t.signalName, "VGA Graphics");
    std::strcpy(t.resolution, "640 x 480");
    t.modeNo = 1;
    t.dotClockMHz   = FloatFromBits(0x41c96666);  // 25.175
    t.hFreqHz       = FloatFromBits(0x46f5da00);  // 31469.0
    t.hTotalUs      = FloatFromBits(0x41fe3958);  // 31.778
    t.hBlankUs      = FloatFromBits(0x40cb645a);  // 6.356
    t.hFrontPorchUs = FloatFromBits(0x3f22d0e5);  // 0.636
    t.hSyncUs       = FloatFromBits(0x40740831);  // 3.813
    t.hBackPorchUs  = FloatFromBits(0x3ff41893);  // 1.907
    t.hActiveUs     = FloatFromBits(0x41cb6042);  // 25.422
    t.vFreqHz       = FloatFromBits(0x426fc28f);  // 59.94
    t.vTotal = 525; t.vBlank = 45; t.vFrontPorch = 10; t.vSync = 2; t.vBackPorch = 33; t.vActive = 480;
    t.syncOnGreen = 0; t.separateSync = 1; t.compositeSync = 0;
    t.hSyncNegative = 0; t.vSyncNegative = 0; t.unused74 = 0; t.unused78 = 0; t.interlace = 0;
}

// Original: 0x43f343 FUN_0043f343 (proposed SgCheckTiming). Returns 0 if the generator cannot make the
// timing (message shown), 1 otherwise. May halve the dot clock and may rescale the horizontal timing.
int CSgCtrl::SgCheckTiming() {
    SgTiming& t = m_s.timing;
    const short* lim = kSgLimits[m_s.sgType];   // UNSURE: no bounds check in the original either (types 0..11 exist)
    if ((short)SgFtol((double)t.dotClockMHz + 1.0) > lim[0]) {
        if (m_s.limitMsg != 0)
            m_host.MessageBox("SG can't set this Timing .\nConvert :somedata devided by 2 !");
        t.dotClockMHz = t.dotClockMHz / 2.0f;
    }
    if ((short)SgFtol((double)t.dotClockMHz + 1.0) > lim[0]) {
        if (m_s.limitMsg != 0)
            m_host.MessageBox("SG can't set this Timing .\nConvert :somedata devided by 2(4) !");
        t.dotClockMHz = t.dotClockMHz / 2.0f;
    }
    if ((short)SgFtol((double)t.hFreqHz / 1000.0) > lim[1]) {
        m_host.MessageBox("SG can't set this Timing. >> [HFre]");
        return 0;
    }
    // ORIGINAL BUG: the V frequency (Hz, e.g. 59.94) is divided by 1000 like the H frequency, so this test
    // compares 0 against 200/800 and never fires.
    if ((short)SgFtol((double)t.vFreqHz / 1000.0) > lim[2]) {
        m_host.MessageBox("SG can't set this Timing. >> [VFre]");
        return 0;
    }
    // Total pixels per line. If odd, drop one pixel and rescale every horizontal value to the new pixel
    // period so the total becomes even (QD rejects odd totals: status 0x82b "Htot is not even").
    short n = (short)SgFtol((double)t.dotClockMHz / ((double)t.hFreqHz / 1000.0) * 1000.0 + 0.5);
    if (n % 2 == 1) {
        float pix = (float)((double)t.hTotalUs / (double)n);
        short cTot   = (short)SgFtol((double)t.hTotalUs / pix + 0.5);
        short cBlank = (short)SgFtol((double)t.hBlankUs / pix + 0.5);
        short cFp    = (short)SgFtol((double)t.hFrontPorchUs / pix + 0.5);
        short cSync  = (short)SgFtol((double)t.hSyncUs / pix + 0.5);
        short cBp    = (short)SgFtol((double)t.hBackPorchUs / pix + 0.5);
        short cAct   = (short)SgFtol((double)t.hActiveUs / pix + 0.5);
        short newTot = (short)(cTot - 1);
        short newAct = (short)(cAct - 1);
        t.dotClockMHz = (float)((double)newTot * (double)t.hFreqHz / 1000000.0 + 0.0005);
        float newPix = (float)(1.0 / (double)t.hFreqHz / (double)newTot * 1000000.0);
        t.hTotalUs      = (float)(newTot * (double)newPix);
        t.hBlankUs      = (float)(cBlank * (double)newPix);
        t.hFrontPorchUs = (float)(cFp * (double)newPix);
        t.hSyncUs       = (float)(cSync * (double)newPix);
        t.hBackPorchUs  = (float)(cBp * (double)newPix);
        t.hActiveUs     = (float)(newAct * (double)newPix);
        // The original runs the x87 at 53-bit precision (_controlfp(_PC_53, _MCW_PC) in the CRT startup at
        // 0x449ff0), so these double expressions give the same results (checked op by op, docs/fp_audit.md).
    }
    return 1;
}

// Original: 0x43e95b FUN_0043e95b (proposed SgLoadTimingFromModel).
// DEVIATION: the original reads the current model's timing at (model data 0x46067c) + 0xfb8; here the
// caller passes that record.
int CSgCtrl::SgLoadTimingFromModel(const SgModelTiming& m) {
    SgTiming& t = m_s.timing;
    t.modeNo = m.modeNo;
    std::strcpy(t.signalName, m.signalName);   // ORIGINAL BUG (potential): unbounded strcpy of 16-byte fields
    std::strcpy(t.resolution, m.resolution);
    float* dst = &t.dotClockMHz;
    for (int i = 0; i < 9; ++i) dst[i] = m.f[i];
    int* iv = &t.vTotal;                     // vTotal..vSyncNegative are contiguous ints
    for (int i = 0; i < 11; ++i) iv[i] = m.v[i];
    t.interlace = m.v[11];
    return 1;
}

std::string CSgCtrl::SgDir() const { return m_host.ModuleDir(); }

} // namespace windas
