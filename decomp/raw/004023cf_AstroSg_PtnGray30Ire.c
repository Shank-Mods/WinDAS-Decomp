// AstroSg_PtnGray30Ire @ 004023cf  block .text  size 659

/* NAMES.md: AstroSg_PtnGray30Ire  [likely] */

void AstroSg_PtnGray30Ire(void)

{
  int iVar1;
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
  puStack_c = &LAB_0044a0e8;
  local_10 = ExceptionList;
  local_24 = 0;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_54);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  local_4c = 0;
  local_48 = 1000;
  local_44 = 1000;
  local_40 = 0x55;
  local_3c = 0x55;
  local_38 = 0x55;
  local_34 = 7;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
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
  local_20[local_24] = 0x5a;
  iVar1 = local_24 + 1;
  if (*(int *)(local_14 + 8) == 1) {
    local_20[local_24 + 1] = 0x62;
    iVar1 = local_24 + 2;
  }
  local_24 = iVar1;
  local_50 = VG_Open();
  if ((char)local_50 == '\0') {
    local_50 = VG_SetPtnWindow(0,&local_4c);
    local_50 = VG_ExeBufRAM();
    if ((char)local_50 == '\0') {
      local_50 = VG_SetPtnSignOn(local_20,local_24);
      if ((char)local_50 == '\0') {
        VG_Close();
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_54);
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_0045921c,0,0);
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_54);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_0045920c,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_54);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_004591fc,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_54);
  }
  ExceptionList = local_10;
  return;
}

