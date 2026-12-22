// SendPacket @ 0040e3c5  block .text  size 37

/* NAMES.md: CEcsPort::SendPacket  [sure] */

BOOL __thiscall CEcsPort::SendPacket(CEcsPort *this,byte *param_1,int param_2)

{
  BOOL BVar1;
  
  BVar1 = SendPacketRaw(this,param_1,param_2);
  return BVar1;
}

