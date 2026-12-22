// OnTimingEdit @ 0040f344  block .text  size 1399

/* NAMES.md: CExpertDlg::OnTimingEdit  [sure] */

void __fastcall CExpertDlg::OnTimingEdit(CCmdTarget *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  CString *this;
  undefined4 *puVar3;
  undefined4 in_stack_ffffff6c;
  undefined4 uStack_8c;
  undefined4 local_68 [8];
  undefined4 local_48 [4];
  int local_38;
  undefined1 local_32;
  int local_28;
  int local_24;
  int local_20;
  CWnd *local_1c;
  char local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af81;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CCmdTarget::BeginWaitCursor(param_1);
  HideTimingEdit((int)param_1);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x0);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x1);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x2);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x3);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x4);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x5);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x6);
  CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetRows((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  for (local_1c = (CWnd *)0x1; (int)local_1c < 0x15; local_1c = local_1c + 1) {
    _itoa((int)local_1c,local_18,10);
    CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(param_1 + 0x2e0),local_1c);
  }
  CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)(DAT_0045fb98 + 1));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x60),s_Mode___00459b70);
  local_24 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0xc),(uint *)&g_nUserModes,1);
  if (g_nUserModes < 1) {
    g_nUserModes = 0;
  }
  if (0x1e < g_nUserModes) {
    g_nUserModes = 0x1e;
  }
  for (local_1c = (CWnd *)0x0; (int)local_1c < g_nUserModes; local_1c = local_1c + 1) {
    CString::Format((CString *)local_1c,(char *)local_14);
    g_groupCount = CEcsBus::GetGroupCount((int)g_pEcs);
    for (local_28 = 0; local_28 < g_groupCount; local_28 = local_28 + 1) {
      puVar1 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_68,local_28);
      puVar3 = local_48;
      for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar3 = *puVar1;
        puVar1 = puVar1 + 1;
        puVar3 = puVar3 + 1;
      }
      if (local_38 != 0) {
        local_32 = local_1c._0_1_;
        puVar1 = local_48;
        puVar3 = local_68 + -0xb;
        for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar3 = *puVar1;
          puVar1 = puVar1 + 1;
          puVar3 = puVar3 + 1;
        }
        CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_28,in_stack_ffffff6c);
      }
    }
    for (local_20 = 0; local_20 < 5; local_20 = local_20 + 1) {
      local_24 = CEcsMonitor::ReadReg
                           (g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_20 * 2),
                            (uint *)(&g_presetValues + (int)local_1c * 4 + local_20 * 0x78),1);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_20 * 2));
      CString::Format(this,(char *)local_14);
      CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
      CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
      CString::Format(*(CString **)(&g_presetValues + (int)local_1c * 4 + local_20 * 0x78),
                      (char *)local_14);
      if (local_20 == 0) {
        if (*(int *)(&g_presetValues + (int)local_1c * 4) == 0) {
          CString::operator=(local_14,&DAT_00459b94);
        }
        if (*(int *)(&g_presetValues + (int)local_1c * 4 + local_20 * 0x78) == 2) {
          CString::operator=(local_14,&DAT_00459b98);
        }
        if (*(int *)(&g_presetValues + (int)local_1c * 4 + local_20 * 0x78) == 3) {
          CString::operator=(local_14,&DAT_00459ba0);
        }
      }
      if ((local_20 == 1) || (local_20 == 2)) {
        if (*(int *)(&g_presetValues + (int)local_1c * 4 + local_20 * 0x78) == 0) {
          CString::operator=(local_14,&DAT_00459ba8);
        }
        else {
          CString::operator=(local_14,&DAT_00459bac);
        }
      }
      FUN_00404940((undefined4 *)local_14);
      CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
      CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
      CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    }
  }
  CCmdTarget::EndWaitCursor(param_1);
  CMSFlexGrid::SetRows((CWnd *)(param_1 + 0x2e0));
  DAT_0045fb98 = -1;
  ShowTimingEdit((int)param_1);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

