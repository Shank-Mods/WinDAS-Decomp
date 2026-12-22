// OnPatn12 @ 00409823  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn12  [sure] */

void CContSgPatternDlg::OnPatn12(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x16),1,1);
  return;
}

