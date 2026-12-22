// Load @ 00404e68  block .text  size 183

/* NAMES.md: CChsData::Load  [likely] */

int __thiscall CChsData::Load(CChsData *this,undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  CFileException *pCVar4;
  CFile local_28 [16];
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044a23b;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8._0_1_ = 1;
  CFile::CFile(local_28);
  local_8 = CONCAT31(local_8._1_3_,2);
  pCVar4 = (CFileException *)0x0;
  uVar3 = 0x40;
  pcVar2 = (char *)FUN_00404940(&param_1);
  local_18 = CFile::Open(local_28,pcVar2,uVar3,pCVar4);
  if (local_18 != 0) {
    Clear((int)this);
    Read(this,(int *)local_28);
    CFile::Close(local_28);
  }
  iVar1 = local_18;
  local_8._0_1_ = 1;
  CFile::~CFile(local_28);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_14);
  local_8 = 0xffffffff;
  CString::~CString((CString *)&param_1);
  ExceptionList = local_10;
  return iVar1;
}

