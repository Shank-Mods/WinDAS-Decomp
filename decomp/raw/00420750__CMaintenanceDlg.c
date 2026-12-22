// ~CMaintenanceDlg @ 00420750  block .text  size 453

/* NAMES.md: CMaintenanceDlg::~CMaintenanceDlg  [sure] */

void __fastcall CMaintenanceDlg::~CMaintenanceDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044c736;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 6;
  if (DAT_0045fe7c != (int *)0x0) {
    (**(code **)(*DAT_0045fe7c + 4))(1);
  }
  if (DAT_0045fe78 != (int *)0x0) {
    (**(code **)(*DAT_0045fe78 + 4))(1);
  }
  if (DAT_0045fe74 != (int *)0x0) {
    (**(code **)(*DAT_0045fe74 + 4))(1);
  }
  if (DAT_0045fe70 != (int *)0x0) {
    (**(code **)(*DAT_0045fe70 + 4))(1);
  }
  if (DAT_0045fe6c != (int *)0x0) {
    (**(code **)(*DAT_0045fe6c + 4))(1);
  }
  if (DAT_0045fe68 != (int *)0x0) {
    (**(code **)(*DAT_0045fe68 + 4))(1);
  }
  local_8._0_1_ = 5;
  CButton::~CButton((CButton *)(param_1 + 0x1a0));
  local_8._0_1_ = 4;
  CButton::~CButton((CButton *)(param_1 + 0x160));
  local_8._0_1_ = 3;
  CButton::~CButton((CButton *)(param_1 + 0x120));
  local_8._0_1_ = 2;
  CStatic::~CStatic((CStatic *)(param_1 + 0xe0));
  local_8._0_1_ = 1;
  CStatic::~CStatic((CStatic *)(param_1 + 0xa0));
  local_8 = (uint)local_8._1_3_ << 8;
  CStatic::~CStatic((CStatic *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

