// ShowProductInfo @ 0043456f  block .text  size 166

/* NAMES.md: CStepDlg::ShowProductInfo  [likely] */

void __fastcall CStepDlg::ShowProductInfo(int param_1)

{
  CWnd::SetWindowTextA(*(CWnd **)(param_1 + 200),&DAT_0045cc44);
  CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xcc),&DAT_0045cc4c);
  CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xd0),s_SERIAL_0045cc54);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 300),5);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 200),5);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0x130),5);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0xcc),5);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0x134),5);
  CWnd::ShowWindow(*(CWnd **)(param_1 + 0xd0),5);
  return;
}

