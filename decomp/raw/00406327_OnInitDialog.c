// OnInitDialog @ 00406327  block .text  size 1471

/* NAMES.md: CConfigDlg::OnInitDialog  [sure] */

undefined4 __fastcall CConfigDlg::OnInitDialog(CDialog *param_1)

{
  bool bVar1;
  char *pcVar2;
  CString *pCVar3;
  LPARAM LVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  CString local_3c [4];
  undefined4 local_38;
  undefined4 local_34;
  CWinApp *local_30;
  int local_2c;
  undefined1 local_28 [4];
  CString local_24 [4];
  int local_20;
  undefined4 local_1c;
  CString local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044a408;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  local_38 = 0;
  HaspSeed(0,local_28,2,0x22b,0,HASP_PASS1,HASP_PASS2,&local_1c,(int *)local_28,&local_2c,&local_34);
  gKeyCheckResult = (gHaspDocValue >> 1) - (DAT_00460588 + 5) * (DAT_0046058a + -3);
  if ((gKeyCheckResult != 2) || (local_2c != 0xb0e2)) {
    AfxMessageBox(s_WINDAS_could_not_find_your_Secur_004596b4,0,0);
    (**(code **)(*(int *)param_1 + 0xd0))();
  }
  CString::CString(local_14,s_WINDAS_00459720);
  local_8 = 0;
  local_30 = (CWinApp *)AfxGetApp();
  CString::CString(local_24);
  local_8._0_1_ = 1;
  pcVar5 = &DAT_00459728;
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
  pCVar3 = (CString *)CWinApp::GetProfileStringA(local_30,(char *)local_3c,pcVar2,pcVar5);
  local_8._0_1_ = 2;
  CString::operator=(local_24,pCVar3);
  local_8 = CONCAT31(local_8._1_3_,1);
  CString::~CString(local_3c);
  bVar1 = FUN_00406e00(local_24,(uchar *)s_INIT_OK_00459730);
  if (bVar1) {
    pcVar6 = s_INIT_OK_00459738;
    pcVar5 = &DAT_00459740;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWinApp::WriteProfileStringA(local_30,pcVar2,pcVar5,pcVar6);
    iVar7 = 1;
    pcVar5 = s_ECS_PORT_00459748;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWinApp::WriteProfileInt(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_NAME_00459754;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWinApp::WriteProfileInt(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_PORT_0045975c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWinApp::WriteProfileInt(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_ISANO_00459764;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    CWinApp::WriteProfileInt(local_30,pcVar2,pcVar5,iVar7);
  }
  else {
    iVar7 = 0;
    pcVar5 = s_ECS_PORT_00459770;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    DAT_0045f80c = CWinApp::GetProfileIntA(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_NAME_0045977c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    DAT_0045f808 = CWinApp::GetProfileIntA(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_PORT_00459784;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    DAT_0045f804 = CWinApp::GetProfileIntA(local_30,pcVar2,pcVar5,iVar7);
    iVar7 = 0;
    pcVar5 = s_SG_ISANO_0045978c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
    DAT_0045f7f0 = CWinApp::GetProfileIntA(local_30,pcVar2,pcVar5,iVar7);
    DAT_0045f7fc = DAT_0045f80c;
    DAT_0045f7f8 = DAT_0045f808;
    DAT_0045f7f4 = DAT_0045f804;
    DAT_0045f800 = DAT_0045f7f0;
  }
  CString::CString(local_18);
  local_8 = CONCAT31(local_8._1_3_,3);
  CComboBox::ResetContent((int)(param_1 + 0x120));
  CComboBox::ResetContent((int)(param_1 + 0x60));
  CComboBox::ResetContent((int)(param_1 + 0xa0));
  CComboBox::ResetContent((int)(param_1 + 0xe0));
  for (local_20 = 0; local_20 < 10; local_20 = local_20 + 1) {
    CString::operator=(local_18,(CString *)(&g_ecsPortNames + local_20 * 4));
    bVar1 = operator(local_18,&DAT_00459798);
    if (bVar1) break;
    LVar4 = FUN_00404940((undefined4 *)local_18);
    CComboBox::InsertString((CComboBox *)(param_1 + 0x120),0xffffffff,LVar4);
  }
  for (local_20 = 0; local_20 < 0xf; local_20 = local_20 + 1) {
    CString::operator=(local_18,(CString *)(&DAT_0045f888 + local_20 * 4));
    bVar1 = operator(local_18,&DAT_0045979c);
    if (bVar1) break;
    LVar4 = FUN_00404940((undefined4 *)local_18);
    CComboBox::InsertString((CComboBox *)(param_1 + 0x60),0xffffffff,LVar4);
  }
  for (local_20 = 0; local_20 < 10; local_20 = local_20 + 1) {
    CString::operator=(local_18,(CString *)(&g_sgPortNames + local_20 * 4));
    bVar1 = operator(local_18,&DAT_004597a0);
    if (bVar1) break;
    LVar4 = FUN_00404940((undefined4 *)local_18);
    CComboBox::InsertString((CComboBox *)(param_1 + 0xa0),0xffffffff,LVar4);
  }
  for (local_20 = 0; local_20 < 10; local_20 = local_20 + 1) {
    CString::operator=(local_18,(CString *)(&g_sgIsaNames + local_20 * 4));
    bVar1 = operator(local_18,&DAT_004597a4);
    if (bVar1) break;
    LVar4 = FUN_00404940((undefined4 *)local_18);
    CComboBox::InsertString((CComboBox *)(param_1 + 0xe0),0xffffffff,LVar4);
  }
  pcVar2 = (char *)FUN_00404940((undefined4 *)(&g_ecsPortNames + DAT_0045f80c * 4));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),pcVar2);
  pcVar2 = (char *)FUN_00404940((undefined4 *)(&DAT_0045f888 + DAT_0045f808 * 4));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x60),pcVar2);
  pcVar2 = (char *)FUN_00404940((undefined4 *)(&g_sgPortNames + DAT_0045f804 * 4));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0xa0),pcVar2);
  pcVar2 = (char *)FUN_00404940((undefined4 *)(&g_sgIsaNames + DAT_0045f800 * 4));
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0xe0),pcVar2);
  switch(DAT_0045f7f8) {
  case 0:
  case 1:
  case 2:
  case 3:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 4:
  case 5:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 6:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),1);
    break;
  case 7:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 8:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  default:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),1);
  }
  local_8._0_1_ = 1;
  CString::~CString(local_18);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_24);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return 1;
}

