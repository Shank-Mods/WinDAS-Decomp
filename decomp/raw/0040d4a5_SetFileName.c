// SetFileName @ 0040d4a5  block .text  size 84

/* NAMES.md: CEcsBus::SetFileName  [likely] */

void __thiscall CEcsBus::SetFileName(int param_1,CString param_2)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044ad71;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::operator=((CString *)(param_1 + 0x858),&param_2);
  local_8 = 0xffffffff;
  CString::~CString(&param_2);
  ExceptionList = local_10;
  return;
}

