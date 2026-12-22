// CheckExpertFile @ 0043a682  block .text  size 1063

/* NAMES.md: CheckExpertFile  [likely] */

undefined4 CheckExpertFile(void)

{
  int iVar1;
  char *pcVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  uint uVar4;
  uint uVar5;
  CFile local_b0 [16];
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  CString local_6c [4];
  CFile local_68 [16];
  CFileException local_58 [8];
  int local_50;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044da2f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFile::CFile(local_b0);
  local_8 = 0;
  CFile::CFile(local_68);
  local_8._0_1_ = 1;
  CFileException::CFileException(local_58,0,0xffffffff,(char *)0x0);
  local_8._0_1_ = 2;
  CString::CString(local_6c);
  local_8._0_1_ = 3;
  iVar1 = CFile::Open(local_b0,s_windas_rls_0045defc,0,local_58);
  if (iVar1 == 0) {
    if (local_50 == 2) {
      CString::operator=(local_6c,s_Release_Version_File_Not_Found__0045df08);
    }
    else {
      CString::operator=(local_6c,s_Release_Version_File_Err__0045df28);
    }
    uVar5 = 0;
    uVar4 = 0;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_6c);
    AfxMessageBox(pcVar2,uVar4,uVar5);
    local_8._0_1_ = 2;
    CString::~CString(local_6c);
    local_8._0_1_ = 1;
    CFileException::~CFileException((undefined4 *)local_58);
    local_8 = (uint)local_8._1_3_ << 8;
    CFile::~CFile(local_68);
    local_8 = 0xffffffff;
    CFile::~CFile(local_b0);
    uVar3 = CONCAT22(extraout_var,0xffff);
  }
  else {
    iVar1 = CFile::Open(local_68,s_serv_exp_0045df44,0,local_58);
    if (iVar1 == 0) {
      if (local_50 == 2) {
        CString::operator=(local_6c,s_Expert_File_Not_Found__0045df50);
      }
      else {
        CString::operator=(local_6c,s_Expert_File_Err__0045df68);
      }
      local_8._0_1_ = 2;
      CString::~CString(local_6c);
      local_8._0_1_ = 1;
      CFileException::~CFileException((undefined4 *)local_58);
      local_8 = (uint)local_8._1_3_ << 8;
      CFile::~CFile(local_68);
      local_8 = 0xffffffff;
      CFile::~CFile(local_b0);
      uVar3 = CONCAT22(extraout_var_00,0xffff);
    }
    else {
      CFile::Read(local_b0,&local_a0,0x34);
      CFile::Read(local_68,&local_44,0x34);
      CFile::Close(local_b0);
      CFile::Close(local_68);
      if (local_a0 == local_44) {
        if (local_9c == local_40) {
          if (local_98 == local_3c) {
            if (local_94 == local_38) {
              if (local_90 == local_34) {
                if (local_8c == local_30) {
                  local_8._0_1_ = 2;
                  CString::~CString(local_6c);
                  local_8._0_1_ = 1;
                  CFileException::~CFileException((undefined4 *)local_58);
                  local_8 = (uint)local_8._1_3_ << 8;
                  CFile::~CFile(local_68);
                  local_8 = 0xffffffff;
                  CFile::~CFile(local_b0);
                  uVar3 = CONCAT22(extraout_var_07,1);
                }
                else {
                  local_8._0_1_ = 2;
                  CString::~CString(local_6c);
                  local_8._0_1_ = 1;
                  CFileException::~CFileException((undefined4 *)local_58);
                  local_8 = (uint)local_8._1_3_ << 8;
                  CFile::~CFile(local_68);
                  local_8 = 0xffffffff;
                  CFile::~CFile(local_b0);
                  uVar3 = CONCAT22(extraout_var_06,0xffff);
                }
              }
              else {
                local_8._0_1_ = 2;
                CString::~CString(local_6c);
                local_8._0_1_ = 1;
                CFileException::~CFileException((undefined4 *)local_58);
                local_8 = (uint)local_8._1_3_ << 8;
                CFile::~CFile(local_68);
                local_8 = 0xffffffff;
                CFile::~CFile(local_b0);
                uVar3 = CONCAT22(extraout_var_05,0xffff);
              }
            }
            else {
              local_8._0_1_ = 2;
              CString::~CString(local_6c);
              local_8._0_1_ = 1;
              CFileException::~CFileException((undefined4 *)local_58);
              local_8 = (uint)local_8._1_3_ << 8;
              CFile::~CFile(local_68);
              local_8 = 0xffffffff;
              CFile::~CFile(local_b0);
              uVar3 = CONCAT22(extraout_var_04,0xffff);
            }
          }
          else {
            local_8._0_1_ = 2;
            CString::~CString(local_6c);
            local_8._0_1_ = 1;
            CFileException::~CFileException((undefined4 *)local_58);
            local_8 = (uint)local_8._1_3_ << 8;
            CFile::~CFile(local_68);
            local_8 = 0xffffffff;
            CFile::~CFile(local_b0);
            uVar3 = CONCAT22(extraout_var_03,0xffff);
          }
        }
        else {
          local_8._0_1_ = 2;
          CString::~CString(local_6c);
          local_8._0_1_ = 1;
          CFileException::~CFileException((undefined4 *)local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          CFile::~CFile(local_68);
          local_8 = 0xffffffff;
          CFile::~CFile(local_b0);
          uVar3 = CONCAT22(extraout_var_02,0xffff);
        }
      }
      else {
        local_8._0_1_ = 2;
        CString::~CString(local_6c);
        local_8._0_1_ = 1;
        CFileException::~CFileException((undefined4 *)local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        CFile::~CFile(local_68);
        local_8 = 0xffffffff;
        CFile::~CFile(local_b0);
        uVar3 = CONCAT22(extraout_var_01,0xffff);
      }
    }
  }
  ExceptionList = local_10;
  return uVar3;
}

