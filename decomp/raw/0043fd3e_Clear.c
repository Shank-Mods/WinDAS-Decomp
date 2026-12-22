// Clear @ 0043fd3e  block .text  size 334

/* NAMES.md: CStdData::Clear  [likely] */

void __fastcall CStdData::Clear(int param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 *puVar3;
  int local_234;
  char local_228 [20];
  undefined1 local_214;
  undefined1 local_213;
  undefined2 local_212;
  undefined2 local_210;
  undefined1 local_20e;
  undefined1 auStack_20d [256];
  undefined1 auStack_10d [257];
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_8 = 0;
  for (local_234 = 0; local_234 < 10; local_234 = local_234 + 1) {
    iVar1 = *(int *)(param_1 + 4);
    *(undefined4 *)(iVar1 + local_234 * 8) = 0;
    *(undefined4 *)(iVar1 + 4 + local_234 * 8) = 0;
    iVar1 = *(int *)(param_1 + 4);
    *(undefined4 *)(iVar1 + 0x50 + local_234 * 8) = 0;
    *(undefined4 *)(iVar1 + 0x54 + local_234 * 8) = 0;
  }
  sprintf(local_228,s_TEST1_0045ebd4);
  local_214 = 0;
  local_213 = 0;
  local_212 = 0;
  local_210 = 0;
  local_20e = 0;
  for (local_234 = 0; local_234 < 0x100; local_234 = local_234 + 1) {
    auStack_20d[local_234] = 0;
    auStack_10d[local_234] = 0;
  }
  pcVar2 = local_228;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0xa4);
  for (iVar1 = 0x87; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *(undefined4 *)pcVar2;
    pcVar2 = pcVar2 + 4;
    puVar3 = puVar3 + 1;
  }
  *(undefined4 *)(*(int *)(param_1 + 4) + 0xa0) = 1;
  return;
}

