// FindServiceKeyFile @ 0042a16b  block .text  size 360

/* NAMES.md: FindServiceKeyFile  [sure] */

undefined4 FindServiceKeyFile(char *param_1)

{
  ushort uVar1;
  DWORD DVar2;
  int iVar3;
  undefined2 extraout_var;
  UINT UVar4;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 uVar5;
  undefined1 auStackY_328 [128];
  CFile aCStack_274 [16];
  char acStack_264 [8];
  CHAR local_25c;
  char acStack_25b [255];
  CFileFind local_15c [28];
  short local_140;
  undefined4 local_13c;
  char acStack_138 [256];
  char acStack_38 [32];
  ushort local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cf54;
  pvStack_10 = ExceptionList;
  local_14 = auStackY_328 + 0x88;
  ExceptionList = &pvStack_10;
  CFileFind::CFileFind(local_15c);
  local_8 = 0;
  CNibbleCodec::CNibbleCodec(&local_13c);
  local_8._0_1_ = 1;
  DVar2 = GetLogicalDriveStringsA(0xff,&local_25c);
  if (DVar2 == 0) {
    local_8 = (uint)local_8._1_3_ << 8;
    CNibbleCodec::~CNibbleCodec(&local_13c);
    local_8 = 0xffffffff;
    CFileFind::~CFileFind(local_15c);
    uVar5 = extraout_var;
  }
  else {
    local_140 = 0;
    for (local_18 = 0; uVar1 = local_18, local_18 < 0xff; local_18 = local_18 + 1) {
      if (acStack_264[(short)local_18 + 8] == '\0') {
        local_18 = local_18 + 1;
        if (acStack_264[(short)local_18 + 8] == '\0') {
          acStack_138[local_140] = '\0';
          break;
        }
        local_18 = uVar1;
      }
      else {
        iVar3 = isalpha((int)acStack_264[(short)local_18 + 8]);
        if (iVar3 != 0) {
          acStack_138[local_140] = acStack_264[(short)local_18 + 8];
          local_140 = local_140 + 1;
        }
      }
    }
    for (local_18 = 0; (short)local_18 < local_140; local_18 = local_18 + 1) {
      acStack_264[0] = acStack_138[(short)local_18];
      acStack_264[1] = 0;
      strcat(acStack_264,&DAT_0045b4f8);
      UVar4 = GetDriveTypeA(acStack_264);
      if (UVar4 == 3) {
        strcpy(acStack_38,acStack_264);
        strcat(acStack_38,s_windows_system_0045b4fc);
        iVar3 = CFileFind::FindFile(local_15c,acStack_38,0);
        if (iVar3 == 1) {
          strcat(acStack_38,s__srvkey_key_0045b50c);
          local_8._0_1_ = 2;
          CFile::CFile(aCStack_274,acStack_38,0);
          local_8._0_1_ = 3;
          CFile::Read(aCStack_274,param_1,5);
          CFile::Close(aCStack_274);
          NibbleSwapDecode(param_1,4);
          local_8._0_1_ = 2;
          CFile::~CFile(aCStack_274);
          local_8 = (uint)local_8._1_3_ << 8;
          CNibbleCodec::~CNibbleCodec(&local_13c);
          local_8 = 0xffffffff;
          CFileFind::~CFileFind(local_15c);
          ExceptionList = pvStack_10;
          return CONCAT22(extraout_var_00,1);
        }
      }
    }
    local_8 = (uint)local_8._1_3_ << 8;
    CNibbleCodec::~CNibbleCodec(&local_13c);
    local_8 = 0xffffffff;
    CFileFind::~CFileFind(local_15c);
    uVar5 = extraout_var_01;
  }
  ExceptionList = pvStack_10;
  return CONCAT22(uVar5,0xffff);
}

