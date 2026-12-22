// RemoveMenu @ 0041db30  block .text  size 34

/* NAMES.md: CMenu::RemoveMenu  [sure] */

void __thiscall CMenu::RemoveMenu(CMenu *this,UINT param_1,UINT param_2)

{
  ::RemoveMenu(*(HMENU *)(this + 4),param_1,param_2);
  return;
}

