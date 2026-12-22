// OnDisplayData @ 0041c916  block .text  size 74

/* NAMES.md: CLoadDataDlg::OnDisplayData  [sure] */

void __fastcall CLoadDataDlg::OnDisplayData(int param_1)

{
  bool bVar1;
  
  bVar1 = g_downloadListShown == 0;
  if (bVar1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),5);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),0);
  }
  g_downloadListShown = (uint)bVar1;
  return;
}

