// GetSubMenu @ 0041db00  block .text  size 36

/* NAMES.md: CMenu::GetSubMenu  [sure] */

void __thiscall CMenu::GetSubMenu(CMenu *this,int param_1)

{
  HMENU pHVar1;
  
  pHVar1 = ::GetSubMenu(*(HMENU *)(this + 4),param_1);
  CMenu::FromHandle(pHVar1);
  return;
}

