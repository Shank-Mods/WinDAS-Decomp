// Clear @ 004049b0  block .text  size 1208

/* NAMES.md: CChsData::Clear  [likely] */

void __fastcall CChsData::Clear(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_3fc;
  undefined2 auStack_3f8 [10];
  undefined2 auStack_3e4 [10];
  undefined4 *local_3d0;
  undefined4 local_3cc [35];
  int local_340;
  undefined4 local_33c;
  undefined2 auStack_338 [50];
  char acStack_2d4 [100];
  int local_270;
  undefined4 local_26c [33];
  undefined4 local_1e8;
  short asStack_1aa [30];
  undefined1 auStack_16e [30];
  undefined2 auStack_150 [30];
  undefined2 auStack_114 [5];
  undefined2 local_10a;
  undefined2 auStack_108 [10];
  undefined2 auStack_f4 [10];
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined2 auStack_cc [100];
  
  local_1e8._0_2_ = 2;
  for (local_270 = 0; local_270 < 0x1e; local_270 = local_270 + 1) {
    asStack_1aa[local_270 + -0x1e] = (short)local_270 + 0x201;
    asStack_1aa[local_270] = (short)local_270 * 2 + 2;
    auStack_16e[local_270] = 0;
    auStack_150[local_270] = 0;
  }
  for (local_270 = 0; local_270 < 5; local_270 = local_270 + 1) {
    auStack_114[local_270] = 0;
  }
  local_10a = 0;
  for (local_270 = 0; local_270 < 10; local_270 = local_270 + 1) {
    auStack_108[local_270] = 0;
    auStack_f4[local_270] = 0;
  }
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0;
  local_3d0 = local_3cc;
  for (local_270 = 0; local_270 < 0x46; local_270 = local_270 + 1) {
    *(undefined2 *)local_3d0 = 0;
    local_3d0 = (undefined4 *)((int)local_3d0 + 2);
  }
  local_d0 = 0;
  for (local_270 = 0; local_270 < 100; local_270 = local_270 + 1) {
    auStack_cc[local_270] = 0;
  }
  local_26c[0]._0_2_ = 0;
  for (local_270 = 0; local_270 < 8; local_270 = local_270 + 1) {
    strcpy(acStack_2d4 + (local_270 * 8 + 0x35) * 2,&DAT_0045f7e8);
  }
  local_33c = 0;
  for (local_270 = 0; local_270 < 0x32; local_270 = local_270 + 1) {
    auStack_338[local_270] = 0;
    (acStack_2d4 + local_270 * 2)[0] = '\0';
    (acStack_2d4 + local_270 * 2)[1] = '\0';
  }
  local_3fc = 0;
  for (local_270 = 0; local_270 < 10; local_270 = local_270 + 1) {
    auStack_3f8[local_270] = 0;
    auStack_3e4[local_270] = 0;
  }
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x10) = 1;
  puVar2 = &local_1e8;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x14);
  for (iVar1 = 0x46; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  puVar2 = local_3cc;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 300);
  for (iVar1 = 0x23; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  puVar2 = &local_1e8;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x85c);
  for (iVar1 = 0x46; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  for (local_270 = 0; local_270 < 5; local_270 = local_270 + 1) {
    for (local_340 = 0; local_340 < 10; local_340 = local_340 + 1) {
      *(undefined1 *)(local_270 * 10 + 0x1b8 + local_340 + *(int *)(param_1 + 4)) = 1;
    }
  }
  puVar2 = &local_d0;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x1ec);
  for (iVar1 = 0x33; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  for (local_270 = 0; local_270 < 5; local_270 = local_270 + 1) {
    puVar2 = local_26c;
    puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x2b8 + local_270 * 0x82);
    for (iVar1 = 0x20; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    *(undefined2 *)puVar3 = *(undefined2 *)puVar2;
  }
  puVar2 = &local_33c;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x544);
  for (iVar1 = 0x33; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  puVar2 = &local_3fc;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x610);
  for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  puVar2 = &local_3fc;
  puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x63c);
  for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  strcpy((char *)(*(int *)(param_1 + 4) + 0x668),&DAT_0045f7ec);
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x678) = 0;
  for (local_270 = 0; local_270 < 0x1a2; local_270 = local_270 + 1) {
    *(undefined1 *)(*(int *)(param_1 + 4) + 0x67a + local_270) = 0;
  }
  return;
}

