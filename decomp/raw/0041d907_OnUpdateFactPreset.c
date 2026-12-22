// OnUpdateFactPreset @ 0041d907  block .text  size 55

/* NAMES.md: CMainFrame::OnUpdateFactPreset  [sure] */

void __thiscall CMainFrame::OnUpdateFactPreset(CMainFrame *this,undefined4 *param_1)

{
  if (*(char *)(g_chsBlock + 0x1c3) == '\0') {
    (**(code **)*param_1)(0,this);
  }
  else {
    (**(code **)*param_1)(1);
  }
  return;
}

