// OnPatn16 @ 004098ef  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn16  [sure] */

void CContSgPatternDlg::OnPatn16(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x1e),1,1);
  return;
}

