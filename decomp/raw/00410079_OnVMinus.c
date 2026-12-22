// OnVMinus @ 00410079  block .text  size 234

/* NAMES.md: CExpertDlg::OnVMinus  [sure] */

void CExpertDlg::OnVMinus(void)

{
  int iVar1;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b019;
  local_10 = ExceptionList;
  if (DAT_0045fb98 == -1) {
    ExceptionList = &local_10;
    AfxMessageBox(s_Select_Mode___00459c64,0,0);
  }
  else {
    ExceptionList = &local_10;
    CString::CString(local_14);
    local_8 = 0;
    *(int *)(&DAT_0045fb20 + DAT_0045fb98 * 4) = *(int *)(&DAT_0045fb20 + DAT_0045fb98 * 4) + -1;
    CString::Format(*(CString **)(&DAT_0045fb20 + DAT_0045fb98 * 4),(char *)local_14);
    CMSFlexGrid::SetCol((CWnd *)0x2e5);
    iVar1 = FUN_00404940((undefined4 *)local_14);
    CMSFlexGrid::SetText((CWnd *)(iVar1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)0x2e6);
    CMSFlexGrid::SetText((CWnd *)(s_Do_you_save_previous_mode___00459f54 + 4));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

