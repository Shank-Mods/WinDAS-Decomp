// PreTranslateMessage @ 004145bc  block .text  size 2998

/* NAMES.md: CFactPresetDlg::PreTranslateMessage  [sure] */

int __thiscall CFactPresetDlg::PreTranslateMessage(CFactPresetDlg *this,tagMSG *param_1)

{
  int iVar1;
  
  if ((param_1->message == 0x101) && (param_1->wParam == 0x10)) {
    DAT_00460590 = 0;
  }
  if (param_1->message != 0x100) goto switchD_0041482e_caseD_a;
  if (param_1->wParam == 0x10) {
    DAT_00460590 = 1;
  }
  if (DAT_004605cc == -1) {
    switch(param_1->wParam) {
    case 9:
    case 0xd:
    case 0x1b:
    case 0x26:
    case 0x28:
      break;
    default:
      return 1;
    case 0x30:
    case 0x60:
      DAT_004605cc = 9;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),9);
      SelectTiming();
      return 1;
    case 0x31:
    case 0x61:
      DAT_004605cc = 0;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),0);
      SelectTiming();
      return 1;
    case 0x32:
    case 0x62:
      DAT_004605cc = 1;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),1);
      SelectTiming();
      return 1;
    case 0x33:
    case 99:
      DAT_004605cc = 2;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),2);
      SelectTiming();
      return 1;
    case 0x34:
    case 100:
      DAT_004605cc = 3;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),3);
      SelectTiming();
      return 1;
    case 0x35:
    case 0x65:
      DAT_004605cc = 4;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),4);
      SelectTiming();
      return 1;
    case 0x36:
    case 0x66:
      DAT_004605cc = 5;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),5);
      SelectTiming();
      return 1;
    case 0x37:
    case 0x67:
      DAT_004605cc = 6;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),6);
      SelectTiming();
      return 1;
    case 0x38:
    case 0x68:
      DAT_004605cc = 7;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),7);
      SelectTiming();
      return 1;
    case 0x39:
    case 0x69:
      DAT_004605cc = 8;
      CListBox::SetCurSel((CListBox *)(this + 0xc24),8);
      SelectTiming();
      return 1;
    }
  }
  switch(param_1->wParam) {
  case 9:
    NextField((int)this);
    iVar1 = 1;
    break;
  default:
    goto switchD_0041482e_caseD_a;
  case 0xd:
    if (g_focusState == 0) {
      DAT_004605cc = CListBox::GetCurSel((int)(this + 0xc24));
      SelectTiming();
      return 1;
    }
    if (g_focusState == 1) {
      ApplyEditValue((int)this);
      return 1;
    }
    if (g_focusState == 9) {
      OnSave((int)this);
      return 1;
    }
    if (g_focusState == 10) {
      OnRestore((CCmdTarget *)this);
      return 1;
    }
    if (g_focusState == 0xb) {
      (**(code **)(*(int *)this + 0xcc))();
      return 1;
    }
    goto switchD_0041482e_caseD_a;
  case 0x1b:
    (**(code **)(*(int *)this + 0xcc))();
    iVar1 = 1;
    break;
  case 0x21:
    if (g_focusState == 0) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else if (g_focusState == 0xb) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0x14;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x22:
    if (g_focusState == 0) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else if (g_focusState == 0xb) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0xffec;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x23:
    if (g_focusState == 0) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else if (g_focusState == 0xb) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 0x8300;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x24:
    if (g_focusState == 0) {
      iVar1 = 1;
    }
    else if (g_focusState == 9) {
      iVar1 = 1;
    }
    else if (g_focusState == 10) {
      iVar1 = 1;
    }
    else if (g_focusState == 0xb) {
      iVar1 = 1;
    }
    else {
      DAT_004605c4 = 32000;
      StepValue((int)this);
      iVar1 = 1;
    }
    break;
  case 0x26:
    if (g_focusState == 9) {
      return 1;
    }
    if (g_focusState == 10) {
      return 1;
    }
    if (g_focusState == 0xb) {
      return 1;
    }
    if (g_focusState == 0) {
      MoveTimingSelection(this,-1);
      return 1;
    }
    if (g_focusState == 1) {
      DAT_004605c4 = 1;
      StepValue((int)this);
      return 1;
    }
    goto switchD_0041482e_caseD_a;
  case 0x28:
    if (g_focusState == 9) {
      return 1;
    }
    if (g_focusState == 10) {
      return 1;
    }
    if (g_focusState == 0xb) {
      return 1;
    }
    if (g_focusState == 0) {
      MoveTimingSelection(this,'\x01');
      return 1;
    }
    if (g_focusState == 1) {
      DAT_004605c4 = 0xffff;
      StepValue((int)this);
      return 1;
    }
switchD_0041482e_caseD_a:
    if (param_1->message == 0x105) {
      switch(param_1->wParam) {
      case 9:
        iVar1 = 1;
        break;
      default:
        iVar1 = 1;
        break;
      case 0x30:
        DAT_004605cc = 9;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),9);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x31:
        DAT_004605cc = 0;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),0);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x32:
        DAT_004605cc = 1;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),1);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x33:
        DAT_004605cc = 2;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),2);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x34:
        DAT_004605cc = 3;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),3);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x35:
        DAT_004605cc = 4;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),4);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x36:
        DAT_004605cc = 5;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),5);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x37:
        DAT_004605cc = 6;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),6);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x38:
        DAT_004605cc = 7;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),7);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x39:
        DAT_004605cc = 8;
        CListBox::SetCurSel((CListBox *)(this + 0xc24),8);
        SelectTiming();
        iVar1 = 1;
        break;
      case 0x45:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 2;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x964));
          iVar1 = 1;
        }
        break;
      case 0x49:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 7;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x824));
          iVar1 = 1;
        }
        break;
      case 0x51:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_focusState = 1;
          g_curItem = 0;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x9e4));
          iVar1 = 1;
        }
        break;
      case 0x52:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 3;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x924));
          iVar1 = 1;
        }
        break;
      case 0x54:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 4;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x8e4));
          iVar1 = 1;
        }
        break;
      case 0x55:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 6;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x864));
          iVar1 = 1;
        }
        break;
      case 0x57:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 1;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x9a4));
          iVar1 = 1;
        }
        break;
      case 0x59:
        if (DAT_004605cc == -1) {
          iVar1 = 1;
        }
        else {
          g_curItem = 5;
          RefreshValues();
          CWnd::SetFocus((CWnd *)(this + 0x8a4));
          iVar1 = 1;
        }
      }
    }
    else {
      iVar1 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
    }
    break;
  case 0x45:
    g_focusState = 1;
    g_curItem = 2;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x964));
    iVar1 = 1;
    break;
  case 0x49:
    g_focusState = 1;
    g_curItem = 7;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x824));
    iVar1 = 1;
    break;
  case 0x51:
    g_focusState = 1;
    g_curItem = 0;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x9e4));
    iVar1 = 1;
    break;
  case 0x52:
    g_focusState = 1;
    g_curItem = 3;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x924));
    iVar1 = 1;
    break;
  case 0x54:
    g_focusState = 1;
    g_curItem = 4;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x8e4));
    iVar1 = 1;
    break;
  case 0x55:
    g_focusState = 1;
    g_curItem = 6;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x864));
    iVar1 = 1;
    break;
  case 0x57:
    g_focusState = 1;
    g_curItem = 1;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x9a4));
    iVar1 = 1;
    break;
  case 0x59:
    g_focusState = 1;
    g_curItem = 5;
    RefreshValues();
    CWnd::SetFocus((CWnd *)(this + 0x8a4));
    iVar1 = 1;
  }
  return iVar1;
}

