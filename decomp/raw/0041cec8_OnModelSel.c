// OnModelSel @ 0041cec8  block .text  size 104

/* NAMES.md: CMainFrame::OnModelSel  [sure] */

void __fastcall CMainFrame::OnModelSel(CWnd *param_1)

{
  CModelSelDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c3c1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CModelSelDlg::CModelSelDlg(local_170,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_170);
  local_8 = 0xffffffff;
  CModelSelDlg::~CModelSelDlg((CDialog *)local_170);
  ExceptionList = local_10;
  return;
}

