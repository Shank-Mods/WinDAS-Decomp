// OnInitDialog @ 00418ab8  block .text  size 341

/* NAMES.md: CFailureDlg::OnInitDialog  [sure] */

undefined4 __fastcall CFailureDlg::OnInitDialog(CDialog *param_1)

{
  short sVar1;
  undefined4 local_c0;
  CManualSgDlg local_bc [160];
  undefined4 local_1c [2];
  char *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044bf57;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  CManualSgDlg::CManualSgDlg(local_bc,(CWnd *)0x0);
  local_8 = 0;
  CSgCtrl::CSgCtrl(&local_c0);
  local_8._0_1_ = 1;
  CGlobals::CGlobals(local_1c);
  local_8 = CONCAT31(local_8._1_3_,2);
  local_14 = CSgCtrl::GetSgTiming();
  sVar1 = CSgCtrl::GetSgType();
  if (sVar1 == 8) {
    CMdlData::SelectTiming(g_pMdl,*(short *)(g_mdlBlock + 0x14));
    SgLoadTimingFromModel();
    local_14[0x20] = -0x37;
    local_14[0x21] = '\0';
    local_14[0x22] = '\0';
    local_14[0x23] = '\0';
    CSgCtrl::SgApply();
    CDialog::DoModal((CDialog *)local_bc);
  }
  if (g_bProcOpen == 0) {
    MonitorEnterService();
  }
  if (g_bEcsLinkFailed == 0) {
    ReadFailures();
  }
  else {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  local_8._0_1_ = 1;
  CGlobals::~CGlobals(local_1c);
  local_8 = (uint)local_8._1_3_ << 8;
  CSgCtrl::~CSgCtrl(&local_c0);
  local_8 = 0xffffffff;
  CManualSgDlg::~CManualSgDlg((CDialog *)local_bc);
  ExceptionList = local_10;
  return 1;
}

