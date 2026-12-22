// SetGroup @ 0040ce02  block .text  size 44

/* NAMES.md: CEcsBus::SetGroup  [sure] */

void __thiscall CEcsBus::SetGroup(CEcsBus *this,int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &param_2;
  puVar3 = (undefined4 *)(*(int *)(this + 0x44c) + param_1 * 0x20);
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

