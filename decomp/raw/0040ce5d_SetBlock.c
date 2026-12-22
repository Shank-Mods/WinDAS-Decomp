// SetBlock @ 0040ce5d  block .text  size 53

/* NAMES.md: CEcsBus::SetBlock  [sure] */

void __thiscall
CEcsBus::SetBlock(CEcsBus *this,int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                 ,undefined4 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(*(int *)(this + 0x450) + param_1 * 0x10);
  *puVar1 = param_2;
  puVar1[1] = param_3;
  puVar1[2] = param_4;
  puVar1[3] = param_5;
  return;
}

