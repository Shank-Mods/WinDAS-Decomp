// QdSg_TimingToPixels @ 004394d9  block .text  size 134

/* NAMES.md: QdSg_TimingToPixels  [guess] */

void __cdecl QdSg_TimingToPixels(void *param_1,undefined2 *param_2)

{
  float fVar1;
  undefined4 uVar2;
  void *this;
  
  fVar1 = 1.0 / *(float *)((int)param_1 + 0x24);
  uVar2 = RoundHalfUp(param_1,*(float *)((int)param_1 + 0x2c) / fVar1);
  param_2[1] = (short)uVar2;
  uVar2 = RoundHalfUp(this,*(float *)((int)param_1 + 0x40) / fVar1);
  *param_2 = (short)uVar2;
  uVar2 = RoundHalfUp(param_2,*(float *)((int)param_1 + 0x34) / fVar1);
  param_2[2] = (short)uVar2;
  uVar2 = RoundHalfUp(param_2,*(float *)((int)param_1 + 0x38) / fVar1);
  param_2[3] = (short)uVar2;
  return;
}

