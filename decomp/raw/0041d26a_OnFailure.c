// OnFailure @ 0041d26a  block .text  size 104

/* NAMES.md: CMainFrame::OnFailure  [sure] */

void __fastcall CMainFrame::OnFailure(CWnd *param_1)

{
  CFailureDlg local_130 [288];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c44c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFailureDlg::CFailureDlg(local_130,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_130);
  local_8 = 0xffffffff;
  CFailureDlg::~CFailureDlg((CDialog *)local_130);
  ExceptionList = local_10;
  return;
}

