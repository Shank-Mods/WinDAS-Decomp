// OnPatn14 @ 00409889  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn14  [sure] */

void CContSgPatternDlg::OnPatn14(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x1a),1,1);
  return;
}

