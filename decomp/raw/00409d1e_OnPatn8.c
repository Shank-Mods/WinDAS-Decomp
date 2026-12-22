// OnPatn8 @ 00409d1e  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn8  [sure] */

void CContSgPatternDlg::OnPatn8(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0xe),1,1);
  return;
}

