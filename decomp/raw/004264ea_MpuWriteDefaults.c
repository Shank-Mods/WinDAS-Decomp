// MpuWriteDefaults @ 004264ea  block .text  size 3063

/* NAMES.md: MpuWriteDefaults  [guess] */

undefined4 __fastcall MpuWriteDefaults(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  bool bVar3;
  LPARAM LVar4;
  void *pvVar5;
  CString *pCVar6;
  char *_Source;
  undefined4 *puVar7;
  CString *this;
  CString *this_00;
  int iVar8;
  CString *this_01;
  CString *this_02;
  undefined4 *puVar9;
  undefined4 in_stack_fffffed4;
  uchar *puVar10;
  undefined1 local_e8;
  undefined4 local_c8 [8];
  CString local_a8 [4];
  undefined4 local_a4;
  CString local_a0 [4];
  CString local_9c [4];
  CString local_98 [4];
  uint local_94;
  CString local_90 [4];
  uint local_8c;
  undefined4 local_88 [2];
  undefined1 local_80;
  undefined3 uStack_7f;
  uint local_7c;
  undefined4 local_78 [4];
  int local_68;
  undefined1 local_62;
  int local_58;
  WPARAM local_54;
  int local_50;
  CString local_4c [4];
  int local_48;
  undefined1 local_44;
  undefined3 uStack_43;
  CString local_40 [4];
  short local_3c;
  int local_38;
  int local_34;
  CString local_30 [4];
  int local_2c;
  int local_28;
  char local_24 [4];
  uint local_20;
  undefined2 local_1c;
  CString local_18 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cd5c;
  local_10 = ExceptionList;
  local_54 = 0;
  local_34 = 0;
  local_28 = 0;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_4c);
  local_8._0_1_ = 1;
  CString::CString(local_40);
  local_8._0_1_ = 2;
  CString::CString(local_30);
  local_8._0_1_ = 3;
  CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_54);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0xe0),5);
  CEcsBus::ClearCache((int)g_pEcs);
  CGlobals::CGlobals(local_88);
  local_8._0_1_ = 4;
  RunStdSequenceA();
  local_50 = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1e),0,1);
  local_2c = 0;
  do {
    if (DAT_00460558 <= local_2c) {
      local_20 = 1;
      local_50 = CEcsMonitor::WriteReg(g_pEcs,1,local_7c,1);
      CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),0x5a);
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
      local_8._0_1_ = 3;
      CGlobals::~CGlobals(local_88);
      local_8._0_1_ = 2;
      CString::~CString(local_30);
      local_8._0_1_ = 1;
      CString::~CString(local_40);
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_4c);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      ExceptionList = local_10;
      return 1;
    }
    local_54 = local_54 + 4;
    CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_54);
    DAT_00460554 = (uint)*(byte *)(g_stdBlock + 0xb9 + local_2c * 0x21c);
    CString::Format((CString *)(g_stdBlock + 0xa4 + local_2c * 0x21c),(char *)local_18);
    LVar4 = FUN_00404940((undefined4 *)local_18);
    CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
    CString::operator=(local_4c,(char *)(g_stdBlock + 0xa4 + local_2c * 0x21c));
    puVar10 = (uchar *)0x2;
    pvVar5 = (void *)CString::Left(local_4c,(int)local_90);
    local_8._0_1_ = 5;
    bVar3 = operator(pvVar5,puVar10);
    if (bVar3) {
LAB_00426749:
      local_e8 = 1;
    }
    else {
      puVar10 = (uchar *)0x2;
      pvVar5 = (void *)CString::Left(local_4c,(int)local_98);
      local_8._0_1_ = 6;
      bVar3 = operator(pvVar5,puVar10);
      local_94 = CONCAT31(local_94._1_3_,bVar3);
      local_8._0_1_ = 5;
      CString::~CString(local_98);
      if ((local_94 & 0xff) != 0) goto LAB_00426749;
      local_e8 = 0;
    }
    local_8c = CONCAT31(local_8c._1_3_,local_e8);
    local_8._0_1_ = 4;
    CString::~CString(local_90);
    if ((local_8c & 0xff) == 0) {
      g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + local_2c * 0x21c);
      CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_stdBlock + 0xba + local_2c * 0x21c),&local_7c,1)
      ;
      local_14 = local_7c;
      if (local_7c == 0) {
        local_14 = 0xff;
      }
      if ((int)g_nUserModes < 1) {
        for (local_38 = 0; local_38 < (int)DAT_00460554; local_38 = local_38 + 1) {
          uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_2c * 0x21c);
          _local_80 = CONCAT31(uStack_7f,uVar1);
          uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_38 + local_2c * 0x21c);
          _local_44 = CONCAT31(uStack_43,uVar2);
          local_20 = (uint)CONCAT11(uVar1,uVar2);
          if (*(char *)(g_stdBlock + 0x1bf + local_38 + local_2c * 0x21c) == -1) {
            local_7c = 0;
            CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
            CString::Format(local_18,(char *)local_18);
            LVar4 = FUN_00404940((undefined4 *)local_18);
            CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
          }
          else if (*(char *)(g_stdBlock + 0x1bf + local_38 + local_2c * 0x21c) == -99) {
            local_7c = 1;
            CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
            CString::Format(this,(char *)local_18);
            LVar4 = FUN_00404940((undefined4 *)local_18);
            CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
          }
          else {
            local_7c = (uint)*(short *)(g_mdlBlock + 0x1034 + local_34 * 0x200 + local_38 * 2);
            local_50 = CEcsMonitor::WriteReg(g_pEcs,local_20,local_7c,0);
            if (local_50 == 0x20000001) {
              AfxMessageBox(s_Check_RS232C_line_0045b18c,0,0);
              local_a4 = 0;
              local_8._0_1_ = 3;
              CGlobals::~CGlobals(local_88);
              local_8._0_1_ = 2;
              CString::~CString(local_30);
              local_8._0_1_ = 1;
              CString::~CString(local_40);
              local_8 = (uint)local_8._1_3_ << 8;
              CString::~CString(local_4c);
              local_8 = 0xffffffff;
              CString::~CString(local_18);
              ExceptionList = local_10;
              return local_a4;
            }
            if (local_50 == 1) {
              local_1c = (undefined2)local_7c;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
              CString::Format(local_18,(char *)local_18);
              LVar4 = FUN_00404940((undefined4 *)local_18);
              CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
            }
            else {
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
              CString::Format(local_18,(char *)local_18);
              LVar4 = FUN_00404940((undefined4 *)local_18);
              CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
            }
          }
        }
        local_34 = local_34 + 1;
      }
      else {
        for (local_48 = 0; (local_48 < (int)g_nUserModes && (local_48 < (int)local_14));
            local_48 = local_48 + 1) {
          local_54 = local_54 + 1;
          CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xe0),local_54);
          CString::Format(this_00,(char *)local_18);
          LVar4 = FUN_00404940((undefined4 *)local_18);
          CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
          pCVar6 = (CString *)operator+((char *)local_a8,(CString *)&DAT_0045b1dc);
          local_8._0_1_ = 9;
          CString::operator=(local_18,pCVar6);
          local_8._0_1_ = 4;
          CString::~CString(local_a8);
          for (local_58 = 0; local_58 < g_groupCount; local_58 = local_58 + 1) {
            puVar7 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_c8,local_58);
            puVar9 = local_78;
            for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
              *puVar9 = *puVar7;
              puVar7 = puVar7 + 1;
              puVar9 = puVar9 + 1;
            }
            if (local_68 != 0) {
              local_62 = (undefined1)local_48;
              puVar7 = local_78;
              puVar9 = local_c8 + -0x19;
              for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
                *puVar9 = *puVar7;
                puVar7 = puVar7 + 1;
                puVar9 = puVar9 + 1;
              }
              CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_58,in_stack_fffffed4);
            }
          }
          for (local_38 = 0; local_38 < (int)DAT_00460554; local_38 = local_38 + 1) {
            uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_2c * 0x21c);
            _local_80 = CONCAT31(uStack_7f,uVar1);
            uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_38 + local_2c * 0x21c);
            _local_44 = CONCAT31(uStack_43,uVar2);
            local_20 = (uint)CONCAT11(uVar1,uVar2);
            if (*(char *)(g_stdBlock + 0x1bf + local_38 + local_2c * 0x21c) == -1) {
              local_7c = 0;
              CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
              CString::Format(local_18,(char *)local_18);
              LVar4 = FUN_00404940((undefined4 *)local_18);
              CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
            }
            else {
              local_7c = (uint)*(short *)(g_mdlBlock + local_28 * 0x710 + 0x3838 + local_48 * 0x3c +
                                         local_38 * 2);
              local_50 = CEcsMonitor::WriteReg(g_pEcs,local_20,local_7c,0);
              if (local_50 == 0x20000001) {
                AfxMessageBox(s_Check_RS232C_line_0045b1f0,0,0);
                local_8._0_1_ = 3;
                CGlobals::~CGlobals(local_88);
                local_8._0_1_ = 2;
                CString::~CString(local_30);
                local_8._0_1_ = 1;
                CString::~CString(local_40);
                local_8 = (uint)local_8._1_3_ << 8;
                CString::~CString(local_4c);
                local_8 = 0xffffffff;
                CString::~CString(local_18);
                ExceptionList = local_10;
                return 0;
              }
              if (local_50 == 1) {
                local_1c = (undefined2)local_7c;
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
                CString::Format(this_01,(char *)local_18);
                LVar4 = FUN_00404940((undefined4 *)local_18);
                CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
              }
              else {
                CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_20);
                CString::Format(this_02,(char *)local_18);
                LVar4 = FUN_00404940((undefined4 *)local_18);
                CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
              }
            }
          }
        }
        local_28 = local_28 + 1;
      }
      if (*(short *)(g_stdBlock + 0xbc + local_2c * 0x21c) != 0) {
        local_50 = CEcsMonitor::WriteReg
                             (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + local_2c * 0x21c),0,1);
        Sleep(2000);
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + local_2c * 0x21c))
        ;
        CString::Format(local_18,(char *)local_18);
        LVar4 = FUN_00404940((undefined4 *)local_18);
        CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,LVar4);
      }
    }
    else {
      MpuWriteBlock((short)local_2c,local_34,local_28);
      pCVar6 = (CString *)CString::Left(local_4c,(int)local_9c);
      local_8._0_1_ = 7;
      CString::operator=(local_40,pCVar6);
      local_8._0_1_ = 4;
      CString::~CString(local_9c);
      pCVar6 = (CString *)CString::Right(local_40,(int)local_a0);
      local_8._0_1_ = 8;
      CString::operator=(local_30,pCVar6);
      local_8._0_1_ = 4;
      CString::~CString(local_a0);
      _Source = (char *)FUN_00404940((undefined4 *)local_30);
      strcpy(local_24,_Source);
      sscanf(local_24,&DAT_0045b168);
      if (local_3c == 2) {
        local_34 = local_34 + 1;
      }
      else if ((2 < local_3c) && (local_3c < 5)) {
        local_28 = local_28 + 1;
      }
    }
    local_2c = local_2c + 1;
  } while( true );
}

