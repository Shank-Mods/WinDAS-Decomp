// AstroSg_PtnColorBar @ 004038c2  block .text  size 673

/* NAMES.md: AstroSg_PtnColorBar  [guess] */

void AstroSg_PtnColorBar(void)

{
  int iVar1;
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
  char local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  undefined1 local_20 [12];
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a180;
  local_10 = ExceptionList;
  local_24 = 0;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_2c);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  local_80 = 0;
  local_7c = 0x7d;
  local_78 = 0x7d;
  local_74 = 0;
  local_70 = 7;
  local_6c = 3;
  local_68 = 6;
  local_64 = 2;
  local_60 = 5;
  local_5c = 1;
  local_58 = 4;
  local_54 = 0;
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
  local_20[local_24] = 0x57;
  iVar1 = local_24 + 1;
  if (*(int *)(local_14 + 8) == 1) {
    local_20[local_24 + 1] = 0x62;
    iVar1 = local_24 + 2;
  }
  local_24 = iVar1;
  local_28 = VG_Open();
  local_30 = (char)local_28;
  if (local_30 == '\0') {
    local_28 = VG_SetPtnColorBar(0,&local_80);
    local_28 = VG_ExeBufRAM();
    local_30 = (char)local_28;
    if (local_30 == '\0') {
      local_28 = VG_SetPtnSignOn(local_20,local_24);
      local_30 = (char)local_28;
      if (local_30 == '\0') {
        VG_Close();
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_2c);
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_004593a4,0,0);
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_2c);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_00459394,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_2c);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_00459384,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_2c);
  }
  ExceptionList = local_10;
  return;
}

