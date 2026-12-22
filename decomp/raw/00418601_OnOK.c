// OnOK @ 00418601  block .text  size 143

/* NAMES.md: CFactPresetSimpleDlg::OnOK  [sure] */

void __fastcall CFactPresetSimpleDlg::OnOK(CDialog *param_1)

{
  undefined4 local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044be6c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgModeGuard::CSgModeGuard(&local_18);
  local_8 = 0;
  if ((g_bEcsLinkFailed == 0) && (DAT_004605d4 == 1)) {
    local_14 = AfxMessageBox(s_Do_you_save_previous_mode___00459f54,0x24,0);
    if (local_14 == 6) {
      OnSave((int)param_1);
    }
    DAT_004605d4 = 0;
  }
  CDialog::OnOK(param_1);
  local_8 = 0xffffffff;
  CSgModeGuard::~CSgModeGuard(&local_18);
  ExceptionList = local_10;
  return;
}

