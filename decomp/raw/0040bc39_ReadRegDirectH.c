// ReadRegDirectH @ 0040bc39  block .text  size 321

/* NAMES.md: CEcsMonitor::ReadRegDirectH  [likely] */

int __thiscall
CEcsMonitor::ReadRegDirectH(CEcsMonitor *this,uint param_1,uint *param_2,uint param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_bc [8];
  undefined4 local_9c [8];
  undefined4 local_7c [9];
  int local_58;
  int local_54;
  undefined4 local_50 [6];
  char local_37;
  int local_2c;
  int local_28;
  undefined4 local_24 [4];
  int local_14;
  char local_e;
  
  local_58 = (int)(param_1 & 0xff00) >> 8;
  local_54 = CEcsBus::GetBlockStart((CEcsBus *)this,local_58);
  local_54 = local_54 + (param_1 & 0xff);
  puVar1 = CEcsBus::GetReg((CEcsBus *)this,local_7c,local_54);
  puVar3 = local_50;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar3 = puVar3 + 1;
  }
  if (local_37 == '\0') {
    *param_2 = 0;
    local_2c = 1;
  }
  else {
    puVar1 = CEcsBus::GetGroup((CEcsBus *)this,local_9c,(int)local_37);
    puVar3 = local_24;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = *puVar1;
      puVar1 = puVar1 + 1;
      puVar3 = puVar3 + 1;
    }
    local_28 = 0;
    while ((local_28 < 2 &&
           (local_2c = CEcsBus::ReadRegDirect((CEcsBus *)this,local_54,(int)local_e,param_2,param_3)
           , local_2c != 1))) {
      local_28 = local_28 + 1;
    }
    if (local_2c == 1) {
      local_28 = 0;
      while (iVar2 = CEcsBus::GetGroupCount((int)this), local_28 < iVar2) {
        puVar1 = CEcsBus::GetGroup((CEcsBus *)this,local_bc,local_28);
        puVar3 = local_24;
        for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar3 = *puVar1;
          puVar1 = puVar1 + 1;
          puVar3 = puVar3 + 1;
        }
        if (local_14 == local_54) {
          local_e = (char)*param_2;
        }
        local_28 = local_28 + 1;
      }
    }
  }
  return local_2c;
}

