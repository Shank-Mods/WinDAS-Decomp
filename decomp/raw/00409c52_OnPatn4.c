// OnPatn4 @ 00409c52  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn4  [sure] */

void CContSgPatternDlg::OnPatn4(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 6),1,1);
  return;
}

