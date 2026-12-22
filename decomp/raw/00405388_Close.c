// Close @ 00405388  block .text  size 33

/* NAMES.md: CSerialPort::Close  [likely] */

void __fastcall CSerialPort::Close(undefined4 *param_1)

{
  *param_1 = &vftable;
  CloseHandle((HANDLE)param_1[1]);
  return;
}

