// CManualSgDlg @ 0041e16d  block .text  size 98

/* NAMES.md: CManualSgDlg::CManualSgDlg  [sure] */

CDialog * __thiscall CManualSgDlg::CManualSgDlg(CManualSgDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c5b9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x8d,param_1);
  local_8 = 0;
  CMSFlexGrid::CMSFlexGrid((CWnd *)(this + 0x60));
  *(undefined ***)this = &vftable;
  ExceptionList = local_10;
  return (CDialog *)this;
}

