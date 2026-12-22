// ResetContent @ 00408790  block .text  size 33

/* NAMES.md: CListBox::ResetContent  [sure] */

void __fastcall CListBox::ResetContent(int param_1)

{
  SendMessageA(*(HWND *)(param_1 + 0x20),0x184,0,0);
  return;
}

