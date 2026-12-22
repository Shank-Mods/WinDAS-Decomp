// OnLoadData @ 0041d41c  block .text  size 104

/* NAMES.md: CMainFrame::OnLoadData  [sure] */

void __fastcall CMainFrame::OnLoadData(CWnd *param_1)

{
  CLoadDataDlg local_1c0 [432];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c4a4;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CLoadDataDlg::CLoadDataDlg(local_1c0,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_1c0);
  local_8 = 0xffffffff;
  CLoadDataDlg::~CLoadDataDlg((CDialog *)local_1c0);
  ExceptionList = local_10;
  return;
}

