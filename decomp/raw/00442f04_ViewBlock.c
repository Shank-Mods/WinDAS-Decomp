// ViewBlock @ 00442f04  block .text  size 440

/* NAMES.md: CViewerDlg::ViewBlock  [likely] */

void __thiscall CViewerDlg::ViewBlock(CViewerDlg *this,short param_1)

{
  CString *pCVar1;
  char *_Source;
  LPARAM LVar2;
  CString local_30 [4];
  CString local_2c [4];
  CString local_28 [4];
  CString local_24 [4];
  short local_20 [2];
  CString local_1c [4];
  CString local_18 [4];
  char local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e058;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_24);
  local_8._0_1_ = 1;
  CString::CString(local_1c);
  local_8._0_1_ = 2;
  CString::CString(local_28);
  local_8._0_1_ = 3;
  CString::operator=(local_18,(char *)(g_stdBlock + param_1 * 0x21c + 0xa4));
  pCVar1 = (CString *)CString::Left(local_18,(int)local_2c);
  local_8._0_1_ = 4;
  CString::operator=(local_24,pCVar1);
  local_8._0_1_ = 3;
  CString::~CString(local_2c);
  pCVar1 = (CString *)CString::Right(local_24,(int)local_30);
  local_8._0_1_ = 5;
  CString::operator=(local_1c,pCVar1);
  local_8 = CONCAT31(local_8._1_3_,3);
  CString::~CString(local_30);
  _Source = (char *)FUN_00404940((undefined4 *)local_1c);
  strcpy(local_14,_Source);
  sscanf(local_14,&DAT_0045f328,local_20);
  CString::Format(g_stdBlock,(char *)local_28);
  LVar2 = FUN_00404940((undefined4 *)local_28);
  CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar2);
  if (local_20[0] == 1) {
    ViewBlockType1(this,param_1);
  }
  else if (local_20[0] == 3) {
    ViewBlockType3(this,param_1);
  }
  local_8._0_1_ = 2;
  CString::~CString(local_28);
  local_8._0_1_ = 1;
  CString::~CString(local_1c);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_24);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

