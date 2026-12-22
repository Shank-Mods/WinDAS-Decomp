// ModelDb_GetCount @ 0042475b  block .text  size 781

/* NAMES.md: ModelDb_GetCount  [sure] */

undefined4 ModelDb_GetCount(void)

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
  uint local_240;
  short local_23c;
  CString local_238 [4];
  char *local_234;
  CHAR local_230 [256];
  undefined4 local_130;
  char local_12c [256];
  CFileException local_2c [8];
  int local_24;
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cb3d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_238);
  local_8 = 0;
  CFile::CFile(local_250);
  local_8._0_1_ = 1;
  CServiceKey::CServiceKey(&local_130);
  local_8._0_1_ = 2;
  CFileException::CFileException(local_2c,0,0xffffffff,(char *)0x0);
  local_8 = CONCAT31(local_8._1_3_,3);
  GetModuleFileNameA((HMODULE)0x0,local_230,0xff);
  local_234 = strrchr(local_230,0x5c);
  local_23c = (short)local_234 - (short)local_230;
  strncpy(local_12c,local_230,(int)local_23c);
  local_12c[local_23c] = '\0';
  uVar1 = FindServiceKeyFile(local_18);
  if ((short)uVar1 == 1) {
    strcat(local_12c,s__mdlsel_sel_0045afb8);
    iVar2 = CFile::Open(local_250,local_12c,0,(CFileException *)0x0);
    if (iVar2 == 0) {
      if (local_24 == 2) {
        CString::operator=(local_238,s_DB_MASTER__File_Not_Found__0045afc4);
      }
      else {
        CString::operator=(local_238,s_DB_MASTER__File_Err__0045afe0);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar3 = (char *)FUN_00404940((undefined4 *)local_238);
      AfxMessageBox(pcVar3,uVar4,uVar5);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_2c);
      local_8._0_1_ = 1;
      CServiceKey::~CServiceKey(&local_130);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_250);
      local_8 = 0xffffffff;
      CString::~CString(local_238);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
  }
  else {
    strcat(local_12c,s__mdlsel_ins_0045aff8);
    iVar2 = CFile::Open(local_250,local_12c,0,(CFileException *)0x0);
    if (iVar2 == 0) {
      if (local_24 == 2) {
        CString::operator=(local_238,s_DB_INSTALL__File_Not_Found__0045b004);
      }
      else {
        CString::operator=(local_238,s_DB_INSTALL__File_Err__0045b020);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar3 = (char *)FUN_00404940((undefined4 *)local_238);
      AfxMessageBox(pcVar3,uVar4,uVar5);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_2c);
      local_8._0_1_ = 1;
      CServiceKey::~CServiceKey(&local_130);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_250);
      local_8 = 0xffffffff;
      CString::~CString(local_238);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  local_240 = CFile::GetLength(local_250);
  CFile::Close(local_250);
  uVar4 = local_240 >> 7;
  local_8._0_1_ = 2;
  CFileException::~CFileException((undefined4 *)local_2c);
  local_8._0_1_ = 1;
  CServiceKey::~CServiceKey(&local_130);
  local_8 = (uint)local_8._1_3_ << 8;
  CFile::~CFile(local_250);
  local_8 = 0xffffffff;
  CString::~CString(local_238);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_01,(short)uVar4);
}

