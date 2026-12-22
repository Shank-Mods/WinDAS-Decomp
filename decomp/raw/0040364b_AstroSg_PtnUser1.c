// AstroSg_PtnUser1 @ 0040364b  block .text  size 603

/* NAMES.md: AstroSg_PtnUser1  [likely] */

void AstroSg_PtnUser1(void)

{
  int iVar1;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  undefined1 local_28 [12];
  undefined4 local_1c;
  undefined4 local_18;
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a16d;
  local_10 = ExceptionList;
  local_2c = 0;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_34);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  local_1c = 0x19;
  local_18 = 0x19;
  switch(*(undefined4 *)(local_14 + 4)) {
  case 0:
    local_28[local_2c] = 0x5e;
    local_2c = local_2c + 1;
    break;
  case 1:
    local_28[local_2c] = 0x5f;
    local_2c = local_2c + 1;
    break;
  case 2:
    local_28[local_2c] = 0x60;
    local_2c = local_2c + 1;
    break;
  case 3:
    local_28[local_2c] = 0x5e;
    local_28[local_2c + 1] = 0x5f;
    local_28[local_2c + 2] = 0x60;
    local_2c = local_2c + 3;
    break;
  case 4:
    local_28[local_2c] = 0x5e;
    local_28[local_2c + 1] = 0x60;
    local_2c = local_2c + 2;
    break;
  case 5:
    local_28[local_2c] = 0x5e;
    local_28[local_2c + 1] = 0x5f;
    local_2c = local_2c + 2;
    break;
  case 6:
    local_28[local_2c] = 0x5f;
    local_28[local_2c + 1] = 0x60;
    local_2c = local_2c + 2;
  }
  local_28[local_2c] = 0x52;
  iVar1 = local_2c + 1;
  if (*(int *)(local_14 + 8) == 1) {
    local_28[local_2c + 1] = 0x62;
    iVar1 = local_2c + 2;
  }
  local_2c = iVar1;
  local_30 = VG_Open();
  if ((char)local_30 == '\0') {
    local_30 = VG_SetPtnDot(0,&local_1c);
    local_30 = VG_ExeBufRAM();
    if ((char)local_30 == '\0') {
      local_30 = VG_SetPtnSignOn(local_28,local_2c);
      if ((char)local_30 == '\0') {
        VG_Close();
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_34);
      }
      else {
        AfxMessageBox(s_ASTRO_SG_ERROR_00459374,0,0);
        local_8 = 0xffffffff;
        CSgCtrl::~CSgCtrl(&local_34);
      }
    }
    else {
      AfxMessageBox(s_ASTRO_SG_ERROR_00459364,0,0);
      local_8 = 0xffffffff;
      CSgCtrl::~CSgCtrl(&local_34);
    }
  }
  else {
    AfxMessageBox(s_ASTRO_SG_ERROR_00459354,0,0);
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_34);
  }
  ExceptionList = local_10;
  return;
}

