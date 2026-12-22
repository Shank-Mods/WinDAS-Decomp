#include "stdafx.h"
#include "dialogs.h"

INT_PTR DoModalChecked(CDialog& dlg) {
    const INT_PTR r = dlg.DoModal();
    if (r == -1)
        AfxMessageBox("This dialog could not be created.\n"
                      "It needs the MSFlexGrid ActiveX control (MSFLXGRD.OCX), which is not registered.\n"
                      "(WinDAS rebuild message)", MB_ICONEXCLAMATION, 0);
    return r;
}
