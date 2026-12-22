// ReadAllValues @ 00416aeb  block .text  size 142

/* NAMES.md: CFactPresetSimpleDlg::ReadAllValues  [likely] */

void __fastcall CFactPresetSimpleDlg::ReadAllValues(int param_1)

{
  uint uVar1;
  uint local_10;
  int local_c;
  int local_8;
  
  for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
    local_c = CEcsMonitor::ReadReg
                        (g_pEcs,(int)*(short *)(g_chsTiming + 2 + local_8 * 2),&local_10,1);
    if ((&DAT_004605a4)[local_8] == 0) {
      *(undefined2 *)(param_1 + 0xa48 + local_8 * 2) = (undefined2)local_10;
    }
    else {
      uVar1 = SignExtend8(local_10);
      *(short *)(param_1 + 0xa48 + local_8 * 2) = (short)uVar1;
    }
  }
  RefreshValues();
  return;
}

