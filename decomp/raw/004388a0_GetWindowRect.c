// GetWindowRect @ 004388a0  block .text  size 30

/* NAMES.md: CWnd::GetWindowRect  [sure] */

void __thiscall CWnd::GetWindowRect(CWnd *this,LPRECT param_1)

{
  ::GetWindowRect(*(HWND *)(this + 0x20),param_1);
  return;
}

