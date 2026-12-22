// ResetContent @ 00406f30  block .text  size 33

/* NAMES.md: CComboBox::ResetContent  [sure] */

void __fastcall CComboBox::ResetContent(int param_1)

{
  SendMessageA(*(HWND *)(param_1 + 0x20),0x14b,0,0);
  return;
}

