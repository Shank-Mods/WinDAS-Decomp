// SetAux @ 0040ceea  block .text  size 44

/* NAMES.md: CEcsBus::SetAux  [guess] */

void __thiscall CEcsBus::SetAux(CEcsBus *this,int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &param_2;
  puVar3 = (undefined4 *)(*(int *)(this + 0x454) + param_1 * 0x24);
  for (iVar1 = 9; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

