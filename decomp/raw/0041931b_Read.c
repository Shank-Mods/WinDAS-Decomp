// Read @ 0041931b  block .text  size 369

/* NAMES.md: CHelpTextFile::Read  [likely] */

void CHelpTextFile::Read(int param_1,short param_2,short param_3)

{
  undefined1 auStack_242 [14];
  CFile local_234 [16];
  short local_224;
  CString local_220 [4];
  char *local_21c;
  CHAR local_218 [256];
  char local_118 [256];
  short local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bfe8;
  pvStack_10 = ExceptionList;
  local_14 = auStack_242 + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_220);
  local_8 = 0;
  GetModuleFileNameA((HMODULE)0x0,local_218,0xff);
  local_21c = strrchr(local_218,0x5c);
  local_224 = (short)local_21c - (short)local_218;
  strncpy(local_118,local_218,(int)local_224);
  local_118[local_224] = '\0';
  local_8 = CONCAT31(local_8._1_3_,1);
  if (param_3 == 1) {
    strcat(local_118,s__dashlp_txt_00459fb4);
  }
  else {
    strcat(local_118,s__catshlp_txt_00459fc0);
  }
  CFile::CFile(local_234,local_118,0);
  local_8._0_1_ = 2;
  for (local_18 = 0; local_18 < param_2; local_18 = local_18 + 1) {
    CFile::Read(local_234,(void *)(param_1 + local_18 * 0x96),0x96);
  }
  CFile::Close(local_234);
  local_8 = CONCAT31(local_8._1_3_,1);
  CFile::~CFile(local_234);
  local_8 = 0xffffffff;
  CString::~CString(local_220);
  FUN_00419500();
  return;
}

