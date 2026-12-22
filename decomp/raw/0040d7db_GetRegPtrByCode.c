// GetRegPtrByCode @ 0040d7db  block .text  size 59

/* NAMES.md: CEcsBus::GetRegPtrByCode  [sure] */

int __thiscall CEcsBus::GetRegPtrByCode(CEcsBus *this,int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = GetBlockStart(this,param_1);
  iVar1 = GetRegPtr(this,iVar1 + (param_2 & 0xff));
  return iVar1;
}

