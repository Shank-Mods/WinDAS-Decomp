// SaveBlockType2 @ 0043bd2f  block .text  size 1118

/* NAMES.md: CSaveDataDlg::SaveBlockType2  [likely] */

void CSaveDataDlg::SaveBlockType2(short param_1)

{
  undefined1 uVar1;
  char *_Source;
  LPARAM LVar2;
  uint auStackY_20090 [32744];
  int iVar3;
  short local_d4 [2];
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
  puStack_c = &LAB_0044dc1f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a0);
  local_8 = 0;
  CGlobals::CGlobals(local_a8);
  local_8._0_1_ = 1;
  strcpy(local_d0,&DAT_0045e0a0);
  strcpy(local_18,s__err__0045e0a4);
  if (DAT_00460554 < 1) {
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_a8);
    local_8 = 0xffffffff;
    CString::~CString(local_a0);
  }
  else {
    CString::Format((CString *)(g_stdBlock + 0xa4 + param_1 * 0x21c),(char *)local_a0);
    _Source = (char *)FUN_00404940((undefined4 *)local_a0);
    strcpy(local_c0,_Source);
    iVar3 = 0x10;
    (**(code **)(iRam000001b0 + 0x40))(local_c0);
    for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
      _local_c4 = CONCAT31(uStack_c3,uVar1);
      local_90[local_9c] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_cc = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    CEcsBus::ClearCache((int)g_pEcs);
    local_c8 = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_ac,1);
    CEcsBus::ClearCache((int)g_pEcs);
    local_c8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_cc,1);
    Sleep(3000);
    MonitorPowerOn();
    Sleep(2000);
    MonitorPowerOff();
    Sleep(2000);
    for (local_9c = 1; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      CEcsBus::ClearCache((int)g_pEcs);
      local_c8 = CEcsMonitor::ReadReg(g_pEcs,local_90[local_9c],(uint *)local_d4,1);
      if (local_c8 == 0x20000001) {
        AfxMessageBox(s_Check_RS232C_line_0045e0b4,0,0);
        local_8 = (uint)local_8._1_3_ << 8;
        CGlobals::~CGlobals(local_a8);
        local_8 = 0xffffffff;
        CString::~CString(local_a0);
        ExceptionList = local_10;
        return;
      }
      if (local_c8 == 1) {
        sprintf(local_98,&DAT_0045e0c8,(int)local_d4[0]);
        (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_98,5);
        (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_d0,2);
      }
      else {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
        CString::Format(local_a0,(char *)local_a0);
        (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_18,5);
        (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_d0,2);
        LVar2 = FUN_00404940((undefined4 *)local_a0);
        CListBox::InsertString((CListBox *)(iVar3 + 0x160),0xffffffff,LVar2);
      }
    }
    local_c8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_ac,1);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_a8);
    local_8 = 0xffffffff;
    CString::~CString(local_a0);
  }
  ExceptionList = local_10;
  return;
}

