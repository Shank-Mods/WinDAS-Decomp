// OnViewer @ 0040ef59  block .text  size 115

/* NAMES.md: CExpertDlg::OnViewer  [sure] */

void __fastcall CExpertDlg::OnViewer(CWnd *param_1)

{
  CViewerDlg local_140 [304];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af45;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  HideTimingEdit((int)param_1);
  CViewerDlg::CViewerDlg(local_140,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_140);
  local_8 = 0xffffffff;
  CViewerDlg::~CViewerDlg((CDialog *)local_140);
  ExceptionList = local_10;
  return;
}

