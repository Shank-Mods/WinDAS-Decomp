// LoadTables @ 0040d098  block .text  size 516

/* NAMES.md: CEcsBus::LoadTables  [sure] */

undefined4 __thiscall CEcsBus::LoadTables(CEcsBus *this,int *param_1)

{
  int iVar1;
  undefined4 local_14;
  int local_10;
  undefined1 local_c [8];
  
  CEcsPort::LoadCommands((CEcsPort *)this,param_1);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(this + 0x21c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_10 = 0;
  while ((local_10 < *(int *)(this + 0x21c) &&
         (iVar1 = (**(code **)(*param_1 + 0x3c))(*(int *)(this + 0x44c) + local_10 * 0x20,0x20),
         iVar1 == 0x20))) {
    local_10 = local_10 + 1;
  }
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(this + 0x220,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_10 = 0;
  while ((local_10 < *(int *)(this + 0x220) &&
         (iVar1 = (**(code **)(*param_1 + 0x3c))(*(int *)(this + 0x450) + local_10 * 0x10,0x10),
         iVar1 == 0x10))) {
    local_10 = local_10 + 1;
  }
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_14 = (**(code **)(*param_1 + 0x3c))(this + 0x218,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_10 = 0;
  do {
    if (*(int *)(this + 0x218) <= local_10) {
LAB_0040d28b:
      BuildBlockIndex(this);
      return local_14;
    }
    iVar1 = (**(code **)(*param_1 + 0x3c))(*(int *)(this + 0x448) + local_10 * 0x24,0x24);
    if (iVar1 != 0x24) {
      local_14 = 0;
      goto LAB_0040d28b;
    }
    local_10 = local_10 + 1;
    local_14 = 0x24;
  } while( true );
}

