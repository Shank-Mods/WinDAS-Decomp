// CPasswordDlg @ 0042a4e0  block .text  size 95

/* NAMES.md: CPasswordDlg::CPasswordDlg  [sure] */

CDialog * __thiscall CPasswordDlg::CPasswordDlg(CPasswordDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cf69;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x6d,param_1);
  local_8 = 0;
  CEdit::CEdit((CWnd *)(this + 100));
  *(undefined ***)this = &vftable;
  ExceptionList = local_10;
  return (CDialog *)this;
}

