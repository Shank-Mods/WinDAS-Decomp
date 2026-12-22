// SelectTiming @ 004122cb  block .text  size 1204

/* NAMES.md: CFactPresetDlg::SelectTiming  [likely] */

undefined4 CFactPresetDlg::SelectTiming(void)

{
  short sVar1;
  char *pcVar2;
  uint uVar3;
  CFactPresetDlg *extraout_var;
  CFactPresetDlg *this;
  uint uVar4;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  CManualSgDlg local_c4 [160];
  int local_24;
  undefined4 local_20 [2];
  CString local_18 [4];
  undefined4 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b7af;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  this = extraout_var;
  CGlobals::CGlobals(local_20);
  local_8._0_1_ = 1;
  CManualSgDlg::CManualSgDlg(local_c4,(CWnd *)0x0);
  local_8._0_1_ = 2;
  CSgCtrl::CSgCtrl(&local_c8);
  local_8 = CONCAT31(local_8._1_3_,3);
  if (DAT_004605cc == DAT_004605d0) {
    local_cc = 1;
    local_8._0_1_ = 2;
    CSgCtrl::~CSgCtrl(&local_c8);
    local_8._0_1_ = 1;
    CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_20);
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  else {
    DAT_004605d0 = DAT_004605cc;
    if ((DAT_004605cc != -1) && (DAT_004605d4 == 1)) {
      local_24 = AfxMessageBox(s_Do_you_save_previous_mode___00459d54,0x24,0);
      if (local_24 == 6) {
        DAT_0045fbf4 = 1;
        OnSave((int)this);
        CWnd::ShowWindow((CWnd *)(this + 0x124),0);
        DAT_0045fbf4 = 0;
      }
    }
    g_curItem = 0;
    g_focusState = 1;
    CWnd::SetFocus((CWnd *)(this + 0x9e4));
    DAT_004605d4 = 0;
    CString::operator=((CString *)(&g_regNameStrings + DAT_004605cc * 4),&DAT_00459d70);
    ShowTimingName(this,DAT_004605cc);
    g_jobState = 0;
    DAT_004606d4 = 0;
    local_14 = (undefined4 *)CSgCtrl::GetSgPatternState();
    *local_14 = 0;
    local_14[1] = 3;
    local_14[2] = 0;
    CMdlData::SelectTiming(g_pMdl,(short)DAT_004605cc + 1);
    SgLoadTimingFromModel();
    CSgCtrl::SgApply();
    sVar1 = CSgCtrl::GetSgType();
    if (sVar1 == 8) {
      CDialog::DoModal((CDialog *)local_c4);
    }
    CChsData::WaitSgSettle(g_pChs);
    ShowSignalInfo((int)this);
    if (DAT_004605cc + 1 == (int)DAT_0045fbc0) {
      CWnd::ShowWindow((CWnd *)(this + 100),0);
      ReadAllValues();
      local_d4 = 1;
      local_8._0_1_ = 2;
      CSgCtrl::~CSgCtrl(&local_c8);
      local_8._0_1_ = 1;
      CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
      local_8 = (uint)local_8._1_3_ << 8;
      CGlobals::~CGlobals(local_20);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      local_cc = local_d4;
    }
    else {
      CString::Format(local_18,(char *)local_18);
      uVar4 = 0;
      uVar3 = 0;
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
      AfxMessageBox(pcVar2,uVar3,uVar4);
      DAT_004605d0 = -1;
      DAT_004605cc = -1;
      CWnd::SetWindowTextA((CWnd *)0x4605e4,&DAT_0045fc00);
      CScrollBar::SetScrollPos((CScrollBar *)0x6a5,(int)DAT_004605a4,1);
      CWnd::SetWindowTextA((CWnd *)&DAT_004605a8,&DAT_0045fc04);
      CScrollBar::SetScrollPos((CScrollBar *)0x665,(int)DAT_004605a6,1);
      CWnd::SetWindowTextA((CWnd *)&DAT_0046056c,&DAT_0045fc08);
      CScrollBar::SetScrollPos((CScrollBar *)0x625,(int)DAT_004605a8,1);
      CWnd::SetWindowTextA((CWnd *)&DAT_00460530,&DAT_0045fc0c);
      CScrollBar::SetScrollPos((CScrollBar *)0x5e5,(int)DAT_004605aa,1);
      CWnd::SetWindowTextA((CWnd *)&DAT_004604f4,&DAT_0045fc10);
      CScrollBar::SetScrollPos((CScrollBar *)0x5a5,(int)DAT_004605ac,1);
      CWnd::SetWindowTextA((CWnd *)0x4604b8,&DAT_0045fc14);
      CScrollBar::SetScrollPos((CScrollBar *)0x565,(int)DAT_004605ae,1);
      CWnd::SetWindowTextA((CWnd *)0x46047c,&DAT_0045fc18);
      CScrollBar::SetScrollPos((CScrollBar *)0x525,(int)DAT_004605b0,1);
      CWnd::SetWindowTextA((CWnd *)0x460440,&DAT_0045fc1c);
      CScrollBar::SetScrollPos((CScrollBar *)0x4e5,(int)DAT_004605b2,1);
      local_d0 = 0;
      local_8._0_1_ = 2;
      CSgCtrl::~CSgCtrl(&local_c8);
      local_8._0_1_ = 1;
      CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
      local_8 = (uint)local_8._1_3_ << 8;
      CGlobals::~CGlobals(local_20);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      local_cc = local_d0;
    }
  }
  ExceptionList = local_10;
  return local_cc;
}

