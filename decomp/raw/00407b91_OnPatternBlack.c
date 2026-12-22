// OnPatternBlack @ 00407b91  block .text  size 126

/* NAMES.md: CControlSgDlg::OnPatternBlack  [sure] */

void CControlSgDlg::OnPatternBlack(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a62e;
  local_10 = ExceptionList;
  if (*DAT_0045f908 != 10) {
    g_jobState = 1;
    DAT_004606d4 = 1;
    ExceptionList = &local_10;
    *DAT_0045f908 = 10;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    CSgCtrl::SgApply();
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

