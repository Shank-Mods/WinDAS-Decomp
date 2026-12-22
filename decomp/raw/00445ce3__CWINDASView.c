// ~CWINDASView @ 00445ce3  block .text  size 159

/* NAMES.md: CWINDASView::~CWINDASView  [sure] */

void __fastcall CWINDASView::~CWINDASView(CScrollView *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044e4f8;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 4;
  CStatic::~CStatic((CStatic *)(param_1 + 0x180));
  local_8._0_1_ = 3;
  CStatic::~CStatic((CStatic *)(param_1 + 0x140));
  local_8._0_1_ = 2;
  CStatic::~CStatic((CStatic *)(param_1 + 0x100));
  local_8._0_1_ = 1;
  CStatic::~CStatic((CStatic *)(param_1 + 0xc0));
  local_8 = (uint)local_8._1_3_ << 8;
  CAnimateCtrl::~CAnimateCtrl((CAnimateCtrl *)(param_1 + 0x80));
  local_8 = 0xffffffff;
  CFormView::~CFormView(param_1);
  ExceptionList = local_10;
  return;
}

