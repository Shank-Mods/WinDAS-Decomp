// OnUpdateFailure @ 0041d895  block .text  size 114

/* NAMES.md: CMainFrame::OnUpdateFailure  [sure] */

void CMainFrame::OnUpdateFailure(undefined4 *param_1)

{
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c565;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  if (*g_chsFailure == 0) {
    (**(code **)*param_1)(0);
  }
  else {
    (**(code **)*param_1)(1);
  }
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return;
}

