// OnPatn9 @ 00409d51  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn9  [sure] */

void CContSgPatternDlg::OnPatn9(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x10),1,1);
  return;
}

