// HideButtons @ 00433ed5  block .text  size 107

/* NAMES.md: CStepDlg::HideButtons  [likely] */

void __thiscall CStepDlg::HideButtons(CStepDlg *this,short param_1)

{
  short local_8;
  
  if ((0 < param_1) && (param_1 < 6)) {
    for (local_8 = param_1 + -1; local_8 < 5; local_8 = local_8 + 1) {
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0x60),0);
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0x74),0);
    }
  }
  return;
}

