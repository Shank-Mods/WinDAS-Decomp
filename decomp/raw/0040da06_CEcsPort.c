// CEcsPort @ 0040da06  block .text  size 66

/* NAMES.md: CEcsPort::CEcsPort  [likely] */

undefined4 * __fastcall CEcsPort::CEcsPort(undefined4 *param_1)

{
  void *pvVar1;
  
  CSerialPort::CSerialPort(param_1);
  *param_1 = &vftable;
  pvVar1 = calloc(0x40,0x98);
  param_1[2] = pvVar1;
  param_1[0x85] = 0;
  return param_1;
}

