// ShowMessages @ 00433b56  block .text  size 648

/* NAMES.md: CStepDlg::ShowMessages  [likely] */

void __fastcall CStepDlg::ShowMessages(int param_1)

{
  bool bVar1;
  int iVar2;
  CString *pCVar3;
  void *pvVar4;
  LPARAM LVar5;
  uchar *puVar6;
  CString local_40 [4];
  CString local_3c [4];
  CString local_38 [4];
  uint local_34;
  CString local_30 [4];
  CString local_2c [4];
  undefined4 local_28;
  CString local_24 [4];
  short local_20;
  CString local_1c [4];
  CString local_18 [4];
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d70e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CMsgFile::CMsgFile(&local_28);
  local_8 = 0;
  CString::CString(local_2c);
  local_8._0_1_ = 1;
  CString::CString(local_18);
  local_8._0_1_ = 2;
  CString::CString(local_1c);
  local_8._0_1_ = 3;
  CString::CString(local_24);
  local_8._0_1_ = 4;
  local_20 = 0;
  do {
    if ((7 < local_20) || (*(short *)(&DAT_00460334 + local_20 * 2) == -1)) {
      local_8._0_1_ = 3;
      CString::~CString(local_24);
      local_8._0_1_ = 2;
      CString::~CString(local_1c);
      local_8._0_1_ = 1;
      CString::~CString(local_18);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_2c);
      local_8 = 0xffffffff;
      CMsgFile::~CMsgFile(&local_28);
      ExceptionList = local_10;
      return;
    }
    CMsgFile::GetMessage
              (((int)*(short *)(&DAT_00460334 + local_20 * 2) >> 8) + -0x41,
               *(ushort *)(&DAT_00460334 + local_20 * 2) & 0xff,local_2c);
    iVar2 = CString::Find(local_2c,&DAT_0045cbc4);
    local_14 = (short)iVar2;
    pCVar3 = (CString *)CString::Mid(local_2c,(int)local_30);
    local_8._0_1_ = 5;
    CString::operator=(local_2c,pCVar3);
    local_8 = CONCAT31(local_8._1_3_,4);
    CString::~CString(local_30);
    CString::operator=(local_18,local_2c);
    while( true ) {
      iVar2 = CString::Find(local_18,&DAT_0045cbc8);
      local_14 = (short)iVar2;
      puVar6 = (uchar *)0x1;
      pvVar4 = (void *)CString::Left(local_18,(int)local_38);
      local_8._0_1_ = 6;
      bVar1 = operator(pvVar4,puVar6);
      local_34 = CONCAT31(local_34._1_3_,bVar1);
      local_8._0_1_ = 4;
      CString::~CString(local_38);
      if ((local_34 & 0xff) != 0) break;
      if (local_14 == -1) {
        LVar5 = FUN_00404940((undefined4 *)local_18);
        CListBox::InsertString((CListBox *)(param_1 + 0x83ec),0xffffffff,LVar5);
        break;
      }
      pCVar3 = (CString *)CString::Left(local_18,(int)local_3c);
      local_8._0_1_ = 7;
      CString::operator=(local_1c,pCVar3);
      local_8._0_1_ = 4;
      CString::~CString(local_3c);
      pCVar3 = (CString *)CString::Mid(local_18,(int)local_40);
      local_8._0_1_ = 8;
      CString::operator=(local_24,pCVar3);
      local_8 = CONCAT31(local_8._1_3_,4);
      CString::~CString(local_40);
      LVar5 = FUN_00404940((undefined4 *)local_1c);
      CListBox::InsertString((CListBox *)(param_1 + 0x83ec),0xffffffff,LVar5);
      CString::operator=(local_18,local_24);
    }
    local_20 = local_20 + 1;
  } while( true );
}

