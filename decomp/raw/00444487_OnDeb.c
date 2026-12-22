// OnDeb @ 00444487  block .text  size 177

/* NAMES.md: CAboutDlg::OnDeb  [sure] */

void __fastcall CAboutDlg::OnDeb(int param_1)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e22e;
  local_10 = ExceptionList;
  if (g_aboutSwitchBits == 3) {
    ExceptionList = &local_10;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    if (g_bDebug == 0) {
      g_bDebug = 1;
      CSgCtrl::SetSgLimitMsg(1);
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1e4),s_Debug_ON_0045f544);
    }
    else {
      g_bDebug = 0;
      CSgCtrl::SetSgLimitMsg(0);
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1e4),s_Debug_OFF_0045f538);
    }
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

