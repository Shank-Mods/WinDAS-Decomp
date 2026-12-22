// CDownloadTimingDlg @ 0040ae80  block .text  size 152

/* NAMES.md: CDownloadTimingDlg::CDownloadTimingDlg  [sure] */

CDialog * __thiscall CDownloadTimingDlg::CDownloadTimingDlg(CDownloadTimingDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ac53;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x90,param_1);
  local_8 = 0;
  CProgressCtrl::CProgressCtrl((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  CListBox::CListBox((CWnd *)(this + 0xa0));
  local_8._0_1_ = 2;
  CButton::CButton((CWnd *)(this + 0xe0));
  local_8 = CONCAT31(local_8._1_3_,3);
  CButton::CButton((CWnd *)(this + 0x120));
  *(undefined ***)this = &vftable;
  ExceptionList = local_10;
  return (CDialog *)this;
}

