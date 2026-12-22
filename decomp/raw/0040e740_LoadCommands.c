// LoadCommands @ 0040e740  block .text  size 243

/* NAMES.md: CEcsPort::LoadCommands  [sure] */

int __thiscall CEcsPort::LoadCommands(CEcsPort *this,int *param_1)

{
  int local_14;
  int local_10;
  undefined1 local_c [8];
  
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_14 = (**(code **)(*param_1 + 0x3c))(this + 0x214,4);
  (**(code **)(*param_1 + 0x3c))(local_c,4);
  local_10 = 0;
  do {
    if (*(int *)(this + 0x214) <= local_10) {
LAB_0040e81e:
      *(int *)(this + 0x214) = local_10;
      return local_14;
    }
    if (g_ecsType == 1) {
      local_14 = (**(code **)(*param_1 + 0x3c))(*(int *)(this + 8) + local_10 * 0x98,0x98);
    }
    else {
      local_14 = (**(code **)(*param_1 + 0x3c))(*(int *)(this + 8) + local_10 * 0x98,0x98);
    }
    if (local_14 != 0x98) {
      local_14 = 0;
      goto LAB_0040e81e;
    }
    local_10 = local_10 + 1;
  } while( true );
}

