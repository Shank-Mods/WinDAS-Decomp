// WriteByte @ 00405499  block .text  size 65

/* NAMES.md: CSerialPort::WriteByte  [sure] */

BOOL __thiscall CSerialPort::WriteByte(CSerialPort *this,undefined1 param_1)

{
  DWORD local_c;
  BOOL local_8;
  
  local_8 = WriteFile(*(HANDLE *)(this + 4),&param_1,1,&local_c,(LPOVERLAPPED)0x0);
  if ((local_8 == 1) && (local_c != 1)) {
    local_8 = 0;
  }
  return local_8;
}

