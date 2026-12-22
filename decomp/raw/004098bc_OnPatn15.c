// OnPatn15 @ 004098bc  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn15  [sure] */

void CContSgPatternDlg::OnPatn15(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x1c),1,1);
  return;
}

