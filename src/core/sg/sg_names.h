// The three SG name tables of the configuration dialog (static CString arrays defined in ConfigDlg.cpp
// in the original, read by CConfigDlg::OnInitDialog 0x406327 to fill its combo boxes, up to "END").
//
// Each table is a global CString array in the original. VC6 emits four functions for such a definition:
// $E1 _StaticInit (calls $E2 and $E3, listed in .CRT$XCU), $E2 _StaticCtor (constructs the elements
// from the literals), $E3 _StaticAtexit (registers $E4 with _onexit) and $E4 _StaticDtor (destroys the
// array through the eh vector destructor iterator 0x449cb2). Here the table is a struct with the
// literals in its constructor; its global definition (sg_names.cpp) is what produces $E1/$E3.
//
// The trailing empty entries are CStrings constructed from 4-byte .bss words right after each array
// (e.g. 0x45f8c4/c8/cc for g_sgNames): zero at start-up, so "". UNSURE: what those words are in the
// source (separate empty char arrays?); nothing writes them before the static initialisers run.
#pragma once
#include <string>

namespace windas {

// g_sgNames, CString[15] at 0x45f888: index = SG_NAME (see sg_ctrl.h), then "END", then 3 x "".
struct SgNameTable {
    std::string name[15];
    // Original: 0x405b4f _StaticCtor_g_sgNames
    SgNameTable();
    // Original: 0x405c47 _StaticDtor_g_sgNames
    ~SgNameTable();
};

// g_sgPortNames, CString[10] at 0x45f860: "NON", "COM1".."COM5", "END", 3 x "" (index = SG_PORT).
struct SgPortNameTable {
    std::string name[10];
    // Original: 0x405c6e _StaticCtor_g_sgPortNames
    SgPortNameTable();
    // Original: 0x405d1b _StaticDtor_g_sgPortNames
    ~SgPortNameTable();
};

// g_sgIsaNames, CString[10] at 0x45f838: "NON", "ISA1", "Default", "ISA3", "ISA4", "END", 4 x ""
// (index = SG_ISANO; entry 2 reads "Default", not "ISA2").
struct SgIsaNameTable {
    std::string name[10];
    // Original: 0x405d42 _StaticCtor_g_sgIsaNames
    SgIsaNameTable();
    // Original: 0x405def _StaticDtor_g_sgIsaNames
    ~SgIsaNameTable();
};

extern const SgNameTable g_sgNames;          // 0x45f888
extern const SgPortNameTable g_sgPortNames;  // 0x45f860
extern const SgIsaNameTable g_sgIsaNames;    // 0x45f838

} // namespace windas
