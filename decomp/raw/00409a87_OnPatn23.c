// OnPatn23 @ 00409a87  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn23  [sure] */

void CContSgPatternDlg::OnPatn23(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x2c),1,1);
  return;
}

