// ~CGdiObject @ 004154b0  block .text  size 81

/* NAMES.md: CGdiObject::~CGdiObject  [sure] */

void __fastcall CGdiObject::~CGdiObject(CGdiObject *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044b8a9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &PTR_LAB_00450c20;
  local_8 = 0;
  ::CGdiObject::DeleteObject(param_1);
  local_8 = 0xffffffff;
  CObject::~CObject((undefined4 *)param_1);
  ExceptionList = local_10;
  return;
}

