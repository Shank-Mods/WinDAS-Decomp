// ClearCache @ 0040c14d  block .text  size 115

/* NAMES.md: CEcsBus::ClearCache  [guess] */

void __fastcall CEcsBus::ClearCache(int param_1)

{
  *(undefined4 *)(param_1 + 0x428) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x42c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x430) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x434) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x438) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x43c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x440) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x444) = 0xffffffff;
  return;
}

