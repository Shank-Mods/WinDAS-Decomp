// OnKeyF3Config @ 004464bd  block .text  size 104

/* NAMES.md: CWINDASView::OnKeyF3Config  [sure] */

void __fastcall CWINDASView::OnKeyF3Config(CWnd *param_1)

{
  CConfigDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e566;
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

