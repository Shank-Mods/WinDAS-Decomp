// Small globals and helpers of ProcStepDlg.cpp (CStepDlg's translation unit) rebuilt in wave 3:
// the procedure button label table g_prcButtonLabels and the third copy of SignExtend8.
#pragma once
#include <string>

namespace windas {
namespace prc {

// g_prcButtonLabels: static CString[24] at 0x46009c. Index = the button id a .prc step stores; the
// procedure dialog shows label[id] on each of its buttons (ShowButtons). Defined in ProcStepDlg.cpp in
// the original as a global CString array, so VC6 emits the $E1..$E4 quartet (see sg/sg_names.h); its
// $E2 constructor got the name InitPrcButtonLabels.
struct PrcButtonLabels {
    std::string label[24];
    // Original: 0x42d3ed InitPrcButtonLabels
    PrcButtonLabels();
    // Original: 0x42d56c _StaticDtor_g_prcButtonLabels
    ~PrcButtonLabels();
};

extern const PrcButtonLabels g_prcButtonLabels;   // 0x46009c

// Original: 0x43510b SignExtend8 (copy 3, used by SetupSliders 0x434682; a CStepDlg __thiscall member
// in the original that ignores `this`)
// `if (v & 0x80) v = (v & 0x7f) - 0x80;` on an unsigned value: 0x80..0xff become -128..-1, other bits of
// a wider value are dropped only in that case (same body as 0x413939 and 0x416e60).
unsigned SignExtend8(unsigned v);

} // namespace prc
} // namespace windas
