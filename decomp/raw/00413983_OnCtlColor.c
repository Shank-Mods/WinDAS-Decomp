// OnCtlColor @ 00413983  block .text  size 673

/* NAMES.md: CFactPresetDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CFactPresetDlg::OnCtlColor(CFactPresetDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbf0);
  }
  else if (param_3 == 3) {
    CDC::SetBkMode(param_1,1);
    if ((param_2 == (CWnd *)(this + 0x164)) && (g_focusState == 9)) {
      (**(code **)(*(int *)param_1 + 0x38))(0xff);
    }
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0046057c);
  }
  else if (param_3 == 2) {
    CDC::SetBkMode(param_1,1);
    (**(code **)(*(int *)param_1 + 0x38))(0);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbe0);
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    if (param_2 == (CWnd *)(this + 0x124)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd8);
    }
    else if (param_2 == (CWnd *)(this + 0xa4)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd8);
    }
    else if (param_2 == (CWnd *)(this + 0xe4)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd8);
    }
    else if (param_2 == (CWnd *)(this + 100)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd8);
    }
    else {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbdc);
    }
  }
  else if (param_3 == 5) {
    if ((param_2 == (CWnd *)(this + 0x6a4)) && (g_curItem == 0)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x664)) && (g_curItem == 1)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x624)) && (g_curItem == 2)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x5e4)) && (g_curItem == 3)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x5a4)) && (g_curItem == 4)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x564)) && (g_curItem == 5)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x524)) && (g_curItem == 6)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x4e4)) && (g_curItem == 7)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0045fbd4);
      return pHVar1;
    }
  }
  return pHVar1;
}

