// GetParent @ 004466e0  block .text  size 30

/* NAMES.md: CWnd::GetParent  [sure] */

void __fastcall CWnd::GetParent(int param_1)

{
  HWND pHVar1;
  
  pHVar1 = ::GetParent(*(HWND *)(param_1 + 0x20));
  CWnd::FromHandle(pHVar1);
  return;
}

