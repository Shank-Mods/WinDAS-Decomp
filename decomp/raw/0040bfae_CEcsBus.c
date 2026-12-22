// CEcsBus @ 0040bfae  block .text  size 252

/* NAMES.md: CEcsBus::CEcsBus  [likely] */

undefined4 * __fastcall CEcsBus::CEcsBus(undefined4 *param_1)

{
  void *pvVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ad4b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CEcsPort::CEcsPort(param_1);
  local_8 = 0;
  CString::CString((CString *)(param_1 + 0x216));
  *param_1 = &vftable;
  pvVar1 = calloc(4000,0x24);
  param_1[0x112] = pvVar1;
  pvVar1 = calloc(100,0x20);
  param_1[0x113] = pvVar1;
  pvVar1 = calloc(0x100,0x10);
  param_1[0x114] = pvVar1;
  pvVar1 = calloc(0x100,0x24);
  param_1[0x115] = pvVar1;
  param_1[0x86] = 1;
  param_1[0x87] = 1;
  param_1[0x88] = 1;
  param_1[0x89] = 1;
  param_1[0x116] = 0;
  ExceptionList = local_10;
  return param_1;
}

