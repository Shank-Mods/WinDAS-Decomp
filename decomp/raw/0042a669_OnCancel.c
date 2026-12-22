// OnCancel @ 0042a669  block .text  size 28

/* NAMES.md: CPasswordDlg::OnCancel  [sure] */

void __fastcall CPasswordDlg::OnCancel(CDialog *param_1)

{
  *(undefined2 *)(param_1 + 0x60) = 0;
  CDialog::OnCancel(param_1);
  return;
}

