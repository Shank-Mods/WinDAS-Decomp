// OnPatn7 @ 00409ceb  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn7  [sure] */

void CContSgPatternDlg::OnPatn7(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0xc),1,1);
  return;
}

