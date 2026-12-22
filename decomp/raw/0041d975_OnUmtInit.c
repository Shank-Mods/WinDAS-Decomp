// OnUmtInit @ 0041d975  block .text  size 99

/* NAMES.md: CMainFrame::OnUmtInit  [sure] */

void CMainFrame::OnUmtInit(void)

{
  CUmtInitDlg local_f0 [224];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c57b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CUmtInitDlg::CUmtInitDlg(local_f0,(CWnd *)0x0);
  local_8 = 0;
  CDialog::DoModal((CDialog *)local_f0);
  local_8 = 0xffffffff;
  CUmtInitDlg::~CUmtInitDlg(local_f0);
  ExceptionList = local_10;
  return;
}

