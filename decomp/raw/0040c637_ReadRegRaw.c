// ReadRegRaw @ 0040c637  block .text  size 1111

/* NAMES.md: CEcsBus::ReadRegRaw  [likely] */

int __thiscall CEcsBus::ReadRegRaw(CEcsBus *this,int param_1,int param_2,uint *param_3,uint param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 in_stack_fffffcfc;
  undefined4 auStack_2fc [2];
  undefined4 local_2d0 [8];
  undefined4 local_2b0 [8];
  undefined4 local_290 [38];
  undefined4 local_1f8 [9];
  int local_1d4;
  uint local_1d0;
  undefined4 local_1cc [4];
  char local_1bc;
  undefined2 local_1bb;
  char cStack_1b9;
  byte bStack_1b8;
  char local_1b7;
  char local_1b3;
  byte local_1b2;
  uint local_1b0;
  uint local_1ac;
  int local_1a8;
  uint local_1a4;
  undefined1 local_1a0 [256];
  undefined4 local_a0 [37];
  int local_c;
  uint local_8;
  
  puVar1 = GetReg(this,local_1f8,param_1);
  puVar3 = local_1cc;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  if ((((*(uint *)(this + 0x438) & 1) == 0) &&
      (((*(int *)(this + 0x428) != (int)local_1bc ||
        (*(uint *)(this + 0x42c) != (CONCAT12(cStack_1b9,local_1bb) & 0xff))) ||
       (*(int *)(this + 0x430) != param_2)))) && (*(int *)(this + 0x434) == 0)) {
    iVar2 = CEcsPort::Transact((CEcsPort *)this,*(void **)(this + 0x428),
                               (char)*(undefined4 *)(this + 0x42c),
                               (char)*(undefined4 *)(this + 0x430),(int)(this + 0x228),
                               (int)local_1a0);
    if (iVar2 != 1) {
      return iVar2;
    }
    *(uint *)(this + 0x438) = *(uint *)(this + 0x438) | 1;
    local_1d4 = 1;
  }
  if ((((param_4 & 1) == 0) && (*(int *)(this + 0x43c) == (int)cStack_1b9)) &&
     ((*(uint *)(this + 0x440) == (CONCAT11(local_1b7,bStack_1b8) & 0xff) &&
      (*(int *)(this + 0x444) == param_2)))) {
    local_1a4 = (uint)(byte)this[local_1b7 + 0x328];
    puVar1 = GetGroup(this,local_2d0,(int)local_1b3);
    if ((*(byte *)(puVar1 + 5) & 4) != 0) {
      local_1a4 = local_1a4 * 0x100 + (uint)(byte)this[local_1b7 + 0x329];
    }
    local_1d4 = 1;
  }
  else {
    local_1d4 = CEcsPort::Transact((CEcsPort *)this,(void *)(int)cStack_1b9,bStack_1b8,(char)param_2
                                   ,(int)local_1a0,(int)(this + 0x228));
    local_1a4 = (uint)(byte)this[local_1b7 + 0x228];
    puVar1 = CEcsPort::GetCommand((CEcsPort *)this,local_290,(int)cStack_1b9);
    puVar3 = local_a0;
    for (iVar2 = 0x26; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = *puVar1;
      puVar1 = puVar1 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar1 = GetGroup(this,local_2b0,(int)local_1b3);
    if ((*(byte *)(puVar1 + 5) & 4) != 0) {
      if (local_c == 0) {
        local_1d4 = CEcsPort::Transact((CEcsPort *)this,(void *)(int)cStack_1b9,bStack_1b8 + 1,
                                       (char)param_2,(int)local_1a0,(int)(this + 0x228));
        local_8 = (uint)(byte)this[local_1b7 + 0x228];
        local_1a4 = local_1a4 * 0x100 + local_8;
        AfxMessageBox(&DAT_00459a14,0,0);
      }
      else {
        local_1a4 = local_1a4 * 0x100 + (uint)(byte)this[local_1b7 + 0x229];
      }
    }
    for (local_1a8 = 0; local_1a8 < 0x100; local_1a8 = local_1a8 + 1) {
      this[local_1a8 + 0x328] = this[local_1a8 + 0x228];
    }
  }
  local_1ac = local_1a4;
  puVar1 = local_1cc;
  puVar3 = auStack_2fc + -2;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  SetReg(this,param_1,in_stack_fffffcfc);
  if (local_1b0 == 0) {
    local_1d0 = 0xffff;
  }
  else {
    local_1d0 = local_1b0;
  }
  *param_3 = (int)local_1a4 >> (local_1b2 & 0x1f) & local_1d0;
  if (local_1d4 == 1) {
    *(int *)(this + 0x43c) = (int)cStack_1b9;
    *(uint *)(this + 0x440) = (uint)bStack_1b8;
    *(int *)(this + 0x444) = param_2;
    *(uint *)(this + 0x438) = param_4;
  }
  else {
    *(undefined4 *)(this + 0x438) = 0xffffffff;
  }
  return local_1d4;
}

