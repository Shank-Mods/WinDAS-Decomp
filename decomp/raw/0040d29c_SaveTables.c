// SaveTables @ 0040d29c  block .text  size 521

/* NAMES.md: CEcsBus::SaveTables  [sure] */

undefined4 __thiscall CEcsBus::SaveTables(CEcsBus *this,int *param_1)

{
  char local_18 [8];
  int local_10;
  char local_c [8];
  
  strcpy(local_c,&DAT_00459a4c);
  CEcsPort::SaveCommands((CEcsPort *)this,param_1);
  strcpy(local_18,&DAT_00459a54);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_18,4);
  (**(code **)(*param_1 + 0x40))(this + 0x21c,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  for (local_10 = 0; local_10 < *(int *)(this + 0x21c); local_10 = local_10 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(this + 0x44c) + local_10 * 0x20,0x20);
  }
  strcpy(local_18,&DAT_00459a5c);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_18,4);
  (**(code **)(*param_1 + 0x40))(this + 0x220,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  for (local_10 = 0; local_10 < *(int *)(this + 0x220); local_10 = local_10 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(this + 0x450) + local_10 * 0x10,0x10);
  }
  strcpy(local_18,&DAT_00459a64);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_18,4);
  (**(code **)(*param_1 + 0x40))(this + 0x218,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  for (local_10 = 0; local_10 < *(int *)(this + 0x218); local_10 = local_10 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(this + 0x448) + local_10 * 0x24,0x24);
  }
  return 1;
}

