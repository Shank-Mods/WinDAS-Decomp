// OnKeyF2ModelSel @ 00446455  block .text  size 104

/* NAMES.md: CWINDASView::OnKeyF2ModelSel  [sure] */

void __fastcall CWINDASView::OnKeyF2ModelSel(CWnd *param_1)

{
  CModelSelDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e550;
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

