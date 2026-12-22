// SetCommand @ 0040e94a  block .text  size 44

/* NAMES.md: CEcsPort::SetCommand  [sure] */

void __thiscall CEcsPort::SetCommand(CEcsPort *this,int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &param_2;
  puVar3 = (undefined4 *)(*(int *)(this + 8) + param_1 * 0x98);
  for (iVar1 = 0x26; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

