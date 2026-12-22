// OnPatn13 @ 00409856  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn13  [sure] */

void CContSgPatternDlg::OnPatn13(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x18),1,1);
  return;
}

