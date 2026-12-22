// GetRegPtr @ 0040cde4  block .text  size 30

/* NAMES.md: CEcsBus::GetRegPtr  [sure] */

int __thiscall CEcsBus::GetRegPtr(CEcsBus *this,int param_1)

{
  return param_1 * 0x24 + *(int *)(this + 0x448);
}

