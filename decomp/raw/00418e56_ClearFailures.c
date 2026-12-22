// ClearFailures @ 00418e56  block .text  size 104

/* NAMES.md: CFailureDlg::ClearFailures  [guess] */

void __fastcall CFailureDlg::ClearFailures(int param_1)

{
  short *local_10;
  int local_8;
  
  CListBox::ResetContent(param_1 + 0xa0);
  local_10 = (short *)(g_chsBlock + 0x2b8);
  do {
    if (*local_10 == 0) {
      return;
    }
    CEcsMonitor::WriteReg(g_pEcs,(int)*local_10,0,1);
    local_10 = local_10 + 0x41;
    local_8 = local_8 + 1;
  } while (local_8 < 5);
  return;
}

