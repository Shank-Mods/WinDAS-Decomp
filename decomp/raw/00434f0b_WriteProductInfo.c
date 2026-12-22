// WriteProductInfo @ 00434f0b  block .text  size 512

/* NAMES.md: CStepDlg::WriteProductInfo  [likely] */

void __fastcall CStepDlg::WriteProductInfo(int param_1)

{
  char *pcVar1;
  short local_38 [2];
  CString local_34 [4];
  int local_30;
  char local_2c [12];
  int local_20;
  short local_1c [2];
  ushort local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d75a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_34);
  local_8 = 0;
  CWnd::GetWindowTextA(*(CWnd **)(param_1 + 300),local_34);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_34);
  strcpy(local_2c,pcVar1);
  sscanf(local_2c,&DAT_0045ccb4,local_1c);
  CWnd::GetWindowTextA(*(CWnd **)(param_1 + 0x130),local_34);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_34);
  strcpy(local_2c,pcVar1);
  sscanf(local_2c,&DAT_0045ccb8,local_38);
  CWnd::GetWindowTextA(*(CWnd **)(param_1 + 0x134),local_34);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_34);
  strcpy(local_2c,pcVar1);
  sscanf(local_2c,&DAT_0045ccbc,&local_20);
  local_1c[0] = local_1c[0] + -0x7c6;
  if (local_1c[0] < 0) {
    AfxMessageBox(s_Product_Year_Err__0045ccc0,0,0);
    local_1c[0] = 0;
  }
  CEcsBus::ClearCache((int)g_pEcs);
  local_30 = CEcsMonitor::WriteReg(g_pEcs,(int)DAT_004602f0,(int)local_1c[0],1);
  if ((local_38[0] < 0) || (0x35 < local_38[0])) {
    AfxMessageBox(s_Product_Week_Err__0045ccd4,0,0);
    local_38[0] = 0;
  }
  CEcsBus::ClearCache((int)g_pEcs);
  local_30 = CEcsMonitor::WriteReg(g_pEcs,(int)DAT_004602f2,(int)local_38[0],1);
  for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
    local_18 = (ushort)(local_20 >> ((byte)((int)local_14 << 3) & 0x1f)) & 0xff;
    CEcsBus::ClearCache((int)g_pEcs);
    local_30 = CEcsMonitor::WriteReg
                         (g_pEcs,(int)*(short *)(&DAT_004602f4 + local_14 * 2),(int)(short)local_18,
                          1);
  }
  local_8 = 0xffffffff;
  CString::~CString(local_34);
  ExceptionList = local_10;
  return;
}

