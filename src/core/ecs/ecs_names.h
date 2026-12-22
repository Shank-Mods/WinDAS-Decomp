// g_ecsPortNames: the ECS (monitor) COM port names of the configuration dialog, a static CString[10] at
// 0x45f810 defined in ConfigDlg.cpp in the original (CConfigDlg::OnInitDialog 0x406327 fills the
// "Ecs Port" combo from it up to "END"; index = ECS_PORT). See sg/sg_names.h for the $E1..$E4 pattern.
// Entries 7..9 are CStrings built from zeroed .bss words (0x45f8ec/f0/f4), i.e. "".
#pragma once
#include <string>

namespace windas {

struct EcsPortNameTable {
    std::string name[10];
    // Original: 0x405e16 _StaticCtor_g_ecsPortNames
    EcsPortNameTable();
    // Original: 0x405ec3 _StaticDtor_g_ecsPortNames
    ~EcsPortNameTable();
};

extern const EcsPortNameTable g_ecsPortNames;   // 0x45f810

} // namespace windas
