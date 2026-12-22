// PreTranslateMessage @ 0042460c  block .text  size 178

/* NAMES.md: CModelSelDlg::PreTranslateMessage  [sure] */

int __thiscall CModelSelDlg::PreTranslateMessage(CModelSelDlg *this,tagMSG *param_1)

{
  CModelSelDlg *pCVar1;
  int iVar2;
  
  if (param_1->message == 0x100) {
    switch(param_1->wParam) {
    case 9:
    case 0x21:
    case 0x22:
    case 0x26:
    case 0x28:
      goto LAB_004246ac;
    default:
      iVar2 = 1;
      break;
    case 0xd:
      pCVar1 = (CModelSelDlg *)CWnd::GetFocus();
      if (pCVar1 == this + 0x120) {
        OnDblClickGrid((int)this);
      }
      else {
        (**(code **)(*(int *)this + 0xcc))();
      }
      iVar2 = 1;
      break;
    case 0x1b:
      (**(code **)(*(int *)this + 0xd0))();
      iVar2 = 1;
      break;
    case 0x23:
      iVar2 = 1;
      break;
    case 0x24:
      iVar2 = 1;
    }
  }
  else {
LAB_004246ac:
    iVar2 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
  }
  return iVar2;
}

