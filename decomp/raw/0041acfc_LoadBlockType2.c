// LoadBlockType2 @ 0041acfc  block .text  size 1320

/* NAMES.md: CLoadDataDlg::LoadBlockType2  [likely] */

void __thiscall CLoadDataDlg::LoadBlockType2(CLoadDataDlg *this,short param_1)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  char *pcVar4;
  CString *this_00;
  uint auStackY_20090 [32740];
  uint uVar5;
  uint uVar6;
  int local_d4;
  char local_d0 [4];
  short local_cc;
  int local_c8;
  undefined1 local_c4;
  undefined3 uStack_c3;
  char local_c0 [20];
  uint local_ac;
  undefined4 local_a8 [2];
  CString local_a0 [4];
  short local_9c;
  char local_98 [8];
  uint local_90 [30];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c23f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a0);
  local_8 = 0;
  CGlobals::CGlobals(local_a8);
  local_8._0_1_ = 1;
  strcpy(local_d0,&DAT_0045a224);
  strcpy(local_18,s__err__0045a228);
  (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_c0,0x10);
  iVar2 = strncmp(local_c0,&DAT_0045a230,1);
  if (iVar2 == 0) {
    for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
      _local_c4 = CONCAT31(uStack_c3,uVar1);
      local_90[local_9c] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_cc = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    local_c8 = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_ac,1);
    local_c8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_cc,1);
    Sleep(3000);
    MonitorPowerOn();
    Sleep(2000);
    MonitorPowerOff();
    Sleep(2000);
    for (local_9c = 1; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_98,5);
      (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_d0,2);
      sscanf(local_98,&DAT_0045a24c,&local_d4);
      CEcsBus::ClearCache((int)g_pEcs);
      local_c8 = CEcsMonitor::WriteReg(g_pEcs,local_90[local_9c],local_d4,1);
      if (local_c8 == 0x20000001) {
        AfxMessageBox(s_Check_RS232C_line_0045a250,0,0);
        local_8 = (uint)local_8._1_3_ << 8;
        CGlobals::~CGlobals(local_a8);
        local_8 = 0xffffffff;
        CString::~CString(local_a0);
        ExceptionList = local_10;
        return;
      }
      if (local_c8 == 1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
        CString::Format((CString *)(local_9c + 1),(char *)local_a0);
        LVar3 = FUN_00404940((undefined4 *)local_a0);
        CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
      }
      else {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
        CString::Format(this_00,(char *)local_a0);
        LVar3 = FUN_00404940((undefined4 *)local_a0);
        CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
      }
    }
    if (*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c) != 0) {
      local_c8 = CEcsMonitor::WriteReg
                           (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c),0,1);
      Sleep(2000);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c));
      CString::Format(local_a0,(char *)local_a0);
      LVar3 = FUN_00404940((undefined4 *)local_a0);
      CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
    }
    local_c8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_ac,1);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_a8);
    local_8 = 0xffffffff;
    CString::~CString(local_a0);
  }
  else {
    CString::operator=(local_a0,s_Label_data_different_0045a234);
    LVar3 = FUN_00404940((undefined4 *)local_a0);
    CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_a0);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_a8);
    local_8 = 0xffffffff;
    CString::~CString(local_a0);
  }
  ExceptionList = local_10;
  return;
}

