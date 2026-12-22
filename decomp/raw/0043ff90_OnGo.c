// OnGo @ 0043ff90  block .text  size 1208

/* NAMES.md: CUmtInitDlg::OnGo  [sure] */

void __fastcall CUmtInitDlg::OnGo(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 in_stack_ffffff28;
  undefined4 auStack_d0 [3];
  undefined4 local_ac [8];
  undefined1 local_8c;
  undefined3 uStack_8b;
  int local_88;
  undefined4 local_84 [4];
  int local_74;
  undefined1 local_6e;
  int local_64;
  WPARAM local_60;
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
  int local_34;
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
  puStack_c = &LAB_0044de5c;
  local_10 = ExceptionList;
  local_60 = 0;
  local_40 = 0;
  local_2c = 0;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_58);
  local_8._0_1_ = 1;
  CString::CString(local_4c);
  local_8._0_1_ = 2;
  CString::CString(local_3c);
  local_8._0_1_ = 3;
  CGlobals::CGlobals(local_20);
  local_8 = CONCAT31(local_8._1_3_,4);
  local_48 = CStdData::GetBlockCount(g_pStd);
  local_28 = CEcsBus::GetGroupCount((int)g_pEcs);
  CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xa0),local_60);
  CEcsBus::ClearCache((int)g_pEcs);
  RunStdSequenceA();
  local_5c = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1e),0,1);
  local_30 = 0;
  local_38 = 0;
  while( true ) {
    if (local_48 <= local_38) goto LAB_004402db;
    local_60 = local_60 + 4;
    CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xa0),local_60);
    if ((*(char *)(g_stdBlock + 0xb8 + local_38 * 0x21c) != '\0') &&
       (local_30 = local_30 + 1, (uint)*(ushort *)(g_mdlBlock + 0x8bfc) == (int)local_30)) break;
    local_38 = local_38 + 1;
  }
  local_34 = (int)*(short *)(g_mdlBlock + 0x10);
  local_14 = (uint)*(byte *)(g_stdBlock + 0xb9 + local_38 * 0x21c);
  for (local_54 = 0; local_54 < local_34; local_54 = local_54 + 1) {
    for (local_44 = 0; local_44 < (int)local_14; local_44 = local_44 + 1) {
      for (local_64 = 0; local_64 < local_28; local_64 = local_64 + 1) {
        puVar3 = CEcsBus::GetGroup((CEcsBus *)g_pEcs,local_ac,local_64);
        puVar5 = local_84;
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar5 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar5 = puVar5 + 1;
        }
        if (local_74 != 0) {
          local_6e = (undefined1)local_54;
          puVar3 = local_84;
          puVar5 = auStack_d0 + -2;
          for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
            *puVar5 = *puVar3;
            puVar3 = puVar3 + 1;
            puVar5 = puVar5 + 1;
          }
          CEcsBus::SetGroup((CEcsBus *)g_pEcs,local_64,in_stack_ffffff28);
        }
      }
      uVar1 = *(undefined1 *)(g_stdBlock + 0xbe + local_38 * 0x21c);
      _local_8c = CONCAT31(uStack_8b,uVar1);
      uVar2 = *(undefined1 *)(g_stdBlock + 0xbf + local_44 + local_38 * 0x21c);
      _local_50 = CONCAT31(uStack_4f,uVar2);
      local_24 = (uint)CONCAT11(uVar1,uVar2);
      local_88 = (int)*(short *)(g_mdlBlock + (*(ushort *)(g_mdlBlock + 0x8bfc) - 1) * 0x710 +
                                 0x3838 + local_54 * 0x3c + local_44 * 2);
      local_5c = CEcsMonitor::WriteReg(g_pEcs,local_24,local_88,0);
      if (local_5c == 0x20000001) {
        AfxMessageBox(s_Check_RS232C_line_0045ebdc,0,0);
        local_8._0_1_ = 3;
        CGlobals::~CGlobals(local_20);
        local_8._0_1_ = 2;
        CString::~CString(local_3c);
        local_8._0_1_ = 1;
        CString::~CString(local_4c);
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_58);
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        ExceptionList = local_10;
        return;
      }
    }
  }
LAB_004402db:
  if (g_ecsType == 2) {
    local_5c = CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1a),0,1);
  }
  if (*(short *)(g_stdBlock + 0xbc + local_38 * 0x21c) != 0) {
    local_5c = CEcsMonitor::WriteReg
                         (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + local_38 * 0x21c),0,1);
    Sleep(2000);
  }
  local_24 = 1;
  local_5c = CEcsMonitor::WriteReg(g_pEcs,1,local_88,1);
  local_5c = CEcsMonitor::WriteReg
                       (g_pEcs,(int)*(short *)(g_chsItems + 6),(int)*(short *)(g_mdlBlock + 0x10),1)
  ;
  local_5c = CEcsMonitor::WriteReg
                       (g_pEcs,(int)*(short *)(g_chsItems + 0xc),(int)*(short *)(g_mdlBlock + 0x10),
                        1);
  CProgressCtrl::SetPos((CProgressCtrl *)(param_1 + 0xa0),100);
  RunStdSequenceB();
  CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
  local_8._0_1_ = 3;
  CGlobals::~CGlobals(local_20);
  local_8._0_1_ = 2;
  CString::~CString(local_3c);
  local_8._0_1_ = 1;
  CString::~CString(local_4c);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_58);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

