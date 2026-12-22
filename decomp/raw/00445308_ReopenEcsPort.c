// ReopenEcsPort @ 00445308  block .text  size 197

/* NAMES.md: CWINDASDoc::ReopenEcsPort  [likely] */

void __thiscall CWINDASDoc::ReopenEcsPort(CWINDASDoc *this,CString *param_1)

{
  CEcsMonitor *this_00;
  CString *pCVar1;
  CString aCStack_32 [2];
  undefined4 *local_30;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e387;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  if (*(undefined4 **)(this + 0x54) != (undefined4 *)0x0) {
    ExceptionList = &local_10;
    (**(code **)**(undefined4 **)(this + 0x54))();
  }
  this_00 = operator_new(0x85c);
  local_8 = 0;
  if (this_00 == (CEcsMonitor *)0x0) {
    local_30 = (undefined4 *)0x0;
  }
  else {
    local_30 = CEcsMonitor::CEcsMonitor(this_00,param_1);
  }
  local_8 = 0xffffffff;
  *(undefined4 **)(this + 0x54) = local_30;
  pCVar1 = (CString *)(this + 0x68);
  CString::CString(aCStack_32 + -6,pCVar1);
  LoadModel((CDocument *)this,SUB41(pCVar1,0));
  ExceptionList = local_10;
  return;
}

