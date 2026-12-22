// ~CConfigDlg @ 004060f7  block .text  size 417

/* NAMES.md: CConfigDlg::~CConfigDlg  [sure] */

void __fastcall CConfigDlg::~CConfigDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044a3da;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 4;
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
  local_8._0_1_ = 3;
  CComboBox::~CComboBox((CComboBox *)(param_1 + 0x120));
  local_8._0_1_ = 2;
  CComboBox::~CComboBox((CComboBox *)(param_1 + 0xe0));
  local_8._0_1_ = 1;
  CComboBox::~CComboBox((CComboBox *)(param_1 + 0xa0));
  local_8 = (uint)local_8._1_3_ << 8;
  CComboBox::~CComboBox((CComboBox *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

