// ShortPacketGet @ 0040e673  block .text  size 174

/* NAMES.md: CEcsPort::ShortPacketGet  [sure] */

int __thiscall CEcsPort::ShortPacketGet(CEcsPort *this,char *param_1,int param_2)

{
  BOOL local_c;
  int local_8;
  
  AfxMessageBox(s_No_use_this_command___This_is_sh_00459ab4,0,0);
  local_c = 1;
  CSerialPort::Configure((CSerialPort *)this,0x2580,'\b','\0','\0',100);
  local_8 = 0;
  for (; ((local_8 < param_2 &&
          (local_c = CSerialPort::ReadByte((CSerialPort *)this,param_1), local_c == 1)) &&
         (*param_1 != -1)); param_1 = param_1 + 1) {
    local_8 = local_8 + 1;
  }
  if (local_c != 1) {
    local_c = 0x20000003;
  }
  CSerialPort::Configure((CSerialPort *)this,0x2580,'\b','\0','\0',3000);
  return local_c;
}

