// MpuWriteBlock @ 00427230  block .text  size 407

/* NAMES.md: MpuWriteBlock  [likely] */

void MpuWriteBlock(short param_1,int param_2,int param_3)

{
  CString *pCVar1;
  char *_Source;
  CString local_30 [4];
  CString local_2c [4];
  CString local_28 [4];
  short local_24 [2];
  CString local_20 [4];
  CString local_1c [4];
  char local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cdaf;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_1c);
  local_8 = 0;
  CString::CString(local_28);
  local_8._0_1_ = 1;
  CString::CString(local_20);
  local_8._0_1_ = 2;
  CString::CString(local_14);
  local_8._0_1_ = 3;
  CString::operator=(local_1c,(char *)(g_stdBlock + 0xa4 + param_1 * 0x21c));
  pCVar1 = (CString *)CString::Left(local_1c,(int)local_2c);
  local_8._0_1_ = 4;
  CString::operator=(local_28,pCVar1);
  local_8._0_1_ = 3;
  CString::~CString(local_2c);
  pCVar1 = (CString *)CString::Right(local_28,(int)local_30);
  local_8._0_1_ = 5;
  CString::operator=(local_20,pCVar1);
  local_8 = CONCAT31(local_8._1_3_,3);
  CString::~CString(local_30);
  _Source = (char *)FUN_00404940((undefined4 *)local_20);
  strcpy(local_18,_Source);
  sscanf(local_18,&DAT_0045b23c,local_24);
  if (local_24[0] == 2) {
    MpuWriteBlockType2(param_1,param_2);
  }
  else if (local_24[0] == 3) {
    MpuWriteBlockType3(param_1,param_3);
  }
  else if (local_24[0] == 4) {
    MpuWriteBlockType4(param_1,param_3);
  }
  local_8._0_1_ = 2;
  CString::~CString(local_14);
  local_8._0_1_ = 1;
  CString::~CString(local_20);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_28);
  local_8 = 0xffffffff;
  CString::~CString(local_1c);
  ExceptionList = local_10;
  return;
}

