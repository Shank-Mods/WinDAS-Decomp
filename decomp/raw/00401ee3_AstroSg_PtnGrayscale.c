// AstroSg_PtnGrayscale @ 00401ee3  block .text  size 708

/* NAMES.md: AstroSg_PtnGrayscale  [likely] */

void AstroSg_PtnGrayscale(void)

{
  int iVar1;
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
  int local_24;
  undefined1 local_20 [12];
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a0c2;
  local_10 = ExceptionList;
  local_24 = 0;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_70);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  local_68 = 0;
  local_64 = 0;
  local_60 = 0x11;
  local_5c = 0x22;
  local_58 = 0x33;
  local_54 = 0x44;
  local_50 = 0x55;
  local_4c = 0x66;
  local_48 = 0x77;
  local_44 = 0x88;
  local_40 = 0x99;
  local_3c = 0xaa;
  local_38 = 0xbb;
  local_34 = 0xcc;
  local_30 = 0xdd;
  local_2c = 0xee;
  local_28 = 0xff;
  switch(*(undefined4 *)(local_14 + 4)) {
  case 0:
    local_20[local_24] = 0x5e;
    local_24 = local_24 + 1;
    break;
  case 1:
    local_20[local_24] = 0x5f;
    local_24 = local_24 + 1;
    break;
  case 2:
    local_20[local_24] = 0x60;
    local_24 = local_24 + 1;
    break;
  case 3:
    local_20[local_24] = 0x5e;
    local_20[local_24 + 1] = 0x5f;
    local_20[local_24 + 2] = 0x60;
    local_24 = local_24 + 3;
    break;
  case 4:
    local_20[local_24] = 0x5e;
    local_20[local_24 + 1] = 0x60;
    local_24 = local_24 + 2;
    break;
  case 5:
    local_20[local_24] = 0x5e;
    local_20[local_24 + 1] = 0x5f;
    local_24 = local_24 + 2;
    break;
  case 6:
    local_20[local_24] = 0x5f;
    local_20[local_24 + 1] = 0x60;
    local_24 = local_24 + 2;
  }
  local_20[local_24] = 0x58;
  iVar1 = local_24 + 1;
  if (*(int *)(local_14 + 8) == 1) {
    local_20[local_24 + 1] = 0x62;
    iVar1 = local_24 + 2;
  }
  local_24 = iVar1;
  local_6c = VG_Open();
  if ((char)local_6c == '\0') {
    local_6c = VG_SetPtnGrayScale(0,&local_68);
    local_6c = VG_ExeBufRAM();
    if ((char)local_6c == '\0') {
      local_6c = VG_SetPtnSignOn(local_20,local_24);
      if ((char)local_6c == '\0') {
        VG_Close();
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_70);
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_004591cc,0,0);
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_70);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_004591bc,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_70);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_004591ac,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_70);
  }
  ExceptionList = local_10;
  return;
}

