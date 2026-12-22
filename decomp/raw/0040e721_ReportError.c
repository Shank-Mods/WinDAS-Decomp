// ReportError @ 0040e721  block .text  size 31

/* NAMES.md: CEcsPort::ReportError  [guess] */

void __thiscall CEcsPort::ReportError(CEcsPort *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)(this + 0xc) = param_1;
  *(undefined4 *)(this + 0x10) = param_2;
  return;
}

