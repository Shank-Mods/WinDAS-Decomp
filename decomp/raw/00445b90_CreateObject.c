// CreateObject @ 00445b90  block .text  size 103

/* NAMES.md: CWINDASView::CreateObject  [likely] */

CFormView * CWINDASView::CreateObject(void)

{
  CFormView *pCVar1;
  CFormView *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e45a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  pCVar1 = (CFormView *)FUN_00406d60(0x1c4);
  local_8 = 0;
  if (pCVar1 == (CFormView *)0x0) {
    local_1c = (CFormView *)0x0;
  }
  else {
    local_1c = CWINDASView(pCVar1);
  }
  ExceptionList = local_10;
  return local_1c;
}

