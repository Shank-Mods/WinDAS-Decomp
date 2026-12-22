// OnPatn25 @ 00409aed  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn25  [sure] */

void CContSgPatternDlg::OnPatn25(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x30),1,1);
  return;
}

