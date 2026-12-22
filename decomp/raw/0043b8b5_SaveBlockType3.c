// SaveBlockType3 @ 0043b8b5  block .text  size 1146

/* NAMES.md: CSaveDataDlg::SaveBlockType3  [likely] */

void CSaveDataDlg::SaveBlockType3(short param_1)

{
  undefined1 uVar1;
  char *_Source;
  LPARAM LVar2;
  uint auStackY_20090 [32743];
  int iVar3;
  short local_d8 [2];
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
  puStack_c = &LAB_0044dbfd;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_a4);
  local_8 = 0;
  CGlobals::CGlobals(local_ac);
  local_8._0_1_ = 1;
  strcpy(local_d4,&DAT_0045e05c);
  strcpy(local_18,s__err__0045e060);
  if (DAT_00460554 < 1) {
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_ac);
    local_8 = 0xffffffff;
    CString::~CString(local_a4);
  }
  else {
    CString::Format((CString *)(g_stdBlock + 0xa4 + param_1 * 0x21c),(char *)local_a4);
    _Source = (char *)FUN_00404940((undefined4 *)local_a4);
    strcpy(local_c4,_Source);
    iVar3 = 0x10;
    (**(code **)(iRam000001b0 + 0x40))(local_c4);
    for (local_9c = 0; local_9c < DAT_00460554; local_9c = local_9c + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_9c);
      _local_c8 = CONCAT31(uStack_c7,uVar1);
      local_90[local_9c] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_d0 = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    CEcsBus::ClearCache((int)g_pEcs);
    local_cc = CEcsMonitor::ReadReg(g_pEcs,local_90[0],&local_b0,1);
    g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + param_1 * 0x21c);
    for (local_a0 = 1; (int)local_a0 <= (int)g_nUserModes; local_a0 = local_a0 + 1) {
      local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],(int)local_a0,1);
      Sleep(2000);
      for (local_9c = 2; local_9c < DAT_00460554; local_9c = local_9c + 1) {
        CEcsBus::ClearCache((int)g_pEcs);
        local_cc = CEcsMonitor::ReadReg(g_pEcs,local_90[local_9c],(uint *)local_d8,1);
        if (local_cc == 0x20000001) {
          AfxMessageBox(s_Check_RS232C_line_0045e070,0,0);
          local_8 = (uint)local_8._1_3_ << 8;
          CGlobals::~CGlobals(local_ac);
          local_8 = 0xffffffff;
          CString::~CString(local_a4);
          ExceptionList = local_10;
          return;
        }
        if (local_cc == 1) {
          sprintf(local_98,&DAT_0045e084,(int)local_d8[0]);
          (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_98,5);
          (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_d4,2);
        }
        else {
          CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_90[local_9c]);
          CString::Format(local_a4,(char *)local_a4);
          (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_18,5);
          (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_d4,2);
          LVar2 = FUN_00404940((undefined4 *)local_a4);
          CListBox::InsertString((CListBox *)(iVar3 + 0x160),0xffffffff,LVar2);
        }
      }
    }
    local_cc = CEcsMonitor::WriteReg(g_pEcs,local_90[0],local_b0,1);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_ac);
    local_8 = 0xffffffff;
    CString::~CString(local_a4);
  }
  ExceptionList = local_10;
  return;
}

