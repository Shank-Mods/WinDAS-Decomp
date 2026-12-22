// OnPatn1 @ 0040978b  block .text  size 50

/* NAMES.md: CContSgPatternDlg::OnPatn1  [sure] */

void CContSgPatternDlg::OnPatn1(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*g_chsThunkRegs,1,1);
  return;
}

