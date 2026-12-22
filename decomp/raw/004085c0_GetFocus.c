// GetFocus @ 004085c0  block .text  size 17

/* NAMES.md: CWnd::GetFocus  [sure] */

void CWnd::GetFocus(void)

{
  HWND pHVar1;
  
  pHVar1 = ::GetFocus();
  CWnd::FromHandle(pHVar1);
  return;
}

