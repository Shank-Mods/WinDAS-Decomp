// HideSliderRows @ 00433e4f  block .text  size 134

/* NAMES.md: CStepDlg::HideSliderRows  [likely] */

void __thiscall CStepDlg::HideSliderRows(CStepDlg *this,short param_1)

{
  short local_8;
  
  if ((0 < param_1) && (param_1 < 9)) {
    for (local_8 = param_1 + -1; local_8 < 8; local_8 = local_8 + 1) {
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0x88),0);
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 0xa8),0);
      CWnd::ShowWindow(*(CWnd **)(this + local_8 * 4 + 200),0);
    }
  }
  return;
}

