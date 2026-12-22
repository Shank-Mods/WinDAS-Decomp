// SaveCommands @ 0040e833  block .text  size 245

/* NAMES.md: CEcsPort::SaveCommands  [sure] */

undefined4 __thiscall CEcsPort::SaveCommands(CEcsPort *this,int *param_1)

{
  char local_18 [8];
  int local_10;
  char local_c [8];
  
  strcpy(local_18,&DAT_00459af4);
  strcpy(local_c,&DAT_00459afc);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  (**(code **)(*param_1 + 0x40))(local_18,4);
  (**(code **)(*param_1 + 0x40))(this + 0x214,4);
  (**(code **)(*param_1 + 0x40))(local_c,4);
  for (local_10 = 0; local_10 < *(int *)(this + 0x214); local_10 = local_10 + 1) {
    if (g_ecsType == 1) {
      (**(code **)(*param_1 + 0x40))(*(int *)(this + 8) + local_10 * 0x98,0x98);
    }
    else {
      (**(code **)(*param_1 + 0x40))(*(int *)(this + 8) + local_10 * 0x98,0x98);
    }
  }
  return 1;
}

