// OnPattern6PctWhite @ 00407c0f  block .text  size 126

/* NAMES.md: CControlSgDlg::OnPattern6PctWhite  [sure] */

void CControlSgDlg::OnPattern6PctWhite(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a641;
  local_10 = ExceptionList;
  if (*DAT_0045f908 != 0xb) {
    g_jobState = 1;
    DAT_004606d4 = 1;
    ExceptionList = &local_10;
    *DAT_0045f908 = 0xb;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    CSgCtrl::SgApply();
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

