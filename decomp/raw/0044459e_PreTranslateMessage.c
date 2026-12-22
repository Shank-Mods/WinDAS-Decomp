// PreTranslateMessage @ 0044459e  block .text  size 1579

/* NAMES.md: CAboutDlg::PreTranslateMessage  [sure] */

int __thiscall CAboutDlg::PreTranslateMessage(CAboutDlg *this,tagMSG *param_1)

{
  int iVar1;
  undefined4 local_1a4 [2];
  uint local_19c;
  tagRECT local_198;
  CPasswordDlg local_188 [96];
  short local_128;
  int local_e4;
  tagRECT local_e0;
  tagRECT local_d0;
  CString local_c0 [4];
  uint local_bc;
  CEtiDlg local_b8 [96];
  float local_58;
  float local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e268;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CRect::CRect(&local_e0);
  CRect::CRect(&local_198);
  CRect::CRect(&local_d0);
  CString::CString(local_c0);
  local_8 = 0;
  CPasswordDlg::CPasswordDlg(local_188,(CWnd *)0x0);
  local_8._0_1_ = 1;
  CEtiDlg::CEtiDlg(local_b8,(CWnd *)0x0);
  local_8._0_1_ = 2;
  CWnd::GetWindowRect((CWnd *)(this + 0x124),&local_e0);
  CWnd::GetWindowRect((CWnd *)(this + 0xe4),&local_198);
  CWnd::GetWindowRect((CWnd *)(this + 100),&local_d0);
  if (param_1->message == 0x204) {
    if ((((local_e0.left <= (param_1->pt).x) && ((param_1->pt).x <= local_e0.right)) &&
        (local_e0.top <= (param_1->pt).y)) && ((param_1->pt).y <= local_e0.bottom)) {
      g_aboutSwitchBits = g_aboutSwitchBits | 1;
      CWnd::ShowWindow((CWnd *)(this + 0x124),0);
      if (g_aboutSwitchBits == 3) {
        CWnd::ShowWindow((CWnd *)(this + 0x1e4),5);
        CWnd::ShowWindow((CWnd *)(this + 0x1a4),5);
        CWnd::ShowWindow((CWnd *)(this + 0x224),5);
        CWnd::ShowWindow((CWnd *)(this + 0x164),5);
        if (g_bDebug == 0) {
          CWnd::SetWindowTextA((CWnd *)(this + 0x1e4),s_Debug_OFF_0045f574);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(this + 0x1e4),s_Debug_ON_0045f568);
        }
        iVar1 = EcsIsLogging();
        if (iVar1 == 0) {
          CWnd::SetWindowTextA((CWnd *)(this + 0x224),s_Log_close_0045f58c);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(this + 0x224),s_Log_open_0045f580);
        }
      }
      local_8._0_1_ = 1;
      CEtiDlg::~CEtiDlg((CDialog *)local_b8);
      local_8 = (uint)local_8._1_3_ << 8;
      CPasswordDlg::~CPasswordDlg((CDialog *)local_188);
      local_8 = 0xffffffff;
      CString::~CString(local_c0);
      ExceptionList = local_10;
      return 1;
    }
    if (((local_198.left <= (param_1->pt).x) && ((param_1->pt).x <= local_198.right)) &&
       ((local_198.top <= (param_1->pt).y && ((param_1->pt).y <= local_198.bottom)))) {
      g_aboutSwitchBits = g_aboutSwitchBits | 2;
      CWnd::ShowWindow((CWnd *)(this + 0xe4),0);
      if (g_aboutSwitchBits == 3) {
        CWnd::ShowWindow((CWnd *)(this + 0x1e4),5);
        CWnd::ShowWindow((CWnd *)(this + 0x1a4),5);
        CWnd::ShowWindow((CWnd *)(this + 0x224),5);
        CWnd::ShowWindow((CWnd *)(this + 0x164),5);
        if (g_bDebug == 0) {
          CWnd::SetWindowTextA((CWnd *)(this + 0x1e4),s_Debug_OFF_0045f5a4);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(this + 0x1e4),s_Debug_ON_0045f598);
        }
        iVar1 = EcsIsLogging();
        if (iVar1 == 0) {
          CWnd::SetWindowTextA((CWnd *)(this + 0x224),s_Log_close_0045f5bc);
        }
        else {
          CWnd::SetWindowTextA((CWnd *)(this + 0x224),s_Log_open_0045f5b0);
        }
      }
      local_8._0_1_ = 1;
      CEtiDlg::~CEtiDlg((CDialog *)local_b8);
      local_8 = (uint)local_8._1_3_ << 8;
      CPasswordDlg::~CPasswordDlg((CDialog *)local_188);
      local_8 = 0xffffffff;
      CString::~CString(local_c0);
      ExceptionList = local_10;
      return 1;
    }
    if (((local_d0.left <= (param_1->pt).x) && ((param_1->pt).x <= local_d0.right)) &&
       ((local_d0.top <= (param_1->pt).y && ((param_1->pt).y <= local_d0.bottom)))) {
      local_128 = 0;
      CDialog::DoModal((CDialog *)local_188);
      if (local_128 == 1) {
        local_19c = 0;
        local_bc = 0;
        if (g_ecsType == 2) {
          local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x34),&local_19c,1);
          local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x36),&local_bc,1);
          local_19c = local_19c << 0x10 | local_bc;
        }
        else {
          CGlobals::CGlobals(local_1a4);
          local_8._0_1_ = 3;
          MonitorEnterService();
          local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x34),&local_19c,1);
          local_e4 = CEcsMonitor::ReadReg(g_pEcs,(int)*(short *)(g_chsItems + 0x36),&local_bc,1);
          MonitorExitService();
          local_19c = local_19c << 8 | local_bc;
          local_8._0_1_ = 2;
          CGlobals::~CGlobals(local_1a4);
        }
        local_58 = (float)(int)local_19c / 2.0;
        local_14 = local_58;
        CDialog::DoModal((CDialog *)local_b8);
      }
      local_8._0_1_ = 1;
      CEtiDlg::~CEtiDlg((CDialog *)local_b8);
      local_8 = (uint)local_8._1_3_ << 8;
      CPasswordDlg::~CPasswordDlg((CDialog *)local_188);
      local_8 = 0xffffffff;
      CString::~CString(local_c0);
      ExceptionList = local_10;
      return 1;
    }
  }
  iVar1 = CDialog::PreTranslateMessage((CDialog *)this,param_1);
  local_8._0_1_ = 1;
  CEtiDlg::~CEtiDlg((CDialog *)local_b8);
  local_8 = (uint)local_8._1_3_ << 8;
  CPasswordDlg::~CPasswordDlg((CDialog *)local_188);
  local_8 = 0xffffffff;
  CString::~CString(local_c0);
  ExceptionList = local_10;
  return iVar1;
}

