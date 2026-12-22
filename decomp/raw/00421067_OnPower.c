// OnPower @ 00421067  block .text  size 441

/* NAMES.md: CMaintenanceDlg::OnPower  [sure] */

void __fastcall CMaintenanceDlg::OnPower(CCmdTarget *param_1)

{
  short sVar1;
  int iVar2;
  BOOL BVar3;
  undefined4 local_38;
  tagMSG local_34;
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c7cb;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  CSgCtrl::CSgCtrl(&local_38);
  local_8 = CONCAT31(local_8._1_3_,1);
  CCmdTarget::BeginWaitCursor(param_1);
  sVar1 = CSgCtrl::GetSgType();
  if (sVar1 == 9) {
    if (DAT_0045fe64 == 2) {
      iVar2 = MonitorPowerOff();
      if (iVar2 == 1) {
        Sleep(1000);
        CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_ON_0045ab0c);
        DAT_0045fe64 = 3;
      }
    }
    else {
      iVar2 = MonitorPowerOn();
      if (iVar2 == 1) {
        Sleep(1000);
        CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_OFF_0045ab18);
        DAT_0045fe64 = 2;
      }
      Sleep(1000);
    }
  }
  else if (DAT_0045fe64 == 0) {
    iVar2 = MonitorPowerOn();
    if (iVar2 == 1) {
      Sleep(1000);
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_OFF_0045ab30);
      DAT_0045fe64 = 1;
    }
    Sleep(1000);
  }
  else {
    iVar2 = MonitorPowerOff();
    if (iVar2 == 1) {
      Sleep(1000);
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_ON_0045ab24);
      DAT_0045fe64 = 0;
    }
  }
  do {
    BVar3 = PeekMessageA(&local_34,(HWND)0x0,0x100,0x108,1);
  } while (BVar3 != 0);
  CCmdTarget::EndWaitCursor(param_1);
  local_8 = local_8 & 0xffffff00;
  CSgCtrl::~CSgCtrl(&local_38);
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return;
}

