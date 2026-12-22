// OnConfig @ 0041cf30  block .text  size 104

/* NAMES.md: CMainFrame::OnConfig  [sure] */

void __fastcall CMainFrame::OnConfig(CWnd *param_1)

{
  CConfigDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c3d7;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CConfigDlg::CConfigDlg(local_170,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_170);
  local_8 = 0xffffffff;
  CConfigDlg::~CConfigDlg((CDialog *)local_170);
  ExceptionList = local_10;
  return;
}

