// OnInitDialog @ 004209d3  block .text  size 1633

/* NAMES.md: CMaintenanceDlg::OnInitDialog  [sure] */

undefined4 __fastcall CMaintenanceDlg::OnInitDialog(CDialog *param_1)

{
  short sVar1;
  char *pcVar2;
  CString *pCVar3;
  CString local_f8 [4];
  CString local_f4 [4];
  CString local_f0 [4];
  CString local_ec [4];
  short local_e8;
  int local_e4;
  uint local_e0;
  undefined4 local_dc;
  uint local_d8;
  CString local_d4 [4];
  CManualSgDlg local_d0 [160];
  undefined4 local_30 [2];
  uint local_28;
  uint local_24;
  CString local_20 [4];
  CString local_1c [4];
  uint local_18;
  char *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c7af;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CString::CString(local_20);
  local_8 = 0;
  CString::CString(local_ec);
  local_8._0_1_ = 1;
  CString::CString(local_d4);
  local_8._0_1_ = 2;
  CString::CString(local_1c);
  local_8._0_1_ = 3;
  CManualSgDlg::CManualSgDlg(local_d0,(CWnd *)param_1);
  local_8._0_1_ = 4;
  CSgCtrl::CSgCtrl(&local_dc);
  local_8._0_1_ = 5;
  CGlobals::CGlobals(local_30);
  local_8 = CONCAT31(local_8._1_3_,6);
  local_14 = CSgCtrl::GetSgTiming();
  sVar1 = CSgCtrl::GetSgType();
  if (sVar1 == 8) {
    local_e8 = *(short *)(g_mdlBlock + 0x14);
    CMdlData::SelectTiming(g_pMdl,local_e8);
    SgLoadTimingFromModel();
    local_14[0x20] = -0x37;
    local_14[0x21] = '\0';
    local_14[0x22] = '\0';
    local_14[0x23] = '\0';
    CSgCtrl::SgApply();
    CDialog::DoModal((CDialog *)local_d0);
  }
  if (*(char *)(g_chsBlock + 0x858) == '\0') {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),0);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),5);
  }
  if (*(char *)(g_chsBlock + 0x859) == '\0') {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x120),5);
  }
  if (*(char *)(g_chsBlock + 0x85a) == '\0') {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x1a0),0);
  }
  else {
    CWnd::ShowWindow((CWnd *)(param_1 + 0x1a0),5);
  }
  MonitorEnterService();
  if (g_bEcsLinkFailed == 0) {
    local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x50),&local_28,1);
    CString::Format(local_20,(char *)local_20);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_20);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xe0),pcVar2);
    if (*(short *)(g_chsItems + 0x52) == 0) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
    }
    else {
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x52),&local_24,1);
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x52) + 1,&local_18,1);
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x52) + 2,&local_e0,1);
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x52) + 3,&local_d8,1);
      CString::Format((CString *)((int)local_24 >> 8),(char *)local_ec);
      CString::Format(local_d4,(char *)local_d4);
      CString::Format((CString *)((int)local_e0 >> 8),(char *)local_1c);
      pCVar3 = (CString *)operator+((char *)local_f0,(CString *)s_Factory_ID___0045aab4);
      local_8._0_1_ = 7;
      pCVar3 = (CString *)operator+(local_f4,pCVar3);
      local_8._0_1_ = 8;
      pCVar3 = (CString *)operator+(local_f8,pCVar3);
      local_8._0_1_ = 9;
      CString::operator=(local_20,pCVar3);
      local_8._0_1_ = 8;
      CString::~CString(local_f8);
      local_8._0_1_ = 7;
      CString::~CString(local_f4);
      local_8 = CONCAT31(local_8._1_3_,6);
      CString::~CString(local_f0);
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_20);
      CWnd::SetWindowTextA((CWnd *)(param_1 + 0xa0),pcVar2);
    }
    if (*(short *)(g_chsItems + 100) == 0) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0x1a0),0);
    }
    else {
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 100),&local_28,1);
      sVar1 = CSgCtrl::GetSgType();
      if (sVar1 == 9) {
        DAT_0045fe64 = local_28 & 3;
        if (DAT_0045fe64 == 2) {
          CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_OFF_0045aac4);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_ON_0045aad0);
        }
      }
      else {
        DAT_0045fe64 = local_28 & 1;
        if (DAT_0045fe64 == 0) {
          CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_ON_0045aae8);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(param_1 + 0x1a0),s_POWER_OFF_0045aadc);
        }
      }
    }
    if (*(short *)(g_chsItems + 0x6c) == 0) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0x120),0);
    }
    else {
      local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x6c),&local_28,1);
      DAT_0045fe60 = local_28;
      if (local_28 == 0) {
        CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),s_Aging_ON_0045ab00);
      }
      else {
        CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),s_Aging_OFF_0045aaf4);
      }
    }
    sVar1 = CSgCtrl::GetSgType();
    if (sVar1 == 9) {
      CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
    }
    else {
      CWnd::ShowWindow((CWnd *)(param_1 + 0x60),5);
    }
  }
  else {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  local_8._0_1_ = 5;
  CGlobals::~CGlobals(local_30);
  local_8._0_1_ = 4;
  CSgCtrl::~CSgCtrl(&local_dc);
  local_8._0_1_ = 3;
  CManualSgDlg::~CManualSgDlg((CDialog *)local_d0);
  local_8._0_1_ = 2;
  CString::~CString(local_1c);
  local_8._0_1_ = 1;
  CString::~CString(local_d4);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_ec);
  local_8 = 0xffffffff;
  CString::~CString(local_20);
  ExceptionList = local_10;
  return 1;
}

