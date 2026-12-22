// SortByCustomer @ 00424144  block .text  size 633

/* NAMES.md: CModelSelDlg::SortByCustomer  [likely] */

void __fastcall CModelSelDlg::SortByCustomer(void *param_1)

{
  undefined2 uVar1;
  int iVar2;
  short local_138;
  short local_134;
  undefined1 local_130 [128];
  undefined1 local_b0 [172];
  
  for (local_134 = 0; local_138 = local_134, (int)local_134 < *(short *)((int)param_1 + 0x94) + -1;
      local_134 = local_134 + 1) {
    while (local_138 = local_138 + 1, local_138 < *(short *)((int)param_1 + 0x94)) {
      iVar2 = strcmp((char *)(g_modelDisplayTable + 0x32 + local_134 * 0xaa),
                     (char *)(g_modelDisplayTable + 0x32 + local_138 * 0xaa));
      if (0 < iVar2) {
        memcpy(local_b0,(void *)(g_modelDisplayTable + local_134 * 0xaa),0xaa);
        memcpy((void *)(g_modelDisplayTable + local_134 * 0xaa),
               (void *)(g_modelDisplayTable + local_138 * 0xaa),0xaa);
        memcpy((void *)(g_modelDisplayTable + local_138 * 0xaa),local_b0,0xaa);
        memcpy(local_130,(void *)(*(int *)((int)param_1 + 0x60) + local_134 * 0x80),0x80);
        memcpy((void *)(*(int *)((int)param_1 + 0x60) + local_134 * 0x80),
               (void *)(*(int *)((int)param_1 + 0x60) + local_138 * 0x80),0x80);
        memcpy((void *)(*(int *)((int)param_1 + 0x60) + local_138 * 0x80),local_130,0x80);
        uVar1 = *(undefined2 *)(*(int *)((int)param_1 + 0x98) + local_134 * 2);
        *(undefined2 *)(*(int *)((int)param_1 + 0x98) + local_134 * 2) =
             *(undefined2 *)(*(int *)((int)param_1 + 0x98) + local_138 * 2);
        *(undefined2 *)(*(int *)((int)param_1 + 0x98) + local_138 * 2) = uVar1;
      }
    }
  }
  FillGrid(param_1,1,*(undefined2 *)((int)param_1 + 0x94));
  return;
}

