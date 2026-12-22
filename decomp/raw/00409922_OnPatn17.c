// OnPatn17 @ 00409922  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn17  [sure] */

void CContSgPatternDlg::OnPatn17(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x20),1,1);
  return;
}

