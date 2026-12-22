// CEtiDlg @ 0040eb10  block .text  size 95

/* NAMES.md: CEtiDlg::CEtiDlg  [sure] */

CDialog * __thiscall CEtiDlg::CEtiDlg(CEtiDlg *this,CWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ae49;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x6e,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 100));
  *(undefined ***)this = &PTR_LAB_004506c8;
  ExceptionList = local_10;
  return (CDialog *)this;
}

