// OnSync @ 0041035d  block .text  size 403

/* NAMES.md: CExpertDlg::OnSync  [sure] */

void __fastcall CExpertDlg::OnSync(int param_1)

{
  int iVar1;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b052;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459cc0,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    iVar1 = *(int *)(&g_presetValues + DAT_0045fb98 * 4);
    if (iVar1 == 0) {
      *(undefined4 *)(&g_presetValues + DAT_0045fb98 * 4) = 2;
      CString::operator=(local_14,&DAT_00459cd0);
    }
    else if (iVar1 == 2) {
      *(undefined4 *)(&g_presetValues + DAT_0045fb98 * 4) = 3;
      CString::operator=(local_14,&DAT_00459cd8);
    }
    else if (iVar1 == 3) {
      *(undefined4 *)(&g_presetValues + DAT_0045fb98 * 4) = 0;
      CString::operator=(local_14,&DAT_00459ce0);
    }
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    FUN_00404940((undefined4 *)local_14);
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetRowSel((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
    DAT_00459b24 = DAT_00459b24 + 1;
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

