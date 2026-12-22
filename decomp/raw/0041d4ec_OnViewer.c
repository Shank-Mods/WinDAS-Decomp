// OnViewer @ 0041d4ec  block .text  size 104

/* NAMES.md: CMainFrame::OnViewer  [sure] */

void __fastcall CMainFrame::OnViewer(CWnd *param_1)

{
  CViewerDlg local_140 [304];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c4d0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CViewerDlg::CViewerDlg(local_140,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_140);
  local_8 = 0xffffffff;
  CViewerDlg::~CViewerDlg((CDialog *)local_140);
  ExceptionList = local_10;
  return;
}

