// OnPatn30 @ 00409c1f  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn30  [sure] */

void CContSgPatternDlg::OnPatn30(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x3a),1,1);
  return;
}

