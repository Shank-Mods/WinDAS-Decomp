// Dead model-name table (see model_names.h). Literals byte for byte (.data 0x45ae4c..0x45af40); the
// fixed-width columns are padded with spaces, each entry 36 characters long.
#include "data/model_names.h"

namespace windas {

// Original: 0x42296f _StaticCtor_g_unusedModelNames
UnusedModelNameTable::UnusedModelNameTable() {
    static const char* const init[8] = {
        "CPD-G200(U/C)  D99     Ver1.0  SONY ",
        "CPD-G200(AEP)  D99     Ver1.0  SONY ",
        "CPD-G500       G1      Ver1.0  SONY ",
        "CPD-G400       F99     Ver1.0  SONY ",
        "END",
        "CPD-E200       D99C    Ver1.0  SONY ",
        "OEM-MODEL      D99     Ver1.0  OEM  ",
        "END",
    };
    for (int i = 0; i < 8; ++i) name[i] = init[i];
}
// Original: 0x4229fe _StaticDtor_g_unusedModelNames
UnusedModelNameTable::~UnusedModelNameTable() {}

// The global definition: its start-up/exit glue is the counterpart of $E1 and $E3.
// Original: 0x422960 _StaticInit_g_unusedModelNames
// Original: 0x4229ec _StaticAtexit_g_unusedModelNames
const UnusedModelNameTable g_unusedModelNames;

} // namespace windas
