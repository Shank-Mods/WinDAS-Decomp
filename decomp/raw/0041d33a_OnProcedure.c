// OnProcedure @ 0041d33a  block .text  size 113

/* NAMES.md: CMainFrame::OnProcedure  [sure] */

void __fastcall CMainFrame::OnProcedure(CWnd *param_1)

{
  CProcSelDlg local_b0 [160];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c478;
  local_10 = ExceptionList;
  g_procMode = 1;
  ExceptionList = &local_10;
  CProcSelDlg::CProcSelDlg(local_b0,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_b0);
  local_8 = 0xffffffff;
  CProcSelDlg::~CProcSelDlg((CDialog *)local_b0);
  ExceptionList = local_10;
  return;
}

