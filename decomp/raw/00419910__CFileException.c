// ~CFileException @ 00419910  block .text  size 84

/* NAMES.md: CFileException::~CFileException  [likely] */

void __fastcall CFileException::~CFileException(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0044c049;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &PTR_LAB_00451064;
  local_8 = 0;
  CString::~CString((CString *)(param_1 + 4));
  local_8 = 0xffffffff;
  CException::~CException(param_1);
  ExceptionList = local_10;
  return;
}

