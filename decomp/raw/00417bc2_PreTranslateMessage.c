// PreTranslateMessage @ 00417bc2  block .text  size 1279

/* NAMES.md: CFactPresetSimpleDlg::PreTranslateMessage  [sure] */

int __thiscall CFactPresetSimpleDlg::PreTranslateMessage(CFactPresetSimpleDlg *this,tagMSG *param_1)

{
  int iVar1;
  
  if ((param_1->message == 0x101) && (param_1->wParam == 0x10)) {
    DAT_00460590 = 0;
  }
  if (param_1->message != 0x100) goto switchD_00417c32_caseD_a;
  if (param_1->wParam == 0x10) {
    DAT_00460590 = 1;
  }
  switch(param_1->wParam) {
  case 9:
    NextField((int)this);
    iVar1 = 1;
    break;
  default:
    goto switchD_00417c32_caseD_a;
  case 0xd:
    if (g_focusState == 0) {
      ApplyEditValue((int)this);
      return 1;
    }
    if (g_focusState == 8) {
      OnSave((int)this);
      return 1;
    }
    if (g_focusState == 9) {
      OnRestore((CCmdTarget *)this);
      return 1;
    }
    if (g_focusState == 10) {
      (**(code **)(*(int *)this + 0xcc))();
      return 1;
    }
    goto switchD_00417c32_caseD_a;
  case 0x1b:
    (**(code **)(*(int *)this + 0xcc))();
    iVar1 = 1;
    break;
  case 0x21:
    if (g_focusState == 8) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0x14;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x22:
    if (g_focusState == 8) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0xffec;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x23:
    if (g_focusState == 8) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0x8300;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x24:
    if (g_focusState == 8) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 32000;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x26:
    if (g_focusState == 8) {
      return 1;
    }
    if (g_focusState == 9) {
      return 1;
    }
    if (g_focusState == 10) {
      return 1;
    }
    if (g_focusState == 0) {
      DAT_004605c4 = 1;
      StepValue((int)this);
      return 1;
    }
    goto switchD_00417c32_caseD_a;
  case 0x28:
    if (g_focusState == 8) {
      return 1;
    }
    if (g_focusState == 9) {
      return 1;
    }
    if (g_focusState == 10) {
      return 1;
    }
    if (g_focusState == 0) {
      DAT_004605c4 = 0xffff;
      StepValue((int)this);
      return 1;
    }
switchD_00417c32_caseD_a:
    iVar1 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
    break;
  case 0x45:
    g_focusState = 1;
    g_curItem = 2;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x960));
    iVar1 = 1;
    break;
  case 0x49:
    g_focusState = 1;
    g_curItem = 7;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x820));
    iVar1 = 1;
    break;
  case 0x51:
    g_focusState = 1;
    g_curItem = 0;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x9e0));
    iVar1 = 1;
    break;
  case 0x52:
    g_focusState = 1;
    g_curItem = 3;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x920));
    iVar1 = 1;
    break;
  case 0x54:
    g_focusState = 1;
    g_curItem = 4;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x8e0));
    iVar1 = 1;
    break;
  case 0x55:
    g_focusState = 1;
    g_curItem = 6;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x860));
    iVar1 = 1;
    break;
  case 0x57:
    g_focusState = 1;
    g_curItem = 1;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x9a0));
    iVar1 = 1;
    break;
  case 0x59:
    g_focusState = 1;
    g_curItem = 5;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x8a0));
    iVar1 = 1;
  }
  return iVar1;
}

