// ~CAboutDlg @ 004440e2  block .text  size 226

/* NAMES.md: CAboutDlg::~CAboutDlg  [sure] */

void __fastcall CAboutDlg::~CAboutDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044e1e9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 7;
  free(*(void **)(param_1 + 0x60));
  CStatic::~CStatic((CStatic *)(param_1 + 0x224));
  local_8._0_1_ = 6;
  CStatic::~CStatic((CStatic *)(param_1 + 0x1e4));
  local_8._0_1_ = 5;
  CButton::~CButton((CButton *)(param_1 + 0x1a4));
  local_8._0_1_ = 4;
  CButton::~CButton((CButton *)(param_1 + 0x164));
  local_8._0_1_ = 3;
  CStatic::~CStatic((CStatic *)(param_1 + 0x124));
  local_8._0_1_ = 2;
  CStatic::~CStatic((CStatic *)(param_1 + 0xe4));
  local_8._0_1_ = 1;
  CStatic::~CStatic((CStatic *)(param_1 + 0xa4));
  local_8 = (uint)local_8._1_3_ << 8;
  CStatic::~CStatic((CStatic *)(param_1 + 100));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

