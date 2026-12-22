// IPatternGenerator implementations.
//
// SgPatternGenerator: the real SG layer (CSgCtrl) on top of an ISgDriver (the generator DLLs, or the
//   RecordingSgDriver). It also carries the SG half of SgSetSignalPatternRgb (0x435381), the procedure
//   step that changes signal/pattern/colour.
// LoggingPatternGenerator: the default for owners without a generator; it only records the requests.
#pragma once
#include "common/interfaces.h"
#include "sg/sg_ctrl.h"
#include "sg/sg_driver.h"
#include <functional>
#include <string>
#include <vector>

namespace windas {

class SgPatternGenerator : public IPatternGenerator {
public:
    // Supplies the model's timing record for a signal (timing) number; the model layer owns it
    // (CModel::SelectTiming + model data +0xfb8 in the original). Return false if unknown.
    using TimingProvider = std::function<bool(int signal, SgModelTiming& out)>;

    SgPatternGenerator(ISgDriver& driver, ISgHost& host) : m_ctrl(m_state, driver, host) {}

    // Registry SG_NAME / SG_PORT / SG_ISANO, then SgOpen + SgInit, as CWINDASDoc's constructor (0x444d08)
    // and the configuration dialog's OK (0x406b22) do.
    void Open(int sgName, int sgPort, int sgIsaNo);
    void Close();                                   // SgClose (exit 0x4451ad, reconfigure 0x406b22)
    void SetTimingProvider(TimingProvider p) { m_timing = std::move(p); }

    // Original: 0x435348 FUN_00435348 (proposed SgResetLastValues). Called from a dialog's OnInitDialog
    // (0x42e3e7, the procedure step dialog) so the next step resends everything.
    void ResetLastValues();

    // SG part of SgSetSignalPatternRgb (0x435381). 0xFF = leave unchanged. pattern 14 = IRE window 50 %
    // area at 100 %. rgb >= 10 = inverted colour rgb-10.
    // DEVIATION: the range checks and their message boxes, and the 0xC9 "model default signal" value,
    // stay in the procedure interpreter (prc area); this method expects validated values.
    void SetSignalPatternRgb(int signal, int pattern, int rgb);

    // IPatternGenerator: each call is SetSignalPatternRgb with the other two values 0xFF.
    void SetSignal(int signal) override { SetSignalPatternRgb(signal, 0xff, 0xff); }
    void SetPattern(int pattern) override { SetSignalPatternRgb(0xff, pattern, 0xff); }
    void SetColor(int color) override { SetSignalPatternRgb(0xff, 0xff, color); }

    CSgCtrl& Ctrl() { return m_ctrl; }
    SgState& State() { return m_state; }

private:
    SgState m_state;
    CSgCtrl m_ctrl;
    TimingProvider m_timing;
    SgModelTiming m_modelTiming{};
    bool m_haveModelTiming = false;
    // Last values sent; globals 0x460366 / 0x460364 / 0x460362 / 0x460360 in the original. They are .bss
    // (0) until 0x435348 sets them to 0xFFFF. DEVIATION: start at -1 (as after 0x435348) so a first
    // request for colour 0 is not mistaken for "unchanged".
    short m_lastSignal = -1, m_lastPattern = -1, m_lastRgb = -1, m_lastInverse = -1;
};

class LoggingPatternGenerator : public IPatternGenerator {
public:
    std::vector<std::string> log;   // "SetSignal(5)", "SetPattern(13)", "SetColor(3)"
    void SetSignal(int signal) override { log.push_back("SetSignal(" + std::to_string(signal) + ")"); }
    void SetPattern(int pattern) override { log.push_back("SetPattern(" + std::to_string(pattern) + ")"); }
    void SetColor(int color) override { log.push_back("SetColor(" + std::to_string(color) + ")"); }
};

} // namespace windas
