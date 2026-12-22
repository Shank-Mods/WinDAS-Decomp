// ~CUmtInitDlg @ 0041da60  block .text  size 93

/* NAMES.md: CUmtInitDlg::~CUmtInitDlg  [sure] */

void __thiscall CUmtInitDlg::~CUmtInitDlg(CUmtInitDlg *this)

{
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_0044c5a5;
  local_10 = ExceptionList;
  local_8 = 1;
  ExceptionList = &local_10;
  CProgressCtrl::~CProgressCtrl((CProgressCtrl *)(this + 0xa0));
  local_8 = local_8 & 0xffffff00;
  CButton::~CButton((CButton *)(this + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog((CDialog *)this);
  ExceptionList = local_10;
  return;
}

