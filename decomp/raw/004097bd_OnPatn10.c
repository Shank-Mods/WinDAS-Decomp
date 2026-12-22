// OnPatn10 @ 004097bd  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn10  [sure] */

void CContSgPatternDlg::OnPatn10(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x12),1,1);
  return;
}

