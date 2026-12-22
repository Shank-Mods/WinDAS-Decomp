// g_unusedModelNames: a static CString[8] at 0x45fef4, defined in ModelSelDlg.cpp in the original.
// It looks like an early, hard-coded model list ("<model>  <chassis>  Ver1.0  <maker>", two groups each
// ended by "END"). No code reads 0x45fef4: dead data, kept for completeness. The $E1..$E4 pattern is
// described in sg/sg_names.h.
#pragma once
#include <string>

namespace windas {

struct UnusedModelNameTable {
    std::string name[8];
    // Original: 0x42296f _StaticCtor_g_unusedModelNames
    UnusedModelNameTable();
    // Original: 0x4229fe _StaticDtor_g_unusedModelNames
    ~UnusedModelNameTable();
};

extern const UnusedModelNameTable g_unusedModelNames;   // 0x45fef4

} // namespace windas
