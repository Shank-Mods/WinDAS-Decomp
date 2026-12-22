// OnOK @ 00408257  block .text  size 124

/* NAMES.md: CControlSgDlg::OnOK  [sure] */

void __fastcall CControlSgDlg::OnOK(CDialog *param_1)

{
  undefined4 local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a724;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_14);
  local_8 = 0;
  CSgModeGuard::CSgModeGuard(&local_18);
  local_8._0_1_ = 1;
  MdlExitSgMode(1);
  CSgCtrl::SgReset();
  CDialog::OnOK(param_1);
  local_8 = (uint)local_8._1_3_ << 8;
  CSgModeGuard::~CSgModeGuard(&local_18);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_14);
  ExceptionList = local_10;
  return;
}

