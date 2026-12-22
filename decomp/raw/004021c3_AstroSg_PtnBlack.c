// AstroSg_PtnBlack @ 004021c3  block .text  size 496

/* NAMES.md: AstroSg_PtnBlack  [likely] */

void AstroSg_PtnBlack(void)

{
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  undefined1 local_20 [12];
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a0d5;
  local_10 = ExceptionList;
  local_24 = 0;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_2c);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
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
  if (*(int *)(local_14 + 8) == 1) {
    local_20[local_24] = 0x62;
    local_24 = local_24 + 1;
  }
  local_28 = VG_Open();
  if ((char)local_28 == '\0') {
    local_28 = VG_SetPtnSignOn(local_20,local_24);
    if ((char)local_28 == '\0') {
      VG_Close();
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_2c);
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_004591ec,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_2c);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_004591dc,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_2c);
  }
  ExceptionList = local_10;
  return;
}

