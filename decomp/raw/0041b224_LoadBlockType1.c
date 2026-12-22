// LoadBlockType1 @ 0041b224  block .text  size 988

/* NAMES.md: CLoadDataDlg::LoadBlockType1  [likely] */

void __thiscall CLoadDataDlg::LoadBlockType1(CLoadDataDlg *this,short param_1)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  char *pcVar4;
  CString *this_00;
  uint auStackY_20040 [32740];
  uint uVar5;
  uint uVar6;
  int local_84;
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
  puStack_c = &LAB_0044c252;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_58);
  local_8 = 0;
  strcpy(local_80,&DAT_0045a2a4);
  strcpy(local_18,s__err__0045a2a8);
  (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_70,0x10);
  iVar2 = strncmp(local_70,&DAT_0045a2b0,1);
  if (iVar2 == 0) {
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
          (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_4c,5);
          (**(code **)(*(int *)(this + 0x1a0) + 0x3c))(local_80,2);
          sscanf(local_4c,&DAT_0045a2cc,&local_84);
          CEcsBus::ClearCache((int)g_pEcs);
          local_7c = CEcsMonitor::WriteReg(g_pEcs,local_40[local_5c],local_84,1);
          if (local_7c == 0x20000001) {
            AfxMessageBox(s_Check_RS232C_line_0045a2d0,0,0);
            local_8 = 0xffffffff;
            CString::~CString(local_58);
            ExceptionList = local_10;
            return;
          }
          if (local_7c == 1) {
            CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_40[local_5c]);
            CString::Format((CString *)(local_5c + 1),(char *)local_58);
            LVar3 = FUN_00404940((undefined4 *)local_58);
            CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
          }
          else {
            CEcsBus::GetRegName((CEcsBus *)g_pEcs,local_40[local_5c]);
            CString::Format(this_00,(char *)local_58);
            LVar3 = FUN_00404940((undefined4 *)local_58);
            CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
          }
        }
      }
    }
    local_8 = 0xffffffff;
    CString::~CString(local_58);
  }
  else {
    CString::operator=(local_58,s_Label_data_different_0045a2b4);
    LVar3 = FUN_00404940((undefined4 *)local_58);
    CListBox::InsertString((CListBox *)(this + 0x160),0xffffffff,LVar3);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_58);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_8 = 0xffffffff;
    CString::~CString(local_58);
  }
  ExceptionList = local_10;
  return;
}

