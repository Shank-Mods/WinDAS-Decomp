// OnCtlColor @ 0044624d  block .text  size 108

/* NAMES.md: CWINDASView::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CWINDASView::OnCtlColor(CWINDASView *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CWnd::OnCtlColor((CWnd *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = CreateSolidBrush(0xb4dcf0);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = CreateSolidBrush(0xf0dcc8);
  }
  return pHVar1;
}

