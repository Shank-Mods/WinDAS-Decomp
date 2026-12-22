// PreTranslateMessage @ 004082d3  block .text  size 506

/* NAMES.md: CControlSgDlg::PreTranslateMessage  [sure] */

int __thiscall CControlSgDlg::PreTranslateMessage(CControlSgDlg *this,tagMSG *param_1)

{
  CControlSgDlg *pCVar1;
  int iVar2;
  
  if (param_1->message == 0x100) {
    switch(param_1->wParam) {
    case 0xd:
      pCVar1 = (CControlSgDlg *)CWnd::GetFocus();
      if (pCVar1 == this + 0x120) {
        OnDblclkTiming((int)this);
      }
      pCVar1 = (CControlSgDlg *)CWnd::GetFocus();
      if (pCVar1 == this + 0x60) {
        (**(code **)(*(int *)this + 0xcc))();
      }
      iVar2 = 1;
      break;
    default:
      goto switchD_00408313_caseD_e;
    case 0x1b:
      (**(code **)(*(int *)this + 0xcc))();
      iVar2 = 1;
      break;
    case 0x30:
    case 0x60:
      CListBox::SetCurSel((CListBox *)(this + 0x120),9);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x31:
    case 0x61:
      CListBox::SetCurSel((CListBox *)(this + 0x120),0);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x32:
    case 0x62:
      CListBox::SetCurSel((CListBox *)(this + 0x120),1);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x33:
    case 99:
      CListBox::SetCurSel((CListBox *)(this + 0x120),2);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x34:
    case 100:
      CListBox::SetCurSel((CListBox *)(this + 0x120),3);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x35:
    case 0x65:
      CListBox::SetCurSel((CListBox *)(this + 0x120),4);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x36:
    case 0x66:
      CListBox::SetCurSel((CListBox *)(this + 0x120),5);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x37:
    case 0x67:
      CListBox::SetCurSel((CListBox *)(this + 0x120),6);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x38:
    case 0x68:
      CListBox::SetCurSel((CListBox *)(this + 0x120),7);
      OnDblclkTiming((int)this);
      iVar2 = 1;
      break;
    case 0x39:
    case 0x69:
      CListBox::SetCurSel((CListBox *)(this + 0x120),8);
      OnDblclkTiming((int)this);
      iVar2 = 1;
    }
  }
  else {
switchD_00408313_caseD_e:
    iVar2 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
  }
  return iVar2;
}

