// WriteRegRaw @ 0040c1c0  block .text  size 1143

/* NAMES.md: CEcsBus::WriteRegRaw  [likely] */

int __thiscall CEcsBus::WriteRegRaw(CEcsBus *this,int param_1,int param_2,int param_3,uint param_4)

{
  CEcsBus CVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 local_1f4 [8];
  undefined4 local_1d4 [9];
  undefined4 local_1b0 [38];
  undefined4 local_118 [9];
  char local_f4;
  int local_f0;
  uint local_ec;
  undefined4 local_e8 [4];
  char local_d8;
  undefined4 local_d7;
  char local_d3;
  char local_cf;
  byte local_ce;
  int local_cc;
  uint local_c8;
  undefined1 local_c4 [32];
  uint local_a4;
  undefined4 local_a0 [37];
  int local_c;
  char local_8;
  
  puVar2 = GetReg(this,local_118,param_1);
  puVar4 = local_e8;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar4 = puVar4 + 1;
  }
  if ((((*(uint *)(this + 0x438) & 1) == 0) &&
      (((*(int *)(this + 0x428) != (int)local_d8 || (*(uint *)(this + 0x42c) != (local_d7 & 0xff)))
       || (*(int *)(this + 0x430) != param_2)))) && (*(int *)(this + 0x434) == 0)) {
    iVar3 = CEcsPort::Transact((CEcsPort *)this,*(void **)(this + 0x428),
                               (char)*(undefined4 *)(this + 0x42c),
                               (char)*(undefined4 *)(this + 0x430),(int)(this + 0x228),(int)local_c4
                              );
    if (iVar3 != 1) {
      return iVar3;
    }
    *(uint *)(this + 0x438) = *(uint *)(this + 0x438) | 1;
    local_f0 = 1;
  }
  puVar2 = CEcsPort::GetCommand((CEcsPort *)this,local_1b0,(int)local_d8);
  puVar4 = local_a0;
  for (iVar3 = 0x26; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar4 = puVar4 + 1;
  }
  local_a4 = 0xffffffff;
  local_f0 = 1;
  if (local_c == 1) {
    local_f0 = ReadRegRaw(this,param_1,param_2,&local_a4,param_4);
  }
  if (local_f0 == 1) {
    if ((local_cc == 0) || (local_cc == 0xffff)) {
      local_ec = 0xffff;
    }
    else {
      if (local_a4 == 0xffffffff) {
        local_f0 = ReadRegRaw(this,param_1,param_2,&local_a4,param_4);
      }
      puVar2 = GetReg(this,local_1d4,param_1);
      puVar4 = local_e8;
      for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar4 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar4 = puVar4 + 1;
      }
      local_ec = local_cc << (local_ce & 0x1f);
      param_3 = (local_c8 & ~local_ec) + (param_3 << (local_ce & 0x1f) & local_ec);
    }
  }
  if (local_f0 == 1) {
    local_f4 = local_d7._1_1_;
    local_8 = local_d3;
    puVar2 = GetGroup(this,local_1f4,(int)local_cf);
    if ((*(byte *)(puVar2 + 5) & 4) != 0) {
      CVar1 = SUB41((uint)param_3 >> 8,0);
      if (local_c == 0) {
        this[0x228] = CVar1;
        this[0x328] = CVar1;
        local_f0 = CEcsPort::Transact((CEcsPort *)this,(void *)(int)local_d8,(char)local_d7,
                                      (char)param_2,(int)(this + 0x228),(int)local_c4);
        local_d7 = CONCAT31(local_d7._1_3_,(char)local_d7 + '\x01');
        local_8 = local_8 + '\x01';
      }
      else {
        this[local_f4 + 0x228] = CVar1;
        this[local_8 + 0x328] = CVar1;
        local_f4 = local_f4 + '\x01';
        local_8 = local_8 + '\x01';
      }
    }
  }
  if (local_f0 == 1) {
    this[local_f4 + 0x228] = SUB41(param_3,0);
  }
  this[local_8 + 0x328] = SUB41(param_3,0);
  if ((param_4 & 1) != 0) {
    local_f0 = CEcsPort::Transact((CEcsPort *)this,(void *)(int)local_d8,(char)local_d7,
                                  (char)param_2,(int)(this + 0x228),(int)local_c4);
  }
  if (local_f0 == 1) {
    *(int *)(this + 0x428) = (int)local_d8;
    *(uint *)(this + 0x42c) = local_d7 & 0xff;
    *(int *)(this + 0x430) = param_2;
    *(undefined4 *)(this + 0x434) = 0;
    *(uint *)(this + 0x438) = param_4;
  }
  else {
    *(undefined4 *)(this + 0x438) = 0xffffffff;
  }
  return local_f0;
}

