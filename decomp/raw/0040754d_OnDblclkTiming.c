// OnDblclkTiming @ 0040754d  block .text  size 344

/* NAMES.md: CControlSgDlg::OnDblclkTiming  [sure] */

void __fastcall CControlSgDlg::OnDblclkTiming(int param_1)

{
  int iVar1;
  undefined4 local_24;
  undefined4 local_20 [2];
  CString local_18 [4];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a55d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CGlobals::CGlobals(local_20);
  local_8._0_1_ = 1;
  CSgCtrl::CSgCtrl(&local_24);
  local_8._0_1_ = 2;
  local_14 = CListBox::GetCurSel(param_1 + 0x120);
  iVar1 = strcmp((char *)(g_mdlBlock + 0x18 + local_14 * 0x50),s_Can_not_use_00459844);
  if (iVar1 == 0) {
    local_8._0_1_ = 1;
    CSgCtrl::~CSgCtrl(&local_24);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_20);
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  else if (local_14 == DAT_004605d0) {
    local_8._0_1_ = 1;
    CSgCtrl::~CSgCtrl(&local_24);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_20);
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  else {
    DAT_004605d0 = local_14;
    ShowTimingName();
    g_jobState = 0;
    DAT_004606d4 = 0;
    CMdlData::SelectTiming(g_pMdl,(short)local_14 + 1);
    SgLoadTimingFromModel();
    CSgCtrl::SgApply();
    local_8._0_1_ = 1;
    CSgCtrl::~CSgCtrl(&local_24);
    local_8 = (uint)local_8._1_3_ << 8;
    CGlobals::~CGlobals(local_20);
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  ExceptionList = local_10;
  return;
}

