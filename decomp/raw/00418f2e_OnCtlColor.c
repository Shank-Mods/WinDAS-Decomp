// OnCtlColor @ 00418f2e  block .text  size 183

/* NAMES.md: CFailureDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CFailureDlg::OnCtlColor(CFailureDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(g_brush1);
  }
  else if (param_3 == 1) {
    CDC::SetBkMode(param_1,1);
    (**(code **)(*(int *)param_1 + 0x38))(0);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(g_brush2);
  }
  else if (param_3 == 2) {
    CDC::SetBkMode(param_1,1);
    (**(code **)(*(int *)param_1 + 0x38))(0);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460570);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0046056c);
  }
  return pHVar1;
}

