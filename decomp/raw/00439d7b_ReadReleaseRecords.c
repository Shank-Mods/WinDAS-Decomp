// ReadReleaseRecords @ 00439d7b  block .text  size 576

/* NAMES.md: ReadReleaseRecords  [likely] */

undefined4 ReadReleaseRecords(void *param_1,short param_2,short param_3)

{
  int iVar1;
  char *pcVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  uint uVar3;
  uint uVar4;
  CFile local_3c [16];
  CString local_2c [4];
  short local_28;
  CFileException local_24 [8];
  int local_1c;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d9ab;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_2c);
  local_8 = 0;
  CFile::CFile(local_3c);
  local_8._0_1_ = 1;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8 = CONCAT31(local_8._1_3_,2);
  if (param_2 == 1) {
    iVar1 = CFile::Open(local_3c,s_windas_rls_0045dd34,0,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_2c,s_RELEASE_File_Not_Found__0045dd40);
      }
      else {
        CString::operator=(local_2c,s_RELEASE_File_Err__0045dd58);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_2c);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_2c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
  }
  else {
    if (param_2 != 2) {
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_2c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_01,0xffff);
    }
    iVar1 = CFile::Open(local_3c,s_wincat_rls_0045dd6c,0,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_2c,s_RELEASE_File_Not_Found__0045dd78);
      }
      else {
        CString::operator=(local_2c,s_RELEASE_File_Err__0045dd90);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_2c);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_2c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  CFile::Read(local_3c,param_1,0x34);
  for (local_28 = 0; local_28 < param_3; local_28 = local_28 + 1) {
    CFile::Read(local_3c,(void *)((int)param_1 + local_28 * 0x33),0x34);
  }
  CFile::Close(local_3c);
  local_8._0_1_ = 1;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8 = (uint)local_8._1_3_ << 8;
  CFile::~CFile(local_3c);
  local_8 = 0xffffffff;
  CString::~CString(local_2c);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_02,1);
}

