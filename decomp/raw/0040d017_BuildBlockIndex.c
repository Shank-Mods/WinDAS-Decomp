// BuildBlockIndex @ 0040d017  block .text  size 103

/* NAMES.md: CEcsBus::BuildBlockIndex  [sure] */

void __fastcall CEcsBus::BuildBlockIndex(void *param_1)

{
  int iVar1;
  byte *pbVar2;
  int local_10;
  int local_8;
  
  local_8 = 0;
  local_10 = 0;
  while( true ) {
    iVar1 = GetBlockCount((int)param_1);
    if (iVar1 <= local_10) break;
    *(int *)((int)param_1 + local_10 * 4 + 0x458) = local_8;
    pbVar2 = (byte *)GetBlock(param_1,local_10);
    local_8 = local_8 + (uint)*pbVar2;
    local_10 = local_10 + 1;
  }
  return;
}

