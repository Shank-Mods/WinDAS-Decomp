// AstroSg_SetTiming @ 00401156  block .text  size 2171

/* NAMES.md: AstroSg_SetTiming  [likely] */

undefined4 __cdecl AstroSg_SetTiming(int param_1)

{
  undefined4 uVar1;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1f8;
  char local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  int local_1b0;
  int local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  int local_1a0;
  int local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  uint local_18c;
  uint local_188;
  uint local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1dc = 0;
  local_1d8 = ftol();
  local_1d4 = ftol();
  local_1d0 = ftol();
  local_1cc = ftol();
  local_1c8 = ftol();
  local_1c4 = 0;
  local_1c0 = 0;
  if (*(int *)(param_1 + 0x7c) == 0) {
    local_1bc = 0;
  }
  else {
    local_1bc = 2;
  }
  local_1b8 = 0;
  local_1b4 = 0;
  local_1b0 = *(int *)(param_1 + 0x48) * 10;
  local_1ac = *(int *)(param_1 + 0x54) * 10;
  local_1a8 = 0;
  local_1a4 = 0;
  local_1a0 = *(int *)(param_1 + 0x58) * 10;
  local_19c = *(int *)(param_1 + 0x5c) * 10;
  local_198 = 0;
  local_194 = 0;
  local_190 = 0;
  if (*(int *)(param_1 + 0x60) == 1) {
    local_18c = 2;
    local_188 = 2;
    local_184 = 2;
    local_180 = 0;
    local_17c = 0;
    local_178 = 1;
    local_174 = 0;
    local_170 = 2;
  }
  if (*(int *)(param_1 + 100) == 1) {
    local_18c = (uint)(*(int *)(param_1 + 0x6c) == 0);
    local_188 = (uint)(*(int *)(param_1 + 0x70) == 0);
    local_184 = 2;
    local_180 = 0;
    local_17c = 0;
    local_178 = 1;
    local_174 = 0;
    local_170 = 0;
  }
  if (*(int *)(param_1 + 0x68) == 1) {
    local_18c = 2;
    local_188 = 2;
    local_184 = (uint)(*(int *)(param_1 + 0x6c) == 0);
    local_180 = 0;
    local_17c = 0;
    local_178 = 1;
    local_174 = 0;
    local_170 = 0;
  }
  local_16c = 0;
  local_168 = 0;
  local_164 = 0x46;
  local_160 = 0;
  local_15c = 0x1e;
  local_158 = 0xff;
  local_154 = 0xff;
  local_150 = 0xff;
  local_14c = 0;
  local_148 = 0;
  local_144 = 0;
  local_140 = 1;
  local_13c = 2;
  local_138 = 0x80;
  local_134 = 0x10;
  local_130 = 0x10;
  local_12c = 0x40;
  local_128 = 0x40;
  local_124 = 0x19;
  local_120 = 0x19;
  local_11c = 0;
  local_118 = 0;
  local_114 = 5;
  local_110 = 1;
  local_10c = 0;
  local_108 = 500;
  local_104 = 500;
  local_100 = 0xff;
  local_fc = 0xff;
  local_f8 = 0xff;
  local_f4 = 7;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0;
  local_e0 = 0x25;
  local_dc = 0;
  local_d8 = 0x3f;
  local_d4 = 0x3f;
  local_d0 = 0;
  local_cc = 0;
  local_c8 = 1;
  local_c4 = 2;
  local_c0 = 3;
  local_bc = 4;
  local_b8 = 5;
  local_b4 = 6;
  local_b0 = 7;
  local_ac = 0;
  local_a8 = 1;
  local_a4 = 2;
  local_a0 = 3;
  local_9c = 4;
  local_98 = 5;
  local_94 = 6;
  local_90 = 7;
  local_8c = 0;
  local_88 = 0;
  local_84 = 0x11;
  local_80 = 0x22;
  local_7c = 0x33;
  local_78 = 0x44;
  local_74 = 0x55;
  local_70 = 0x66;
  local_6c = 0x77;
  local_68 = 0x88;
  local_64 = 0x99;
  local_60 = 0xaa;
  local_5c = 0xbb;
  local_58 = 0xcc;
  local_54 = 0xdd;
  local_50 = 0xee;
  local_4c = 0xff;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  local_8 = 0;
  local_23c = 0;
  local_238 = 0;
  local_234 = 0;
  local_230 = 0;
  local_22c = 0;
  local_228 = 0;
  local_224 = 0;
  local_220 = 0;
  local_21c = 0;
  local_218 = 0;
  local_214 = 0;
  local_210 = 0;
  local_20c = 0;
  local_208 = 1;
  local_204 = 1;
  local_200 = 1;
  local_1f8 = 0;
  local_1e0 = VG_Open();
  local_1e4 = (char)local_1e0;
  if (local_1e4 != '\0') {
    AfxMessageBox(s_ASTRO_SG_COMMUNICATION_ERROR_0045908c,0,0);
    return 1;
  }
  local_1e0 = VG2_SetProgram(0,&local_1dc);
  local_1e4 = (char)local_1e0;
  if (local_1e4 != '\0') {
    local_1e0 = VG_SelectDevice(1,0);
    local_1e4 = (char)local_1e0;
    if (local_1e4 != '\0') {
      AfxMessageBox(s_ASTRO_SG_COMMUNICATION_ERROR_004590ac,0,0);
      return 1;
    }
    local_1e0 = VG2_SetProgram(0,&local_1dc);
    local_1e4 = (char)local_1e0;
    if (local_1e4 != '\0') {
      AfxMessageBox(s_ASTRO_SG_COMMUNICATION_ERROR_004590cc,0,0);
      VG_Close();
      return 1;
    }
  }
  local_1e0 = VG_ExeBufRAM();
  local_1e4 = (char)local_1e0;
  if (local_1e4 == '\0') {
    local_1e0 = VG2_SetExeProgram(&local_1dc);
    local_1e4 = (char)local_1e0;
    if (local_1e4 == '\0') {
      local_1e0 = VG_SetPtnSelect(0,&local_23c);
      local_1e4 = (char)local_1e0;
      if (local_1e4 == -0x30) {
        AfxMessageBox(s_ASTRO_SG_ERROR_0045912c,0,0);
        VG_Close();
        uVar1 = 1;
      }
      else if ((local_1e4 == '\0') || (local_1e4 == '\0')) {
        VG_Close();
        uVar1 = 0;
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_0045913c,0,0);
        VG_Close();
        uVar1 = 1;
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_COMMUNICATION_ERROR_0045910c,0,0);
      uVar1 = 1;
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_COMMUNICATION_ERROR_004590ec,0,0);
    uVar1 = 1;
  }
  return uVar1;
}

