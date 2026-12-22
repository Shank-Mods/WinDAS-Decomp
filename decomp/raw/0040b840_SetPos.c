// SetPos @ 0040b840  block .text  size 37

/* NAMES.md: CProgressCtrl::SetPos  [likely] */

void __thiscall CProgressCtrl::SetPos(CProgressCtrl *this,WPARAM param_1)

{
  SendMessageA(*(HWND *)(this + 0x20),0x402,param_1,0);
  return;
}

