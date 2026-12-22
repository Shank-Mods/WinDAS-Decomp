// DownloadPresetTimings @ 0040b074  block .text  size 1330

/* NAMES.md: DownloadPresetTimings  [guess] */

undefined4 DownloadPresetTimings(void)

{
  LPARAM LVar1;
  undefined4 *puVar2;
  int iVar3;
  CString *this;
  CString *this_00;
  int iVar4;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  undefined4 *puVar5;
  undefined4 in_stack_ffffff60;
  int extraout_var;
  char *pcVar6;
  undefined4 uVar7;
  undefined4 auStack_70 [6];
  undefined4 local_58 [4];
  int local_48;
  undefined1 local_42;
  int local_38;
  WPARAM local_34;
  int local_30;
  int local_2c;
  int local_28;
  CString local_20 [4];
  short local_1c [4];
  undefined2 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ac79;
  local_10 = ExceptionList;
  local_34 = 0;
  ExceptionList = &local_10;
  CString::CString(local_20);
  local_8 = 0;
  iVar3 = extraout_var;
  CProgressCtrl::SetPos((CProgressCtrl *)(extraout_var + 0x60),local_34);
  CWnd::ShowWindow((CWnd *)(iVar3 + 0xa0),0);
  CWnd::ShowWindow((CWnd *)(iVar3 + 0x60),5);
  local_30 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1e),0,1);
  CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x1e));
  CString::Format(this,(char *)local_20);
  LVar1 = FUN_00404940((undefined4 *)local_20);
  CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,LVar1);
  for (local_28 = 0; local_28 < *(short *)(g_mdlBlock + 0x10); local_28 = local_28 + 1) {
    local_34 = local_34 + 5;
    CProgressCtrl::SetPos((CProgressCtrl *)(iVar3 + 0x60),local_34);
    CString::Format(this_00,(char *)local_20);
    LVar1 = FUN_00404940((undefined4 *)local_20);
    CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,LVar1);
    local_1c[0] = (short)*(char *)(g_mdlBlock + 0x50 + local_28 * 0x50);
    local_1c[1] = (short)*(char *)(g_mdlBlock + 0x51 + local_28 * 0x50);
    local_1c[2] = (short)*(char *)(g_mdlBlock + 0x52 + local_28 * 0x50);
    local_1c[3] = ftol();
    local_14 = ftol();
    g_groupCount = CEcsBus::GetGroupCount((int)g_pEcs);
    for (local_38 = 0; local_38 < g_groupCount; local_38 = local_38 + 1) {
      puVar2 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,auStack_70 + -2,local_38);
      puVar5 = local_58;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar5 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar5 = puVar5 + 1;
      }
      if (local_48 != 0) {
        local_42 = (undefined1)local_28;
        puVar2 = local_58;
        puVar5 = auStack_70 + -0xc;
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar5 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar5 = puVar5 + 1;
        }
        CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_38,in_stack_ffffff60);
      }
    }
    for (local_2c = 0; local_2c < 5; local_2c = local_2c + 1) {
      local_30 = CEcsMonitor::WriteReg
                           (g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_2c * 2),
                            (int)local_1c[local_2c],0);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsBlock + 0xe8 + local_2c * 2));
      CString::Format(this_01,(char *)local_20);
      LVar1 = FUN_00404940((undefined4 *)local_20);
      CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,LVar1);
    }
  }
  CProgressCtrl::SetPos((CProgressCtrl *)(iVar3 + 0x60),0x5a);
  CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,0x45f910);
  local_30 = CEcsMonitor::WriteReg
                       (g_pEcs,(int)*(short *)(g_chsItems + 6),(int)*(short *)(g_mdlBlock + 0x10),1)
  ;
  CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 6));
  CString::Format(this_02,(char *)local_20);
  LVar1 = FUN_00404940((undefined4 *)local_20);
  CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,LVar1);
  if (g_ecsType == 2) {
    local_30 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1a),0,1);
    CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x14));
    CString::Format(this_03,(char *)local_20);
    iVar3 = FUN_00404940((undefined4 *)local_20);
    CListBox::InsertString((CListBox *)(iVar3 + 0xa0),0xffffffff,iVar3);
  }
  local_30 = CEcsMonitor::WriteReg
                       (g_pEcs,(int)*(short *)(g_chsItems + 0xc),(int)*(short *)(g_mdlBlock + 0x10),
                        1);
  CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0xc));
  CString::Format(local_20,(char *)local_20);
  LVar1 = FUN_00404940((undefined4 *)local_20);
  CListBox::InsertString((CListBox *)0x9f,0xffffffff,LVar1);
  local_30 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x14),0,1);
  CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x14));
  pcVar6 = s_S_save_____15s_004599d4;
  CString::Format(this_04,(char *)local_20);
  LVar1 = FUN_00404940((undefined4 *)local_20);
  iVar3 = 0x40b510;
  CListBox::InsertString((CListBox *)(pcVar6 + 0xa0),0xffffffff,LVar1);
  Sleep(200);
  CProgressCtrl::SetPos((CProgressCtrl *)(iVar3 + 0x60),100);
  Sleep(500);
  CWnd::ShowWindow((CWnd *)(iVar3 + 0x60),0);
  CWnd::ShowWindow((CWnd *)(iVar3 + 0x120),0);
  if (g_bDebug == 0) {
    CWnd::ShowWindow((CWnd *)(iVar3 + 0xe0),0);
  }
  else {
    CWnd::ShowWindow((CWnd *)(iVar3 + 0xe0),5);
  }
  uVar7 = 1;
  local_8 = 0xffffffff;
  CString::~CString(local_20);
  ExceptionList = local_10;
  return uVar7;
}

