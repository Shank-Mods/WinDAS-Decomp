// HideReadbackRows @ 00433dde  block .text  size 113

/* NAMES.md: CStepDlg::HideReadbackRows  [sure] */

void __thiscall CStepDlg::HideReadbackRows(CStepDlg *this,short param_1)

{
  short local_8;
  
  if ((0 < param_1) && (param_1 < 5)) {
    for (local_8 = param_1 + -1; local_8 < 4; local_8 = local_8 + 1) {
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0xe8),0);
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0x108),0);
    }
  }
  return;
}

