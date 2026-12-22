// JobPolarityShow @ 004383da  block .text  size 964

/* NAMES.md: CStepDlg::JobPolarityShow  [guess] */

void __fastcall CStepDlg::JobPolarityShow(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  LPARAM LVar4;
  int iVar5;
  CString *this;
  undefined4 *puVar6;
  undefined4 in_stack_ffffff24;
  undefined4 auStack_d4 [3];
  undefined4 local_b0 [8];
  undefined1 local_90;
  undefined3 uStack_8f;
  uint local_8c;
  undefined4 local_88 [4];
  int local_78;
  undefined1 local_72;
  CString local_68 [4];
  int local_64;
  undefined4 local_60;
  int local_5c;
  CString local_58 [4];
  int local_54;
  undefined1 local_50;
  undefined3 uStack_4f;
  CString local_4c [4];
  int local_48;
  int local_44;
  undefined4 local_40;
  CString local_3c [4];
  int local_38;
  uint local_34;
  short local_30;
  undefined4 local_2c;
  int local_28;
  uint local_24;
  undefined4 local_20 [2];
  CString local_18 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d91b;
  local_10 = ExceptionList;
  local_60 = 0;
  local_40 = 0;
  local_2c = 0;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_68);
  local_8._0_1_ = 1;
  CString::CString(local_58);
  local_8._0_1_ = 2;
  CString::CString(local_4c);
  local_8._0_1_ = 3;
  CString::CString(local_3c);
  local_8._0_1_ = 4;
  CGlobals::CGlobals(local_20);
  local_8 = CONCAT31(local_8._1_3_,5);
  local_48 = CStdData::GetBlockCount(g_pStd);
  local_28 = CEcsBus::GetGroupCount((int)g_pEcs);
  CEcsBus::ClearCache((int)g_pEcs);
  RunStdSequenceA();
  local_30 = 0;
  local_38 = 0;
  while( true ) {
    if (local_48 <= local_38) goto LAB_0043873b;
    if ((*(char *)(g_stdBlock + 0xb8 + local_38 * 0x21c) != '\0') &&
       (local_30 = local_30 + 1, (uint)*(ushort *)(g_mdlBlock + 0x8bfc) == (int)local_30)) break;
    local_38 = local_38 + 1;
  }
  local_5c = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0xc),&local_34,1);
  local_14 = (uint)*(byte *)(g_stdBlock + 0xb9 + local_38 * 0x21c);
  for (local_54 = 0; local_54 < (int)local_34; local_54 = local_54 + 1) {
    for (local_64 = 0; local_64 < local_28; local_64 = local_64 + 1) {
      puVar3 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_b0,local_64);
      puVar6 = local_88;
      for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar6 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar6 = puVar6 + 1;
      }
      if (local_78 != 0) {
        local_72 = (undefined1)local_54;
        puVar3 = local_88;
        puVar6 = auStack_d4 + -2;
        for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
          *puVar6 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar6 = puVar6 + 1;
        }
        CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_64,in_stack_ffffff24);
      }
    }
    for (local_44 = 0; local_44 < (int)local_14; local_44 = local_44 + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_38 * 0x21c);
      _local_90 = CONCAT31(uStack_8f,uVar1);
      uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_44 + local_38 * 0x21c);
      _local_50 = CONCAT31(uStack_4f,uVar2);
      local_24 = (uint)CONCAT11(uVar1,uVar2);
      CEcsBus::ClearCache((int)g_pEcs);
      local_5c = CEcsMonitor::ReadReg(g_pEcs,local_24,&local_8c,0);
      if (local_5c == 0x20000001) {
        AfxMessageBox(s_Check_RS232C_line_0045cea4,0,0);
        local_8._0_1_ = 4;
        CGlobals::~CGlobals(local_20);
        local_8._0_1_ = 3;
        CString::~CString(local_3c);
        local_8._0_1_ = 2;
        CString::~CString(local_4c);
        local_8._0_1_ = 1;
        CString::~CString(local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_68);
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        ExceptionList = local_10;
        return;
      }
      if (local_5c == 1) {
        if ((local_54 == 0) && (local_44 == 1)) {
          CString::Format(local_18,(char *)local_18);
          LVar4 = FUN_00404940((undefined4 *)local_18);
          CListBox::InsertString((CListBox *)(param_1 + 0x83ec),0xffffffff,LVar4);
        }
      }
      else {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_24);
        CString::Format(this,(char *)local_18);
      }
    }
  }
LAB_0043873b:
  RunStdSequenceB();
  local_8._0_1_ = 4;
  CGlobals::~CGlobals(local_20);
  local_8._0_1_ = 3;
  CString::~CString(local_3c);
  local_8._0_1_ = 2;
  CString::~CString(local_4c);
  local_8._0_1_ = 1;
  CString::~CString(local_58);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_68);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

