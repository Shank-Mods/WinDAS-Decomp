// GetCurSel @ 00406ed0  block .text  size 33

/* NAMES.md: CComboBox::GetCurSel  [sure] */

void __fastcall CComboBox::GetCurSel(int param_1)

{
  SendMessageA(*(HWND *)(param_1 + 0x20),0x147,0,0);
  return;
}

