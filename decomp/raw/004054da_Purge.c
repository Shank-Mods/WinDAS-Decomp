// Purge @ 004054da  block .text  size 34

/* NAMES.md: CSerialPort::Purge  [likely] */

BOOL __fastcall CSerialPort::Purge(int param_1)

{
  BOOL BVar1;
  
  BVar1 = PurgeComm(*(HANDLE *)(param_1 + 4),3);
  return BVar1;
}

