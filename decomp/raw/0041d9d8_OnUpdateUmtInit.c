// OnUpdateUmtInit @ 0041d9d8  block .text  size 77

/* NAMES.md: CMainFrame::OnUpdateUmtInit  [sure] */

void __thiscall CMainFrame::OnUpdateUmtInit(CMainFrame *this,undefined4 *param_1)

{
  if ((*(short *)(g_mdlBlock + 0x8bfc) == 0) || (0x1e < *(ushort *)(g_mdlBlock + 0x8bfc))) {
    (**(code **)*param_1)(0,this);
  }
  else {
    (**(code **)*param_1)(1);
  }
  return;
}

