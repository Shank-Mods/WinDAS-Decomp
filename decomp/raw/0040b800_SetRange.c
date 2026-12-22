// SetRange @ 0040b800  block .text  size 56

/* NAMES.md: CProgressCtrl::SetRange  [sure] */

void __thiscall CProgressCtrl::SetRange(CProgressCtrl *this,uint param_1,int param_2)

{
  SendMessageA(*(HWND *)(this + 0x20),0x401,0,param_1 & 0xffff | param_2 << 0x10);
  return;
}

