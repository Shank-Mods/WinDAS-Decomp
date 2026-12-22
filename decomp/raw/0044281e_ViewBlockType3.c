// ViewBlockType3 @ 0044281e  block .text  size 884

/* NAMES.md: CViewerDlg::ViewBlockType3  [likely] */

void __thiscall CViewerDlg::ViewBlockType3(CViewerDlg *this,short param_1)

{
  undefined1 uVar1;
  int iVar2;
  LPARAM LVar3;
  char *pcVar4;
  CString *this_00;
  uint auStackY_20090 [32741];
  uint uVar5;
  uint uVar6;
  undefined1 local_d4 [4];
  char local_d0 [4];
  undefined1 local_cc;
  undefined3 uStack_cb;
  char local_c4 [24];
  CString local_ac [4];
  short local_a8;
  short local_a4;
  short local_a0;
  char local_9c [12];
  uint local_90 [30];
  char local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e005;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_ac);
  local_8 = 0;
  strcpy(local_d0,&DAT_0045f28c);
  strcpy(local_18,s__err__0045f290);
  (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_c4,0x10);
  iVar2 = strncmp(local_c4,&DAT_0045f298,1);
  if (iVar2 == 0) {
    for (local_a0 = 0; local_a0 < DAT_00460554; local_a0 = local_a0 + 1) {
      uVar1 = *(undefined1 *)(g_stdBlock + param_1 * 0x21c + 0xbf + (int)local_a0);
      _local_cc = CONCAT31(uStack_cb,uVar1);
      local_90[local_a0] =
           (uint)CONCAT11(*(undefined1 *)(g_stdBlock + 0xbe + param_1 * 0x21c),uVar1);
    }
    g_nUserModes = (uint)*(byte *)(g_stdBlock + 0xb8 + param_1 * 0x21c);
    local_a4 = 0;
    for (local_a0 = 1; (int)local_a0 <= (int)g_nUserModes; local_a0 = local_a0 + 1) {
      CEcsBus::GetRegName(g_pEcs,local_90[0]);
      CString::Format(this_00,(char *)local_ac);
      LVar3 = FUN_00404940((undefined4 *)local_ac);
      CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
      for (local_a8 = 2; local_a8 < DAT_00460554; local_a8 = local_a8 + 1) {
        CEcsBus::ClearCache((int)g_pEcs);
        (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_9c,5);
        (**(code **)(*(int *)(this + 0x120) + 0x3c))(local_d0,2);
        local_a4 = local_a4 + 1;
        sscanf(local_9c,&DAT_0045f2c0,local_d4);
        CEcsBus::GetRegName(g_pEcs,local_90[local_a8]);
        CString::Format((CString *)(int)local_a4,(char *)local_ac);
        LVar3 = FUN_00404940((undefined4 *)local_ac);
        CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
      }
    }
    local_8 = 0xffffffff;
    CString::~CString(local_ac);
  }
  else {
    CString::operator=(local_ac,s_Label_data_different_0045f29c);
    LVar3 = FUN_00404940((undefined4 *)local_ac);
    CListBox::InsertString((CListBox *)(this + 0xa0),0xffffffff,LVar3);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_ac);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_8 = 0xffffffff;
    CString::~CString(local_ac);
  }
  ExceptionList = local_10;
  return;
}

