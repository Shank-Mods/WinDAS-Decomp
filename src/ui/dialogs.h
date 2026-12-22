// Helpers shared by the dialog shells. Every dialog class wraps portable logic (src/core/dlgpreset,
// src/core/dlgdata); the declarations are in PresetDlgs.h / DataDlgs.h, which cannot be included
// together (see apphost.h), so the rest of the UI opens the dialogs through dlg_run.h.
#pragma once
#include "resource.h"
#include "winhost.h"
#include "dlg_run.h"

// DoModal, plus a message when the template could not be created at all (DoModal == -1). That happens
// for the dialogs with the MSFlexGrid ActiveX control (130, 141, 143, 153) when MSFLXGRD.OCX is not
// registered. DEVIATION (rebuild only): the original then silently shows nothing.
INT_PTR DoModalChecked(CDialog& dlg);
