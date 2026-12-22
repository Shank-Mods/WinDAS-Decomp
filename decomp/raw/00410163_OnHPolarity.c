// OnHPolarity @ 00410163  block .text  size 253

/* NAMES.md: CExpertDlg::OnHPolarity  [sure] */

void __fastcall CExpertDlg::OnHPolarity(int param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b02c;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459c80,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    if (*(int *)(&DAT_0045f9b8 + DAT_0045fb98 * 4) == 0) {
      *(undefined4 *)(&DAT_0045f9b8 + DAT_0045fb98 * 4) = 1;
      CString::operator=(local_14,&DAT_00459c90);
    }
    else {
      *(undefined4 *)(&DAT_0045f9b8 + DAT_0045fb98 * 4) = 0;
      CString::operator=(local_14,&DAT_00459c94);
    }
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    FUN_00404940((undefined4 *)local_14);
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

