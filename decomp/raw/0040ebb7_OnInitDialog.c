// OnInitDialog @ 0040ebb7  block .text  size 71

/* NAMES.md: CEtiDlg::OnInitDialog  [sure] */

undefined4 __fastcall CEtiDlg::OnInitDialog(CDialog *param_1)

{
  char local_10 [12];
  
  CDialog::OnInitDialog(param_1);
  sprintf(local_10,s___10_1f_00459b18,(double)*(float *)(param_1 + 0x60));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 100),local_10);
  return 1;
}

