// ~CMainFrame @ 0041cd18  block .text  size 154

/* NAMES.md: CMainFrame::~CMainFrame  [sure] */

void __fastcall CMainFrame::~CMainFrame(CFrameWnd *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044c3ab;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 2;
  if (*(int *)(param_1 + 0xc0) != 0) {
    free(*(void **)(param_1 + 0xc0));
  }
  CToolBar::~CToolBar((CToolBar *)(param_1 + 0x14c));
  local_8._0_1_ = 1;
  CStatusBar::~CStatusBar((CStatusBar *)(param_1 + 0xcc));
  local_8 = (uint)local_8._1_3_ << 8;
  CHelpTextFile::~CHelpTextFile((undefined4 *)(param_1 + 0xc4));
  local_8 = 0xffffffff;
  CFrameWnd::~CFrameWnd(param_1);
  ExceptionList = local_10;
  return;
}

