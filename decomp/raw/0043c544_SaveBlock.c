// SaveBlock @ 0043c544  block .text  size 391

/* NAMES.md: CSaveDataDlg::SaveBlock  [likely] */

void CSaveDataDlg::SaveBlock(short param_1)

{
  CString *pCVar1;
  char *_Source;
  CString local_2c [4];
  CString local_28 [4];
  CString local_24 [4];
  undefined2 local_20 [2];
  CString local_1c [4];
  CString local_18 [4];
  char local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dc69;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_24);
  local_8._0_1_ = 1;
  CString::CString(local_1c);
  local_8._0_1_ = 2;
  CString::operator=(local_18,(char *)(g_stdBlock + 0xa4 + param_1 * 0x21c));
  pCVar1 = (CString *)CString::Left(local_18,(int)local_28);
  local_8._0_1_ = 3;
  CString::operator=(local_24,pCVar1);
  local_8._0_1_ = 2;
  CString::~CString(local_28);
  pCVar1 = (CString *)CString::Right(local_24,(int)local_2c);
  local_8._0_1_ = 4;
  CString::operator=(local_1c,pCVar1);
  local_8 = CONCAT31(local_8._1_3_,2);
  CString::~CString(local_2c);
  _Source = (char *)FUN_00404940((undefined4 *)local_1c);
  strcpy(local_14,_Source);
  sscanf(local_14,&DAT_0045e128,local_20);
  switch(local_20[0]) {
  case 1:
    SaveBlockType1(param_1);
    break;
  case 2:
    SaveBlockType2(param_1);
    break;
  case 3:
    SaveBlockType3(param_1);
    break;
  case 4:
    SaveBlockType4(param_1);
  }
  local_8._0_1_ = 1;
  CString::~CString(local_1c);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_24);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

