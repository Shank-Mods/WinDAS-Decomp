// GetCount @ 0040555b  block .text  size 333

/* NAMES.md: CMdlSelCmm::GetCount  [sure] */

void CMdlSelCmm::GetCount(void)

{
  undefined1 auStack_24e [26];
  CFile local_234 [16];
  ulong local_224;
  short local_220;
  CString local_21c [4];
  char *local_218;
  CHAR local_214 [256];
  char local_114 [256];
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a2a8;
  pvStack_10 = ExceptionList;
  local_14 = auStack_24e + -0xe;
  ExceptionList = &pvStack_10;
  CString::CString(local_21c);
  local_8 = 0;
  GetModuleFileNameA((HMODULE)0x0,local_214,0xff);
  local_218 = strrchr(local_214,0x5c);
  local_220 = (short)local_218 - (short)local_214;
  strncpy(local_114,local_214,(int)local_220);
  local_114[local_220] = '\0';
  local_8._0_1_ = 1;
  strcat(local_114,s__mdlsel_cmm_00459510);
  CFile::CFile(local_234,local_114,0);
  local_8._0_1_ = 2;
  local_224 = CFile::GetLength(local_234);
  CFile::Close(local_234);
  local_8 = CONCAT31(local_8._1_3_,1);
  CFile::~CFile(local_234);
  local_8 = 0xffffffff;
  CString::~CString(local_21c);
  FUN_0040572c();
  return;
}

