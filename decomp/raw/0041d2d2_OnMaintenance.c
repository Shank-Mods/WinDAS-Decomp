// OnMaintenance @ 0041d2d2  block .text  size 104

/* NAMES.md: CMainFrame::OnMaintenance  [sure] */

void __fastcall CMainFrame::OnMaintenance(CWnd *param_1)

{
  CMaintenanceDlg local_1f0 [480];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c462;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CMaintenanceDlg::CMaintenanceDlg(local_1f0,param_1);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_1f0);
  local_8 = 0xffffffff;
  CMaintenanceDlg::~CMaintenanceDlg((CDialog *)local_1f0);
  ExceptionList = local_10;
  return;
}

