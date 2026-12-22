// CWINDASView @ 00445c2b  block .text  size 184

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CWINDASView::CWINDASView  [sure] */

CFormView * __fastcall CWINDASView::CWINDASView(CFormView *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e4a9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CFormView::CFormView(param_1,0x65);
  local_8 = 0;
  CAnimateCtrl::CAnimateCtrl((CWnd *)(param_1 + 0x80));
  local_8._0_1_ = 1;
  CStatic::CStatic((CWnd *)(param_1 + 0xc0));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(param_1 + 0x100));
  local_8._0_1_ = 3;
  CStatic::CStatic((CWnd *)(param_1 + 0x140));
  local_8 = CONCAT31(local_8._1_3_,4);
  CStatic::CStatic((CWnd *)(param_1 + 0x180));
  *(undefined ***)param_1 = &vftable;
  *(CFormView **)(param_1 + 0x1c0) = param_1;
  _DAT_004607c0 = param_1;
  ExceptionList = local_10;
  return param_1;
}

