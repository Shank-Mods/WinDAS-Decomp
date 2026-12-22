// SetScrollRange @ 00415710  block .text  size 40

/* NAMES.md: CScrollBar::SetScrollRange  [sure] */

void __thiscall CScrollBar::SetScrollRange(CScrollBar *this,int param_1,int param_2,BOOL param_3)

{
  ::SetScrollRange(*(HWND *)(this + 0x20),2,param_1,param_2,param_3);
  return;
}

