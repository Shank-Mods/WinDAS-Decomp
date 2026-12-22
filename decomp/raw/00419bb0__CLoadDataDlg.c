// ~CLoadDataDlg @ 00419bb0  block .text  size 453

/* NAMES.md: CLoadDataDlg::~CLoadDataDlg  [sure] */

void __fastcall CLoadDataDlg::~CLoadDataDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044c166;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 6;
  if (g_brush1 != (int *)0x0) {
    (**(code **)(*g_brush1 + 4))(1);
  }
  if (DAT_0046057c != (int *)0x0) {
    (**(code **)(*DAT_0046057c + 4))(1);
  }
  if (DAT_00460578 != (int *)0x0) {
    (**(code **)(*DAT_00460578 + 4))(1);
  }
  if (g_brush2 != (int *)0x0) {
    (**(code **)(*g_brush2 + 4))(1);
  }
  if (DAT_00460570 != (int *)0x0) {
    (**(code **)(*DAT_00460570 + 4))(1);
  }
  if (DAT_0046056c != (int *)0x0) {
    (**(code **)(*DAT_0046056c + 4))(1);
  }
  local_8._0_1_ = 5;
  CFile::~CFile((CFile *)(param_1 + 0x1a0));
  local_8._0_1_ = 4;
  CListBox::~CListBox((CListBox *)(param_1 + 0x160));
  local_8._0_1_ = 3;
  CProgressCtrl::~CProgressCtrl((CProgressCtrl *)(param_1 + 0x120));
  local_8._0_1_ = 2;
  CStatic::~CStatic((CStatic *)(param_1 + 0xe0));
  local_8._0_1_ = 1;
  CButton::~CButton((CButton *)(param_1 + 0xa0));
  local_8 = (uint)local_8._1_3_ << 8;
  CButton::~CButton((CButton *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

