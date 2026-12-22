// ShowSignalInfo @ 004133da  block .text  size 998

/* NAMES.md: CFactPresetDlg::ShowSignalInfo  [likely] */

void __fastcall CFactPresetDlg::ShowSignalInfo(int param_1)

{
  char *pcVar1;
  CString *this;
  CString *this_00;
  CString *this_01;
  uint local_2c;
  short local_28;
  int local_24;
  ushort local_20;
  CString local_1c [4];
  float local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b7f1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_1c);
  local_8 = 0;
  local_24 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2e),&local_2c,1);
  local_20 = (ushort)local_2c & 1;
  local_28 = (short)((int)(local_2c & 2) >> 1);
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2e));
  if (*pcVar1 == '#') {
    local_14 = (short)((int)(local_2c & 0x3c) >> 2);
    if (local_14 == 0) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),s_Sync_G_00459df4);
    }
    else if (local_14 == 2) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),&DAT_00459dec);
    }
    else if (local_14 == 10) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),&DAT_00459de8);
    }
  }
  else {
    local_14 = (short)((int)(local_2c & 0xc) >> 2);
    if (local_14 == 0) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),&DAT_00459dfc);
    }
    else if (local_14 == 2) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),&DAT_00459e00);
    }
    else if (local_14 == 3) {
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0x224),s_Sync_G_00459e08);
    }
  }
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2a));
  CString::operator=(local_1c,pcVar1);
  local_24 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2a),&local_2c,1);
  local_18 = (float)(int)local_2c / 10.0;
  CString::Format(this,(char *)local_1c);
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2a));
  if (*pcVar1 == '#') {
    if (local_20 == 0) {
      CString::Format(this_00,(char *)local_1c);
    }
    else {
      CString::Format(local_1c,(char *)local_1c);
    }
  }
  else if (local_20 == 0) {
    CString::Format(this_00,(char *)local_1c);
  }
  else {
    CString::Format(local_1c,(char *)local_1c);
  }
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x724),pcVar1);
  local_24 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2c),&local_2c,1);
  local_18 = (float)(int)local_2c / 100.0;
  CString::Format(this_01,(char *)local_1c);
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2c));
  if (*pcVar1 == '#') {
    if ((CString *)(int)local_28 == (CString *)0x0) {
      CString::Format((CString *)0x0,(char *)local_1c);
    }
    else {
      CString::Format((CString *)(int)local_28,(char *)local_1c);
    }
  }
  else if ((CString *)(int)local_28 == (CString *)0x0) {
    CString::Format((CString *)0x0,(char *)local_1c);
  }
  else {
    CString::Format((CString *)(int)local_28,(char *)local_1c);
  }
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x764),pcVar1);
  local_24 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x32),&local_2c,1);
  DAT_0045fbc0 = SUB42((CString *)(local_2c + 1),0);
  CString::Format((CString *)(local_2c + 1),(char *)local_1c);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x7a4),pcVar1);
  local_8 = 0xffffffff;
  CString::~CString(local_1c);
  ExceptionList = local_10;
  return;
}

