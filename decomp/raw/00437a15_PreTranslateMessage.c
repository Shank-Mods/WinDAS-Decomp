// PreTranslateMessage @ 00437a15  block .text  size 930

/* NAMES.md: CStepDlg::PreTranslateMessage  [sure] */

int __thiscall CStepDlg::PreTranslateMessage(CStepDlg *this,tagMSG *param_1)

{
  int iVar1;
  int local_8;
  
  if ((param_1->message == 0x101) && (param_1->wParam == 0x10)) {
    DAT_00460590 = 0;
  }
  if (param_1->message == 0x100) {
    if (param_1->wParam == 0x10) {
      DAT_00460590 = 1;
    }
    switch(param_1->wParam) {
    case 9:
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    default:
      goto switchD_00437a85_caseD_a;
    case 0xd:
      switch(g_focusState) {
      case 0:
        iVar1 = 1;
        break;
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
        OnStepButton(this,g_focusState);
        iVar1 = 1;
        break;
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
      case 0xd:
        ApplySliderEdit((int)this);
        iVar1 = 1;
        break;
      default:
        goto switchD_00437a85_caseD_a;
      }
      break;
    case 0x1b:
      (**(code **)(*(int *)this + 0xcc))();
      iVar1 = 1;
      break;
    case 0x21:
      DAT_004605c4 = 0x14;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x22:
      DAT_004605c4 = 0xffec;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x23:
      DAT_004605c4 = 0x8300;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x24:
      DAT_004605c4 = 32000;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x26:
      DAT_004605c4 = 1;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x28:
      DAT_004605c4 = 0xffff;
      ApplySliderStep((int)this);
      iVar1 = 1;
      break;
    case 0x43:
      for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        if (*(short *)(&DAT_00460350 + local_8 * 2) == 2) {
          OnStepButton(this,(short)local_8 + 1);
        }
      }
      iVar1 = 1;
      break;
    case 0x45:
      g_focusState = 7;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x49:
      g_focusState = 0xc;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x4a:
      for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        if (*(short *)(&DAT_00460350 + local_8 * 2) == 3) {
          OnStepButton(this,(short)local_8 + 1);
        }
      }
      iVar1 = 1;
      break;
    case 0x4b:
      for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        if (*(short *)(&DAT_00460350 + local_8 * 2) == 1) {
          OnStepButton(this,(short)local_8 + 1);
        }
      }
      iVar1 = 1;
      break;
    case 0x51:
      g_focusState = 5;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x52:
      g_focusState = 8;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x54:
      g_focusState = 9;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x55:
      g_focusState = 0xb;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x57:
      g_focusState = 6;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x59:
      g_focusState = 10;
      HandleTabKey((int)this);
      iVar1 = 1;
      break;
    case 0x70:
      OnStepButton(this,1);
      iVar1 = 1;
      break;
    case 0x71:
      OnStepButton(this,2);
      iVar1 = 1;
      break;
    case 0x72:
      OnStepButton(this,3);
      iVar1 = 1;
      break;
    case 0x73:
      OnStepButton(this,4);
      iVar1 = 1;
      break;
    case 0x74:
      OnStepButton(this,5);
      iVar1 = 1;
    }
  }
  else {
switchD_00437a85_caseD_a:
    iVar1 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
  }
  return iVar1;
}

