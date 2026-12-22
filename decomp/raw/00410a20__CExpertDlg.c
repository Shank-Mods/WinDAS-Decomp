// ~CExpertDlg @ 00410a20  block .text  size 255

/* NAMES.md: CExpertDlg::~CExpertDlg  [sure] */

void __fastcall CExpertDlg::~CExpertDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044b13c;
  local_10 = ExceptionList;
  local_8 = 10;
  ExceptionList = &local_10;
  CMSFlexGrid::~CMSFlexGrid((CWnd *)(param_1 + 0x2e0));
  local_8._0_1_ = 9;
  CButton::~CButton((CButton *)(param_1 + 0x2a0));
  local_8._0_1_ = 8;
  CButton::~CButton((CButton *)(param_1 + 0x260));
  local_8._0_1_ = 7;
  CButton::~CButton((CButton *)(param_1 + 0x220));
  local_8._0_1_ = 6;
  CButton::~CButton((CButton *)(param_1 + 0x1e0));
  local_8._0_1_ = 5;
  CButton::~CButton((CButton *)(param_1 + 0x1a0));
  local_8._0_1_ = 4;
  CButton::~CButton((CButton *)(param_1 + 0x160));
  local_8._0_1_ = 3;
  CButton::~CButton((CButton *)(param_1 + 0x120));
  local_8._0_1_ = 2;
  CButton::~CButton((CButton *)(param_1 + 0xe0));
  local_8._0_1_ = 1;
  CButton::~CButton((CButton *)(param_1 + 0xa0));
  local_8 = (uint)local_8._1_3_ << 8;
  CStatic::~CStatic((CStatic *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

