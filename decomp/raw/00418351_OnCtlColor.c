// OnCtlColor @ 00418351  block .text  size 688

/* NAMES.md: CFactPresetSimpleDlg::OnCtlColor  [sure] */

HBRUSH__ * __thiscall
CFactPresetSimpleDlg::OnCtlColor(CFactPresetSimpleDlg *this,CDC *param_1,CWnd *param_2,uint param_3)

{
  HBRUSH__ *pHVar1;
  
  pHVar1 = CDialog::OnCtlColor((CDialog *)this,param_1,param_2,param_3);
  if (param_3 == 4) {
    CDC::SetBkMode(param_1,1);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa20));
  }
  else if (param_3 == 3) {
    CDC::SetBkMode(param_1,1);
    if ((param_2 == (CWnd *)(this + 0x120)) && (g_focusState == 9)) {
      (**(code **)(*(int *)param_1 + 0x38))(0xff);
    }
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(DAT_0046057c);
  }
  else if (param_3 == 2) {
    CDC::SetBkMode(param_1,1);
    (**(code **)(*(int *)param_1 + 0x38))(0);
    pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa30));
  }
  else if (param_3 == 6) {
    CDC::SetBkMode(param_1,1);
    if (param_2 == (CWnd *)(this + 0x5a0)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa38));
    }
    else if (param_2 == (CWnd *)(this + 0x5e0)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa38));
    }
    else if (param_2 == (CWnd *)(this + 0x60)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa38));
    }
    else {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa34));
    }
  }
  else if (param_3 == 5) {
    if ((param_2 == (CWnd *)(this + 0x7e0)) && (g_curItem == 0)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x7a0)) && (g_curItem == 1)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x760)) && (g_curItem == 2)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x720)) && (g_curItem == 3)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x6e0)) && (g_curItem == 4)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x6a0)) && (g_curItem == 5)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x660)) && (g_curItem == 6)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
    if ((param_2 == (CWnd *)(this + 0x620)) && (g_curItem == 7)) {
      pHVar1 = (HBRUSH__ *)CGdiObject::GetSafeHandle(*(int *)(this + 0xa3c));
      return pHVar1;
    }
  }
  return pHVar1;
}

