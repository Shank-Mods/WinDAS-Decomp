// OnColorG @ 00407d8d  block .text  size 128

/* NAMES.md: CControlSgDlg::OnColorG  [sure] */

void CControlSgDlg::OnColorG(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a67a;
  local_10 = ExceptionList;
  if (*(int *)(DAT_0045f908 + 4) != 1) {
    g_jobState = 1;
    DAT_004606d4 = 0;
    ExceptionList = &local_10;
    *(undefined4 *)(DAT_0045f908 + 4) = 1;
    CSgCtrl::CSgCtrl(&local_14);
    local_8 = 0;
    CSgCtrl::SgApply();
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_14);
  }
  ExceptionList = local_10;
  return;
}

