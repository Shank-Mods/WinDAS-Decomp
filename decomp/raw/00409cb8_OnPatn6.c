// OnPatn6 @ 00409cb8  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn6  [sure] */

void CContSgPatternDlg::OnPatn6(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 10),1,1);
  return;
}

