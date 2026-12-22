// GetClientRect @ 004388c0  block .text  size 30

/* NAMES.md: CWnd::GetClientRect  [sure] */

void __thiscall CWnd::GetClientRect(CWnd *this,LPRECT param_1)

{
  ::GetClientRect(*(HWND *)(this + 0x20),param_1);
  return;
}

