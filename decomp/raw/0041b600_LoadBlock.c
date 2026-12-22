// LoadBlock @ 0041b600  block .text  size 584

/* NAMES.md: CLoadDataDlg::LoadBlock  [likely] */

void __thiscall CLoadDataDlg::LoadBlock(CLoadDataDlg *this,short param_1)

{
  CString *pCVar1;
  char *_Source;
  LPARAM LVar2;
  CString local_34 [4];
  CString local_30 [4];
  int local_2c;
  CString local_28 [4];
  undefined2 local_24 [2];
  CString local_20 [4];
  CString local_1c [4];
  char local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c292;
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
  pCVar1 = (CString *)CString::Left(local_1c,(int)local_30);
  local_8._0_1_ = 4;
  CString::operator=(local_28,pCVar1);
  local_8._0_1_ = 3;
  CString::~CString(local_30);
  pCVar1 = (CString *)CString::Right(local_28,(int)local_34);
  local_8._0_1_ = 5;
  CString::operator=(local_20,pCVar1);
  local_8 = CONCAT31(local_8._1_3_,3);
  CString::~CString(local_34);
  _Source = (char *)FUN_00404940((undefined4 *)local_20);
  strcpy(local_18,_Source);
  sscanf(local_18,&DAT_0045a314,local_24);
  switch(local_24[0]) {
  case 1:
    LoadBlockType1(this,param_1);
    if (*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c) != 0) {
      local_2c = CEcsMonitor::WriteReg
                           (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c),0,1);
      Sleep(2000);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c));
      CString::Format(local_14,(char *)local_14);
      LVar2 = FUN_00404940((undefined4 *)local_14);
      CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar2);
    }
    break;
  case 2:
    LoadBlockType2(this,param_1);
    break;
  case 3:
    LoadBlockType3(this,param_1);
    break;
  case 4:
    LoadBlockType4(this,param_1);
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

