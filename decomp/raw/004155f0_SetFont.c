// SetFont @ 004155f0  block .text  size 41

/* NAMES.md: CWnd::SetFont  [sure] */

void __thiscall CWnd::SetFont(CWnd *this,int param_1,LPARAM param_2)

{
  WPARAM wParam;
  
  wParam = CGdiObject::GetSafeHandle(param_1);
  SendMessageA(*(HWND *)(this + 0x20),0x30,wParam,param_2);
  return;
}

