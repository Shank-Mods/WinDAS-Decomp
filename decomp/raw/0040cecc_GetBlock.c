// GetBlock @ 0040cecc  block .text  size 30

/* NAMES.md: CEcsBus::GetBlock  [sure] */

int __thiscall CEcsBus::GetBlock(CEcsBus *this,int param_1)

{
  return param_1 * 0x10 + *(int *)(this + 0x450);
}

