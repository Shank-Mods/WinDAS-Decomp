// OnPatn21 @ 00409a21  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn21  [sure] */

void CContSgPatternDlg::OnPatn21(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x28),1,1);
  return;
}

