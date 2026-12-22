// OnPatn28 @ 00409b86  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn28  [sure] */

void CContSgPatternDlg::OnPatn28(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x36),1,1);
  return;
}

