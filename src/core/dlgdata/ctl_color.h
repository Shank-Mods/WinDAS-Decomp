// The OnCtlColor result type shared by the dialog logic of both dialog areas (dlgdata includes it from
// dlg_common.h, dlgpreset from preset_dlg_common.h). A header of its own because the two areas' common
// headers cannot be included together (both define kIDOK.. as enumerators), while one type with one
// layout is needed: two different `windas::CtlColorResult` structs would share the decorated name of
// their implicit inline constructors (an ODR clash once both areas are linked into one program).
#pragma once
#include "common/types.h"

namespace windas {

// OnCtlColor decisions. The original creates CBrush objects with these COLORREFs in the dialog
// constructors; the shell maps a colour to a brush.
struct CtlColorResult {
    bool custom = false;          // false: keep CDialog::OnCtlColor's brush
    bool transparent = false;     // CDC::SetBkMode(TRANSPARENT)
    bool setTextColor = false;    // CDC::SetTextColor(textColor) (CDC vtable +0x38)
    DWORD textColor = 0;
    DWORD brushColor = 0;         // COLORREF 0x00BBGGRR
};

// A custom result: brush colour, SetBkMode(TRANSPARENT) if `transparent`, SetTextColor if textColor >= 0.
inline CtlColorResult MakeCtlColor(bool transparent, long textColor, DWORD brushColor)
{
    CtlColorResult r;
    r.custom = true;
    r.transparent = transparent;
    r.setTextColor = textColor >= 0;
    r.textColor = textColor >= 0 ? static_cast<DWORD>(textColor) : 0;
    r.brushColor = brushColor;
    return r;
}

} // namespace windas
