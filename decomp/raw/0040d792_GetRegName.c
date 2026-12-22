// GetRegName @ 0040d792  block .text  size 73

/* NAMES.md: CEcsBus::GetRegName  [likely] */

int __thiscall CEcsBus::GetRegName(CEcsBus *this,uint param_1)

{
  int iVar1;
  
  iVar1 = GetBlockStart(this,(int)(param_1 & 0xff00) >> 8);
  iVar1 = GetRegPtr(this,iVar1 + (param_1 & 0xff));
  return iVar1;
}

