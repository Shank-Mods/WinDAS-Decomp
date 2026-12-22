// SgPatternGenerator: IPatternGenerator over CSgCtrl.
#include "sg/sg_pattern_generator.h"

namespace windas {

void SgPatternGenerator::Open(int sgName, int sgPort, int sgIsaNo) {
    // Same sequence as CWINDASDoc::CWINDASDoc (0x444d08) after reading the registry.
    m_ctrl.SetSgName(sgName);
    m_ctrl.SetSgPort(sgPort);
    m_ctrl.SetSgIsaNo(sgIsaNo);
    m_ctrl.SgOpen();
    m_ctrl.SgInit();
}

void SgPatternGenerator::Close() { m_ctrl.SgClose(); }

// Original: 0x435348 FUN_00435348
void SgPatternGenerator::ResetLastValues() {
    m_lastSignal = m_lastPattern = m_lastRgb = m_lastInverse = (short)0xffff;
    m_state.timingUnchanged = 0;
}

// SG half of 0x435381 SgSetSignalPatternRgb (see the header for what was left out).
void SgPatternGenerator::SetSignalPatternRgb(int signal, int pattern, int rgb) {
    bool changed = false;
    m_state.timingUnchanged = 1;
    m_state.colorUnchanged = 1;
    if (signal != 0xff && m_lastSignal != signal) {
        m_lastSignal = (short)signal;
        // Original: CModel::SelectTiming(model, signal) makes it the current model timing.
        if (m_timing && m_timing(signal, m_modelTiming))
            m_haveModelTiming = true;
        m_state.timingUnchanged = 0;
        changed = true;
    }
    if (pattern != 0xff) {
        if (pattern == 0xe) {
            m_state.ireArea = 0x32;
            m_state.ireLevel = 100;
            m_lastPattern = (short)pattern;
            m_state.pattern.pattern = 0xd;
            changed = true;
        } else if (m_lastPattern != pattern) {
            m_lastPattern = (short)pattern;
            m_state.pattern.pattern = pattern;
            changed = true;
        }
    }
    if (rgb != 0xff) {
        short inverse = (short)(rgb > 9);
        if (inverse) rgb -= 10;
        if (m_lastRgb != rgb) {
            m_lastRgb = (short)rgb;
            m_state.pattern.color = rgb;
            m_state.colorUnchanged = 0;
            changed = true;
        }
        if (m_lastInverse != inverse) {
            m_lastInverse = inverse;
            m_state.pattern.inverse = inverse;
            m_state.colorUnchanged = 0;
            changed = true;
        }
    }
    if (changed) {
        // Original: SgLoadTimingFromModel (0x43e95b) from the current model timing, then SgOutput.
        // Without a model timing the SG keeps its current (default VGA) timing.
        if (m_haveModelTiming)
            m_ctrl.SgLoadTimingFromModel(m_modelTiming);
        m_ctrl.SgOutput();
        // Original: if GetSgType() == 8 (MANUAL) it shows CManualSgDlg so the operator sets the generator
        // by hand, then calls 0x405026. UI only; not part of the core.
    }
}

} // namespace windas
