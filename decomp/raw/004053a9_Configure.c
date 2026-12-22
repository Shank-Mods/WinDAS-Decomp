// Configure @ 004053a9  block .text  size 175

/* NAMES.md: CSerialPort::Configure  [sure] */

BOOL __thiscall
CSerialPort::Configure
          (CSerialPort *this,uint param_1,BYTE param_2,BYTE param_3,BYTE param_4,uint param_5)

{
  int local_38;
  _DCB local_34;
  _COMMTIMEOUTS local_18;
  
  local_38 = GetCommState(*(HANDLE *)(this + 4),&local_34);
  if (local_38 == 1) {
    local_34.BaudRate = param_1;
    local_34.ByteSize = param_2;
    local_34.Parity = param_3;
    local_34.StopBits = param_4;
    local_38 = SetCommState(*(HANDLE *)(this + 4),&local_34);
  }
  if (local_38 == 1) {
    local_18.ReadIntervalTimeout = param_5;
    local_18.ReadTotalTimeoutMultiplier = (int)(10000 / (ulonglong)param_1) * 2 + 2;
    local_18.ReadTotalTimeoutConstant = param_5;
    local_18.WriteTotalTimeoutMultiplier = (int)(10000 / (ulonglong)param_1) * 2 + 2;
    local_18.WriteTotalTimeoutConstant = param_5 / 100;
    local_38 = SetCommTimeouts(*(HANDLE *)(this + 4),&local_18);
  }
  return local_38;
}

