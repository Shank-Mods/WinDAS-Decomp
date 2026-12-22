// OnPatn29 @ 00409bb9  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn29  [sure] */

void CContSgPatternDlg::OnPatn29(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x38),1,1);
  return;
}

