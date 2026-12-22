// OnPatn18 @ 00409955  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn18  [sure] */

void CContSgPatternDlg::OnPatn18(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x22),1,1);
  return;
}

