// VtgSg_SetPattern @ 00440480  block .text  size 2890

/* NAMES.md: VtgSg_SetPattern  [likely] */

int VtgSg_SetPattern(void)

{
  short sVar1;
  char *pcVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  ushort extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  ushort extraout_var_05;
  short sVar4;
  CHAR local_29c [256];
  undefined4 local_19c;
  short local_198;
  char local_194 [128];
  char local_114 [128];
  char local_94 [128];
  undefined4 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044de7c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_19c);
  local_8 = 0;
  GetModuleFileNameA((HMODULE)0x0,local_29c,0xff);
  pcVar2 = strrchr(local_29c,0x5c);
  sVar4 = (short)pcVar2 - (short)local_29c;
  strncpy(local_114,local_29c,(int)sVar4);
  local_114[sVar4] = '\0';
  strcat(local_114,s__SG_DAS_VTG_vtt_0045ebf0);
  strncpy(local_94,local_29c,(int)sVar4);
  local_94[sVar4] = '\0';
  strcat(local_94,s__SG_Grid_vtp_0045ec00);
  strncpy(local_194,local_29c,(int)sVar4);
  local_194[sVar4] = '\0';
  strcat(local_194,s__SG_color_vtc_0045ec10);
  local_14 = (undefined4 *)CSgCtrl::GetSgPatternState();
  local_198 = *(short *)(local_14 + 2);
  sVar1 = VTGFile_tim(g_vtgCard,local_114);
  if (sVar1 == 1) {
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_19c);
    iVar3 = CONCAT22(extraout_var,1);
  }
  else {
    switch(*local_14) {
    case 0:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P1_vtp_0045ec20);
      break;
    case 1:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P2_vtp_0045ec30);
      break;
    case 2:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P3_vtp_0045ec40);
      break;
    case 3:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P4_vtp_0045ec50);
      break;
    case 4:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P5_vtp_0045ec60);
      break;
    case 5:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P6_vtp_0045ec70);
      break;
    case 6:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P7_vtp_0045ec80);
      break;
    case 7:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P8_vtp_0045ec90);
      break;
    case 8:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P9_vtp_0045eca0);
      break;
    case 9:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P10_vtp_0045ecb0);
      break;
    case 10:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P11_vtp_0045ecc0);
      break;
    case 0xb:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P12_vtp_0045ecd0);
      break;
    case 0xc:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P13_vtp_0045ece0);
      break;
    case 0xd:
      VtgSg_WriteBoxFile();
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_BOX_vtp_0045ecf0);
      sVar1 = VTGFile_pic(g_vtgCard,local_94);
      if (sVar1 == 1) {
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_19c);
        ExceptionList = local_10;
        return CONCAT22(extraout_var_00,1);
      }
      VtgSg_WriteIreFile();
      strncpy(local_194,local_29c,(int)sVar4);
      local_194[sVar4] = '\0';
      strcat(local_194,s__SG_DAS_IRE_vtc_0045ed00);
      sVar1 = VTGFile_col(g_vtgCard,local_194);
      if (sVar1 == 1) {
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_19c);
        ExceptionList = local_10;
        return CONCAT22(extraout_var_01,1);
      }
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_19c);
      ExceptionList = local_10;
      return (uint)extraout_var_02 << 0x10;
    case 0xf:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P13_vtp_0045ed10);
      break;
    case 0x10:
      strncpy(local_94,local_29c,(int)sVar4);
      local_94[sVar4] = '\0';
      strcat(local_94,s__SG_DAS_P13_75_vtp_0045ed20);
    }
    sVar1 = VTGFile_pic(g_vtgCard,local_94);
    if (sVar1 == 1) {
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_19c);
      iVar3 = CONCAT22(extraout_var_03,1);
    }
    else {
      switch(local_14[1]) {
      case 0:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_R_vtc_0045ed44);
        }
        else {
          strcat(local_194,s__SG_DAS_IR_vtc_0045ed34);
        }
        break;
      case 1:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_G_vtc_0045ed64);
        }
        else {
          strcat(local_194,s__SG_DAS_IG_vtc_0045ed54);
        }
        break;
      case 2:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_B_vtc_0045ed84);
        }
        else {
          strcat(local_194,s__SG_DAS_IB_vtc_0045ed74);
        }
        break;
      case 3:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_RGB_vtc_0045ee08);
        }
        else {
          strcat(local_194,s__SG_DAS_IRGB_vtc_0045edf4);
        }
        break;
      case 4:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_RB_vtc_0045ede4);
        }
        else {
          strcat(local_194,s__SG_DAS_IRB_vtc_0045edd4);
        }
        break;
      case 5:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_RG_vtc_0045eda4);
        }
        else {
          strcat(local_194,s__SG_DAS_IRG_vtc_0045ed94);
        }
        break;
      case 6:
        strncpy(local_194,local_29c,(int)sVar4);
        local_194[sVar4] = '\0';
        if (local_198 == 0) {
          strcat(local_194,s__SG_DAS_GB_vtc_0045edc4);
        }
        else {
          strcat(local_194,s__SG_DAS_IGB_vtc_0045edb4);
        }
      }
      sVar1 = VTGFile_col(g_vtgCard,local_194);
      if (sVar1 == 1) {
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_19c);
        iVar3 = CONCAT22(extraout_var_04,1);
      }
      else {
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_19c);
        iVar3 = (uint)extraout_var_05 << 0x10;
      }
    }
  }
  ExceptionList = local_10;
  return iVar3;
}

