// OnCtlColor @ 0042d247  block .text  size 141

/* NAMES.md: CProcSelDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CProcSelDlg::OnCtlColor(CProcSelDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460038);
  }
  else if (param_3 == 2) {
    CDC::SetBkMode(param_1,1);
    (**(code **)(*(int *)param_1 + 0x38))(0);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460028);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460024);
  }
  return pHVar1;
}

