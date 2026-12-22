// LoadFile @ 0040bdf1  block .text  size 106

/* NAMES.md: CEcsMonitor::LoadFile  [likely] */

int __thiscall CEcsMonitor::LoadFile(void *param_1,CString param_2)

{
  int iVar1;
  CString aCStack_25 [21];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044ad12;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::CString(aCStack_25 + -3,&param_2);
  iVar1 = CEcsBus::LoadFile(param_1,SUB41(param_1,0));
  local_8 = 0xffffffff;
  CString::~CString(&param_2);
  ExceptionList = local_10;
  return iVar1;
}

