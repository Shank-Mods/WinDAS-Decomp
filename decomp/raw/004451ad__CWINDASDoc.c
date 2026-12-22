// ~CWINDASDoc @ 004451ad  block .text  size 347

/* NAMES.md: CWINDASDoc::~CWINDASDoc  [sure] */

void __fastcall CWINDASDoc::~CWINDASDoc(CDocument *param_1)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044e372;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 4;
  if (*(undefined4 **)(param_1 + 0x54) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 0x54))(1);
  }
  if (*(undefined4 **)(param_1 + 0x60) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 0x60))(1);
  }
  if (*(undefined4 **)(param_1 + 0x5c) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 0x5c))(1);
  }
  if (*(undefined4 **)(param_1 + 0x58) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 0x58))(1);
  }
  CSgCtrl::CSgCtrl(&local_14);
  local_8._0_1_ = 5;
  CSgCtrl::SgClose(&local_14);
  local_8._0_1_ = 4;
  CSgCtrl::~CSgCtrl(&local_14);
  local_8._0_1_ = 3;
  CString::~CString((CString *)(param_1 + 0x74));
  local_8._0_1_ = 2;
  CString::~CString((CString *)(param_1 + 0x70));
  local_8._0_1_ = 1;
  CString::~CString((CString *)(param_1 + 0x6c));
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString((CString *)(param_1 + 0x68));
  local_8 = 0xffffffff;
  CDocument::~CDocument(param_1);
  ExceptionList = local_10;
  return;
}

