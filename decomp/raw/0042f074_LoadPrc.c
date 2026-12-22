// LoadPrc @ 0042f074  block .text  size 521

/* NAMES.md: CStepDlg::LoadPrc  [sure] */

void __fastcall CStepDlg::LoadPrc(CString *param_1)

{
  char *pcVar1;
  undefined4 *puVar2;
  CString *pCVar3;
  CString *this;
  uint uVar4;
  CFileException *pCVar5;
  CString local_50 [4];
  CString local_4c [4];
  CFile local_48 [16];
  CString local_38 [4];
  CString local_34 [4];
  CString local_30 [4];
  CString local_2c [4];
  short local_28;
  CFileException local_24 [20];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d59f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFile::CFile(local_48);
  local_8 = 0;
  CFileException::CFileException(local_24,0,0xffffffff,(char *)0x0);
  local_8._0_1_ = 1;
  CString::CString(local_34);
  local_8._0_1_ = 2;
  CString::CString(local_2c);
  local_8._0_1_ = 3;
  CString::CString(local_38);
  local_8._0_1_ = 4;
  CString::CString(local_30);
  local_8 = CONCAT31(local_8._1_3_,5);
  pCVar5 = local_24;
  uVar4 = 0;
  pcVar1 = (char *)FUN_00404940(&g_strPrcPath);
  CFile::Open(local_48,pcVar1,uVar4,pCVar5);
  CFile::Read(local_48,*(void **)(param_1 + 0x8360),0x80);
  local_28 = 1;
  while ((local_28 < 0x100 &&
         (uVar4 = CFile::Read(local_48,(void *)(*(int *)(param_1 + 0x8360) + local_28 * 0x82),0x80),
         0x7f < uVar4))) {
    local_28 = local_28 + 1;
  }
  CFile::Close(local_48);
  CString::Format(this,(char *)local_2c);
  CString::Format(param_1,(char *)local_30);
  puVar2 = (undefined4 *)CString::Mid(local_2c,(int)local_4c);
  local_8._0_1_ = 6;
  CString::Format((CString *)*puVar2,(char *)local_38);
  local_8._0_1_ = 5;
  CString::~CString(local_4c);
  pCVar3 = (CString *)operator+(local_50,local_38);
  local_8._0_1_ = 7;
  CString::operator=(local_2c,pCVar3);
  local_8._0_1_ = 5;
  CString::~CString(local_50);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_2c);
  CWnd::SetWindowTextA((CWnd *)param_1,pcVar1);
  local_8._0_1_ = 4;
  CString::~CString(local_30);
  local_8._0_1_ = 3;
  CString::~CString(local_38);
  local_8._0_1_ = 2;
  CString::~CString(local_2c);
  local_8._0_1_ = 1;
  CString::~CString(local_34);
  local_8 = (uint)local_8._1_3_ << 8;
  CFileException::~CFileException((undefined4 *)local_24);
  local_8 = 0xffffffff;
  CFile::~CFile(local_48);
  ExceptionList = local_10;
  return;
}

