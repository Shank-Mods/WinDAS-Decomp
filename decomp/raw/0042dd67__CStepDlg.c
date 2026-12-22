// ~CStepDlg @ 0042dd67  block .text  size 1498

/* NAMES.md: CStepDlg::~CStepDlg  [likely] */

void __fastcall CStepDlg::~CStepDlg(CDialog *param_1)

{
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044d53a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 6;
  for (local_14 = 0; local_14 < 5; local_14 = local_14 + 1) {
    if (*(int **)(param_1 + local_14 * 4 + 0x60) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0x60) + 4))(1);
    }
    if (*(int **)(param_1 + local_14 * 4 + 0x74) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0x74) + 4))(1);
    }
  }
  for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
    if (*(int **)(param_1 + local_14 * 4 + 0x88) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0x88) + 4))(1);
    }
    if (*(int **)(param_1 + local_14 * 4 + 0xa8) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0xa8) + 4))(1);
    }
    if (*(int **)(param_1 + local_14 * 4 + 200) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 200) + 4))(1);
    }
  }
  for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
    if (*(int **)(param_1 + local_14 * 4 + 0xe8) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0xe8) + 4))(1);
    }
    if (*(int **)(param_1 + local_14 * 4 + 0x108) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + local_14 * 4 + 0x108) + 4))(1);
    }
  }
  g_bProcOpen = 0;
  CGdiObject::DeleteObject((CGdiObject *)&g_stepFonts);
  CGdiObject::DeleteObject((CGdiObject *)&DAT_004602d0);
  CGdiObject::DeleteObject((CGdiObject *)&DAT_004602c8);
  CGdiObject::DeleteObject((CGdiObject *)&DAT_004602c0);
  CGdiObject::DeleteObject((CGdiObject *)&DAT_004602b8);
  CGdiObject::DeleteObject((CGdiObject *)&g_fontStepBig);
  if (DAT_00460070 != (int *)0x0) {
    (**(code **)(*DAT_00460070 + 4))(1);
  }
  if (DAT_0046006c != (int *)0x0) {
    (**(code **)(*DAT_0046006c + 4))(1);
  }
  if (DAT_00460068 != (int *)0x0) {
    (**(code **)(*DAT_00460068 + 4))(1);
  }
  if (DAT_00460064 != (int *)0x0) {
    (**(code **)(*DAT_00460064 + 4))(1);
  }
  if (DAT_00460060 != (int *)0x0) {
    (**(code **)(*DAT_00460060 + 4))(1);
  }
  if (DAT_0046005c != (int *)0x0) {
    (**(code **)(*DAT_0046005c + 4))(1);
  }
  if (DAT_00460058 != (int *)0x0) {
    (**(code **)(*DAT_00460058 + 4))(1);
  }
  if (*(int **)(param_1 + 300) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 300) + 4))(1);
  }
  if (*(int **)(param_1 + 0x130) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x130) + 4))(1);
  }
  if (*(int **)(param_1 + 0x134) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x134) + 4))(1);
  }
  (**(code **)(**(int **)(param_1 + 0x128) + 0x60))();
  if (*(int **)(param_1 + 0x128) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x128) + 4))(1);
  }
  local_8._0_1_ = 5;
  CButton::~CButton((CButton *)(param_1 + 0x846c));
  local_8._0_1_ = 4;
  CStatic::~CStatic((CStatic *)(param_1 + 0x842c));
  local_8._0_1_ = 3;
  CListBox::~CListBox((CListBox *)(param_1 + 0x83ec));
  local_8._0_1_ = 2;
  CStatic::~CStatic((CStatic *)(param_1 + 0x83ac));
  local_8._0_1_ = 1;
  CEdit::~CEdit((CEdit *)(param_1 + 0x836c));
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString((CString *)(param_1 + 0x8364));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

