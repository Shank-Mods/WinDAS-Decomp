// SetCheck @ 00408680  block .text  size 37

/* NAMES.md: CButton::SetCheck  [sure] */

void __thiscall CButton::SetCheck(CButton *this,WPARAM param_1)

{
  SendMessageA(*(HWND *)(this + 0x20),0xf1,param_1,0);
  return;
}

