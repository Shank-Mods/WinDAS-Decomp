// Read @ 0040a22d  block .text  size 442

/* NAMES.md: CMdlSelCus::Read  [sure] */

void CMdlSelCus::Read(int param_1,short param_2)

{
  uint uVar1;
  undefined1 auStack_252 [26];
  CFile local_238 [16];
  short local_228;
  CString local_224 [4];
  char *local_220;
  CHAR local_21c [256];
  char local_11c [256];
  short local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ab23;
  pvStack_10 = ExceptionList;
  local_14 = auStack_252 + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_224);
  local_8 = 0;
  CNibbleCodec::CNibbleCodec(&local_18);
  local_8._0_1_ = 1;
  GetModuleFileNameA((HMODULE)0x0,local_21c,0xff);
  local_220 = strrchr(local_21c,0x5c);
  local_228 = (short)local_220 - (short)local_21c;
  strncpy(local_11c,local_21c,(int)local_228);
  local_11c[local_228] = '\0';
  local_8._0_1_ = 2;
  strcat(local_11c,s__mdlsel_cus_00459894);
  CFile::CFile(local_238,local_11c,0);
  local_8 = CONCAT31(local_8._1_3_,3);
  local_1c = 0;
  do {
    if (param_2 <= local_1c) {
LAB_0040a39a:
      CFile::Close(local_238);
      local_8._0_1_ = 2;
      CFile::~CFile(local_238);
      local_8 = (uint)local_8._1_3_ << 8;
      CNibbleCodec::~CNibbleCodec(&local_18);
      local_8 = 0xffffffff;
      CString::~CString(local_224);
      FUN_0040a477();
      return;
    }
    uVar1 = CFile::Read(local_238,(void *)(param_1 + local_1c * 0x16),0x16);
    if (uVar1 < 0x16) {
      NibbleSwapDecode((char *)(param_1 + 2 + local_1c * 0x16),0x13);
      goto LAB_0040a39a;
    }
    NibbleSwapDecode((char *)(param_1 + 2 + local_1c * 0x16),0x13);
    local_1c = local_1c + 1;
  } while( true );
}

