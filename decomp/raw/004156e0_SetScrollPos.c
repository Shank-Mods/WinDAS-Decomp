// SetScrollPos @ 004156e0  block .text  size 36

/* NAMES.md: CScrollBar::SetScrollPos  [sure] */

void __thiscall CScrollBar::SetScrollPos(CScrollBar *this,int param_1,BOOL param_2)

{
  ::SetScrollPos(*(HWND *)(this + 0x20),2,param_1,param_2);
  return;
}

