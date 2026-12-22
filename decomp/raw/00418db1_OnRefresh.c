// OnRefresh @ 00418db1  block .text  size 165

/* NAMES.md: CFailureDlg::OnRefresh  [sure] */

void __fastcall CFailureDlg::OnRefresh(CCmdTarget *param_1)

{
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bf7d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  ClearFailures((int)param_1);
  CCmdTarget::BeginWaitCursor(param_1);
  MonitorPowerOff();
  Sleep(1000);
  MonitorPowerOn();
  Sleep(2000);
  ReadFailures();
  CListBox::InsertString((CListBox *)(param_1 + 0xa0),0xffffffff,0x459f9c);
  CCmdTarget::EndWaitCursor(param_1);
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return;
}

