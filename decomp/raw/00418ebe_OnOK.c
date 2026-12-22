// OnOK @ 00418ebe  block .text  size 112

/* NAMES.md: CFailureDlg::OnOK  [sure] */

void __fastcall CFailureDlg::OnOK(CDialog *param_1)

{
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bf90;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  if (g_bEcsLinkFailed == 0) {
    ExceptionList = &local_10;
    CGlobals::CGlobals(local_18);
    local_8 = 0;
    if (g_bProcOpen == 0) {
      MonitorExitService();
    }
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_18);
  }
  CDialog::OnOK(param_1);
  ExceptionList = local_10;
  return;
}

