// OnAging @ 00421220  block .text  size 379

/* NAMES.md: CMaintenanceDlg::OnAging  [sure] */

void __fastcall CMaintenanceDlg::OnAging(CCmdTarget *param_1)

{
  int iVar1;
  bool bVar2;
  uint local_c;
  int local_8;
  
  local_8 = 3;
  CCmdTarget::BeginWaitCursor(param_1);
  CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsItems + 0x6c));
  Sleep(1000);
  if (DAT_0045fe60 == 0) {
    do {
      iVar1 = local_8 + -1;
      bVar2 = local_8 == 0;
      local_8 = iVar1;
      if (bVar2) goto LAB_00421384;
      local_c = 1;
      CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x6c),1,1);
      Sleep(200);
      iVar1 = CEcsMonitor::ReadReg
                        ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x6c),&local_c,1);
    } while ((iVar1 != 1) || (local_c != 1));
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),s_Aging_OFF_0045ab48);
    DAT_0045fe60 = local_c;
LAB_00421384:
    Sleep(3000);
  }
  else {
    do {
      iVar1 = local_8 + -1;
      bVar2 = local_8 == 0;
      local_8 = iVar1;
      if (bVar2) goto LAB_0042138f;
      local_c = 0;
      CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x6c),0,1);
      Sleep(200);
      iVar1 = CEcsMonitor::ReadReg
                        ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x6c),&local_c,1);
    } while ((iVar1 != 1) || (local_c != 0));
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),s_Aging_ON_0045ab3c);
    DAT_0045fe60 = local_c;
  }
LAB_0042138f:
  CCmdTarget::EndWaitCursor(param_1);
  return;
}

