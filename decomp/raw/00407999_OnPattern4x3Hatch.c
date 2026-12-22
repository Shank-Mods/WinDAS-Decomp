// OnPattern4x3Hatch @ 00407999  block .text  size 126

/* NAMES.md: CControlSgDlg::OnPattern4x3Hatch  [sure] */

void CControlSgDlg::OnPattern4x3Hatch(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a5e2;
  local_10 = ExceptionList;
  if (*DAT_0045f908 != 6) {
    g_jobState = 1;
    DAT_004606d4 = 1;
    ExceptionList = &local_10;
    *DAT_0045f908 = 6;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    CSgCtrl::SgApply();
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

