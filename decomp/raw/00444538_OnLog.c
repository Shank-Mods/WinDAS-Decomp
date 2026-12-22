// OnLog @ 00444538  block .text  size 102

/* NAMES.md: CAboutDlg::OnLog  [sure] */

void __fastcall CAboutDlg::OnLog(int param_1)

{
  int iVar1;
  
  if (g_aboutSwitchBits == 3) {
    iVar1 = EcsIsLogging();
    if (iVar1 == 0) {
      EcsOpenLog();
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),s_Log_open_0045f55c);
    }
    else {
      EcsCloseLog();
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),s_Log_close_0045f550);
    }
  }
  return;
}

