// OnClickGrid @ 0040ac6a  block .text  size 91

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CDcnvPointDlg::OnClickGrid  [sure] */

void __fastcall CDcnvPointDlg::OnClickGrid(int param_1)

{
  int iVar1;
  
  DAT_004604f0 = CMSFlexGrid::GetRow((CWnd *)(param_1 + 0x124));
  _DAT_004604ec = CMSFlexGrid::GetCol((CWnd *)(param_1 + 0x124));
  iVar1 = CMSFlexGrid::GetCols((CWnd *)(param_1 + 0x124));
  DAT_004604e8 = iVar1 + -1;
  CWnd::SendMessage(DAT_004604f4,0x464,0,0);
  return;
}

