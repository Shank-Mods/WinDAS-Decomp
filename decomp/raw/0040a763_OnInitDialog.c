// OnInitDialog @ 0040a763  block .text  size 101

/* NAMES.md: CDcnvPointDlg::OnInitDialog  [sure] */

undefined4 __fastcall CDcnvPointDlg::OnInitDialog(CDialog *param_1)

{
  CDialog::OnInitDialog(param_1);
  *(undefined2 *)(param_1 + 0x168) = 0;
  *(undefined2 *)(param_1 + 0x16a) = 0;
  CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
  DrawGrid((int)param_1);
  return 1;
}

