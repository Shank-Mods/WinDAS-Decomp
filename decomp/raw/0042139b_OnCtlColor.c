// OnCtlColor @ 0042139b  block .text  size 128

/* NAMES.md: CMaintenanceDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CMaintenanceDlg::OnCtlColor(CMaintenanceDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fe7c);
  }
  else if (param_3 == 3) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fe78);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fe68);
  }
  return pHVar1;
}

