// OnPatn26 @ 00409b20  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn26  [sure] */

void CContSgPatternDlg::OnPatn26(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x32),1,1);
  return;
}

