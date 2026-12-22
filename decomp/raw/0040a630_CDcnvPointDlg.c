// CDcnvPointDlg @ 0040a630  block .text  size 164

/* NAMES.md: CDcnvPointDlg::CDcnvPointDlg  [sure] */

CDialog * __thiscall CDcnvPointDlg::CDcnvPointDlg(CDcnvPointDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ab93;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x99,param_1);
  local_8 = 0;
  CButton::CButton((CWnd *)(this + 100));
  local_8._0_1_ = 1;
  CButton::CButton((CWnd *)(this + 0xa4));
  local_8._0_1_ = 2;
  CButton::CButton((CWnd *)(this + 0xe4));
  local_8 = CONCAT31(local_8._1_3_,3);
  CMSFlexGrid::CMSFlexGrid((CWnd *)(this + 0x124));
  *(undefined ***)this = &vftable;
  *(CDcnvPointDlg **)(this + 0x164) = this;
  ExceptionList = local_10;
  return (CDialog *)this;
}

