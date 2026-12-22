// AstroSg_PtnWindow13 @ 0040267e  block .text  size 734

/* NAMES.md: AstroSg_PtnWindow13  [guess] */

void AstroSg_PtnWindow13(void)

{
  int iVar1;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  int local_28;
  undefined1 local_24 [12];
  undefined4 local_18;
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a0fb;
  local_10 = ExceptionList;
  local_28 = 0;
  local_2c = 0xff;
  local_18 = 100;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_5c);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  local_2c = (DAT_004606b0 * 0xff) / 100;
  sqrt((double)(int)DAT_004606b2);
  local_50 = ftol();
  local_54 = 0;
  local_48 = local_2c;
  local_44 = local_2c;
  local_40 = local_2c;
  local_3c = 7;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_18 = local_50;
  switch(*(undefined4 *)(local_14 + 4)) {
  case 0:
    local_24[local_28] = 0x5e;
    local_28 = local_28 + 1;
    break;
  case 1:
    local_24[local_28] = 0x5f;
    local_28 = local_28 + 1;
    break;
  case 2:
    local_24[local_28] = 0x60;
    local_28 = local_28 + 1;
    break;
  case 3:
    local_24[local_28] = 0x5e;
    local_24[local_28 + 1] = 0x5f;
    local_24[local_28 + 2] = 0x60;
    local_28 = local_28 + 3;
    break;
  case 4:
    local_24[local_28] = 0x5e;
    local_24[local_28 + 1] = 0x60;
    local_28 = local_28 + 2;
    break;
  case 5:
    local_24[local_28] = 0x5e;
    local_24[local_28 + 1] = 0x5f;
    local_28 = local_28 + 2;
    break;
  case 6:
    local_24[local_28] = 0x5f;
    local_24[local_28 + 1] = 0x60;
    local_28 = local_28 + 2;
  }
  local_24[local_28] = 0x5a;
  iVar1 = local_28 + 1;
  if (*(int *)(local_14 + 8) == 1) {
    local_24[local_28 + 1] = 0x62;
    iVar1 = local_28 + 2;
  }
  local_28 = iVar1;
  local_4c = local_50;
  local_58 = VG_Open();
  if ((char)local_58 == '\0') {
    local_58 = VG_SetPtnWindow(0,&local_54);
    local_58 = VG_ExeBufRAM();
    if ((char)local_58 == '\0') {
      local_58 = VG_SetPtnSignOn(local_24,local_28);
      if ((char)local_58 == '\0') {
        VG_Close();
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_5c);
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_0045924c,0,0);
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_5c);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_0045923c,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_5c);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_0045922c,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_5c);
  }
  ExceptionList = local_10;
  return;
}

