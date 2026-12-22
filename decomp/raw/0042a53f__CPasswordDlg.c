// ~CPasswordDlg @ 0042a53f  block .text  size 84

/* NAMES.md: CPasswordDlg::~CPasswordDlg  [sure] */

void __fastcall CPasswordDlg::~CPasswordDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044cf7c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 0;
  CEdit::~CEdit((CEdit *)(param_1 + 100));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

