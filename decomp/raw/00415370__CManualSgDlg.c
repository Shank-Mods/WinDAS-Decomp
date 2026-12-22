// ~CManualSgDlg @ 00415370  block .text  size 75

/* NAMES.md: CManualSgDlg::~CManualSgDlg  [likely] */

void __fastcall CManualSgDlg::~CManualSgDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044b889;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CMSFlexGrid::~CMSFlexGrid((CWnd *)(param_1 + 0x60));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

