// OnPatn20 @ 004099ee  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn20  [sure] */

void CContSgPatternDlg::OnPatn20(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x26),1,1);
  return;
}

