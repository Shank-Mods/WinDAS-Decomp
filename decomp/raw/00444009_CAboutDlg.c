// CAboutDlg @ 00444009  block .text  size 217

/* NAMES.md: CAboutDlg::CAboutDlg  [sure] */

CDialog * __fastcall CAboutDlg::CAboutDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e170;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog(param_1,100,(CWnd *)0x0);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(param_1 + 100));
  local_8._0_1_ = 1;
  CStatic::CStatic((CWnd *)(param_1 + 0xa4));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(param_1 + 0xe4));
  local_8._0_1_ = 3;
  CStatic::CStatic((CWnd *)(param_1 + 0x124));
  local_8._0_1_ = 4;
  CButton::CButton((CWnd *)(param_1 + 0x164));
  local_8._0_1_ = 5;
  CButton::CButton((CWnd *)(param_1 + 0x1a4));
  local_8._0_1_ = 6;
  CStatic::CStatic((CWnd *)(param_1 + 0x1e4));
  local_8 = CONCAT31(local_8._1_3_,7);
  CStatic::CStatic((CWnd *)(param_1 + 0x224));
  *(undefined ***)param_1 = &vftable;
  ExceptionList = local_10;
  return param_1;
}

