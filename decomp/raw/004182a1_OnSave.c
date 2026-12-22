// OnSave @ 004182a1  block .text  size 176

/* NAMES.md: CFactPresetSimpleDlg::OnSave  [sure] */

void __fastcall CFactPresetSimpleDlg::OnSave(int param_1)

{
  BOOL BVar1;
  tagMSG local_24;
  int local_8;
  
  local_8 = 0;
  g_focusState = 9;
  g_curItem = 0xffff;
  CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsItems + 0x16),local_8,1);
  ReadAllValues(param_1);
  DAT_004605d4 = 0;
  if (*(short *)(param_1 + 0xa5a) == 0) {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),5);
  }
  do {
    BVar1 = PeekMessageA(&local_24,(HWND)0x0,0x100,0x108,1);
  } while (BVar1 != 0);
  return;
}

