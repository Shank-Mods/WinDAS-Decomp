// SaveBlockType1 @ 0043c18d  block .text  size 951

/* NAMES.md: CSaveDataDlg::SaveBlockType1  [likely] */

void CSaveDataDlg::SaveBlockType1(short param_1)

{
  undefined1 uVar1;
  char *_Source;
  LPARAM LVar2;
  uint auStackY_20040 [32744];
  int iVar3;
  short local_84 [2];
  char local_80 [4];
  int local_7c;
  undefined1 local_78;
  undefined3 uStack_77;
  short local_74;
  char local_70 [20];
  short local_5c;
  CString local_58 [4];
  short local_54;
  short local_50;
  char local_4c [8];
  short local_44;
  uint local_40 [10];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dc32;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_58);
  local_8 = 0;
  strcpy(local_80,&DAT_0045e0e4);
  strcpy(local_18,s__err__0045e0e8);
  if (DAT_00460554 < 1) {
    local_8 = 0xffffffff;
    CString::~CString(local_58);
  }
  else {
    CString::Format((CString *)(g_stdBlock + 0xa4 + param_1 * 0x21c),(char *)local_58);
    _Source = (char *)FUN_00404940((undefined4 *)local_58);
    strcpy(local_70,_Source);
    iVar3 = 0x10;
    (**(code **)(iRam000001b0 + 0x40))(local_70);
    for (local_50 = 0; local_50 < DAT_00460554; local_50 = local_50 + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_50);
      _local_78 = CONCAT31(uStack_77,uVar1);
      local_40[local_50] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_44 = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    local_74 = (short)*(char *)(g_stdBlock + 0x1c0 + param_1 * 0x21c);
    for (local_50 = 0; local_50 <= local_44; local_50 = local_50 + 1) {
      CEcsBus::ClearCache((int)g_pEcs);
      local_7c = CEcsMonitor::WriteReg(g_pEcs,local_40[0],(int)local_50,1);
      Sleep(3000);
      for (local_54 = 0; local_54 <= local_74; local_54 = local_54 + 1) {
        CEcsBus::ClearCache((int)g_pEcs);
        local_7c = CEcsMonitor::WriteReg(g_pEcs,local_40[1],(int)local_54,1);
        for (local_5c = 2; local_5c < DAT_00460554; local_5c = local_5c + 1) {
          CEcsBus::ClearCache((int)g_pEcs);
          local_7c = CEcsMonitor::ReadReg(g_pEcs,local_40[local_5c],(uint *)local_84,0);
          if (local_7c == 0x20000001) {
            AfxMessageBox(s_Check_RS232C_line_0045e0f8,0,0);
            local_8 = 0xffffffff;
            CString::~CString(local_58);
            ExceptionList = local_10;
            return;
          }
          if (local_7c == 1) {
            sprintf(local_4c,&DAT_0045e10c,(int)local_84[0]);
            (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_4c,5);
            (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_80,2);
          }
          else {
            CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_40[local_5c]);
            CString::Format(local_58,(char *)local_58);
            (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_18,5);
            (**(code **)(*(int *)(iVar3 + 0x1a0) + 0x40))(local_80,2);
            LVar2 = FUN_00404940((undefined4 *)local_58);
            CListBox::InsertString((CListBox *)(iVar3 + 0x160),0xffffffff,LVar2);
          }
        }
      }
    }
    local_8 = 0xffffffff;
    CString::~CString(local_58);
  }
  ExceptionList = local_10;
  return;
}

