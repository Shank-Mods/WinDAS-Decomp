// OnPatternSmallHatch @ 00407a95  block .text  size 126

/* NAMES.md: CControlSgDlg::OnPatternSmallHatch  [sure] */

void CControlSgDlg::OnPatternSmallHatch(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a608;
  local_10 = ExceptionList;
  if (*DAT_0045f908 != 8) {
    g_jobState = 1;
    DAT_004606d4 = 1;
    ExceptionList = &local_10;
    *DAT_0045f908 = 8;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    CSgCtrl::SgApply();
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

