// Transact @ 0040dab2  block .text  size 1486

/* NAMES.md: CEcsPort::Transact  [sure] */

int __thiscall
CEcsPort::Transact(CEcsPort *this,void *param_1,CEcsPort param_2,CEcsPort param_3,int param_4,
                  int param_5)

{
  BOOL BVar1;
  int iVar2;
  undefined4 *puVar3;
  CEcsPort *pCVar4;
  undefined4 local_3c8 [38];
  undefined4 local_330 [38];
  undefined4 local_298 [38];
  undefined4 local_200 [38];
  undefined4 local_168 [38];
  undefined4 local_d0 [38];
  short local_38;
  CString local_34 [4];
  short local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined4 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ae0f;
  local_10 = ExceptionList;
  local_24 = 1;
  if (param_1 == (void *)0x0) {
    iVar2 = 1;
  }
  else {
    local_18 = 0;
    local_2c = 0;
    local_28 = 0;
    if (g_ecsType == 1) {
      ExceptionList = &local_10;
      local_14 = GetCommand(this,local_d0,(int)param_1);
      local_14 = local_14 + 5;
      for (local_1c = 0; local_14[local_1c] != 0xff; local_1c = local_1c + 1) {
        if ((int)local_14[local_1c] < 0x100) {
          this[local_18 + 0x14] = *(CEcsPort *)(local_14 + local_1c);
          local_18 = local_18 + 1;
        }
        else if (local_14[local_1c] == 0x1000) {
          this[local_18 + 0x14] = param_2;
          local_18 = local_18 + 1;
          local_2c = local_2c + 1;
        }
        else if (local_14[local_1c] == 0x4000) {
          this[local_18 + 0x14] = param_3;
          local_18 = local_18 + 1;
          local_2c = local_2c + 1;
        }
        else if ((local_14[local_1c] & 0x2000) == 0x2000) {
          for (local_20 = 0; local_20 < (int)(local_14[local_1c] & 0xffffdfff);
              local_20 = local_20 + 2) {
            if (local_20 + 1U == (local_14[local_1c] & 0xffffdfff)) {
              this[local_18 + 0x14] = *(CEcsPort *)(param_4 + local_28);
            }
            else {
              this[local_18 + 0x14] = SUB41((int)(uint)*(byte *)(param_4 + local_28) >> 4,0);
              this[local_18 + 0x15] = (CEcsPort)(*(byte *)(param_4 + local_28) & 0xf);
              local_18 = local_18 + 1;
            }
            local_18 = local_18 + 1;
            local_28 = local_28 + 1;
          }
        }
      }
      this[local_18 + 0x14] = (CEcsPort)0xff;
      BVar1 = SendPacket(this,(byte *)(this + 0x14),0x100);
      if (BVar1 != 1) {
        local_24 = 0x20000001;
      }
      if ((local_24 == 1) && (iVar2 = RecvPacket(this,(byte *)(this + 0x114),0x100), iVar2 != 1)) {
        local_24 = 0x20000001;
      }
      if (local_24 == 1) {
        pCVar4 = this + 0x114;
        puVar3 = GetCommand(this,local_168,(int)param_1);
        iVar2 = EcsCheckReply1((int)(puVar3 + 0x15),(int)pCVar4,param_5);
        if (iVar2 != 1) {
          local_24 = 0x20000002;
        }
      }
      if (local_24 != 1) {
        puVar3 = GetCommand(this,local_200,(int)param_1);
        ReportError(this,local_24,puVar3);
      }
      iVar2 = local_24;
    }
    else {
      local_30 = 0;
      ExceptionList = &local_10;
      local_14 = GetCommand(this,local_298,(int)param_1);
      local_14 = local_14 + 5;
      for (local_1c = 0; local_14[local_1c] != 0x8000; local_1c = local_1c + 1) {
        if ((int)local_14[local_1c] < 0x100) {
          this[local_18 + 0x14] = *(CEcsPort *)(local_14 + local_1c);
          local_30 = local_30 + (ushort)(byte)this[local_18 + 0x14];
          local_18 = local_18 + 1;
        }
        else if (local_14[local_1c] == 0x1000) {
          this[local_18 + 0x14] = param_2;
          local_30 = local_30 + (ushort)(byte)this[local_18 + 0x14];
          local_18 = local_18 + 1;
          local_2c = local_2c + 1;
        }
        else if (local_14[local_1c] == 0x4000) {
          this[local_18 + 0x14] = param_3;
          local_30 = local_30 + (ushort)(byte)this[local_18 + 0x14];
          local_18 = local_18 + 1;
          local_2c = local_2c + 1;
        }
        else if ((local_14[local_1c] & 0x2000) == 0x2000) {
          for (local_20 = 0; local_20 < (int)(local_14[local_1c] & 0xffffdfff);
              local_20 = local_20 + 1) {
            this[local_18 + 0x14] = *(CEcsPort *)(param_4 + local_28);
            local_30 = local_30 + (ushort)(byte)this[local_18 + 0x14];
            local_18 = local_18 + 1;
            local_28 = local_28 + 1;
          }
        }
      }
      this[local_18 + 0x14] = SUB21(local_30,0);
      BVar1 = SendPacket(this,(byte *)(this + 0x14),0x100);
      if (BVar1 != 1) {
        local_24 = 0x20000001;
      }
      if ((local_24 == 1) && (iVar2 = RecvPacket(this,(byte *)(this + 0x114),0x100), iVar2 != 1)) {
        local_24 = 0x20000001;
      }
      CString::CString(local_34);
      local_8 = 0;
      if (local_24 == 1) {
        pCVar4 = this + 0x114;
        puVar3 = GetCommand(this,local_330,(int)param_1);
        local_24 = EcsCheckReply2((int)(puVar3 + 0x15),(char *)pCVar4,param_5);
        if (local_24 != 1) {
          if (local_24 < 0x20001000) {
            local_24 = 0x20000002;
          }
          else {
            local_38 = (short)local_24 + -0x1000;
            CString::Format(local_34,(char *)local_34);
          }
        }
      }
      if (local_24 != 1) {
        pCVar4 = (CEcsPort *)GetCommand(param_1,local_3c8,(int)param_1);
        ReportError(pCVar4,local_24,pCVar4);
      }
      iVar2 = local_24;
      local_8 = 0xffffffff;
      CString::~CString(local_34);
    }
  }
  ExceptionList = local_10;
  return iVar2;
}

