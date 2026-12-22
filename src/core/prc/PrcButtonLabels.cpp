#include "prc/PrcButtonLabels.h"

namespace windas {
namespace prc {

// Original: 0x42d3ed InitPrcButtonLabels
PrcButtonLabels::PrcButtonLabels() {
    // Literals as in windas.exe (.data 0x45bab8..0x45bb68), in the original's order.
    static const char* const init[24] = {
        "NON", "OK", "CANCEL", "READJUST", "FAIL_INFO", "TEST", "BYPASS", "CONTINUE", "VERIFY",
        "MAGENTA", "WHITE", "PIN", "KEY", "TILT", "OTHER", "LCC", "ADJUST", "PREVIOUS", "RED",
        "GREEN", "BLUE", "NEXT", "HIGH", "LOW",
    };
    for (int i = 0; i < 24; ++i) label[i] = init[i];
}

// Original: 0x42d56c _StaticDtor_g_prcButtonLabels
PrcButtonLabels::~PrcButtonLabels() {}

// The global definition: its start-up/exit glue is the counterpart of $E1 and $E3.
// Original: 0x42d3de _StaticInit_g_prcButtonLabels
// Original: 0x42d55a _StaticAtexit_g_prcButtonLabels
const PrcButtonLabels g_prcButtonLabels;

// Original: 0x43510b SignExtend8
unsigned SignExtend8(unsigned v) {
    if (v & 0x80) v = (v & 0x7f) - 0x80;
    return v;
}

} // namespace prc
} // namespace windas
