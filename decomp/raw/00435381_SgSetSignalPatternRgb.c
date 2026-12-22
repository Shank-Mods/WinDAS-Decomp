// SgSetSignalPatternRgb @ 00435381  block .text  size 1254

/* NAMES.md: SgSetSignalPatternRgb  [likely] */

undefined4 SgSetSignalPatternRgb(short param_1,short param_2,short param_3)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_c8;
  CManualSgDlg local_c4 [160];
  ushort local_24;
  undefined4 local_20 [2];
  CString local_18 [4];
  int *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d78e;
  local_10 = ExceptionList;
  bVar2 = false;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CGlobals::CGlobals(local_20);
  local_8._0_1_ = 1;
  CManualSgDlg::CManualSgDlg(local_c4,(CWnd *)0x0);
  local_8._0_1_ = 2;
  CSgCtrl::CSgCtrl(&local_c8);
  local_8._0_1_ = 3;
  local_14 = (int *)CSgCtrl::GetSgPatternState();
  g_jobState = 1;
  DAT_004606d4 = 1;
  if (param_1 == 0xc9) {
    param_1 = *(short *)(g_mdlBlock + 0x14);
  }
  if ((((param_1 < 1) || ((*(short *)(g_mdlBlock + 0x10) < param_1 && (param_1 < 0x65)))) ||
      (((short)(*(short *)(g_mdlBlock + 0x12) + 100) < param_1 && (param_1 < 0xc9)))) ||
     (((0xc9 < param_1 && (param_1 < 0xff)) || (0xff < param_1)))) {
    CString::Format((CString *)(int)param_1,(char *)local_18);
    uVar6 = 0;
    uVar5 = 0;
    pcVar4 = (char *)FUN_00404940((undefined4 *)local_18);
    AfxMessageBox(pcVar4,uVar5,uVar6);
    local_d8 = 0;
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
    if ((param_1 != 0xff) && (DAT_00460366 != param_1)) {
      DAT_00460366 = param_1;
      CMdlData::SelectTiming(g_pMdl,param_1);
      g_jobState = 0;
      bVar2 = true;
    }
    if (((param_2 < 0) || ((0x10 < param_2 && (param_2 < 0xff)))) || (0xff < param_2)) {
      CString::Format((CString *)(int)param_2,(char *)local_18);
      uVar6 = 0;
      uVar5 = 0;
      pcVar4 = (char *)FUN_00404940((undefined4 *)local_18);
      AfxMessageBox(pcVar4,uVar5,uVar6);
      local_dc = 0;
      local_8._0_1_ = 2;
      CSgCtrl::~CSgCtrl(&local_c8);
      local_8._0_1_ = 1;
      CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
      local_8 = (uint)local_8._1_3_ << 8;
      CGlobals::~CGlobals(local_20);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      local_d8 = local_dc;
    }
    else {
      if (param_2 != 0xff) {
        if (param_2 == 0xe) {
          DAT_004606b2 = 0x32;
          DAT_004606b0 = 100;
          DAT_00460364 = param_2;
          *local_14 = 0xd;
          bVar2 = true;
        }
        else if (DAT_00460364 != param_2) {
          DAT_00460364 = param_2;
          *local_14 = (int)param_2;
          bVar2 = true;
        }
      }
      if (((param_3 < 0) || ((6 < param_3 && (param_3 < 10)))) ||
         (((0x10 < param_3 && (param_3 < 0xff)) || (0xff < param_3)))) {
        CString::Format(local_18,(char *)local_18);
        uVar6 = 0;
        uVar5 = 0;
        pcVar4 = (char *)FUN_00404940((undefined4 *)local_18);
        AfxMessageBox(pcVar4,uVar5,uVar6);
        local_e0 = 0;
        local_8._0_1_ = 2;
        CSgCtrl::~CSgCtrl(&local_c8);
        local_8._0_1_ = 1;
        CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
        local_8 = (uint)local_8._1_3_ << 8;
        CGlobals::~CGlobals(local_20);
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        local_d8 = local_e0;
      }
      else {
        if (param_3 != 0xff) {
          bVar1 = 9 < param_3;
          if (bVar1) {
            param_3 = param_3 + -10;
          }
          local_24 = (ushort)bVar1;
          if (DAT_00460362 != param_3) {
            DAT_00460362 = param_3;
            local_14[1] = (int)param_3;
            DAT_004606d4 = 0;
            bVar2 = true;
          }
          if (DAT_00460360 != local_24) {
            DAT_00460360 = local_24;
            local_14[2] = (int)(short)local_24;
            DAT_004606d4 = 0;
            bVar2 = true;
          }
        }
        if (bVar2) {
          SgLoadTimingFromModel();
          CSgCtrl::SgApply();
          sVar3 = CSgCtrl::GetSgType();
          if (sVar3 == 8) {
            CDialog::DoModal((CDialog *)local_c4);
          }
          CChsData::WaitSgSettle(g_pChs);
        }
        local_e4 = 1;
        local_8._0_1_ = 2;
        CSgCtrl::~CSgCtrl(&local_c8);
        local_8._0_1_ = 1;
        CManualSgDlg::~CManualSgDlg((CDialog *)local_c4);
        local_8 = (uint)local_8._1_3_ << 8;
        CGlobals::~CGlobals(local_20);
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        local_d8 = local_e4;
      }
    }
  }
  ExceptionList = local_10;
  return local_d8;
}

