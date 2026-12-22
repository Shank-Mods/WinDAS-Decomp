// InsertString @ 00406f00  block .text  size 39

/* NAMES.md: CComboBox::InsertString  [sure] */

void __thiscall CComboBox::InsertString(CComboBox *this,WPARAM param_1,LPARAM param_2)

{
  SendMessageA(*(HWND *)(this + 0x20),0x14a,param_1,param_2);
  return;
}

