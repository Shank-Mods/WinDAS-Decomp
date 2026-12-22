// OnCancel @ 0042d1bc  block .text  size 139

/* NAMES.md: CProcSelDlg::OnCancel  [sure] */

void __fastcall CProcSelDlg::OnCancel(CDialog *param_1)

{
  undefined4 local_1c [2];
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d376;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  if (g_bEcsLinkFailed == 0) {
    ExceptionList = &local_10;
    CGlobals::CGlobals(local_1c);
    local_8 = 0;
    MonitorExitService();
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_1c);
  }
  CSgCtrl::CSgCtrl(&local_14);
  local_8 = 1;
  CSgCtrl::SgReset();
  CDialog::OnCancel(param_1);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_14);
  ExceptionList = local_10;
  return;
}

