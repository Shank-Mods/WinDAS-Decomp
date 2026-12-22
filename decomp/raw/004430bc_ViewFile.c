// ViewFile @ 004430bc  block .text  size 2976

/* NAMES.md: CViewerDlg::ViewFile  [likely] */

undefined4 __fastcall CViewerDlg::ViewFile(void *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  CString *pCVar4;
  char *pcVar5;
  void *pvVar6;
  LPARAM LVar7;
  CString *pCVar8;
  CString *this;
  CString *this_00;
  CString *this_01;
  CString *this_02;
  CString *this_03;
  uint uVar9;
  uchar *puVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined1 local_f0;
  CString local_cc [4];
  CString local_c8 [4];
  uint local_c4;
  CString local_c0 [4];
  uint local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  CString local_b0 [4];
  CString local_ac;
  undefined3 uStack_ab;
  int local_a8;
  char local_a4 [4];
  CString local_a0 [16];
  int local_90;
  CString local_8c [4];
  int local_88;
  CString local_84;
  undefined3 uStack_83;
  int local_80;
  char local_7c [8];
  undefined1 local_74 [20];
  char local_60 [16];
  CString *local_50;
  uint local_4c;
  int local_48;
  CString local_44 [4];
  char local_40 [16];
  undefined1 local_30 [16];
  char local_20 [8];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e0a7;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_44);
  local_8 = 0;
  CString::CString(local_8c);
  local_8._0_1_ = 1;
  strcpy(local_a4,&DAT_0045f33c);
  strcpy(local_18,s__err__0045f340);
  strcpy(local_7c,&DAT_0045f348);
  uVar13 = 0;
  uVar12 = 0;
  uVar2 = FUN_00404940((undefined4 *)&g_strDataFilePath);
  local_90 = (**(code **)(*(int *)((int)param_1 + 0x120) + 0x28))(uVar2,uVar12,uVar13);
  if (local_90 != 0) {
    (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_40,0x10);
    (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_30,0x10);
    (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_60,0x10);
    CString::Format(g_strModelName,(char *)local_44);
    iVar3 = CString::GetLength((int *)local_44);
    if (0xf < iVar3) {
      pCVar4 = (CString *)CString::Left(local_44,(int)local_b0);
      local_8._0_1_ = 2;
      CString::operator=(local_44,pCVar4);
      local_8._0_1_ = 1;
      CString::~CString(local_b0);
    }
    pcVar5 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy((char *)local_a0,pcVar5);
    iVar3 = strcmp(local_40,(char *)local_a0);
    if ((iVar3 != 0) && (DAT_004606d8 == 0)) {
      CString::Format(local_a0,(char *)local_44);
      uVar11 = 0;
      uVar9 = 4;
      pcVar5 = (char *)FUN_00404940((undefined4 *)local_44);
      local_48 = AfxMessageBox(pcVar5,uVar9,uVar11);
      if (local_48 == 7) {
        local_b4 = 0;
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_8c);
        local_8 = 0xffffffff;
        CString::~CString(local_44);
        ExceptionList = local_10;
        return local_b4;
      }
      DAT_004606d8 = 1;
    }
    CString::Format(local_44,(char *)local_44);
    pcVar5 = (char *)FUN_00404940((undefined4 *)local_44);
    strcpy((char *)local_a0,pcVar5);
    iVar3 = strcmp(local_60,(char *)local_a0);
    if (iVar3 != 0) {
      CString::Format(local_44,(char *)local_44);
      uVar11 = 0;
      uVar9 = 0;
      pcVar5 = (char *)FUN_00404940((undefined4 *)local_44);
      AfxMessageBox(pcVar5,uVar9,uVar11);
      local_b8 = 0;
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_8c);
      local_8 = 0xffffffff;
      CString::~CString(local_44);
      ExceptionList = local_10;
      return local_b8;
    }
    for (local_50 = (CString *)0x0; (int)local_50 < DAT_00460558; local_50 = local_50 + 1) {
      DAT_00460554 = (uint)(byte)g_stdBlock[(int)local_50 * 0x21c + 0xb9];
      CString::operator=(local_8c,(char *)(g_stdBlock + (int)local_50 * 0x21c + 0xa4));
      puVar10 = (uchar *)0x2;
      pvVar6 = (void *)CString::Left(local_8c,(int)local_c0);
      local_8._0_1_ = 3;
      bVar1 = operator(pvVar6,puVar10);
      if (bVar1) {
LAB_004434a1:
        local_f0 = 1;
      }
      else {
        puVar10 = (uchar *)0x2;
        pvVar6 = (void *)CString::Left(local_8c,(int)local_c8);
        local_8._0_1_ = 4;
        bVar1 = operator(pvVar6,puVar10);
        local_c4 = CONCAT31(local_c4._1_3_,bVar1);
        local_8._0_1_ = 3;
        CString::~CString(local_c8);
        if ((local_c4 & 0xff) != 0) goto LAB_004434a1;
        local_f0 = 0;
      }
      local_bc = CONCAT31(local_bc._1_3_,local_f0);
      local_8._0_1_ = 1;
      CString::~CString(local_c0);
      if ((local_bc & 0xff) == 0) {
        if (local_50 == (CString *)(DAT_004606dc + -1)) {
          CString::Format(g_stdBlock,(char *)local_44);
          LVar7 = FUN_00404940((undefined4 *)local_44);
          CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
        }
        (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_74,0x10);
        g_nUserModes = (uint)(byte)g_stdBlock[(int)local_50 * 0x21c + 0xb8];
        if (g_nUserModes == 0) {
          for (local_80 = 0; local_80 < (int)DAT_00460554; local_80 = local_80 + 1) {
            _local_ac = CONCAT31(uStack_ab,g_stdBlock[(int)local_50 * 0x21c + 0xbe]);
            _local_84 = CONCAT31(uStack_83,g_stdBlock[local_80 + (int)local_50 * 0x21c + 0xbf]);
            local_4c = (uint)CONCAT11(g_stdBlock[(int)local_50 * 0x21c + 0xbe],
                                      g_stdBlock[local_80 + (int)local_50 * 0x21c + 0xbf]);
            if (g_stdBlock[local_80 + (int)local_50 * 0x21c + 0x1bf] == (CString)0xff) {
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_20,5);
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_a4,2);
              if (local_50 == (CString *)(DAT_004606dc + -1)) {
                CEcsBus::GetRegName(g_pEcs,local_4c);
                CString::Format(local_44,(char *)local_44);
                LVar7 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
              }
            }
            else if (g_stdBlock[local_80 + (int)local_50 * 0x21c + 0x1bf] == (CString)0x9d) {
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_20,5);
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_a4,2);
              local_a8 = 1;
              if (local_50 == (CString *)(DAT_004606dc + -1)) {
                CEcsBus::GetRegName(g_pEcs,local_4c);
                CString::Format((CString *)(local_80 + 1),(char *)local_44);
                LVar7 = FUN_00404940((undefined4 *)local_44);
                CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
              }
            }
            else {
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_20,5);
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_a4,2);
              if (local_50 == (CString *)(DAT_004606dc + -1)) {
                local_a8 = atoi(local_20);
                iVar3 = strcmp(local_20,s__err__0045f418);
                if (iVar3 == 0) {
                  CEcsBus::GetRegName(g_pEcs,local_4c);
                  CString::Format(this,(char *)local_44);
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
                }
                else {
                  if (g_bDebug == 0) {
                    CEcsBus::GetRegName(g_pEcs,local_4c);
                    CString::Format(local_44,(char *)local_44);
                  }
                  else {
                    CEcsBus::GetRegName(g_pEcs,local_4c);
                    CString::Format(this_00,(char *)local_44);
                  }
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
                }
              }
            }
          }
        }
        else {
          for (local_88 = 0; local_88 < (int)g_nUserModes; local_88 = local_88 + 1) {
            if (local_50 == (CString *)(DAT_004606dc + -1)) {
              CString::Format((CString *)(DAT_004606dc + -1),(char *)local_44);
              LVar7 = FUN_00404940((undefined4 *)local_44);
              CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
            }
            pCVar4 = local_44;
            pCVar8 = (CString *)operator+((char *)local_cc,(CString *)&DAT_0045f46c);
            local_8._0_1_ = 5;
            CString::operator=(local_44,pCVar8);
            local_8._0_1_ = 1;
            CString::~CString(local_cc);
            (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_74,0x10,pCVar4);
            for (local_80 = 0; local_80 < (int)DAT_00460554; local_80 = local_80 + 1) {
              _local_ac = CONCAT31(uStack_ab,g_stdBlock[(int)local_50 * 0x21c + 0xbe]);
              _local_84 = CONCAT31(uStack_83,g_stdBlock[local_80 + (int)local_50 * 0x21c + 0xbf]);
              local_4c = (uint)CONCAT11(g_stdBlock[(int)local_50 * 0x21c + 0xbe],
                                        g_stdBlock[local_80 + (int)local_50 * 0x21c + 0xbf]);
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_20,5);
              (**(code **)(*(int *)((int)param_1 + 0x120) + 0x3c))(local_a4,2);
              if (local_50 == (CString *)(DAT_004606dc + -1)) {
                iVar3 = strcmp(local_20,s__err__0045f470);
                if (iVar3 == 0) {
                  CEcsBus::GetRegName(g_pEcs,local_4c);
                  CString::Format(local_44,(char *)local_44);
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
                }
                else if (g_stdBlock[local_80 + (int)local_50 * 0x21c + 0x1bf] == (CString)0xff) {
                  if (local_50 == (CString *)(DAT_004606dc + -1)) {
                    CEcsBus::GetRegName(g_pEcs,local_4c);
                    CString::Format(this_01,(char *)local_44);
                    LVar7 = FUN_00404940((undefined4 *)local_44);
                    CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
                  }
                }
                else {
                  local_a8 = atoi(local_20);
                  if (g_bDebug == 0) {
                    CEcsBus::GetRegName(g_pEcs,local_4c);
                    CString::Format(this_03,(char *)local_44);
                  }
                  else {
                    CEcsBus::GetRegName(g_pEcs,local_4c);
                    CString::Format(this_02,(char *)local_44);
                  }
                  LVar7 = FUN_00404940((undefined4 *)local_44);
                  CListBox::InsertString((CListBox *)((int)param_1 + 0xa0),0xffffffff,LVar7);
                }
              }
            }
          }
        }
      }
      else {
        ViewBlock(param_1,(short)local_50);
      }
    }
    (**(code **)(*(int *)((int)param_1 + 0x120) + 0x54))();
  }
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_8c);
  local_8 = 0xffffffff;
  CString::~CString(local_44);
  ExceptionList = local_10;
  return 1;
}

