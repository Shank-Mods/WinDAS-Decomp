// OnSaveData @ 0041d484  block .text  size 104

/* NAMES.md: CMainFrame::OnSaveData  [sure] */

void __fastcall CMainFrame::OnSaveData(CWnd *param_1)

{
  CSaveDataDlg local_1c0 [432];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c4ba;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSaveDataDlg::CSaveDataDlg(local_1c0,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_1c0);
  local_8 = 0xffffffff;
  CSaveDataDlg::~CSaveDataDlg((CDialog *)local_1c0);
  ExceptionList = local_10;
  return;
}

