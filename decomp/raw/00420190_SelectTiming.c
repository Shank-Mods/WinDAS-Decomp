// SelectTiming @ 00420190  block .text  size 843

/* NAMES.md: CMdlData::SelectTiming  [likely] */

undefined4 __thiscall CMdlData::SelectTiming(CMdlData *this,short param_1)

{
  float fVar1;
  int iVar2;
  undefined4 *puVar3;
  char *pcVar4;
  char local_54 [16];
  undefined4 local_44;
  float local_40;
  undefined4 local_3c;
  short local_34;
  short local_32;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  short local_1e;
  char local_1c;
  char local_1b;
  char local_1a;
  char local_19;
  
  if ((0 < param_1) && (param_1 < 100)) {
    puVar3 = (undefined4 *)(*(int *)(this + 4) + 0x18 + (param_1 + -1) * 0x50);
    pcVar4 = local_54;
    for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pcVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      pcVar4 = pcVar4 + 4;
    }
  }
  if ((100 < param_1) && (param_1 < 200)) {
    puVar3 = (undefined4 *)(*(int *)(this + 4) + 0x978 + (param_1 + -0x65) * 0x50);
    pcVar4 = local_54;
    for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pcVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      pcVar4 = pcVar4 + 4;
    }
  }
  if (param_1 == 0xc9) {
    puVar3 = (undefined4 *)
             (*(int *)(this + 4) + 0x18 + (*(short *)(*(int *)(this + 4) + 0x14) + -1) * 0x50);
    pcVar4 = local_54;
    for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pcVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      pcVar4 = pcVar4 + 4;
    }
    param_1 = *(short *)(*(int *)(this + 4) + 0x14);
  }
  fVar1 = (1000.0 / local_40) / (float)(int)local_34;
  *(short *)(*(int *)(this + 4) + 0xfd8) = param_1;
  strcpy((char *)(*(int *)(this + 4) + 0xfb8),local_54);
  sprintf((char *)(*(int *)(this + 4) + 0xfc8),s__4d_x___4d_0045aa74,(int)local_2a,(int)local_1e);
  *(undefined4 *)(*(int *)(this + 4) + 0xfdc) = local_44;
  *(float *)(*(int *)(this + 4) + 0xfe0) = local_40 * 1000.0;
  *(float *)(*(int *)(this + 4) + 0xfe4) = (float)(int)local_34 * fVar1;
  *(float *)(*(int *)(this + 4) + 0xfe8) = (float)(int)local_32 * fVar1;
  *(float *)(*(int *)(this + 4) + 0xfec) = (float)(int)local_30 * fVar1;
  *(float *)(*(int *)(this + 4) + 0xff0) = (float)(int)local_2e * fVar1;
  *(float *)(*(int *)(this + 4) + 0xff4) = (float)(int)local_2c * fVar1;
  *(float *)(*(int *)(this + 4) + 0xff8) = (float)(int)local_2a * fVar1;
  *(undefined4 *)(*(int *)(this + 4) + 0xffc) = local_3c;
  *(undefined2 *)(*(int *)(this + 4) + 0x1000) = local_28;
  *(undefined2 *)(*(int *)(this + 4) + 0x1002) = local_26;
  *(undefined2 *)(*(int *)(this + 4) + 0x1004) = local_24;
  *(undefined2 *)(*(int *)(this + 4) + 0x1006) = local_22;
  *(undefined2 *)(*(int *)(this + 4) + 0x1008) = local_20;
  *(short *)(*(int *)(this + 4) + 0x100a) = local_1e;
  *(short *)(*(int *)(this + 4) + 0x1012) = (short)local_1b;
  *(short *)(*(int *)(this + 4) + 0x1014) = (short)local_1a;
  *(short *)(*(int *)(this + 4) + 0x1016) = (short)local_19;
  if (local_1c == '\0') {
    *(undefined2 *)(*(int *)(this + 4) + 0x100c) = 0;
    *(undefined2 *)(*(int *)(this + 4) + 0x100e) = 1;
    *(undefined2 *)(*(int *)(this + 4) + 0x1010) = 0;
  }
  if (local_1c == '\x02') {
    *(undefined2 *)(*(int *)(this + 4) + 0x100c) = 0;
    *(undefined2 *)(*(int *)(this + 4) + 0x100e) = 0;
    *(undefined2 *)(*(int *)(this + 4) + 0x1010) = 1;
  }
  if (local_1c == '\x03') {
    *(undefined2 *)(*(int *)(this + 4) + 0x100c) = 1;
    *(undefined2 *)(*(int *)(this + 4) + 0x100e) = 0;
    *(undefined2 *)(*(int *)(this + 4) + 0x1010) = 0;
  }
  return 1;
}

