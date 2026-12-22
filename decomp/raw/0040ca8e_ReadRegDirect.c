// ReadRegDirect @ 0040ca8e  block .text  size 763

/* NAMES.md: CEcsBus::ReadRegDirect  [likely] */

int __thiscall
CEcsBus::ReadRegDirect(CEcsBus *this,int param_1,int param_2,uint *param_3,uint param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_2a8 [8];
  undefined4 local_288 [38];
  undefined4 local_1f0 [9];
  int local_1cc;
  uint local_1c8;
  undefined4 local_1c4 [4];
  char local_1b4;
  uint local_1b3;
  char local_1af;
  char local_1ae;
  undefined4 local_1ad;
  uint local_1a8;
  uint local_1a0;
  undefined1 local_19c [256];
  undefined4 local_9c [37];
  int local_8;
  
  puVar1 = GetReg(this,local_1f0,param_1);
  puVar3 = local_1c4;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  if ((((*(uint *)(this + 0x438) & 1) == 0) &&
      (((*(int *)(this + 0x428) != (int)local_1b4 || (*(uint *)(this + 0x42c) != (local_1b3 & 0xff))
        ) || (*(int *)(this + 0x430) != param_2)))) && (*(int *)(this + 0x434) == 0)) {
    iVar2 = CEcsPort::Transact((CEcsPort *)this,*(void **)(this + 0x428),
                               (char)*(undefined4 *)(this + 0x42c),
                               (char)*(undefined4 *)(this + 0x430),(int)(this + 0x228),
                               (int)local_19c);
    if (iVar2 != 1) {
      return iVar2;
    }
    *(uint *)(this + 0x438) = *(uint *)(this + 0x438) | 1;
    local_1cc = 1;
  }
  if ((((param_4 & 1) != 0) || (*(int *)(this + 0x428) != (int)local_1ae)) ||
     ((*(uint *)(this + 0x42c) != (local_1ad & 0xff) || (*(int *)(this + 0x430) != param_2)))) {
    local_1cc = CEcsPort::Transact((CEcsPort *)this,(void *)(int)local_1ae,(char)local_1ad,
                                   (char)param_2,(int)local_19c,(int)(this + 0x228));
  }
  local_1a0 = (uint)(byte)this[local_1ad._1_1_ + 0x228];
  puVar1 = CEcsPort::GetCommand((CEcsPort *)this,local_288,(int)local_1ae);
  puVar3 = local_9c;
  for (iVar2 = 0x26; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  puVar1 = GetGroup(this,local_2a8,(int)local_1ad._2_1_);
  if ((*(byte *)(puVar1 + 5) & 4) != 0) {
    if (local_8 == 0) {
      local_1cc = CEcsPort::Transact((CEcsPort *)this,(void *)(int)local_1ae,
                                     (char)local_1ad + '\x01',(char)param_2,(int)local_19c,
                                     (int)(this + 0x228));
      local_1a0 = local_1a0 + (uint)(byte)this[local_1af + 0x228] * 0x100;
    }
    else {
      local_1a0 = local_1a0 * 0x100 + (uint)(byte)this[local_1af + 0x228];
    }
  }
  if (local_1a8 == 0) {
    local_1c8 = 0xffff;
  }
  else {
    local_1c8 = local_1a8;
  }
  *param_3 = (int)local_1a0 >> (local_1ad._3_1_ & 0x1f) & local_1c8;
  return local_1cc;
}

