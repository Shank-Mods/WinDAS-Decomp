// GetReleaseCount @ 00439fbb  block .text  size 530

/* NAMES.md: GetReleaseCount  [likely] */

short GetReleaseCount(short param_1)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  CFile local_3c [16];
  uint local_2c;
  CString local_28 [4];
  CFileException local_24 [8];
  int local_1c;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d9d0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_28);
  local_8 = 0;
  CFile::CFile(local_3c);
  local_8._0_1_ = 1;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8 = CONCAT31(local_8._1_3_,2);
  if (param_1 == 1) {
    iVar1 = CFile::Open(local_3c,s_windas_rls_0045dda4,0,local_24);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_28,s_Release_Version_File_Not_Found__0045ddb0);
      }
      else {
        CString::operator=(local_28,s_Release_Version_File_Err__0045ddd0);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_28);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_28);
      ExceptionList = local_10;
      return -1;
    }
  }
  else {
    if (param_1 != 2) {
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_28);
      ExceptionList = local_10;
      return -1;
    }
    iVar1 = CFile::Open(local_3c,s_wincat_rls_0045ddec,0,local_24);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_28,s_Release_Version_File_Not_Found__0045ddf8);
      }
      else {
        CString::operator=(local_28,s_Release_Version_File_Err__0045de18);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_28);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_3c);
      local_8 = 0xffffffff;
      CString::~CString(local_28);
      ExceptionList = local_10;
      return -1;
    }
  }
  local_2c = CFile::GetLength(local_3c);
  CFile::Close(local_3c);
  uVar3 = local_2c / 0x34;
  local_8._0_1_ = 1;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8 = (uint)local_8._1_3_ << 8;
  CFile::~CFile(local_3c);
  local_8 = 0xffffffff;
  CString::~CString(local_28);
  ExceptionList = local_10;
  return (short)uVar3 + -1;
}

