// OnUpdateMaintenance @ 0041d93e  block .text  size 55

/* NAMES.md: CMainFrame::OnUpdateMaintenance  [sure] */

void __thiscall CMainFrame::OnUpdateMaintenance(CMainFrame *this,undefined4 *param_1)

{
  if (*(char *)(g_chsBlock + 0x1c4) == '\0') {
    (**(code **)*param_1)(0,this);
  }
  else {
    (**(code **)*param_1)(1);
  }
  return;
}

