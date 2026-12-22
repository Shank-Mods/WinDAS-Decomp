// OnUpdateExpert @ 0041d624  block .text  size 50

/* NAMES.md: CMainFrame::OnUpdateExpert  [sure] */

void __thiscall CMainFrame::OnUpdateExpert(CMainFrame *this,undefined4 *param_1)

{
  if (g_bExpert == 0) {
    (**(code **)*param_1)(0,this);
  }
  else {
    (**(code **)*param_1)(1);
  }
  return;
}

