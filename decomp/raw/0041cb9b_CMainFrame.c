// CMainFrame @ 0041cb9b  block .text  size 381

/* NAMES.md: CMainFrame::CMainFrame  [likely] */

CFrameWnd * __fastcall CMainFrame::CMainFrame(CFrameWnd *param_1)

{
  uint uVar1;
  void *pvVar2;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [3];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c37a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFrameWnd::CFrameWnd(param_1);
  local_8 = 0;
  CHelpTextFile::CHelpTextFile((undefined4 *)(param_1 + 0xc4));
  local_8._0_1_ = 1;
  CStatusBar::CStatusBar((CStatusBar *)(param_1 + 0xcc));
  local_8._0_1_ = 2;
  CToolBar::CToolBar((CToolBar *)(param_1 + 0x14c));
  local_8 = CONCAT31(local_8._1_3_,3);
  *(undefined ***)param_1 = &vftable;
  local_1c[2] = HASP_PASS1;
  local_1c[1] = HASP_PASS2;
  HaspSeed(0,HASP_PASS2,2,0x4e23,0,HASP_PASS1,HASP_PASS2,local_1c,&local_20,&local_24,&local_28);
  local_28 = local_1c[0] + local_24;
  DAT_00460588 = (short)((local_20 / 0x1de2) * 0xde >> 4) + -0x10;
  uVar1 = CHelpTextFile::GetCount(1);
  *(short *)(param_1 + 200) = (short)uVar1;
  if (*(short *)(param_1 + 200) < 1) {
    *(undefined4 *)(param_1 + 0xc0) = 0;
  }
  else {
    pvVar2 = calloc((int)*(short *)(param_1 + 200),0x96);
    *(void **)(param_1 + 0xc0) = pvVar2;
    CHelpTextFile::Read(*(int *)(param_1 + 0xc0),*(short *)(param_1 + 200),1);
  }
  ExceptionList = local_10;
  return param_1;
}

