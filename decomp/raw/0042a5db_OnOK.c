// OnOK @ 0042a5db  block .text  size 142

/* NAMES.md: CPasswordDlg::OnOK  [sure] */

void __fastcall CPasswordDlg::OnOK(CDialog *param_1)

{
  bool bVar1;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cf8f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CString::operator=(local_14,&DAT_0045ff1c);
  CWnd::GetWindowTextA((CWnd *)(param_1 + 100),local_14);
  bVar1 = operator((uchar *)s_GET_ETI_0045b518,local_14);
  if (bVar1) {
    *(undefined2 *)(param_1 + 0x60) = 1;
  }
  CDialog::OnOK(param_1);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

