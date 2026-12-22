// ViewBlockType1 @ 00442b92  block .text  size 882

/* NAMES.md: CViewerDlg::ViewBlockType1  [likely] */

void __thiscall CViewerDlg::ViewBlockType1(CViewerDlg *this,short param_1)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  char *pcVar4;
  uint auStackY_20040 [32741];
  uint uVar5;
  uint uVar6;
  undefined1 local_84 [4];
  char local_80 [4];
  undefined1 local_7c;
  undefined3 uStack_7b;
  short local_78;
  char local_74 [20];
  short local_60;
  CString local_5c [4];
  short local_58;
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
  puStack_c = &LAB_0044e018;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_5c);
  local_8 = 0;
  strcpy(local_80,&DAT_0045f2d4);
  strcpy(local_18,s__err__0045f2d8);
  (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_74,0x10);
  iVar2 = strncmp(local_74,&DAT_0045f2e0,1);
  if (iVar2 == 0) {
    for (local_50 = 0; local_50 < DAT_00460554; local_50 = local_50 + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_50);
      _local_7c = CONCAT31(uStack_7b,uVar1);
      local_40[local_50] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    local_44 = (short)*(char *)(g_stdBlock + 0x1bf + param_1 * 0x21c);
    local_78 = (short)*(char *)(g_stdBlock + 0x1c0 + param_1 * 0x21c);
    local_54 = 0;
    for (local_50 = 0; local_50 <= local_44; local_50 = local_50 + 1) {
      CEcsBus::GetRegName(g_pEcs,local_40[0]);
      CString::Format(local_5c,(char *)local_5c);
      LVar3 = FUN_00404940((undefined4 *)local_5c);
      CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
      for (local_58 = 0; local_58 <= local_78; local_58 = local_58 + 1) {
        CEcsBus::GetRegName(g_pEcs,local_40[1]);
        CString::Format(local_5c,(char *)local_5c);
        LVar3 = FUN_00404940((undefined4 *)local_5c);
        CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
        for (local_60 = 2; local_60 < DAT_00460554; local_60 = local_60 + 1) {
          CEcsBus::ClearCache((int)g_pEcs);
          (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_4c,5);
          (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_80,2);
          local_54 = local_54 + 1;
          sscanf(local_4c,&DAT_0045f314,local_84);
          CEcsBus::GetRegName(g_pEcs,local_40[local_60]);
          CString::Format((CString *)(int)local_54,(char *)local_5c);
          LVar3 = FUN_00404940((undefined4 *)local_5c);
          CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
        }
      }
    }
    local_8 = 0xffffffff;
    CString::~CString(local_5c);
  }
  else {
    CString::operator=(local_5c,s_Label_data_different_0045f2e4);
    LVar3 = FUN_00404940((undefined4 *)local_5c);
    CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_5c);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_8 = 0xffffffff;
    CString::~CString(local_5c);
  }
  ExceptionList = local_10;
  return;
}

