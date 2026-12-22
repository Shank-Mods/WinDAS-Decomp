// OnDownTiming @ 0040efcc  block .text  size 115

/* NAMES.md: CExpertDlg::OnDownTiming  [sure] */

void __fastcall CExpertDlg::OnDownTiming(CWnd *param_1)

{
  CDownloadTimingDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af5b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  HideTimingEdit((int)param_1);
  CDownloadTimingDlg::CDownloadTimingDlg(local_170,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_170);
  local_8 = 0xffffffff;
  CDownloadTimingDlg::~CDownloadTimingDlg((CDialog *)local_170);
  ExceptionList = local_10;
  return;
}

