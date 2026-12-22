// ModelDb_Read @ 00424a68  block .text  size 832

/* NAMES.md: ModelDb_Read  [sure] */

undefined4 ModelDb_Read(int param_1,short param_2)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  uint uVar4;
  uint uVar5;
  CFile local_250 [16];
  short local_240;
  CString local_23c [4];
  char *local_238;
  CHAR local_234 [256];
  undefined4 local_134;
  char local_130 [256];
  short local_30;
  CFileException local_2c [8];
  int local_24;
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cb74;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFile::CFile(local_250);
  local_8 = 0;
  CServiceKey::CServiceKey(&local_134);
  local_8._0_1_ = 1;
  CFileException::CFileException(local_2c,0,0xffffffff,(char *)0x0);
  local_8._0_1_ = 2;
  CString::CString(local_23c);
  local_8 = CONCAT31(local_8._1_3_,3);
  GetModuleFileNameA((HMODULE)0x0,local_234,0xff);
  local_238 = strrchr(local_234,0x5c);
  local_240 = (short)local_238 - (short)local_234;
  strncpy(local_130,local_234,(int)local_240);
  local_130[local_240] = '\0';
  uVar1 = FindServiceKeyFile(local_18);
  if ((short)uVar1 == 1) {
    strcat(local_130,s__mdlsel_sel_0045b038);
    iVar2 = CFile::Open(local_250,local_130,0,(CFileException *)0x0);
    if (iVar2 == 0) {
      if (local_24 == 2) {
        CString::operator=(local_23c,s_DB_MASTER__File_Not_Found__0045b044);
      }
      else {
        CString::operator=(local_23c,s_DB_MASTER__File_Err__0045b060);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar3 = (char *)FUN_00404940((undefined4 *)local_23c);
      AfxMessageBox(pcVar3,uVar4,uVar5);
      local_8._0_1_ = 2;
      CString::~CString(local_23c);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_2c);
      local_8 = (uint)local_8._1_3_ << 8;
      CServiceKey::~CServiceKey(&local_134);
      local_8 = 0xffffffff;
      CFile::~CFile(local_250);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
  }
  else {
    strcat(local_130,s__mdlsel_ins_0045b078);
    iVar2 = CFile::Open(local_250,local_130,0,(CFileException *)0x0);
    if (iVar2 == 0) {
      if (local_24 == 2) {
        CString::operator=(local_23c,s_DB_INSTALL__File_Not_Found__0045b084);
      }
      else {
        CString::operator=(local_23c,s_DB_INSTALL__File_Err__0045b0a0);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar3 = (char *)FUN_00404940((undefined4 *)local_23c);
      AfxMessageBox(pcVar3,uVar4,uVar5);
      local_8._0_1_ = 2;
      CString::~CString(local_23c);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_2c);
      local_8 = (uint)local_8._1_3_ << 8;
      CServiceKey::~CServiceKey(&local_134);
      local_8 = 0xffffffff;
      CFile::~CFile(local_250);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  local_30 = 0;
  while ((local_30 < param_2 &&
         (uVar4 = CFile::Read(local_250,(void *)(param_1 + local_30 * 0x80),0x80), 0x7f < uVar4))) {
    local_30 = local_30 + 1;
  }
  CFile::Close(local_250);
  local_8._0_1_ = 2;
  CString::~CString(local_23c);
  local_8._0_1_ = 1;
  CFileException::~CFileException((undefined4 *)local_2c);
  local_8 = (uint)local_8._1_3_ << 8;
  CServiceKey::~CServiceKey(&local_134);
  local_8 = 0xffffffff;
  CFile::~CFile(local_250);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_01,1);
}

