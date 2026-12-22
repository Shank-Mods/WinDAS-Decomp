// Clear @ 0041ead0  block .text  size 2607

/* NAMES.md: CMdlData::Clear  [sure] */

void __fastcall CMdlData::Clear(int param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int local_96c;
  int local_968;
  undefined4 local_964;
  undefined2 auStack_960 [900];
  char local_258 [4];
  char local_254 [16];
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined2 local_234;
  undefined2 local_232;
  undefined2 local_230;
  undefined2 local_22e;
  undefined2 local_22c;
  undefined2 local_22a;
  undefined2 local_228;
  undefined2 local_226;
  undefined2 local_224;
  undefined2 local_222;
  undefined2 local_220;
  undefined2 local_21e;
  undefined1 local_21c;
  undefined1 local_21b;
  undefined1 local_21a;
  undefined1 local_219;
  char local_218 [8];
  undefined2 local_210;
  undefined1 auStack_20e [10];
  undefined4 local_204 [128];
  
  strcpy(local_254,&DAT_0045fe54);
  local_244 = 0;
  local_240 = 0;
  local_234 = 0;
  local_232 = 0;
  local_230 = 0;
  local_22e = 0;
  local_22c = 0;
  local_22a = 0;
  local_23c = 0;
  local_228 = 0;
  local_226 = 0;
  local_224 = 0;
  local_222 = 0;
  local_220 = 0;
  local_21e = 0;
  local_21c = 0;
  local_21b = 0;
  local_21a = 0;
  local_219 = 0;
  strcpy(local_218,s_111_222_0045a970);
  local_210 = 0;
  for (local_968 = 0; local_968 < 10; local_968 = local_968 + 1) {
    auStack_20e[local_968] = 0;
  }
  for (local_968 = 0; local_968 < 0x100; local_968 = local_968 + 1) {
    *(undefined2 *)((int)local_204 + local_968 * 2) = 0;
  }
  local_964 = 0;
  for (local_968 = 0; local_968 < 0x1e; local_968 = local_968 + 1) {
    for (local_96c = 0; local_96c < 0x1e; local_96c = local_96c + 1) {
      auStack_960[local_968 * 0x1e + local_96c] = 0;
    }
  }
  strcpy(local_258,&DAT_0045a978);
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x10) = 0;
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x12) = 0;
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x14) = 0;
  *(undefined2 *)(*(int *)(param_1 + 4) + 0x88d8) = 0;
  for (local_968 = 0; local_968 < 0x1e; local_968 = local_968 + 1) {
    pcVar2 = local_254;
    puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x18 + local_968 * 0x50);
    for (iVar1 = 0x14; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + 4;
      puVar3 = puVar3 + 1;
    }
  }
  for (local_968 = 0; local_968 < 0x14; local_968 = local_968 + 1) {
    pcVar2 = local_254;
    puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x978 + local_968 * 0x50);
    for (iVar1 = 0x14; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + 4;
      puVar3 = puVar3 + 1;
    }
  }
  for (local_968 = 0; local_968 < 10; local_968 = local_968 + 1) {
    pcVar2 = local_254;
    puVar3 = (undefined4 *)(*(int *)(param_1 + 4) + 0x88dc + local_968 * 0x50);
    for (iVar1 = 0x14; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + 4;
      puVar3 = puVar3 + 1;
    }
  }
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x102c) = 0;
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x1030) = 0;
  for (local_968 = 0; local_968 < 0x14; local_968 = local_968 + 1) {
    puVar3 = local_204;
    puVar4 = (undefined4 *)(*(int *)(param_1 + 4) + 0x1034 + local_968 * 0x200);
    for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
  }
  for (local_968 = 0; local_968 < 10; local_968 = local_968 + 1) {
    puVar3 = &local_964;
    puVar4 = (undefined4 *)(*(int *)(param_1 + 4) + 0x3834 + local_968 * 0x710);
    for (iVar1 = 0x1c4; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
  }
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x7ed4) = 0;
  for (local_968 = 0; local_968 < 0x1e; local_968 = local_968 + 1) {
    strcpy((char *)(*(int *)(param_1 + 4) + 0x7ed8 + local_968 * 0x10),&DAT_0045fe58);
  }
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x80b8) = 0;
  for (local_968 = 0; local_968 < 5; local_968 = local_968 + 1) {
    strcpy((char *)(*(int *)(param_1 + 4) + 0x80bc + local_968 * 0x10),&DAT_0045fe5c);
  }
  for (local_968 = 0; local_968 < 0x74; local_968 = local_968 + 1) {
    *(undefined1 *)(*(int *)(param_1 + 4) + 0x810c + local_968) = 0;
  }
  for (local_968 = 0; local_968 < 0xf; local_968 = local_968 + 1) {
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8180 + local_968 * 0xc) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8182 + local_968 * 0xc) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8184 + local_968 * 0xc) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8186 + local_968 * 0xc) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8188 + local_968 * 0xc) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x818a + local_968 * 0xc) = 0;
  }
  for (local_968 = 0; local_968 < 5; local_968 = local_968 + 1) {
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8234 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8236 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8238 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x823a + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x823c + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x823e + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8240 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8242 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8244 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8246 + local_968 * 0x14) = 0;
  }
  for (local_968 = 0; local_968 < 5; local_968 = local_968 + 1) {
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x8298 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x829a + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x829c + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x829e + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82a0 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82a2 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82a4 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82a6 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82a8 + local_968 * 0x14) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 0x82aa + local_968 * 0x14) = 0;
  }
  for (local_968 = 0; local_968 < 5; local_968 = local_968 + 1) {
    for (local_96c = 0; local_96c < 0xf; local_96c = local_96c + 1) {
      *(undefined2 *)(*(int *)(param_1 + 4) + 0x82fc + local_968 * 300 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x82fe + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x8300 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x8302 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x8304 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x8306 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x8308 + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x830a + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x830c + local_96c * 0x14) = 0;
      *(undefined2 *)(*(int *)(param_1 + 4) + local_968 * 300 + 0x830e + local_96c * 0x14) = 0;
    }
  }
  return;
}

