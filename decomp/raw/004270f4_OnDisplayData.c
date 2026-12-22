// OnDisplayData @ 004270f4  block .text  size 74

/* NAMES.md: CMpuDlg::OnDisplayData  [sure] */

void __fastcall CMpuDlg::OnDisplayData(int param_1)

{
  bool bVar1;
  
  bVar1 = g_downloadListShown == 0;
  if (bVar1) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),5);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
  }
  g_downloadListShown = (uint)bVar1;
  return;
}

