// OnPatn27 @ 00409b53  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn27  [sure] */

void CContSgPatternDlg::OnPatn27(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x34),1,1);
  return;
}

