// OnPatn24 @ 00409aba  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn24  [sure] */

void CContSgPatternDlg::OnPatn24(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x2e),1,1);
  return;
}

