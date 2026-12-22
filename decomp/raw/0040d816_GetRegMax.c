// GetRegMax @ 0040d816  block .text  size 110

/* NAMES.md: CEcsBus::GetRegMax  [sure] */

undefined2 __thiscall CEcsBus::GetRegMax(CEcsBus *this,uint param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_50 [8];
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24 [6];
  undefined2 local_c;
  
  local_30 = (int)(param_1 & 0xff00) >> 8;
  local_2c = GetBlockStart(this,local_30);
  local_2c = local_2c + (param_1 & 0xff);
  local_28 = GetRegPtr(this,local_2c);
  puVar1 = GetGroup(this,local_50,(int)*(char *)(local_28 + 0x19));
  puVar3 = local_24;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  return local_c;
}

