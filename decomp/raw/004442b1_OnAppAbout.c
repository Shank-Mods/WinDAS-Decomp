// OnAppAbout @ 004442b1  block .text  size 97

/* NAMES.md: CWINDASApp::OnAppAbout  [sure] */

void CWINDASApp::OnAppAbout(void)

{
  CDialog local_274 [612];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e1ff;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CAboutDlg::CAboutDlg(local_274);
  local_8 = 0;
  CDialog::DoModal(local_274);
  local_8 = 0xffffffff;
  CAboutDlg::~CAboutDlg(local_274);
  ExceptionList = local_10;
  return;
}

