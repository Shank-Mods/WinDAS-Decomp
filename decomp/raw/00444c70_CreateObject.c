// CreateObject @ 00444c70  block .text  size 100

/* NAMES.md: CWINDASDoc::CreateObject  [likely] */

CDocument * CWINDASDoc::CreateObject(void)

{
  CDocument *pCVar1;
  CDocument *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e28a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  pCVar1 = (CDocument *)FUN_00406d60(0x78);
  local_8 = 0;
  if (pCVar1 == (CDocument *)0x0) {
    local_1c = (CDocument *)0x0;
  }
  else {
    local_1c = CWINDASDoc(pCVar1);
  }
  ExceptionList = local_10;
  return local_1c;
}

