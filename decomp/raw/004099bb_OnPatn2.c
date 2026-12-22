// OnPatn2 @ 004099bb  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn2  [sure] */

void CContSgPatternDlg::OnPatn2(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 2),1,1);
  return;
}

