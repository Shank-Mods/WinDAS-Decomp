// ~CEtiDlg @ 0040ec30  block .text  size 75

/* NAMES.md: CEtiDlg::~CEtiDlg  [sure] */

void __fastcall CEtiDlg::~CEtiDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044ae69;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CStatic::~CStatic((CStatic *)(param_1 + 100));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

