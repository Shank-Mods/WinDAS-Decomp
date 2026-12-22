// MpuWriteBlockType3 @ 00427843  block .text  size 1324

/* NAMES.md: MpuWriteBlockType3  [likely] */

void MpuWriteBlockType3(short param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  CString *this;
  CString *this_00;
  uint auStackY_20090 [32746];
  int local_c8;
  char local_c4 [4];
  short local_c0;
  int local_bc;
  undefined1 local_b8;
  undefined3 uStack_b7;
  undefined4 local_b4;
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
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cdf3;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a4);
  local_8 = 0;
  CGlobals::CGlobals(local_ac);
  local_8 = CONCAT31(local_8._1_3_,1);
  strcpy(local_c4,&DAT_0045b2a4);
  strcpy(local_18,s__err__0045b2a8);
  for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
    uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
    _local_b8 = CONCAT31(uStack_b7,uVar1);
    local_90[local_9c] = (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
  }
  local_c0 = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
  g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + param_1 * 0x21c);
  local_bc = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_b0,1);
  CEcsBus::ClearCache((int)g_pEcs);
  local_a0 = 1;
  do {
    if ((int)g_nUserModes < (int)local_a0) {
      local_bc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_b0,1);
      local_8 = local_8 & 0xffffff00;
      CGlobals::~CGlobals(local_ac);
      local_8 = 0xffffffff;
      CString::~CString(local_a4);
      ExceptionList = local_10;
      return;
    }
    local_bc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_a0,1);
    for (local_9c = 2; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      local_c8 = (int)*(short *)(g_mdlBlock + param_2 * 0x710 + 0x3838 + (local_a0 + -1) * 0x3c +
                                local_9c * 2);
      sscanf(local_98,&DAT_0045b2b0,&local_c8);
      local_bc = CEcsMonitor::WriteReg(g_pEcs,local_90[local_9c],local_c8,0);
      if (local_bc == 0x20000001) {
        AfxMessageBox(s_Check_RS232C_line_0045b2b4,0,0);
        local_8 = local_8 & 0xffffff00;
        CGlobals::~CGlobals(local_ac);
        local_8 = 0xffffffff;
        CString::~CString(local_a4);
        ExceptionList = local_10;
        return;
      }
      if (local_bc == 1) {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
        CString::Format(local_a4,(char *)local_a4);
        iVar2 = FUN_00404940((undefined4 *)local_a4);
        CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
      }
      else {
        CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
        CString::Format((CString *)(local_9c + 1),(char *)local_a4);
        iVar2 = FUN_00404940((undefined4 *)local_a4);
        CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
      }
    }
    local_b4 = 1;
    local_bc = CEcsMonitor::WriteReg(g_pEcs,1,local_c8,1);
    if (*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c) != 0) {
      local_bc = CEcsMonitor::WriteReg
                           (g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c),0,1);
      Sleep(2000);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_stdBlock + 0xbc + param_1 * 0x21c));
      CString::Format(this,(char *)local_a4);
      iVar2 = FUN_00404940((undefined4 *)local_a4);
      CListBox::InsertString((CListBox *)(iVar2 + 0x120),0xffffffff,iVar2);
      Sleep(1000);
      local_bc = CEcsMonitor::WriteReg(g_pEcs,local_90[1],0,1);
      Sleep(2000);
      CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[1]);
      CString::Format(this_00,(char *)local_a4);
      LVar3 = FUN_00404940((undefined4 *)local_a4);
      CListBox::InsertString((CListBox *)0x11f,0xffffffff,LVar3);
    }
    local_a0 = local_a0 + 1;
  } while( true );
}

