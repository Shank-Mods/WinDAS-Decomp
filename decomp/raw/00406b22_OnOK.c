// OnOK @ 00406b22  block .text  size 370

/* NAMES.md: CConfigDlg::OnOK  [sure] */

void __fastcall CConfigDlg::OnOK(CCmdTarget *param_1)

{
  CWinApp *this;
  char *pcVar1;
  char *pcVar2;
  CString *pCVar3;
  int iVar4;
  undefined4 local_24;
  undefined4 local_20 [2];
  undefined4 local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a42d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CCmdTarget::BeginWaitCursor(param_1);
  CString::CString(local_14,s_WINDAS_00459808);
  local_8 = 0;
  this = (CWinApp *)AfxGetApp();
  pcVar2 = s_ECS_PORT_00459810;
  pCVar3 = DAT_0045f7fc;
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWinApp::WriteProfileInt(this,pcVar1,pcVar2,(int)pCVar3);
  pcVar2 = s_SG_NAME_0045981c;
  iVar4 = DAT_0045f7f8;
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWinApp::WriteProfileInt(this,pcVar1,pcVar2,iVar4);
  pcVar2 = s_SG_PORT_00459824;
  iVar4 = DAT_0045f7f4;
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWinApp::WriteProfileInt(this,pcVar1,pcVar2,iVar4);
  pcVar2 = s_SG_ISANO_0045982c;
  iVar4 = DAT_0045f7f0;
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWinApp::WriteProfileInt(this,pcVar1,pcVar2,iVar4);
  CGlobals::CGlobals(local_20);
  local_8._0_1_ = 1;
  local_18 = CGlobals::GetEcs();
  CSgCtrl::CSgCtrl(&local_24);
  local_8._0_1_ = 2;
  CSgCtrl::SgClose(&local_24);
  CSgCtrl::SetSgName(DAT_0045f7f8);
  CSgCtrl::SetSgPort(DAT_0045f7f4);
  CSgCtrl::SetSgIsaNo(DAT_0045f7f0);
  CSgCtrl::SgOpen();
  CSgCtrl::SgReset();
  CWINDASDoc::ReopenEcsPort(g_pDoc,DAT_0045f7fc);
  CCmdTarget::EndWaitCursor(param_1);
  CDialog::OnOK((CDialog *)param_1);
  local_8._0_1_ = 1;
  CSgCtrl::~CSgCtrl(&local_24);
  local_8 = (uint)local_8._1_3_ << 8;
  CGlobals::~CGlobals(local_20);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

