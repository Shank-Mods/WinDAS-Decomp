// OnKeyF6ContSg @ 0044658d  block .text  size 194

/* NAMES.md: CWINDASView::OnKeyF6ContSg  [sure] */

void __fastcall CWINDASView::OnKeyF6ContSg(CWnd *param_1)

{
  short sVar1;
  CControlSgDlg local_954 [352];
  CContSgPatternDlg local_7f4 [2016];
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e5a7;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_14);
  local_8 = 0;
  sVar1 = CSgCtrl::GetSgType();
  if (sVar1 == 9) {
    CContSgPatternDlg::CContSgPatternDlg(local_7f4,param_1);
    local_8._0_1_ = 1;
    CDialog::DoModal((CDialog *)local_7f4);
    local_8 = (uint)local_8._1_3_ << 8;
    CContSgPatternDlg::~CContSgPatternDlg((CDialog *)local_7f4);
  }
  else {
    CControlSgDlg::CControlSgDlg(local_954,param_1);
    local_8._0_1_ = 2;
    CDialog::DoModal((CDialog *)local_954);
    local_8 = (uint)local_8._1_3_ << 8;
    CControlSgDlg::~CControlSgDlg((CDialog *)local_954);
  }
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_14);
  ExceptionList = local_10;
  return;
}

