// HideProductInfo @ 00434615  block .text  size 109

/* NAMES.md: CStepDlg::HideProductInfo  [likely] */

void __fastcall CStepDlg::HideProductInfo(int param_1)

{
  CWnd::ShowWindow(*(CWnd **)(param_1 + 300),0);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 200),0);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0x130),0);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0xcc),0);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0x134),0);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0xd0),0);
  return;
}

