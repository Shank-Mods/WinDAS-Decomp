// OnDisplayData @ 0040b5b9  block .text  size 74

/* NAMES.md: CDownloadTimingDlg::OnDisplayData  [sure] */

void __fastcall CDownloadTimingDlg::OnDisplayData(int param_1)

{
  bool bVar1;
  
  bVar1 = g_downloadListShown == 0;
  if (bVar1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),5);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
  }
  g_downloadListShown = (uint)bVar1;
  return;
}

