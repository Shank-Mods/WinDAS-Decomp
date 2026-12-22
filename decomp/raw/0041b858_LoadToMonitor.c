// LoadToMonitor @ 0041b858  block .text  size 4248

/* NAMES.md: CLoadDataDlg::LoadToMonitor  [likely] */

undefined4 __fastcall CLoadDataDlg::LoadToMonitor(void *param_1)

{
  bool bVar1;
  int iVar2;
  CString *pCVar3;
  char *pcVar4;
  LPARAM LVar5;
  void *pvVar6;
  undefined4 *puVar7;
  CString *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  CString *this_04;
  CString *this_05;
  undefined4 *puVar8;
  undefined4 auStackY_3a4 [128];
  undefined4 in_stack_fffffe60;
  uint uVar9;
  uint uVar10;
  uchar *puVar11;
  size_t _MaxCount;
  undefined1 local_150;
  undefined4 local_128 [8];
  undefined4 local_108;
  CString local_104 [4];
  undefined4 local_100;
  undefined4 local_fc;
  CString local_f8 [4];
  uint local_f4;
  CString local_f0 [4];
  uint local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  CString local_e0 [4];
  undefined4 local_dc [2];
  CString local_d4;
  undefined3 uStack_d3;
  int local_d0;
  undefined4 local_cc [4];
  int local_bc;
  undefined1 local_b6;
  char local_ac [4];
  CString local_a8 [16];
  int local_98;
  WPARAM local_94;
  int local_90;
  CString local_8c [4];
  int local_88;
  CString local_84;
  undefined3 uStack_83;
  int local_80;
  char local_7c [8];
  char local_74 [20];
  char local_60 [16];
  int local_50;
  uint local_4c;
  int local_48;
  CString local_44 [4];
  char local_40 [32];
  char local_20 [8];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c2ed;
  local_10 = ExceptionList;
  local_94 = 0;
  ExceptionList = &local_10;
  CString::CString(local_44);
  local_8 = 0;
  CString::CString(local_8c);
  local_8._0_1_ = 1;
  CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),local_94);
  FUN_00404940((undefined4 *)&g_strDataFilePath);
  local_90 = (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x28))();
  if (local_90 != 0) {
    CGlobals::CGlobals(local_dc);
    local_8._0_1_ = 2;
    RunStdSequenceA();
    strcpy(local_ac,&DAT_0045a328);
    strcpy(local_18,s__err__0045a32c);
    strcpy(local_7c,&DAT_0045a334);
    (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
    (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
    (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
    CString::Format(g_strModelName,(char *)local_44);
    iVar2 = CString::GetLength((int *)local_44);
    if (0xf < iVar2) {
      pCVar3 = (CString *)CString::Left(local_44,(int)local_e0);
      local_8._0_1_ = 3;
      CString::operator=(local_44,pCVar3);
      local_8._0_1_ = 2;
      CString::~CString(local_e0);
    }
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy((char *)local_a8,pcVar4);
    iVar2 = strcmp(local_40,(char *)local_a8);
    if (iVar2 != 0) {
      CString::Format(local_a8,(char *)local_44);
      uVar10 = 0;
      uVar9 = 4;
      pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
      local_48 = AfxMessageBox(pcVar4,uVar9,uVar10);
      if (local_48 == 7) {
        local_e4 = 0;
        local_8._0_1_ = 1;
        CGlobals::~CGlobals(local_dc);
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_8c);
        local_8 = 0xffffffff;
        CString::~CString(local_44);
        ExceptionList = local_10;
        return local_e4;
      }
    }
    CString::Format(local_44,(char *)local_44);
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy((char *)local_a8,pcVar4);
    iVar2 = strcmp(local_60,(char *)local_a8);
    if (iVar2 != 0) {
      CString::Format(local_44,(char *)local_44);
      uVar10 = 0;
      uVar9 = 0;
      pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
      AfxMessageBox(pcVar4,uVar9,uVar10);
      local_e8 = 0;
      local_8._0_1_ = 1;
      CGlobals::~CGlobals(local_dc);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_8c);
      local_8 = 0xffffffff;
      CString::~CString(local_44);
      ExceptionList = local_10;
      return local_e8;
    }
    CWnd::ShowWindow((CWnd *)((int)param_1 + 0x160),0);
    CWnd::ShowWindow((CWnd *)((int)param_1 + 0x120),5);
    for (local_50 = 0; local_50 < DAT_00460558; local_50 = local_50 + 1) {
      local_94 = local_94 + 4;
      if (0x50 < (int)local_94) {
        local_94 = 0x50;
      }
      CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),local_94);
      DAT_00460554 = (uint)(byte)g_stdBlock[local_50 * 0x21c + 0xb9];
      CString::Format(g_stdBlock,(char *)local_44);
      LVar5 = FUN_00404940((undefined4 *)local_44);
      CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
      CString::operator=(local_8c,(char *)(g_stdBlock + local_50 * 0x21c + 0xa4));
      puVar11 = (uchar *)0x2;
      pvVar6 = (void *)CString::Left(local_8c,(int)local_f0);
      local_8._0_1_ = 4;
      bVar1 = operator(pvVar6,puVar11);
      if (bVar1) {
LAB_0041bd2b:
        local_150 = 1;
      }
      else {
        puVar11 = (uchar *)0x2;
        pvVar6 = (void *)CString::Left(local_8c,(int)local_f8);
        local_8._0_1_ = 5;
        bVar1 = operator(pvVar6,puVar11);
        local_f4 = CONCAT31(local_f4._1_3_,bVar1);
        local_8._0_1_ = 4;
        CString::~CString(local_f8);
        if ((local_f4 & 0xff) != 0) goto LAB_0041bd2b;
        local_150 = 0;
      }
      local_ec = CONCAT31(local_ec._1_3_,local_150);
      local_8._0_1_ = 2;
      CString::~CString(local_f0);
      if ((local_ec & 0xff) == 0) {
        (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
        iVar2 = strncmp(local_74,&DAT_0045a3dc,1);
        if (iVar2 != 0) {
          CString::operator=(local_44,s_Label_data_different_0045a3e0);
          LVar5 = FUN_00404940((undefined4 *)local_44);
          CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
          uVar10 = 0;
          uVar9 = 0;
          pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
          AfxMessageBox(pcVar4,uVar9,uVar10);
          local_fc = 0;
          local_8._0_1_ = 1;
          CGlobals::~CGlobals(local_dc);
          local_8 = (uint)local_8._1_3_ << 8;
          CString::~CString(local_8c);
          local_8 = 0xffffffff;
          CString::~CString(local_44);
          ExceptionList = local_10;
          return local_fc;
        }
        g_nUserModes = (uint)(byte)g_stdBlock[local_50 * 0x21c + 0xb8];
        if (g_nUserModes == 0) {
          for (local_80 = 0; local_80 < (int)DAT_00460554; local_80 = local_80 + 1) {
            _local_d4 = CONCAT31(uStack_d3,g_stdBlock[local_50 * 0x21c + 0xbe]);
            _local_84 = CONCAT31(uStack_83,g_stdBlock[local_80 + local_50 * 0x21c + 0xbf]);
            local_4c = (uint)CONCAT11(g_stdBlock[local_50 * 0x21c + 0xbe],
                                      g_stdBlock[local_80 + local_50 * 0x21c + 0xbf]);
            if (g_stdBlock[local_80 + local_50 * 0x21c + 0x1bf] == (CString)0xff) {
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              local_d0 = 0;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
              CString::Format(this,(char *)local_44);
              LVar5 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
            }
            else if (g_stdBlock[local_80 + local_50 * 0x21c + 0x1bf] == (CString)0x9d) {
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              local_d0 = 1;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
              CString::Format(local_44,(char *)local_44);
              LVar5 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
            }
            else {
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              iVar2 = strcmp(local_20,s__err__0045a418);
              if (iVar2 == 0) {
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                CString::Format(local_44,(char *)local_44);
                LVar5 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
              }
              else {
                local_d0 = atoi(local_20);
                local_90 = CEcsMonitor::WriteReg(g_pEcs,local_4c,local_d0,0);
                if (local_90 == 0x20000001) {
                  AfxMessageBox(s_Check_RS232C_line_0045a438,0,0);
                  local_100 = 0;
                  local_8._0_1_ = 1;
                  CGlobals::~CGlobals(local_dc);
                  local_8 = (uint)local_8._1_3_ << 8;
                  CString::~CString(local_8c);
                  local_8 = 0xffffffff;
                  CString::~CString(local_44);
                  ExceptionList = local_10;
                  return local_100;
                }
                if (local_90 == 1) {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                  in_stack_fffffe60 = 0x41c1b9;
                  CString::Format(this_00,(char *)local_44);
                  LVar5 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
                }
                else {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                  CString::Format(this_01,(char *)local_44);
                  LVar5 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
                }
              }
            }
          }
        }
        else {
          for (local_88 = 0; local_88 < (int)g_nUserModes; local_88 = local_88 + 1) {
            local_94 = local_94 + 1;
            if (0x50 < (int)local_94) {
              local_94 = 0x50;
            }
            CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),local_94);
            CString::Format(this_02,(char *)local_44);
            LVar5 = FUN_00404940((undefined4 *)local_44);
            CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
            pCVar3 = (CString *)operator+((char *)local_104,(CString *)&DAT_0045a488);
            local_8._0_1_ = 6;
            CString::operator=(local_44,pCVar3);
            local_8._0_1_ = 2;
            CString::~CString(local_104);
            (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
            _MaxCount = 4;
            pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
            iVar2 = strncmp(local_74,pcVar4,_MaxCount);
            if (iVar2 != 0) {
              CString::operator=(local_44,s_Mode_data_different_0045a48c);
              LVar5 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
              uVar10 = 0;
              uVar9 = 0;
              pcVar4 = (char *)FUN_00404940((undefined4 *)local_44);
              AfxMessageBox(pcVar4,uVar9,uVar10);
              local_108 = 0;
              local_8._0_1_ = 1;
              CGlobals::~CGlobals(local_dc);
              local_8 = (uint)local_8._1_3_ << 8;
              CString::~CString(local_8c);
              local_8 = 0xffffffff;
              CString::~CString(local_44);
              ExceptionList = local_10;
              return local_108;
            }
            for (local_98 = 0; local_98 < g_groupCount; local_98 = local_98 + 1) {
              puVar7 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_128,local_98);
              puVar8 = local_cc;
              for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
                *puVar8 = *puVar7;
                puVar7 = puVar7 + 1;
                puVar8 = puVar8 + 1;
              }
              if (local_bc != 0) {
                local_b6 = (undefined1)local_88;
                puVar7 = local_cc;
                puVar8 = auStackY_3a4 + 0x81;
                for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
                  *puVar8 = *puVar7;
                  puVar7 = puVar7 + 1;
                  puVar8 = puVar8 + 1;
                }
                CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_98,in_stack_fffffe60);
              }
            }
            for (local_80 = 0; local_80 < (int)DAT_00460554; local_80 = local_80 + 1) {
              _local_d4 = CONCAT31(uStack_d3,g_stdBlock[local_50 * 0x21c + 0xbe]);
              _local_84 = CONCAT31(uStack_83,g_stdBlock[local_80 + local_50 * 0x21c + 0xbf]);
              local_4c = (uint)CONCAT11(g_stdBlock[local_50 * 0x21c + 0xbe],
                                        g_stdBlock[local_80 + local_50 * 0x21c + 0xbf]);
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x3c))();
              iVar2 = strcmp(local_20,s__err__0045a4a0);
              if (iVar2 == 0) {
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                CString::Format(this_03,(char *)local_44);
                LVar5 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
              }
              else if (g_stdBlock[local_80 + local_50 * 0x21c + 0x1bf] == (CString)0xff) {
                local_d0 = 0;
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                CString::Format(this_04,(char *)local_44);
                LVar5 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
              }
              else {
                local_d0 = atoi(local_20);
                local_90 = CEcsMonitor::WriteReg(g_pEcs,local_4c,local_d0,0);
                if (local_90 == 0x20000001) {
                  AfxMessageBox(s_Check_RS232C_line_0045a4c8,0,0);
                  local_8._0_1_ = 1;
                  CGlobals::~CGlobals(local_dc);
                  local_8 = (uint)local_8._1_3_ << 8;
                  CString::~CString(local_8c);
                  local_8 = 0xffffffff;
                  CString::~CString(local_44);
                  ExceptionList = local_10;
                  return 0;
                }
                if (local_90 == 1) {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                  CString::Format(local_44,(char *)local_44);
                  LVar5 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
                }
                else {
                  CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_4c);
                  CString::Format(this_05,(char *)local_44);
                  LVar5 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
                }
              }
            }
          }
        }
        if (*(short *)(g_stdBlock + local_50 * 0x21c + 0xbc) != 0) {
          local_90 = CEcsMonitor::WriteReg
                               (g_pEcs,(int)*(short *)(g_stdBlock + local_50 * 0x21c + 0xbc),0,1);
          Sleep(2000);
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,
                              (int)*(short *)(g_stdBlock + local_50 * 0x21c + 0xbc));
          CString::Format(local_44,(char *)local_44);
          LVar5 = FUN_00404940((undefined4 *)local_44);
          CListBox::InsertString((CListBox *)((int)param_1 + 0x160),0xffffffff,LVar5);
        }
      }
      else {
        LoadBlock(param_1,(short)local_50);
      }
    }
    local_4c = 1;
    local_90 = CEcsMonitor::WriteReg(g_pEcs,1,local_d0,1);
    CEcsBus::ClearCache((int)g_pEcs);
    CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),0x5a);
    (**(code **)(*(int *)((int)param_1 + 0x1a0) + 0x54))();
    RunStdSequenceB();
    CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),0x5f);
    Sleep(100);
    CProgressCtrl::SetPos((CProgressCtrl *)((int)param_1 + 0x120),100);
    Sleep(100);
    CWnd::ShowWindow((CWnd *)((int)param_1 + 0x120),0);
    CWnd::ShowWindow((CWnd *)((int)param_1 + 0x60),0);
    if (g_bDebug == 0) {
      CWnd::ShowWindow((CWnd *)((int)param_1 + 0xa0),0);
    }
    else {
      CWnd::ShowWindow((CWnd *)((int)param_1 + 0xa0),5);
    }
    local_8._0_1_ = 1;
    CGlobals::~CGlobals(local_dc);
  }
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_8c);
  local_8 = 0xffffffff;
  CString::~CString(local_44);
  ExceptionList = local_10;
  return 1;
}

