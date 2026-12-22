// OnInitDialog @ 00423092  block .text  size 157

/* NAMES.md: CModelSelDlg::OnInitDialog  [sure] */

undefined4 __fastcall CModelSelDlg::OnInitDialog(CDialog *param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ca77;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CString::CString(local_14);
  local_8 = 0;
  FillGrid((CModelSelDlg *)param_1,0,0);
  CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x120));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x120));
  CWnd::SetFocus((CWnd *)(param_1 + 0x120));
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return 0;
}

