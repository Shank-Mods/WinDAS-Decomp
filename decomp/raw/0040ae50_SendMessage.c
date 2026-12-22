// SendMessage @ 0040ae50  block .text  size 38

/* NAMES.md: CWnd::SendMessage  [sure] */

void __thiscall CWnd::SendMessage(CWnd *this,UINT param_1,WPARAM param_2,LPARAM param_3)

{
  SendMessageA(*(HWND *)(this + 0x20),param_1,param_2,param_3);
  return;
}

