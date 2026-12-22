// GetCurSel @ 00408700  block .text  size 33

/* NAMES.md: CListBox::GetCurSel  [sure] */

void __fastcall CListBox::GetCurSel(int param_1)

{
  SendMessageA(*(HWND *)(param_1 + 0x20),0x188,0,0);
  return;
}

