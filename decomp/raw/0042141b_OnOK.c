// OnOK @ 0042141b  block .text  size 267

/* NAMES.md: CMaintenanceDlg::OnOK  [sure] */

void __fastcall CMaintenanceDlg::OnOK(CDialog *param_1)

{
  void **ppvVar1;
  int iVar2;
  bool bVar3;
  undefined4 local_24 [2];
  int local_1c;
  uint local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c7de;
  local_10 = ExceptionList;
  local_14 = 3;
  ExceptionList = &local_10;
  if (g_bEcsLinkFailed == 0) {
    ExceptionList = &local_10;
    ppvVar1 = &local_10;
    if (DAT_0045fe60 != 0) {
      do {
        ExceptionList = ppvVar1;
        iVar2 = local_14 + -1;
        bVar3 = local_14 == 0;
        local_14 = iVar2;
        if (bVar3) goto LAB_004214ea;
        local_18 = 0;
        local_1c = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x6c),0,1);
        Sleep(200);
        local_1c = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x6c),&local_18,1);
        ppvVar1 = ExceptionList;
      } while ((local_1c != 1) || (local_18 != 0));
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),s_Aging_ON_0045ab54);
      DAT_0045fe60 = local_18;
    }
LAB_004214ea:
    CGlobals::CGlobals(local_24);
    local_8 = 0;
    MonitorExitService();
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_24);
  }
  CDialog::OnOK(param_1);
  ExceptionList = local_10;
  return;
}

