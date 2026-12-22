// OnVPolarity @ 00410260  block .text  size 253

/* NAMES.md: CExpertDlg::OnVPolarity  [sure] */

void __fastcall CExpertDlg::OnVPolarity(int param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b03f;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459ca0,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    if (*(int *)(&DAT_0045fa30 + DAT_0045fb98 * 4) == 0) {
      *(undefined4 *)(&DAT_0045fa30 + DAT_0045fb98 * 4) = 1;
      CString::operator=(local_14,&DAT_00459cb0);
    }
    else {
      *(undefined4 *)(&DAT_0045fa30 + DAT_0045fb98 * 4) = 0;
      CString::operator=(local_14,&DAT_00459cb4);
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

