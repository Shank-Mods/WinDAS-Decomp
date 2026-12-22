// GetGroup @ 0040ce2e  block .text  size 47

/* NAMES.md: CEcsBus::GetGroup  [sure] */

undefined4 * __thiscall CEcsBus::GetGroup(CEcsBus *this,undefined4 *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(*(int *)(this + 0x44c) + param_2 * 0x20);
  puVar3 = param_1;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return param_1;
}

