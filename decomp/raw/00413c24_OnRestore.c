// OnRestore @ 00413c24  block .text  size 372

/* NAMES.md: CFactPresetDlg::OnRestore  [sure] */

void __fastcall CFactPresetDlg::OnRestore(CCmdTarget *param_1)

{
  BOOL BVar1;
  tagMSG local_3c;
  undefined4 local_20 [2];
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b832;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_20);
  local_8 = 0;
  if (DAT_004605d0 == -1) {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_20);
  }
  else {
    CCmdTarget::BeginWaitCursor(param_1);
    local_18 = 0;
    g_focusState = 10;
    g_curItem = 0xffff;
    CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
    g_curItem = 0xffff;
    RefreshValues();
    CString::CString(local_14);
    local_8 = CONCAT31(local_8._1_3_,1);
    CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x1a),local_18,1);
    if (g_ecsType == 2) {
      MonitorPowerOff();
      Sleep(1000);
      MonitorPowerOn();
      Sleep(1000);
    }
    ReadAllValues();
    DAT_004605d4 = 0;
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),5);
    do {
      BVar1 = PeekMessageA(&local_3c,(HWND)0x0,0x100,0x108,1);
    } while (BVar1 != 0);
    CCmdTarget::EndWaitCursor(param_1);
    local_8 = local_8 & 0xffffff00;
    CString::~CString(local_14);
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_20);
  }
  ExceptionList = local_10;
  return;
}

