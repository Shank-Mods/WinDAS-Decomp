// OnInitDialog @ 0040eeca  block .text  size 143

/* NAMES.md: CExpertDlg::OnInitDialog  [sure] */

undefined4 __fastcall CExpertDlg::OnInitDialog(CDialog *param_1)

{
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af2f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  g_nUserModes = 0;
  HideTimingEdit((int)param_1);
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  MonitorEnterService();
  if (g_bEcsLinkFailed != 0) {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return 1;
}

