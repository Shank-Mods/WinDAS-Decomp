// CreateObject @ 0041cb00  block .text  size 103

/* NAMES.md: CMainFrame::CreateObject  [likely] */

CFrameWnd * CMainFrame::CreateObject(void)

{
  CFrameWnd *pCVar1;
  CFrameWnd *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c33a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  pCVar1 = (CFrameWnd *)FUN_00406d60(0x1ec);
  local_8 = 0;
  if (pCVar1 == (CFrameWnd *)0x0) {
    local_1c = (CFrameWnd *)0x0;
  }
  else {
    local_1c = CMainFrame(pCVar1);
  }
  ExceptionList = local_10;
  return local_1c;
}

