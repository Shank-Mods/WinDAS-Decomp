// OnInitDialog @ 0040afa7  block .text  size 205

/* NAMES.md: CDownloadTimingDlg::OnInitDialog  [sure] */

undefined4 __fastcall CDownloadTimingDlg::OnInitDialog(CDialog *param_1)

{
  int iVar1;
  CString *this;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ac66;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  g_downloadListShown = 0;
  CProgressCtrl::SetRange((CProgressCtrl *)(param_1 + 0x60),0,100);
  CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0xe0),0);
  CString::CString(local_14);
  local_8 = 0;
  CListBox::ResetContent((int)(param_1 + 0xa0));
  CString::Format(this,(char *)local_14);
  iVar1 = FUN_00404940((undefined4 *)local_14);
  CListBox::InsertString((CListBox *)(iVar1 + 0xa0),0xffffffff,iVar1);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return 1;
}

