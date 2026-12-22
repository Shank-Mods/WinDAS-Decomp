// ECS port name table (see ecs_names.h). Literals as in windas.exe (.data 0x459684..0x4596b0).
#include "ecs/ecs_names.h"

namespace windas {

// Original: 0x405e16 _StaticCtor_g_ecsPortNames
EcsPortNameTable::EcsPortNameTable() {
    static const char* const init[10] = {"NON", "COM1", "COM2", "COM3", "COM4", "COM5", "END", "", "", ""};
    for (int i = 0; i < 10; ++i) name[i] = init[i];
}
// Original: 0x405ec3 _StaticDtor_g_ecsPortNames
EcsPortNameTable::~EcsPortNameTable() {}

// The global definition: its start-up/exit glue is the counterpart of $E1 and $E3.
// Original: 0x405e07 _StaticInit_g_ecsPortNames
// Original: 0x405eb1 _StaticAtexit_g_ecsPortNames
const EcsPortNameTable g_ecsPortNames;

} // namespace windas
