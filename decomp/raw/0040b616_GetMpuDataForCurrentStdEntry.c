// GetMpuDataForCurrentStdEntry @ 0040b616  block .text  size 209

/* NAMES.md: GetMpuDataForCurrentStdEntry  [guess] */

undefined4 GetMpuDataForCurrentStdEntry(void)

{
  short local_14;
  short local_8;
  
  local_8 = -1;
  local_14 = 0;
  while (((int)local_14 < *(int *)(g_stdBlock + 0xa0) &&
         ((*(char *)(g_stdBlock + 0xb8 + local_14 * 0x21c) != '\0' ||
          (local_8 = local_8 + 1,
          *(ushort *)(g_chsBlock + 0x138) >> 8 !=
          (ushort)*(byte *)(g_stdBlock + 0xbe + local_14 * 0x21c)))))) {
    local_14 = local_14 + 1;
  }
  return CONCAT22((short)((uint)g_mdlBlock >> 0x10),
                  *(undefined2 *)
                   (g_mdlBlock + 0x1034 + local_8 * 0x200 +
                   (short)(*(ushort *)(g_chsBlock + 0x138) & 0xff) * 2));
}

