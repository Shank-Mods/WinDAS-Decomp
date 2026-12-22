// SG name tables (see sg_names.h). Literals byte for byte as in windas.exe (.data 0x4595c0..0x459680).
#include "sg/sg_names.h"

namespace windas {

// Original: 0x405b4f _StaticCtor_g_sgNames
SgNameTable::SgNameTable() {
    static const char* const init[15] = {
        "VG-819", "VG-819S", "VG-823", "VG-823DAS", "VG-516", "VG-530", "QD-801_ISA", "QD-801_232",
        "MANUAL", "eVilla", "VG-802_PCI", "END", "", "", "",
    };
    for (int i = 0; i < 15; ++i) name[i] = init[i];
}
// Original: 0x405c47 _StaticDtor_g_sgNames (the 15 strings are destroyed in reverse order, as there)
SgNameTable::~SgNameTable() {}

// Original: 0x405c6e _StaticCtor_g_sgPortNames
SgPortNameTable::SgPortNameTable() {
    static const char* const init[10] = {"NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", ""};
    for (int i = 0; i < 10; ++i) name[i] = init[i];
}
// Original: 0x405d1b _StaticDtor_g_sgPortNames
SgPortNameTable::~SgPortNameTable() {}

// Original: 0x405d42 _StaticCtor_g_sgIsaNames
SgIsaNameTable::SgIsaNameTable() {
    static const char* const init[10] = {"NON", "ISA1", "Default", "ISA3", "ISA4", "END", "", "", "", ""};
    for (int i = 0; i < 10; ++i) name[i] = init[i];
}
// Original: 0x405def _StaticDtor_g_sgIsaNames
SgIsaNameTable::~SgIsaNameTable() {}

// The global definitions: the compiler-generated start-up/exit glue of these lines is the counterpart
// of $E1 (construct + register) and $E3 (_onexit of the destructor).
// Original: 0x405b40 _StaticInit_g_sgNames
// Original: 0x405c35 _StaticAtexit_g_sgNames
const SgNameTable g_sgNames;
// Original: 0x405c5f _StaticInit_g_sgPortNames
// Original: 0x405d09 _StaticAtexit_g_sgPortNames
const SgPortNameTable g_sgPortNames;
// Original: 0x405d33 _StaticInit_g_sgIsaNames
// Original: 0x405ddd _StaticAtexit_g_sgIsaNames
const SgIsaNameTable g_sgIsaNames;

} // namespace windas
