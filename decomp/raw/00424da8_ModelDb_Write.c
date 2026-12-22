// ModelDb_Write @ 00424da8  block .text  size 2747

/* NAMES.md: ModelDb_Write  [sure] */

undefined4 ModelDb_Write(int param_1,short param_2,short param_3)

{
  int iVar1;
  char *pcVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  size_t sVar3;
  undefined2 extraout_var_01;
  uint uVar4;
  uint uVar5;
  CFile local_24c [16];
  short local_23c;
  CString local_238 [4];
  char *local_234;
  CHAR local_230 [256];
  undefined4 local_130;
  char local_12c [256];
  short local_2c;
  CFileException local_28 [8];
  int local_20;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cbb4;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFile::CFile(local_24c);
  local_8 = 0;
  CNibbleCodec::CNibbleCodec(&local_14);
  local_8._0_1_ = 1;
  CServiceKey::CServiceKey(&local_130);
  local_8._0_1_ = 2;
  CFileException::CFileException(local_28,0,0xffffffff,(char *)0x0);
  local_8._0_1_ = 3;
  CString::CString(local_238);
  local_8 = CONCAT31(local_8._1_3_,4);
  GetModuleFileNameA((HMODULE)0x0,local_230,0xff);
  local_234 = strrchr(local_230,0x5c);
  local_23c = (short)local_234 - (short)local_230;
  strncpy(local_12c,local_230,(int)local_23c);
  local_12c[local_23c] = '\0';
  if (param_3 == 1) {
    strcat(local_12c,s__mdlsel_sel_0045b0b8);
    iVar1 = CFile::Open(local_24c,local_12c,0x1001,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_20 == 2) {
        CString::operator=(local_238,s_DB_MASTER__File_Not_Found__0045b0c4);
      }
      else {
        CString::operator=(local_238,s_DB_MASTER__File_Err__0045b0e0);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_238);
      AfxMessageBox(pcVar2,uVar4,uVar5);
      local_8._0_1_ = 3;
      CString::~CString(local_238);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_28);
      local_8._0_1_ = 1;
      CServiceKey::~CServiceKey(&local_130);
      local_8 = (uint)local_8._1_3_ << 8;
      CNibbleCodec::~CNibbleCodec(&local_14);
      local_8 = 0xffffffff;
      CFile::~CFile(local_24c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var,0xffff);
    }
  }
  else {
    strcat(local_12c,s__mdlsel_ins_0045b0f8);
    iVar1 = CFile::Open(local_24c,local_12c,0x1001,(CFileException *)0x0);
    if (iVar1 == 0) {
      if (local_20 == 2) {
        CString::operator=(local_238,s_DB_INSTALL__File_Not_Found__0045b104);
      }
      else {
        CString::operator=(local_238,s_DB_INSTALL__File_Err__0045b120);
      }
      uVar5 = 0;
      uVar4 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_238);
      AfxMessageBox(pcVar2,uVar4,uVar5);
      local_8._0_1_ = 3;
      CString::~CString(local_238);
      local_8._0_1_ = 2;
      CFileException::~CFileException((undefined4 *)local_28);
      local_8._0_1_ = 1;
      CServiceKey::~CServiceKey(&local_130);
      local_8 = (uint)local_8._1_3_ << 8;
      CNibbleCodec::~CNibbleCodec(&local_14);
      local_8 = 0xffffffff;
      CFile::~CFile(local_24c);
      ExceptionList = local_10;
      return CONCAT22(extraout_var_00,0xffff);
    }
  }
  for (local_2c = 0; local_2c < param_2; local_2c = local_2c + 1) {
    if (*(char *)(param_1 + local_2c * 0x80) == '\0') {
      if (*(char *)(param_1 + 0x16 + local_2c * 0x80) == '\0') {
        if (*(char *)(param_1 + 0x20 + local_2c * 0x80) == '\0') {
          if (*(short *)(param_1 + 0x14 + local_2c * 0x80) == 0) {
            if (*(short *)(param_1 + 0x2a + local_2c * 0x80) == 0) {
              if (*(short *)(param_1 + 0x2c + local_2c * 0x80) == 0) {
                if (*(short *)(param_1 + 0x2e + local_2c * 0x80) == 0) {
                  if (*(char *)(param_1 + 0x30 + local_2c * 0x80) != '\0') {
                    sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
                    NibbleSwapEncode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
                    NibbleSwapEncode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
                    NibbleSwapEncode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
                    NibbleSwapEncode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
                    CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
                    sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
                    NibbleSwapDecode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
                    NibbleSwapDecode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
                    NibbleSwapDecode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
                    sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
                    NibbleSwapDecode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
                  }
                }
                else {
                  CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
                }
              }
              else {
                CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
              }
            }
            else {
              CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
            }
          }
          else {
            CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
          }
        }
        else {
          sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
          NibbleSwapEncode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
          NibbleSwapEncode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
          NibbleSwapEncode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
          NibbleSwapEncode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
          CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
          sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
          NibbleSwapDecode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
          NibbleSwapDecode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
          NibbleSwapDecode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
          sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
          NibbleSwapDecode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
        }
      }
      else {
        sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
        NibbleSwapEncode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
        NibbleSwapEncode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
        NibbleSwapEncode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
        NibbleSwapEncode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
        CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
        sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
        NibbleSwapDecode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
        NibbleSwapDecode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
        NibbleSwapDecode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
        sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
        NibbleSwapDecode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
      }
    }
    else {
      sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
      NibbleSwapEncode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
      NibbleSwapEncode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
      NibbleSwapEncode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
      NibbleSwapEncode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
      CFile::Write(local_24c,(void *)(param_1 + local_2c * 0x80),0x80);
      sVar3 = strlen((char *)(param_1 + local_2c * 0x80));
      NibbleSwapDecode((char *)(param_1 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x16 + local_2c * 0x80));
      NibbleSwapDecode((char *)(param_1 + 0x16 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x20 + local_2c * 0x80));
      NibbleSwapDecode((char *)(param_1 + 0x20 + local_2c * 0x80),(short)sVar3);
      sVar3 = strlen((char *)(param_1 + 0x30 + local_2c * 0x80));
      NibbleSwapDecode((char *)(param_1 + 0x30 + local_2c * 0x80),(short)sVar3);
    }
  }
  CFile::Close(local_24c);
  local_8._0_1_ = 3;
  CString::~CString(local_238);
  local_8._0_1_ = 2;
  CFileException::~CFileException((undefined4 *)local_28);
  local_8._0_1_ = 1;
  CServiceKey::~CServiceKey(&local_130);
  local_8 = (uint)local_8._1_3_ << 8;
  CNibbleCodec::~CNibbleCodec(&local_14);
  local_8 = 0xffffffff;
  CFile::~CFile(local_24c);
  ExceptionList = local_10;
  return CONCAT22(extraout_var_01,1);
}

