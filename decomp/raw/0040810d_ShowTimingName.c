// ShowTimingName @ 0040810d  block .text  size 147

/* NAMES.md: CControlSgDlg::ShowTimingName  [guess] */

void CControlSgDlg::ShowTimingName(void)

{
  char *pcVar1;
  CString local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a708;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CString::CString(local_18);
  local_8._0_1_ = 1;
  CString::Format(local_14,(char *)local_14);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0xe0),pcVar1);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_18);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

