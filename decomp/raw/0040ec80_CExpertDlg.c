// CExpertDlg @ 0040ec80  block .text  size 278

/* NAMES.md: CExpertDlg::CExpertDlg  [sure] */

CDialog * __thiscall CExpertDlg::CExpertDlg(CExpertDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af1c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x8f,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  CButton::CButton((CWnd *)(this + 0xa0));
  local_8._0_1_ = 2;
  CButton::CButton((CWnd *)(this + 0xe0));
  local_8._0_1_ = 3;
  CButton::CButton((CWnd *)(this + 0x120));
  local_8._0_1_ = 4;
  CButton::CButton((CWnd *)(this + 0x160));
  local_8._0_1_ = 5;
  CButton::CButton((CWnd *)(this + 0x1a0));
  local_8._0_1_ = 6;
  CButton::CButton((CWnd *)(this + 0x1e0));
  local_8._0_1_ = 7;
  CButton::CButton((CWnd *)(this + 0x220));
  local_8._0_1_ = 8;
  CButton::CButton((CWnd *)(this + 0x260));
  local_8._0_1_ = 9;
  CButton::CButton((CWnd *)(this + 0x2a0));
  local_8 = CONCAT31(local_8._1_3_,10);
  CMSFlexGrid::CMSFlexGrid((CWnd *)(this + 0x2e0));
  *(undefined ***)this = &vftable;
  ExceptionList = local_10;
  return (CDialog *)this;
}

