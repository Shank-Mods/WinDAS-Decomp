// GetScrollPos @ 004156c0  block .text  size 26

/* NAMES.md: CScrollBar::GetScrollPos  [sure] */

void __fastcall CScrollBar::GetScrollPos(int param_1)

{
  ::GetScrollPos(*(HWND *)(param_1 + 0x20),2);
  return;
}

