// Write @ 0041fbb8  block .text  size 1496

/* NAMES.md: CMdlData::Write  [sure] */

undefined4 CMdlData::Write(int *param_1)

{
  int in_ECX;
  int local_30;
  char local_2c [8];
  int local_24;
  char local_20 [8];
  char local_18 [20];
  
  strcpy(local_20,&DAT_0045a9b4);
  strcpy(local_2c,&DAT_0045a9bc);
  (**(code **)(*param_1 + 0x40))(local_20,4);
  (**(code **)(*param_1 + 0x40))(local_2c,4);
  (**(code **)(*param_1 + 0x40))(local_20,4);
  (**(code **)(*param_1 + 0x40))(local_20,4);
  (**(code **)(*param_1 + 0x40))(*(undefined4 *)(in_ECX + 4),0x10);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x10,2);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x12,2);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x14,2);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x16,2);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x102c,4);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x1030,4);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x7ed4,4);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x80b8,4);
  (**(code **)(*param_1 + 0x40))(local_20,4);
  (**(code **)(*param_1 + 0x40))(local_20,4);
  strcpy(local_18,s_____PRE_PARA_____0045a9c4);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  for (local_24 = 0; local_24 < *(short *)(*(int *)(in_ECX + 4) + 0x10); local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x18 + local_24 * 0x50,0x50);
  }
  strcpy(local_18,s_____ADJ_PARA_____0045a9d8);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  for (local_24 = 0; local_24 < *(short *)(*(int *)(in_ECX + 4) + 0x12); local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x978 + local_24 * 0x50,0x50);
  }
  strcpy(local_18,s_____MPU_DATA_____0045a9ec);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  for (local_24 = 0; local_24 < *(int *)(*(int *)(in_ECX + 4) + 0x102c); local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x1034 + local_24 * 0x200,0x200);
  }
  strcpy(local_18,s_____MPU_MODE_____0045aa00);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  for (local_24 = 0; local_24 < *(int *)(*(int *)(in_ECX + 4) + 0x1030); local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x3834 + local_24 * 0x710,0x710);
  }
  strcpy(local_18,s_____PRC_DATA_____0045aa14);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x7ed4,4);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x7ed8,0x1e0);
  strcpy(local_18,s_____TUP_DATA_____0045aa28);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x80b8,4);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x80bc,0x50);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x810c,0x74);
  strcpy(local_18,s_____SPECIAL______0045aa3c);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  for (local_24 = 0; local_24 < 0xf; local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x8180 + local_24 * 0xc,0xc);
  }
  for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x8234 + local_24 * 0x14,0x14);
  }
  for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x8298 + local_24 * 0x14,0x14);
  }
  for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
    for (local_30 = 0; local_30 < 0xf; local_30 = local_30 + 1) {
      (**(code **)(*param_1 + 0x40))
                (*(int *)(in_ECX + 4) + 0x82fc + local_24 * 300 + local_30 * 0x14,0x14);
    }
  }
  strcpy(local_18,s____AVPRE_PARA____0045aa50);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x88d8,2);
  for (local_24 = 0; local_24 < *(short *)(*(int *)(in_ECX + 4) + 0x88d8); local_24 = local_24 + 1)
  {
    (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x88dc + local_24 * 0x50,0x50);
  }
  strcpy(local_18,s_____UMT_NO_____0045aa64);
  (**(code **)(*param_1 + 0x40))(local_18,0x10);
  (**(code **)(*param_1 + 0x40))(*(int *)(in_ECX + 4) + 0x8bfc,2);
  return 1;
}

