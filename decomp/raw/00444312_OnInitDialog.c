// OnInitDialog @ 00444312  block .text  size 333

/* NAMES.md: CAboutDlg::OnInitDialog  [sure] */

undefined4 __fastcall CAboutDlg::OnInitDialog(CDialog *param_1)

{
  void *pvVar1;
  char *pcVar2;
  CString local_1c [4];
  undefined4 local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e21b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CReleaseFile::CReleaseFile(&local_18);
  local_8 = 0;
  CString::CString(local_1c);
  local_8._0_1_ = 1;
  local_14 = GetReleaseCount(1);
  pvVar1 = calloc(0x33,(int)local_14);
  *(void **)(param_1 + 0x60) = pvVar1;
  ReadReleaseRecords(*(void **)(param_1 + 0x60),1,local_14);
  CString::operator=(local_1c,s_WinDAS_Version_0045f528);
  CString::operator+=(local_1c,(char *)(*(int *)(param_1 + 0x60) + (local_14 + -1) * 0x33));
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_1c);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0xa4),pcVar2);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x124),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x1e4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x1a4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x224),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x164),0);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_1c);
  local_8 = 0xffffffff;
  CReleaseFile::~CReleaseFile(&local_18);
  ExceptionList = local_10;
  return 1;
}

