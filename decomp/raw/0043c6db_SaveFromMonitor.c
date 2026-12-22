// SaveFromMonitor @ 0043c6db  block .text  size 3930

/* NAMES.md: CSaveDataDlg::SaveFromMonitor  [likely] */

undefined4 __fastcall CSaveDataDlg::SaveFromMonitor(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  bool bVar3;
  int iVar4;
  CString *pCVar5;
  char *pcVar6;
  LPARAM LVar7;
  void *pvVar8;
  undefined4 *puVar9;
  CString *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  undefined4 *puVar10;
  undefined4 in_stack_fffffe64;
  uchar *puVar11;
  undefined1 local_148;
  undefined4 local_110 [8];
  CString local_f0 [4];
  undefined4 local_ec;
  CString local_e8 [4];
  uint local_e4;
  CString local_e0 [4];
  uint local_dc;
  CString local_d8 [4];
  CString local_d4 [4];
  CString local_d0 [4];
  undefined4 local_cc [2];
  undefined1 local_c4;
  undefined3 uStack_c3;
  CString local_c0 [4];
  uint local_bc;
  undefined4 local_b8 [4];
  int local_a8;
  undefined1 local_a2;
  char local_98 [4];
  int local_94;
  WPARAM local_90;
  int local_8c;
  CString local_88 [4];
  int local_84;
  undefined1 local_80;
  undefined3 uStack_7f;
  int local_7c;
  char local_78 [8];
  char local_70 [20];
  char local_5c [16];
  int local_4c;
  uint local_48;
  CString local_44 [4];
  char local_40 [16];
  char local_30 [16];
  char local_20 [8];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dce8;
  local_10 = ExceptionList;
  local_90 = 0;
  ExceptionList = &local_10;
  CString::CString(local_44);
  local_8 = 0;
  CString::CString(local_88);
  local_8._0_1_ = 1;
  CString::CString(local_c0);
  local_8._0_1_ = 2;
  CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_90);
  CString::operator=(local_c0,&DAT_00460564);
  CString::operator=(local_c0,(CString *)&g_strDataFilePath);
  FUN_00404940((undefined4 *)&g_strDataFilePath);
  local_8c = (**(code **)(*(int *)(param_1 + 0x1a0) + 0x28))();
  if (local_8c != 0) {
    CGlobals::CGlobals(local_cc);
    local_8._0_1_ = 3;
    RunStdSequenceA();
    strcpy(local_98,&DAT_0045e12c);
    strcpy(local_18,s__err__0045e130);
    strcpy(local_78,&DAT_0045e138);
    CString::Format(g_strModelName,(char *)local_44);
    iVar4 = CString::GetLength((int *)local_44);
    if (0xf < iVar4) {
      pCVar5 = (CString *)CString::Left(local_44,(int)local_d0);
      local_8._0_1_ = 4;
      CString::operator=(local_44,pCVar5);
      local_8._0_1_ = 3;
      CString::~CString(local_d0);
    }
    pcVar6 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy(local_40,pcVar6);
    CString::Format(g_strMdlFile,(char *)local_44);
    iVar4 = CString::GetLength((int *)local_44);
    if (0xf < iVar4) {
      pCVar5 = (CString *)CString::Left(local_44,(int)local_d4);
      local_8._0_1_ = 5;
      CString::operator=(local_44,pCVar5);
      local_8._0_1_ = 3;
      CString::~CString(local_d4);
    }
    pcVar6 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy(local_30,pcVar6);
    CString::Format(g_chsBlock,(char *)local_44);
    iVar4 = CString::GetLength((int *)local_44);
    if (0xf < iVar4) {
      pCVar5 = (CString *)CString::Left(local_44,(int)local_d8);
      local_8._0_1_ = 6;
      CString::operator=(local_44,pCVar5);
      local_8._0_1_ = 3;
      CString::~CString(local_d8);
    }
    pcVar6 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy(local_5c,pcVar6);
    (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
    (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
    (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe0),5);
    for (local_4c = 0; local_4c < DAT_00460558; local_4c = local_4c + 1) {
      local_90 = local_90 + 4;
      if (0x50 < (int)local_90) {
        local_90 = 0x50;
      }
      CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_90);
      DAT_00460554 = (uint)*(byte *)(g_stdBlock + 0xb9 + local_4c * 0x21c);
      CString::Format((CString *)(g_stdBlock + 0xa4 + local_4c * 0x21c),(char *)local_44);
      LVar7 = FUN_00404940((undefined4 *)local_44);
      CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
      CString::operator=(local_88,(char *)(g_stdBlock + 0xa4 + local_4c * 0x21c));
      puVar11 = (uchar *)0x2;
      pvVar8 = (void *)CString::Left(local_88,(int)local_e0);
      local_8._0_1_ = 7;
      bVar3 = operator(pvVar8,puVar11);
      if (bVar3) {
LAB_0043cb92:
        local_148 = 1;
      }
      else {
        puVar11 = (uchar *)0x2;
        pvVar8 = (void *)CString::Left(local_88,(int)local_e8);
        local_8._0_1_ = 8;
        bVar3 = operator(pvVar8,puVar11);
        local_e4 = CONCAT31(local_e4._1_3_,bVar3);
        local_8._0_1_ = 7;
        CString::~CString(local_e8);
        if ((local_e4 & 0xff) != 0) goto LAB_0043cb92;
        local_148 = 0;
      }
      local_dc = CONCAT31(local_dc._1_3_,local_148);
      local_8._0_1_ = 3;
      CString::~CString(local_e0);
      if ((local_dc & 0xff) == 0) {
        CString::Format(local_44,(char *)local_44);
        pcVar6 = (char *)FUN_00404940((undefined4 *)local_44);
        strcpy(local_70,pcVar6);
        (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
        g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + local_4c * 0x21c);
        CEcsBus::ClearCache((int)g_pEcs);
        if ((int)g_nUserModes < 1) {
          for (local_7c = 0; local_7c < (int)DAT_00460554; local_7c = local_7c + 1) {
            uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_4c * 0x21c);
            _local_c4 = CONCAT31(uStack_c3,uVar1);
            uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_7c + local_4c * 0x21c);
            _local_80 = CONCAT31(uStack_7f,uVar2);
            local_48 = (uint)CONCAT11(uVar1,uVar2);
            if (*(char *)(g_stdBlock + 0x1bf + local_7c + local_4c * 0x21c) == -1) {
              local_bc = 0;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
              CString::Format(this,(char *)local_44);
              sprintf(local_20,&DAT_0045e188);
              (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
              (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
              LVar7 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
            }
            else if (*(char *)(g_stdBlock + 0x1bf + local_7c + local_4c * 0x21c) == -99) {
              local_bc = 1;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
              CString::Format((CString *)(local_7c + 1),(char *)local_44);
              sprintf(local_20,&DAT_0045e19c);
              (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
              (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
              LVar7 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
            }
            else {
              local_8c = CEcsMonitor::ReadReg(g_pEcs,local_48,&local_bc,0);
              if (local_8c == 0x20000001) {
                AfxMessageBox(s_Check_RS232C_line_0045e1a0,0,0);
                local_ec = 0;
                local_8._0_1_ = 2;
                CGlobals::~CGlobals(local_cc);
                local_8._0_1_ = 1;
                CString::~CString(local_c0);
                local_8 = (uint)local_8._1_3_ << 8;
                CString::~CString(local_88);
                local_8 = 0xffffffff;
                CString::~CString(local_44);
                ExceptionList = local_10;
                return local_ec;
              }
              if (local_8c == 1) {
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
                CString::Format(local_44,(char *)local_44);
                sprintf(local_20,&DAT_0045e1cc);
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                LVar7 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
              }
              else {
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
                CString::Format(this_00,(char *)local_44);
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                LVar7 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
              }
            }
          }
        }
        else {
          for (local_84 = 0; local_84 < (int)g_nUserModes; local_84 = local_84 + 1) {
            local_90 = local_90 + 1;
            if (0x50 < (int)local_90) {
              local_90 = 0x50;
            }
            CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_90);
            CString::Format(this_01,(char *)local_44);
            LVar7 = FUN_00404940((undefined4 *)local_44);
            CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
            pCVar5 = (CString *)operator+((char *)local_f0,(CString *)&DAT_0045e1f4);
            local_8._0_1_ = 9;
            CString::operator=(local_44,pCVar5);
            local_8._0_1_ = 3;
            CString::~CString(local_f0);
            pcVar6 = (char *)FUN_00404940((undefined4 *)local_44);
            strcpy(local_70,pcVar6);
            (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
            for (local_94 = 0; local_94 < g_groupCount; local_94 = local_94 + 1) {
              puVar9 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_110,local_94);
              puVar10 = local_b8;
              for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
                *puVar10 = *puVar9;
                puVar9 = puVar9 + 1;
                puVar10 = puVar10 + 1;
              }
              if (local_a8 != 0) {
                local_a2 = (undefined1)local_84;
                puVar9 = local_b8;
                puVar10 = (undefined4 *)((int)register0x00000010 + -0x19c);
                for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
                  *puVar10 = *puVar9;
                  puVar9 = puVar9 + 1;
                  puVar10 = puVar10 + 1;
                }
                CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_94,in_stack_fffffe64);
              }
            }
            for (local_7c = 0; local_7c < (int)DAT_00460554; local_7c = local_7c + 1) {
              uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_4c * 0x21c);
              _local_c4 = CONCAT31(uStack_c3,uVar1);
              uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_7c + local_4c * 0x21c);
              _local_80 = CONCAT31(uStack_7f,uVar2);
              local_48 = (uint)CONCAT11(uVar1,uVar2);
              if (*(char *)(g_stdBlock + 0x1bf + local_7c + local_4c * 0x21c) == -1) {
                local_bc = 0;
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
                CString::Format(this_02,(char *)local_44);
                sprintf(local_20,&DAT_0045e208);
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                LVar7 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
              }
              else {
                local_8c = CEcsMonitor::ReadReg(g_pEcs,local_48,&local_bc,0);
                if (local_8c == 0x20000001) {
                  AfxMessageBox(s_Check_RS232C_line_0045e20c,0,0);
                  local_8._0_1_ = 2;
                  CGlobals::~CGlobals(local_cc);
                  local_8._0_1_ = 1;
                  CString::~CString(local_c0);
                  local_8 = (uint)local_8._1_3_ << 8;
                  CString::~CString(local_88);
                  local_8 = 0xffffffff;
                  CString::~CString(local_44);
                  ExceptionList = local_10;
                  return 0;
                }
                if (local_8c == 1) {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
                  CString::Format(this_03,(char *)local_44);
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
                  sprintf(local_20,&DAT_0045e234);
                  (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                  (**(code **)(*(int *)(param_1 + 0x1a0) + 0x40))();
                }
                else {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_48);
                  CString::Format(this_04,(char *)local_44);
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar7);
                }
              }
            }
          }
        }
      }
      else {
        SaveBlock((short)local_4c);
      }
    }
    local_48 = 1;
    local_8c = CEcsMonitor::WriteReg(g_pEcs,1,local_bc,1);
    CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),0x5a);
    (**(code **)(*(int *)(param_1 + 0x1a0) + 0x54))();
    RunStdSequenceB();
    CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),0x5f);
    Sleep(100);
    CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),100);
    Sleep(100);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe0),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
    if (g_bDebug == 0) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
    }
    else {
      CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),5);
    }
    local_8._0_1_ = 2;
    CGlobals::~CGlobals(local_cc);
  }
  local_8._0_1_ = 1;
  CString::~CString(local_c0);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_88);
  local_8 = 0xffffffff;
  CString::~CString(local_44);
  ExceptionList = local_10;
  return 1;
}

