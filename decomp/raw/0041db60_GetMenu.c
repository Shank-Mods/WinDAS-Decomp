// GetMenu @ 0041db60  block .text  size 30

/* NAMES.md: CWnd::GetMenu  [sure] */

void __fastcall CWnd::GetMenu(int param_1)

{
  HMENU pHVar1;
  
  pHVar1 = ::GetMenu(*(HWND *)(param_1 + 0x20));
  CMenu::FromHandle(pHVar1);
  return;
}

