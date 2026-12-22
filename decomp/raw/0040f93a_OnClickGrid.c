// OnClickGrid @ 0040f93a  block .text  size 412

/* NAMES.md: CExpertDlg::OnClickGrid  [sure] */

void __fastcall CExpertDlg::OnClickGrid(int param_1)

{
  CWnd *pCVar1;
  char *pcVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 in_stack_ffffff80;
  undefined4 auStack_78 [2];
  undefined4 local_58 [8];
  undefined4 local_38 [4];
  int local_28;
  undefined1 local_22;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044afa7;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)((int)DAT_0045fb98 + 1));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x60),s_Select_Mode_00459bb0);
  pCVar1 = (CWnd *)CMSFlexGrid::GetRow((CWnd *)(param_1 + 0x2e0));
  DAT_0045fb98 = pCVar1 + -1;
  if (((int)DAT_0045fb98 < 0) || (g_nUserModes <= (int)DAT_0045fb98)) {
    DAT_0045fb98 = (CWnd *)0xffffffff;
    CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else {
    CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(param_1 + 0x2e0),pCVar1);
    CString::Format(local_14,(char *)local_14);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x60),pcVar2);
    g_groupCount = CEcsBus::GetGroupCount((int)g_pEcs);
    for (local_18 = 0; local_18 < g_groupCount; local_18 = local_18 + 1) {
      puVar3 = CEcsBus::GetGroup(g_pEcs,local_58,local_18);
      puVar5 = local_38;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar5 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar5 = puVar5 + 1;
      }
      if (local_28 != 0) {
        local_22 = DAT_0045fb98._0_1_;
        puVar3 = local_38;
        puVar5 = auStack_78 + -2;
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar5 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar5 = puVar5 + 1;
        }
        CEcsBus::SetGroup(g_pEcs,local_18,in_stack_ffffff80);
      }
    }
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

