// SetCurSel @ 00408730  block .text  size 37

/* NAMES.md: CListBox::SetCurSel  [sure] */

void __thiscall CListBox::SetCurSel(CListBox *this,WPARAM param_1)

{
  SendMessageA(*(HWND *)(this + 0x20),0x186,param_1,0);
  return;
}

