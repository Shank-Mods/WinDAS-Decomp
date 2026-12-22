// LoadBlockType3 @ 0041a735  block .text  size 1479

/* NAMES.md: CLoadDataDlg::LoadBlockType3  [likely] */

void __thiscall CLoadDataDlg::LoadBlockType3(CLoadDataDlg *this,short param_1)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  char *pcVar4;
  CString *this_00;
  uint auStackY_20090 [32739];
  uint uVar5;
  uint uVar6;
  int local_d8;
  char local_d4 [4];
  short local_d0;
  int local_cc;
  undefined1 local_c8;
  undefined3 uStack_c7;
  char local_c4 [20];
  uint local_b0;
  undefined4 local_ac [2];
  CString local_a4 [4];
  short local_a0;
  short local_9c;
  char local_98 [8];
  uint local_90 [30];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c21d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a4);
  local_8 = 0;
  CGlobals::CGlobals(local_ac);
  local_8._0_1_ = 1;
  strcpy(local_d4,&DAT_0045a194);
  strcpy(local_18,s__err__0045a198);
  (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_c4,0x10);
  iVar2 = strncmp(local_c4,&DAT_0045a1a0,1);
  if (iVar2 == 0) {
    for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
      _local_c8 = CONCAT31(uStack_c7,uVar1);
      local_90[local_9c] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_d0 = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    CEcsBus::ClearCache((int)g_pEcs);
    g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + param_1 * 0x21c);
    local_cc = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_b0,1);
    for (local_a0 = 1; (int)local_a0 <= (int)g_nUserModes; local_a0 = local_a0 + 1) {
      local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_a0,1);
      Sleep(1000);
      for (local_9c = 2; local_9c < DAT_00460554; local_9c = local_9c + 1) {
        (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_98,5);
        (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_d4,2);
        sscanf(local_98,&DAT_0045a1bc,&local_d8);
        CEcsBus::ClearCache((int)g_pEcs);
        local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[local_9c],local_d8,1);
        if (local_cc == 0x20000001) {
          AfxMessageBox(s_Check_RS232C_line_0045a1c0,0,0);
          local_8 = (uint)local_8._1_3_ << 8;
          CGlobals::~CGlobals(local_ac);
          local_8 = 0xffffffff;
          CString::~CString(local_a4);
          ExceptionList = local_10;
          return;
        }
        if (local_cc == 1) {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
          CString::Format((CString *)(local_9c + 1),(char *)local_a4);
          LVar3 = FUN_00404940((undefined4 *)local_a4);
          CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
          CString::Format(this_00,(char *)local_a4);
          LVar3 = FUN_00404940((undefined4 *)local_a4);
          CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
        }
      }
      if (*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c) != 0) {
        local_cc = CEcsMonitor::WriteReg
                             (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c),0,1);
        Sleep(1000);
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c));
        CString::Format(local_a4,(char *)local_a4);
        LVar3 = FUN_00404940((undefined4 *)local_a4);
        CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
      }
      local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[1],0,1);
      Sleep(1000);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[1]);
      CString::Format(local_a4,(char *)local_a4);
      LVar3 = FUN_00404940((undefined4 *)local_a4);
      CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
    }
    local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_b0,1);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_ac);
    local_8 = 0xffffffff;
    CString::~CString(local_a4);
  }
  else {
    CString::operator=(local_a4,s_Label_data_different_0045a1a4);
    LVar3 = FUN_00404940((undefined4 *)local_a4);
    CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_a4);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_ac);
    local_8 = 0xffffffff;
    CString::~CString(local_a4);
  }
  ExceptionList = local_10;
  return;
}

