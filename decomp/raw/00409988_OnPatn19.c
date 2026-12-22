// OnPatn19 @ 00409988  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn19  [sure] */

void CContSgPatternDlg::OnPatn19(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x24),1,1);
  return;
}

