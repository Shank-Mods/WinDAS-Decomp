// OnPatn11 @ 004097f0  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn11  [sure] */

void CContSgPatternDlg::OnPatn11(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x14),1,1);
  return;
}

