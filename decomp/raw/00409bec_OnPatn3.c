// OnPatn3 @ 00409bec  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn3  [sure] */

void CContSgPatternDlg::OnPatn3(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 4),1,1);
  return;
}

