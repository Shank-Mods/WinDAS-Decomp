// OnSave @ 00413d98  block .text  size 203

/* NAMES.md: CFactPresetDlg::OnSave  [sure] */

void __fastcall CFactPresetDlg::OnSave(int param_1)

{
  BOOL BVar1;
  tagMSG local_24;
  int local_8;
  
  if (DAT_004605d0 != -1) {
    local_8 = 0;
    g_focusState = 9;
    g_curItem = 0xffff;
    CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
    CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x16),local_8,1);
    ReadAllValues();
    DAT_004605d4 = 0;
    if (DAT_0045fbf4 == 0) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0x124),5);
    }
    do {
      BVar1 = PeekMessageA(&local_24,(HWND)0x0,0x100,0x108,1);
    } while (BVar1 != 0);
  }
  return;
}

