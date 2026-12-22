// ~CProcSelDlg @ 0042aa01  block .text  size 373

/* NAMES.md: CProcSelDlg::~CProcSelDlg  [sure] */

void __fastcall CProcSelDlg::~CProcSelDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_0044d010;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 1;
  CGdiObject::DeleteObject((CGdiObject *)&g_fontProcSel);
  if (DAT_00460038 != (int *)0x0) {
    (**(code **)(*DAT_00460038 + 4))(1);
  }
  if (DAT_00460034 != (int *)0x0) {
    (**(code **)(*DAT_00460034 + 4))(1);
  }
  if (DAT_00460030 != (int *)0x0) {
    (**(code **)(*DAT_00460030 + 4))(1);
  }
  if (DAT_0046002c != (int *)0x0) {
    (**(code **)(*DAT_0046002c + 4))(1);
  }
  if (DAT_00460028 != (int *)0x0) {
    (**(code **)(*DAT_00460028 + 4))(1);
  }
  if (DAT_00460024 != (int *)0x0) {
    (**(code **)(*DAT_00460024 + 4))(1);
  }
  local_8 = local_8 & 0xffffff00;
  CListBox::~CListBox((CListBox *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

