// ~CEcsPort @ 0040da48  block .text  size 106

/* NAMES.md: CEcsPort::~CEcsPort  [likely] */

void __fastcall CEcsPort::~CEcsPort(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044adfc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &vftable;
  local_8 = 0;
  if (gEcsLoggingOn != 0) {
    EcsCloseLog();
  }
  free((void *)param_1[2]);
  local_8 = 0xffffffff;
  CSerialPort::Close(param_1);
  ExceptionList = local_10;
  return;
}

