// InsertString @ 00408760  block .text  size 39

/* NAMES.md: CListBox::InsertString  [sure] */

void __thiscall CListBox::InsertString(CListBox *this,WPARAM param_1,LPARAM param_2)

{
  SendMessageA(*(HWND *)(this + 0x20),0x181,param_1,param_2);
  return;
}

