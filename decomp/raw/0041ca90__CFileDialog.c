// ~CFileDialog @ 0041ca90  block .text  size 78

/* NAMES.md: CFileDialog::~CFileDialog  [likely] */

void __thiscall CFileDialog::~CFileDialog(CFileDialog *this)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044c319;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  CString::~CString((CString *)(this + 0xb0));
  local_8 = 0xffffffff;
  CCommonDialog::~CCommonDialog((CDialog *)this);
  ExceptionList = local_10;
  return;
}

