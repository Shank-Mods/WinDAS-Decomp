// OnPatn5 @ 00409c85  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn5  [sure] */

void CContSgPatternDlg::OnPatn5(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 8),1,1);
  return;
}

