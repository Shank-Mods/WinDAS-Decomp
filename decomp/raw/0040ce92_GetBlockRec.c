// GetBlockRec @ 0040ce92  block .text  size 58

/* NAMES.md: CEcsBus::GetBlockRec  [sure] */

undefined4 * __thiscall CEcsBus::GetBlockRec(CEcsBus *this,undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(*(int *)(this + 0x450) + param_2 * 0x10);
  *param_1 = *puVar1;
  param_1[1] = puVar1[1];
  param_1[2] = puVar1[2];
  param_1[3] = puVar1[3];
  return param_1;
}

