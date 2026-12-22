// GetCount @ 00419513  block .text  size 713

/* NAMES.md: CHelpTextFile::GetCount  [likely] */

uint CHelpTextFile::GetCount(short param_1)

{
  int iVar1;
  char *pcVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  uint uVar3;
  uint uVar4;
  CFile local_244 [16];
  uint local_234;
  short local_230;
  CString local_22c [4];
  char *local_228;
  CHAR local_224 [256];
  char local_124 [256];
  CFileException local_24 [8];
  int local_1c;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c013;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_22c);
  local_8 = 0;
  CFile::CFile(local_244);
  local_8._0_1_ = 1;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8 = CONCAT31(local_8._1_3_,2);
  GetModuleFileNameA((HMODULE)0x0,local_224,0xff);
  local_228 = strrchr(local_224,0x5c);
  local_230 = (short)local_228 - (short)local_224;
  strncpy(local_124,local_224,(int)local_230);
  local_124[local_230] = '\0';
  if (param_1 == 1) {
    strcat(local_124,s__dashlp_txt_00459ffc);
    iVar1 = CFile::Open(local_244,local_124,0,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_22c,s_DAS_HELP_File_Not_Found__0045a008);
      }
      else {
        CString::operator=(local_22c,s_DAS_HELP_File_Err__0045a024);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_22c);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_244);
      local_8 = 0xffffffff;
      CString::~CString(local_22c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
  }
  else {
    strcat(local_124,s__catshlp_txt_0045a038);
    iVar1 = CFile::Open(local_244,local_124,0,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_22c,s_CATS_HELP_File_Not_Found__0045a048);
      }
      else {
        CString::operator=(local_22c,s_CATS_HELP_File_Err__0045a064);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_22c);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_244);
      local_8 = 0xffffffff;
      CString::~CString(local_22c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  local_234 = CFile::GetLength(local_244);
  CFile::Close(local_244);
  uVar3 = local_234 / 0x96;
  local_8._0_1_ = 1;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8 = (uint)local_8._1_3_ << 8;
  CFile::~CFile(local_244);
  local_8 = 0xffffffff;
  CString::~CString(local_22c);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_01,(short)uVar3);
}

