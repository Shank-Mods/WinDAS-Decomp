// OnMpu @ 0041d554  block .text  size 104

/* NAMES.md: CMainFrame::OnMpu  [sure] */

void __fastcall CMainFrame::OnMpu(CWnd *param_1)

{
  CMpuDlg local_170 [352];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c4e6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CMpuDlg::CMpuDlg(local_170,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_170);
  local_8 = 0xffffffff;
  CMpuDlg::~CMpuDlg((CDialog *)local_170);
  ExceptionList = local_10;
  return;
}

