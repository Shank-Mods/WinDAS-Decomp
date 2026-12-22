// GetReg @ 0040cdb5  block .text  size 47

/* NAMES.md: CEcsBus::GetReg  [sure] */

undefined4 * __thiscall CEcsBus::GetReg(CEcsBus *this,undefined4 *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(*(int *)(this + 0x448) + param_2 * 0x24);
  puVar3 = param_1;
  for (iVar1 = 9; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return param_1;
}

