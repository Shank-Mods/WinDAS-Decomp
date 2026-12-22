// ShowSignalStatus @ 0042fde8  block .text  size 1274

/* NAMES.md: CStepDlg::ShowSignalStatus  [likely] */

void __fastcall CStepDlg::ShowSignalStatus(int param_1)

{
  char *pcVar1;
  CString *pCVar2;
  CString *this;
  CString *this_00;
  CString local_58 [4];
  CString local_54 [4];
  CString local_50 [4];
  CString local_4c [4];
  CString local_48 [4];
  CString local_44 [4];
  uint local_40;
  short local_3c;
  CString local_38 [4];
  int local_34;
  ushort local_30;
  CString local_2c [4];
  CString local_28 [4];
  CString local_24 [4];
  float local_20;
  CString local_1c [4];
  CString local_18 [4];
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d631;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_2c);
  local_8 = 0;
  CString::CString(local_38);
  local_8._0_1_ = 1;
  CString::CString(local_18);
  local_8._0_1_ = 2;
  CString::CString(local_1c);
  local_8._0_1_ = 3;
  CString::CString(local_24);
  local_8._0_1_ = 4;
  CString::CString(local_28);
  local_8 = CONCAT31(local_8._1_3_,5);
  CString::operator=(local_38,&DAT_0045bcc8);
  local_34 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2e),&local_40,1);
  local_30 = (ushort)local_40 & 1;
  local_3c = (short)((int)(local_40 & 2) >> 1);
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2e));
  if (*pcVar1 == '#') {
    local_14 = (short)((int)(local_40 & 0x3c) >> 2);
    if (local_14 == 0) {
      CString::operator=(local_28,s_Sync__Sync_G_0045bce4);
    }
    else if (local_14 == 2) {
      CString::operator=(local_28,s_Sync__Comp_0045bcd8);
    }
    else if (local_14 == 10) {
      CString::operator=(local_28,s_Sync__Ext_0045bccc);
    }
  }
  else {
    local_14 = (short)((int)(local_40 & 0xc) >> 2);
    if (local_14 == 0) {
      CString::operator=(local_28,s_Sync__Ext_0045bcf4);
    }
    else if (local_14 == 2) {
      CString::operator=(local_28,s_Sync__Comp_0045bd00);
    }
    else if (local_14 == 3) {
      CString::operator=(local_28,s_Sync__Sync_G_0045bd0c);
    }
  }
  local_34 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2a),&local_40,1);
  local_20 = (float)(int)local_40 / 10.0;
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2a));
  if (*pcVar1 == '#') {
    if (local_30 == 0) {
      CString::Format(this,(char *)local_1c);
    }
    else {
      CString::Format(local_1c,(char *)local_1c);
    }
  }
  else if (local_30 == 0) {
    CString::Format(this,(char *)local_1c);
  }
  else {
    CString::Format(local_1c,(char *)local_1c);
  }
  local_34 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x2c),&local_40,1);
  local_20 = (float)(int)local_40 / 100.0;
  pcVar1 = (char *)CEcsBus::GetRegName((CEcsBus *)g_pEcs,(int)*(short *)(g_chsItems + 0x2a));
  if (*pcVar1 == '#') {
    if (local_3c == 0) {
      CString::Format(this_00,(char *)local_24);
    }
    else {
      CString::Format(local_24,(char *)local_24);
    }
  }
  else if (local_3c == 0) {
    CString::Format(this_00,(char *)local_24);
  }
  else {
    CString::Format(local_24,(char *)local_24);
  }
  local_34 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x32),&local_40,1);
  CString::Format(local_18,(char *)local_18);
  pCVar2 = (CString *)operator+(local_44,local_18);
  local_8._0_1_ = 6;
  pCVar2 = (CString *)operator+(local_48,pCVar2);
  local_8._0_1_ = 7;
  pCVar2 = (CString *)operator+(local_4c,pCVar2);
  local_8._0_1_ = 8;
  pCVar2 = (CString *)operator+(local_50,pCVar2);
  local_8._0_1_ = 9;
  pCVar2 = (CString *)operator+(local_54,pCVar2);
  local_8._0_1_ = 10;
  pCVar2 = (CString *)operator+(local_58,pCVar2);
  local_8._0_1_ = 0xb;
  CString::operator=(local_2c,pCVar2);
  local_8._0_1_ = 10;
  CString::~CString(local_58);
  local_8._0_1_ = 9;
  CString::~CString(local_54);
  local_8._0_1_ = 8;
  CString::~CString(local_50);
  local_8._0_1_ = 7;
  CString::~CString(local_4c);
  local_8._0_1_ = 6;
  CString::~CString(local_48);
  local_8._0_1_ = 5;
  CString::~CString(local_44);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_2c);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x836c),pcVar1);
  local_8._0_1_ = 4;
  CString::~CString(local_28);
  local_8._0_1_ = 3;
  CString::~CString(local_24);
  local_8._0_1_ = 2;
  CString::~CString(local_1c);
  local_8._0_1_ = 1;
  CString::~CString(local_18);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_38);
  local_8 = 0xffffffff;
  CString::~CString(local_2c);
  ExceptionList = local_10;
  return;
}

