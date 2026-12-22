// SaveFile @ 0040d4f9  block .text  size 281

/* NAMES.md: CEcsBus::SaveFile  [likely] */

int __thiscall CEcsBus::SaveFile(void *param_1,CString param_2)

{
  int iVar1;
  CString *pCVar2;
  char *pcVar3;
  uint uVar4;
  CFileException *pCVar5;
  CString local_30 [4];
  CString local_2c [4];
  CFile local_28 [16];
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044ada8;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8._0_1_ = 1;
  CFile::CFile(local_28);
  local_8._0_1_ = 2;
  pCVar2 = (CString *)operator+(local_2c,(char *)((int)param_1 + 0x858));
  local_8._0_1_ = 3;
  pCVar2 = (CString *)operator+(local_30,pCVar2);
  local_8._0_1_ = 4;
  CString::operator=(local_14,pCVar2);
  local_8._0_1_ = 3;
  CString::~CString(local_30);
  local_8 = CONCAT31(local_8._1_3_,2);
  CString::~CString(local_2c);
  pCVar5 = (CFileException *)0x0;
  uVar4 = 0x1021;
  pcVar3 = (char *)FUN_00404940((undefined4 *)local_14);
  local_18 = CFile::Open(local_28,pcVar3,uVar4,pCVar5);
  if (local_18 != 0) {
    SaveTables(param_1,(int *)local_28);
    CFile::Close(local_28);
  }
  iVar1 = local_18;
  local_8._0_1_ = 1;
  CFile::~CFile(local_28);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_14);
  local_8 = 0xffffffff;
  CString::~CString(&param_2);
  ExceptionList = local_10;
  return iVar1;
}

