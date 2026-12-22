// CEcsPort @ 0040d96f  block .text  size 151

/* NAMES.md: CEcsPort::CEcsPort  [sure] */

undefined4 * __thiscall CEcsPort::CEcsPort(CEcsPort *this,CString *param_1)

{
  void *pvVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ade9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSerialPort::CSerialPort((CSerialPort *)this,param_1);
  local_8 = 0;
  *(undefined ***)this = &vftable;
  pvVar1 = calloc(0x40,0x98);
  *(void **)(this + 8) = pvVar1;
  *(undefined4 *)(this + 0x214) = 0;
  CSerialPort::Configure((CSerialPort *)this,0x2580,'\b','\0','\0',3000);
  EcsSetLogging(0);
  ExceptionList = local_10;
  return (undefined4 *)this;
}

