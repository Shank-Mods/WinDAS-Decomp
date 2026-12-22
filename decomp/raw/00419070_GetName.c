// GetName @ 00419070  block .text  size 120

/* NAMES.md: COleFont::GetName  [sure] */

CString * __thiscall COleFont::GetName(COleFont *this,CString *param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bfbc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 1;
  COleDispatchDriver::GetProperty((COleDispatchDriver *)this,0,8,local_14);
  CString::CString(param_1,local_14);
  local_8 = local_8 & 0xffffff00;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return param_1;
}

