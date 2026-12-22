// WriteReleaseRecords @ 0043a1cd  block .text  size 969

/* NAMES.md: WriteReleaseRecords  [likely] */

undefined4 WriteReleaseRecords(int param_1,short param_2,short param_3)

{
  int iVar1;
  char *pcVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  uint uVar3;
  uint uVar4;
  CFile local_84 [16];
  int local_74;
  int local_70;
  int local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  CString local_40 [4];
  CFile local_3c [16];
  CTime local_2c [4];
  short local_28;
  CFileException local_24 [8];
  int local_1c;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d9fe;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_40);
  local_8 = 0;
  CFile::CFile(local_84);
  local_8._0_1_ = 1;
  CFile::CFile(local_3c);
  local_8._0_1_ = 2;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8 = CONCAT31(local_8._1_3_,3);
  if (param_2 == 1) {
    iVar1 = CFile::Open(local_84,s_windas_rls_0045de34,0x1001,local_24);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_40,s_Release_Version_File_Not_Found__0045de40);
      }
      else {
        CString::operator=(local_40,s_Release_Version_File_Err__0045de60);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_40);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8._0_1_ = 1;
      CFile::~CFile(local_3c);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_84);
      local_8 = 0xffffffff;
      CString::~CString(local_40);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
    iVar1 = CFile::Open(local_3c,s_serv_exp_0045de7c,0x1001,local_24);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_40,s_Expert_File_Not_Found__0045de88);
      }
      else {
        CString::operator=(local_40,s_Expert_File_Err__0045dea0);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_40);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8._0_1_ = 1;
      CFile::~CFile(local_3c);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_84);
      local_8 = 0xffffffff;
      CString::~CString(local_40);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  else {
    if (param_2 != 2) {
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8._0_1_ = 1;
      CFile::~CFile(local_3c);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_84);
      local_8 = 0xffffffff;
      CString::~CString(local_40);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_02,0xffff);
    }
    iVar1 = CFile::Open(local_84,s_wincat_rls_0045deb4,0x1001,local_24);
    if (iVar1 == 0) {
      if (local_1c == 2) {
        CString::operator=(local_40,s_Release_Version_File_Not_Found__0045dec0);
      }
      else {
        CString::operator=(local_40,s_Release_Version_File_Err__0045dee0);
      }
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_40);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_24);
      local_8._0_1_ = 1;
      CFile::~CFile(local_3c);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_84);
      local_8 = 0xffffffff;
      CString::~CString(local_40);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_01,0xffff);
    }
  }
  local_74 = param_3 + 1;
  CTime::GetTickCount();
  local_70 = CTime::GetYear(local_2c);
  local_6c = CTime::GetMonth(local_2c);
  local_68 = CTime::GetDay(local_2c);
  local_64 = CTime::GetHour(local_2c);
  local_60 = CTime::GetMinute(local_2c);
  CFile::Write(local_84,&local_74,0x34);
  if (param_2 == 1) {
    CFile::Write(local_3c,&local_74,0x34);
    CFile::Close(local_3c);
  }
  for (local_28 = 0; local_28 < param_3; local_28 = local_28 + 1) {
    CFile::Write(local_84,(void *)(param_1 + local_28 * 0x33),0x34);
  }
  CFile::Close(local_84);
  local_8._0_1_ = 2;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8._0_1_ = 1;
  CFile::~CFile(local_3c);
  local_8 = (uint)local_8._1_3_ << 8;
  CFile::~CFile(local_84);
  local_8 = 0xffffffff;
  CString::~CString(local_40);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_03,1);
}

