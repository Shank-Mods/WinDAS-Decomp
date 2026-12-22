// OnGotoStep @ 00434c47  block .text  size 223

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CStepDlg::OnGotoStep  [likely] */

void __fastcall CStepDlg::OnGotoStep(int param_1)

{
  short local_10;
  
  *(short *)(param_1 + 0x8368) =
       ((short)DAT_004604f0 + -1) * (short)DAT_004604e8 + (short)_DAT_004604ec;
  local_10 = 1;
  do {
    if (DAT_0046035a <= local_10) {
LAB_00434d18:
      RunSteps();
      return;
    }
    if ((*(char *)(param_1 + 0x177 + local_10 * 0x82) == '\x19') &&
       (*(short *)(param_1 + 0x17a + local_10 * 0x82) ==
        *(short *)(&DAT_00460368 +
                  (short)((*(short *)(param_1 + 0x8368) + -1) % 0x30) * 8 +
                  (short)((*(short *)(param_1 + 0x8368) + -1) / 0x30) * 2))) {
      DAT_0046035c = local_10;
      goto LAB_00434d18;
    }
    local_10 = local_10 + 1;
  } while( true );
}

