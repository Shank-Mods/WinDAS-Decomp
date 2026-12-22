// OnInitDialog @ 004073ce  block .text  size 383

/* NAMES.md: CControlSgDlg::OnInitDialog  [sure] */

undefined4 __fastcall CControlSgDlg::OnInitDialog(CWnd *param_1)

{
  char *pcVar1;
  undefined4 local_34;
  CWnd *local_30;
  int local_2c;
  CWnd *local_28;
  CWnd *local_24;
  int local_20;
  undefined4 local_1c [2];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a538;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog((CDialog *)param_1);
  CGlobals::CGlobals(local_1c);
  local_8 = 0;
  CSgModeGuard::CSgModeGuard(&local_34);
  local_8._0_1_ = 1;
  pcVar1 = (char *)FUN_00404940(&g_strModelName);
  CWnd::SetWindowTextA(param_1 + 0xa0,pcVar1);
  CString::CString(local_14);
  local_8 = CONCAT31(local_8._1_3_,2);
  MdlEnterSgMode(1);
  CListBox::ResetContent((int)(param_1 + 0x120));
  local_2c = (int)*(short *)(g_mdlBlock + 0x10);
  for (local_20 = 0; local_20 < local_2c; local_20 = local_20 + 1) {
    CString::Format((CString *)(local_20 + 1),(char *)local_14);
    param_1 = (CWnd *)FUN_00404940((undefined4 *)local_14);
    CListBox::InsertString((CListBox *)(param_1 + 0x120),0xffffffff,(LPARAM)param_1);
  }
  DAT_004605d0 = 0xffffffff;
  local_24 = CWnd::GetDlgItem(param_1,0x427);
  CButton::SetCheck((CButton *)local_24,1);
  local_28 = CWnd::GetDlgItem(param_1,0x433);
  CButton::SetCheck((CButton *)local_28,1);
  local_30 = CWnd::GetDlgItem(param_1,0x43a);
  CButton::SetCheck((CButton *)local_30,1);
  local_8._0_1_ = 1;
  CString::~CString(local_14);
  local_8 = (uint)local_8._1_3_ << 8;
  CSgModeGuard::~CSgModeGuard(&local_34);
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_1c);
  ExceptionList = local_10;
  return 1;
}

