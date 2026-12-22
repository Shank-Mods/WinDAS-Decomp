// NibbleSwapDecode @ 004051cc  block .text  size 225

/* NAMES.md: NibbleSwapDecode  [sure] */

void NibbleSwapDecode(char *param_1,short param_2)

{
  char cVar1;
  byte abStackY_8108 [32740];
  short local_10c;
  byte local_108 [256];
  char *local_8;
  
  local_8 = param_1;
  for (local_10c = 0; local_10c < param_2; local_10c = local_10c + 1) {
    cVar1 = *local_8;
    local_8 = local_8 + 1;
    local_108[local_10c] = cVar1 << 4 | cVar1 >> 4 & 0xfU;
  }
  local_108[local_10c] = 0;
  strcpy(param_1,(char *)local_108);
  return;
}

