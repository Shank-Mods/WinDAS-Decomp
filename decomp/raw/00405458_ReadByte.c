// ReadByte @ 00405458  block .text  size 65

/* NAMES.md: CSerialPort::ReadByte  [likely] */

BOOL __thiscall CSerialPort::ReadByte(CSerialPort *this,LPVOID param_1)

{
  BOOL local_c;
  DWORD local_8;
  
  local_c = ReadFile(*(HANDLE *)(this + 4),param_1,1,&local_8,(LPOVERLAPPED)0x0);
  if ((local_c == 1) && (local_8 != 1)) {
    local_c = 0;
  }
  return local_c;
}

