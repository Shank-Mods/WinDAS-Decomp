// OnPatn22 @ 00409a54  block .text  size 51

/* NAMES.md: CContSgPatternDlg::OnPatn22  [sure] */

void CContSgPatternDlg::OnPatn22(void)

{
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsThunkRegs + 0x2a),1,1);
  return;
}

