// ~CDownloadTimingDlg @ 0040b720  block .text  size 129

/* NAMES.md: CDownloadTimingDlg::~CDownloadTimingDlg  [sure] */

void __fastcall CDownloadTimingDlg::~CDownloadTimingDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044acc3;
  local_10 = ExceptionList;
  local_8 = 3;
  ExceptionList = &local_10;
  CButton::~CButton((CButton *)(param_1 + 0x120));
  local_8._0_1_ = 2;
  CButton::~CButton((CButton *)(param_1 + 0xe0));
  local_8._0_1_ = 1;
  CListBox::~CListBox((CListBox *)(param_1 + 0xa0));
  local_8 = (uint)local_8._1_3_ << 8;
  CProgressCtrl::~CProgressCtrl((CProgressCtrl *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

