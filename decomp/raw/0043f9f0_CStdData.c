// CStdData @ 0043f9f0  block .text  size 43

/* NAMES.md: CStdData::CStdData  [likely] */

undefined4 * __fastcall CStdData::CStdData(undefined4 *param_1)

{
  void *pvVar1;
  
  *param_1 = &vftable;
  pvVar1 = malloc(0x404c);
  param_1[1] = pvVar1;
  return param_1;
}

