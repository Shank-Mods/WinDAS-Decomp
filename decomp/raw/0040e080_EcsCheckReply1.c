// EcsCheckReply1 @ 0040e080  block .text  size 336

/* NAMES.md: EcsCheckReply1  [sure] */

undefined4 EcsCheckReply1(int param_1,int param_2,int param_3)

{
  int local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_14 = 1;
  local_8 = 0;
  local_18 = 0;
  local_c = 0;
  do {
    if (*(int *)(param_1 + local_c * 4) == 0xff) {
LAB_0040e1a7:
      if (*(char *)(param_1 + local_c * 4) != *(char *)(param_2 + local_8)) {
        local_14 = 0x20000002;
      }
      return local_14;
    }
    if (*(int *)(param_1 + local_c * 4) < 0x100) {
      if (*(char *)(param_1 + local_c * 4) != *(char *)(param_2 + local_8)) {
        local_14 = 0x20000002;
        goto LAB_0040e1a7;
      }
      local_8 = local_8 + 1;
    }
    if ((*(uint *)(param_1 + local_c * 4) & 0x2000) == 0x2000) {
      for (local_10 = 0; local_10 < (int)(*(uint *)(param_1 + local_c * 4) & 0xffffdfff);
          local_10 = local_10 + 2) {
        if (local_10 + 1U == (*(uint *)(param_1 + local_c * 4) & 0xffffdfff)) {
          *(undefined1 *)(param_3 + local_18) = *(undefined1 *)(param_2 + local_8);
        }
        else {
          *(byte *)(param_3 + local_18) =
               *(char *)(param_2 + local_8) * '\x10' + (*(byte *)(param_2 + local_8 + 1) & 0xf);
          local_8 = local_8 + 2;
          local_18 = local_18 + 1;
        }
      }
    }
    local_c = local_c + 1;
  } while( true );
}

