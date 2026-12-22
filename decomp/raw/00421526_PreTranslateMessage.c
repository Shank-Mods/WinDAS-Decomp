// PreTranslateMessage @ 00421526  block .text  size 77

/* NAMES.md: CMaintenanceDlg::PreTranslateMessage  [sure] */

int __thiscall CMaintenanceDlg::PreTranslateMessage(CMaintenanceDlg *this,tagMSG *param_1)

{
  int iVar1;
  
  if ((param_1->message == 0x100) && (param_1->wParam == 0x1b)) {
    (**(code **)(*(int *)this + 0xcc))();
    iVar1 = 1;
  }
  else {
    iVar1 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
  }
  return iVar1;
}

