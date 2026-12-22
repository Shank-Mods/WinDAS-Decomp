// SendPacketRaw @ 0040e52d  block .text  size 326

/* NAMES.md: CEcsPort::SendPacketRaw  [sure] */

BOOL __thiscall CEcsPort::SendPacketRaw(CEcsPort *this,byte *param_1,int param_2)

{
  byte bVar1;
  BOOL BVar2;
  int local_14;
  char local_10;
  char local_f;
  
  CSerialPort::Purge((int)this);
  bVar1 = param_1[1];
  local_14 = 0;
  while( true ) {
    if (param_2 <= local_14) {
      return 1;
    }
    if (gEcsLoggingOn != 0) {
      _itoa((uint)*param_1,&local_10,0x10);
      if (*param_1 < 0x10) {
        local_f = local_10;
        local_10 = '0';
      }
      CFile::Write((CFile *)&g_ecsLogFile,&local_10,2);
      CFile::Write((CFile *)&g_ecsLogFile,&DAT_00459aa8,1);
    }
    BVar2 = CSerialPort::WriteByte((CSerialPort *)this,*param_1);
    if (BVar2 != 1) break;
    if (g_ecsType == 1) {
      if (*param_1 == 0xff) {
        if (gEcsLoggingOn == 0) {
          return 1;
        }
        strcpy(&local_10,&DAT_00459aac);
        CFile::Write((CFile *)&g_ecsLogFile,&local_10,3);
        return 1;
      }
    }
    else if (local_14 == (short)(bVar1 - 1)) {
      if (gEcsLoggingOn == 0) {
        return 1;
      }
      strcpy(&local_10,&DAT_00459ab0);
      CFile::Write((CFile *)&g_ecsLogFile,&local_10,3);
      return 1;
    }
    local_14 = local_14 + 1;
    param_1 = param_1 + 1;
  }
  return BVar2;
}

