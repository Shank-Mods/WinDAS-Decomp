// RecvPacket @ 0040e3ea  block .text  size 323

/* NAMES.md: CEcsPort::RecvPacket  [sure] */

int __thiscall CEcsPort::RecvPacket(CEcsPort *this,byte *param_1,int param_2)

{
  short local_1c;
  BOOL local_18;
  int local_14;
  char local_10;
  char local_f;
  
  local_1c = 0xff;
  local_18 = 1;
  local_14 = 0;
  do {
    if (param_2 <= local_14) {
LAB_0040e517:
      if (local_18 != 1) {
        local_18 = 0x20000003;
      }
      return local_18;
    }
    local_18 = CSerialPort::ReadByte((CSerialPort *)this,param_1);
    if (local_14 == 1) {
      local_1c = *param_1 - 1;
    }
    if (gEcsLoggingOn != 0) {
      _itoa((uint)*param_1,&local_10,0x10);
      if (*param_1 < 0x10) {
        local_f = local_10;
        local_10 = '0';
      }
      CFile::Write((CFile *)&g_ecsLogFile,&local_10,2);
      CFile::Write((CFile *)&g_ecsLogFile,&DAT_00459aa4,1);
    }
    if (local_18 != 1) goto LAB_0040e517;
    if (g_ecsType == 1) {
      if (*param_1 == 0xff) {
        if (gEcsLoggingOn != 0) {
          local_10 = '\r';
          local_f = 10;
          CFile::Write((CFile *)&g_ecsLogFile,&local_10,2);
        }
        goto LAB_0040e517;
      }
    }
    else if (local_14 == local_1c) {
      if (gEcsLoggingOn != 0) {
        local_10 = '\r';
        local_f = 10;
        CFile::Write((CFile *)&g_ecsLogFile,&local_10,2);
      }
      goto LAB_0040e517;
    }
    local_14 = local_14 + 1;
    param_1 = param_1 + 1;
  } while( true );
}

