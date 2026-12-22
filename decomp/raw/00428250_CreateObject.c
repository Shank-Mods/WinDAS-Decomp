// CreateObject @ 00428250  block .text  size 100

/* NAMES.md: CMSFlexGrid::CreateObject  [likely] */

CWnd * CMSFlexGrid::CreateObject(void)

{
  CWnd *pCVar1;
  CWnd *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ce2a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  pCVar1 = (CWnd *)FUN_00406d60(0x40);
  local_8 = 0;
  if (pCVar1 == (CWnd *)0x0) {
    local_1c = (CWnd *)0x0;
  }
  else {
    local_1c = CMSFlexGrid(pCVar1);
  }
  ExceptionList = local_10;
  return local_1c;
}

