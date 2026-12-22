// ~CDcnvPointDlg @ 0040ad70  block .text  size 129

/* NAMES.md: CDcnvPointDlg::~CDcnvPointDlg  [sure] */

void __fastcall CDcnvPointDlg::~CDcnvPointDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044ac13;
  local_10 = ExceptionList;
  local_8 = 3;
  ExceptionList = &local_10;
  CMSFlexGrid::~CMSFlexGrid((CWnd *)(param_1 + 0x124));
  local_8._0_1_ = 2;
  CButton::~CButton((CButton *)(param_1 + 0xe4));
  local_8._0_1_ = 1;
  CButton::~CButton((CButton *)(param_1 + 0xa4));
  local_8 = (uint)local_8._1_3_ << 8;
  CButton::~CButton((CButton *)(param_1 + 100));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

