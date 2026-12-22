// ReadAllValues @ 0041308b  block .text  size 136

/* NAMES.md: CFactPresetDlg::ReadAllValues  [likely] */

void CFactPresetDlg::ReadAllValues(void)

{
  uint uVar1;
  uint local_10;
  int local_c;
  int local_8;
  
  for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
    local_c = CEcsMonitor::ReadReg
                        (g_pEcs,(int)*(short *)(g_chsTiming + 2 + local_8 * 2),&local_10,1);
    if ((&DAT_004605a4)[local_8] == 0) {
      (&g_factPresetValues)[local_8] = (undefined2)local_10;
    }
    else {
      uVar1 = SignExtend8(local_10);
      (&g_factPresetValues)[local_8] = (short)uVar1;
    }
  }
  RefreshValues();
  return;
}

