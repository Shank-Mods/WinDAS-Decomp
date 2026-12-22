// ~CEcsBus @ 0040c0aa  block .text  size 163

/* NAMES.md: CEcsBus::~CEcsBus  [likely] */

void __fastcall CEcsBus::~CEcsBus(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044ad5e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &vftable;
  local_8 = 0;
  free((void *)param_1[0x112]);
  free((void *)param_1[0x113]);
  free((void *)param_1[0x114]);
  free((void *)param_1[0x115]);
  CString::~CString((CString *)(param_1 + 0x216));
  local_8 = 0xffffffff;
  CEcsPort::~CEcsPort(param_1);
  ExceptionList = local_10;
  return;
}

