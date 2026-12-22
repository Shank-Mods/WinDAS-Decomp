// CUmtInitDlg @ 0043fec0  block .text  size 113

/* NAMES.md: CUmtInitDlg::CUmtInitDlg  [sure] */

CDialog * __thiscall CUmtInitDlg::CUmtInitDlg(CUmtInitDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044de25;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x6f,param_1);
  local_8 = 0;
  CButton::CButton((CWnd *)(this + 0x60));
  local_8 = CONCAT31(local_8._1_3_,1);
  CProgressCtrl::CProgressCtrl((CWnd *)(this + 0xa0));
  *(undefined ***)this = &vftable;
  ExceptionList = local_10;
  return (CDialog *)this;
}

