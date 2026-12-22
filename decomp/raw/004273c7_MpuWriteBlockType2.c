// MpuWriteBlockType2 @ 004273c7  block .text  size 1148

/* NAMES.md: MpuWriteBlockType2  [likely] */

void MpuWriteBlockType2(short param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  CString *this;
  uint auStackY_20090 [32747];
  int local_c4;
  char local_c0 [4];
  short local_bc;
  int local_b8;
  undefined1 local_b4;
  undefined3 uStack_b3;
  undefined4 local_b0;
  uint local_ac;
  undefined4 local_a8 [2];
  CString local_a0 [4];
  short local_9c;
  char local_98 [8];
  uint local_90 [30];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cdd1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a0);
  local_8 = 0;
  CGlobals::CGlobals(local_a8);
  local_8 = CONCAT31(local_8._1_3_,1);
  strcpy(local_c0,&DAT_0045b240);
  strcpy(local_18,s__err__0045b244);
  for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
    uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
    _local_b4 = CONCAT31(uStack_b3,uVar1);
    local_90[local_9c] = (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
  }
  local_bc = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
  local_b8 = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_ac,1);
  local_b8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_bc,1);
  MonitorPowerOn();
  Sleep(2000);
  MonitorPowerOff();
  Sleep(2000);
  CEcsBus::ClearCache((int)g_pEcs);
  local_9c = 1;
  while( true ) {
    if (DAT_00460554 <= local_9c) {
      local_b0 = 1;
      local_b8 = CEcsMonitor::WriteReg(g_pEcs,1,local_c4,1);
      if (*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c) != 0) {
        local_b8 = CEcsMonitor::WriteReg
                             (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c),0,1);
        Sleep(2000);
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c));
        CString::Format(local_a0,(char *)local_a0);
        iVar2 = FUN_00404940((undefined4 *)local_a0);
        CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
      }
      local_b8 = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_ac,1);
      local_8 = local_8 & 0xffffff00;
      CGlobals::~CGlobals(local_a8);
      local_8 = 0xffffffff;
      CString::~CString(local_a0);
      ExceptionList = local_10;
      return;
    }
    local_c4 = (int)*(short *)(g_mdlBlock + 0x1034 + param_2 * 0x200 + local_9c * 2);
    sscanf(local_98,&DAT_0045b24c,&local_c4);
    local_b8 = CEcsMonitor::WriteReg(g_pEcs,local_90[local_9c],local_c4,0);
    if (local_b8 == 0x20000001) break;
    if (local_b8 == 1) {
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
      CString::Format(this,(char *)local_a0);
      iVar2 = FUN_00404940((undefined4 *)local_a0);
      CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
    }
    else {
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
      CString::Format(local_a0,(char *)local_a0);
      iVar2 = FUN_00404940((undefined4 *)local_a0);
      CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
    }
    local_9c = local_9c + 1;
  }
  AfxMessageBox(s_Check_RS232C_line_0045b250,0,0);
  local_8 = local_8 & 0xffffff00;
  CGlobals::~CGlobals(local_a8);
  local_8 = 0xffffffff;
  CString::~CString(local_a0);
  ExceptionList = local_10;
  return;
}

