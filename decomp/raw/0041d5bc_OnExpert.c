// OnExpert @ 0041d5bc  block .text  size 104

/* NAMES.md: CMainFrame::OnExpert  [sure] */

void __fastcall CMainFrame::OnExpert(CWnd *param_1)

{
  CExpertDlg local_330 [800];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c4fc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CExpertDlg::CExpertDlg(local_330,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_330);
  local_8 = 0xffffffff;
  CExpertDlg::~CExpertDlg((CDialog *)local_330);
  ExceptionList = local_10;
  return;
}

