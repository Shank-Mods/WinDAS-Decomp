// OnOK @ 00413e63  block .text  size 228

/* NAMES.md: CFactPresetDlg::OnOK  [sure] */

void __fastcall CFactPresetDlg::OnOK(CDialog *param_1)

{
  undefined4 local_24 [2];
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b857;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgModeGuard::CSgModeGuard(&local_1c);
  local_8 = 0;
  if (g_bEcsLinkFailed == 0) {
    if (DAT_004605d4 == 1) {
      local_14 = AfxMessageBox(s_Do_you_save_previous_mode___00459eac,0x24,0);
      if (local_14 == 6) {
        OnSave((int)param_1);
      }
      DAT_004605d4 = 0;
    }
    CGlobals::CGlobals(local_24);
    local_8 = CONCAT31(local_8._1_3_,1);
    MdlExitSgMode(0);
    if (g_bProcOpen == 0) {
      MonitorExitService();
    }
    local_8 = local_8 & 0xffffff00;
    CGlobals::~CGlobals(local_24);
  }
  CSgCtrl::CSgCtrl(&local_18);
  local_8._0_1_ = 2;
  CSgCtrl::SgReset();
  CDialog::OnOK(param_1);
  local_8 = (uint)local_8._1_3_ << 8;
  CSgCtrl::~CSgCtrl(&local_18);
  local_8 = 0xffffffff;
  CSgModeGuard::~CSgModeGuard(&local_1c);
  ExceptionList = local_10;
  return;
}

