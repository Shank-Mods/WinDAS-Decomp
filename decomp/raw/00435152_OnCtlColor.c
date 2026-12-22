// OnCtlColor @ 00435152  block .text  size 502

/* NAMES.md: CStepDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall CStepDlg::OnCtlColor(CStepDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460070);
  }
  else if (param_3 == 3) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0046006c);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0046005c);
  }
  else if (param_3 == 2) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460060);
  }
  else if (param_3 == 5) {
    if ((param_2 == *(CWnd **)(this + 0x88)) && (g_curItem == 0)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0x8c)) && (g_curItem == 1)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0x90)) && (g_curItem == 2)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0x94)) && (g_curItem == 3)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0x98)) && (g_curItem == 4)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0x9c)) && (g_curItem == 5)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0xa0)) && (g_curItem == 6)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
    if ((param_2 == *(CWnd **)(this + 0xa4)) && (g_curItem == 7)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_00460058);
      return pHVar1;
    }
  }
  return pHVar1;
}

