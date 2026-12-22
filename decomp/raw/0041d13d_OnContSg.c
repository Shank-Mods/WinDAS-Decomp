// OnContSg @ 0041d13d  block .text  size 301

/* NAMES.md: CMainFrame::OnContSg  [sure] */

void CMainFrame::OnContSg(void)

{
  short sVar1;
  char *pcVar2;
  uint uVar3;
  CWnd *extraout_var;
  CWnd *pCVar4;
  uint uVar5;
  CControlSgDlg local_958 [352];
  CContSgPatternDlg local_7f8 [2016];
  undefined4 local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c436;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  pCVar4 = extraout_var;
  CSgCtrl::CSgCtrl(&local_18);
  local_8._0_1_ = 1;
  sVar1 = CSgCtrl::GetSgType();
  if (sVar1 == 8) {
    CString::Format(local_14,(char *)local_14);
    uVar5 = 0;
    uVar3 = 0;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    AfxMessageBox(pcVar2,uVar3,uVar5);
    local_8 = (uint)local_8._1_3_ << 8;
    CSgCtrl::~CSgCtrl(&local_18);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else {
    sVar1 = CSgCtrl::GetSgType();
    if (sVar1 == 9) {
      CContSgPatternDlg::CContSgPatternDlg(local_7f8,pCVar4);
      local_8._0_1_ = 2;
      CDialog::DoModal((CDialog *)local_7f8);
      local_8 = CONCAT31(local_8._1_3_,1);
      CContSgPatternDlg::~CContSgPatternDlg((CDialog *)local_7f8);
    }
    else {
      CControlSgDlg::CControlSgDlg(local_958,pCVar4);
      local_8._0_1_ = 3;
      CDialog::DoModal((CDialog *)local_958);
      local_8 = CONCAT31(local_8._1_3_,1);
      CControlSgDlg::~CControlSgDlg((CDialog *)local_958);
    }
    local_8 = local_8 & 0xffffff00;
    CSgCtrl::~CSgCtrl(&local_18);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

