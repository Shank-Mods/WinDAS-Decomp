// CWINDASDoc @ 00444d08  block .text  size 1189

/* NAMES.md: CWINDASDoc::CWINDASDoc  [likely] */

CDocument * __fastcall CWINDASDoc::CWINDASDoc(CDocument *param_1)

{
  bool bVar1;
  char *pcVar2;
  CString *pCVar3;
  CEcsMonitor *this;
  undefined4 *puVar4;
  CString extraout_CL;
  CString CVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  CString aCStack_9e [2];
  undefined4 *local_9c;
  undefined4 *local_98;
  undefined4 *local_94;
  undefined4 *local_90;
  CString local_5c [4];
  uint local_58;
  undefined4 local_54;
  CString *local_50;
  CWinApp *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  uint local_3c;
  CString local_38 [4];
  short local_34 [2];
  uint local_30;
  short local_2c [2];
  undefined4 local_28 [2];
  undefined4 local_20;
  undefined4 local_1c;
  CString local_18 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e326;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDocument::CDocument(param_1);
  local_8 = 0;
  CString::CString((CString *)(param_1 + 0x68));
  local_8._0_1_ = 1;
  CString::CString((CString *)(param_1 + 0x6c));
  local_8._0_1_ = 2;
  CString::CString((CString *)(param_1 + 0x70));
  local_8._0_1_ = 3;
  CString::CString((CString *)(param_1 + 0x74));
  local_8._0_1_ = 4;
  *(undefined ***)param_1 = &vftable;
  local_3c = 1;
  local_50 = (CString *)0x1;
  local_58 = 0;
  local_30 = 0;
  local_14 = 0;
  g_pDoc = param_1;
  CString::CString(local_18,s_WINDAS_0045f5d4);
  local_8._0_1_ = 5;
  local_4c = (CWinApp *)AfxGetApp();
  CString::CString(local_38);
  local_8._0_1_ = 6;
  pcVar6 = &DAT_0045f5dc;
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
  pCVar3 = (CString *)CWinApp::GetProfileStringA(local_4c,(char *)local_5c,pcVar2,pcVar6);
  local_8._0_1_ = 7;
  CString::operator=(local_38,pCVar3);
  local_8 = CONCAT31(local_8._1_3_,6);
  CString::~CString(local_5c);
  bVar1 = FUN_00406e00(local_38,(uchar *)s_INIT_OK_0045f5e4);
  if (bVar1) {
    pcVar7 = s_INIT_OK_0045f5ec;
    pcVar6 = &DAT_0045f5f4;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWinApp::WriteProfileStringA(local_4c,pcVar2,pcVar6,pcVar7);
    CWinApp::WriteProfileInt(local_4c,s_WINDAS_0045f608,s_ECS_TYPE_0045f5fc,1);
    iVar8 = 1;
    pcVar6 = s_ECS_PORT_0045f610;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWinApp::WriteProfileInt(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_NAME_0045f61c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWinApp::WriteProfileInt(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_PORT_0045f624;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWinApp::WriteProfileInt(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_ISANO_0045f62c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWinApp::WriteProfileInt(local_4c,pcVar2,pcVar6,iVar8);
  }
  else {
    iVar8 = 0;
    pcVar6 = s_ECS_PORT_0045f638;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    local_50 = (CString *)CWinApp::GetProfileIntA(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_NAME_0045f644;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    local_58 = CWinApp::GetProfileIntA(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_PORT_0045f64c;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    local_30 = CWinApp::GetProfileIntA(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_SG_ISANO_0045f654;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    local_14 = CWinApp::GetProfileIntA(local_4c,pcVar2,pcVar6,iVar8);
    iVar8 = 0;
    pcVar6 = s_ECS_TYPE_0045f660;
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    local_3c = CWinApp::GetProfileIntA(local_4c,pcVar2,pcVar6,iVar8);
  }
  this = operator_new(0x85c);
  local_8._0_1_ = 8;
  if (this == (CEcsMonitor *)0x0) {
    local_90 = (undefined4 *)0x0;
  }
  else {
    local_90 = CEcsMonitor::CEcsMonitor(this,local_50);
  }
  local_8._0_1_ = 6;
  *(undefined4 **)(param_1 + 0x54) = local_90;
  puVar4 = operator_new(8);
  local_8._0_1_ = 9;
  if (puVar4 == (undefined4 *)0x0) {
    local_94 = (undefined4 *)0x0;
  }
  else {
    local_94 = CStdData::CStdData(puVar4);
  }
  local_8._0_1_ = 6;
  *(undefined4 **)(param_1 + 0x60) = local_94;
  puVar4 = operator_new(8);
  local_8._0_1_ = 10;
  if (puVar4 == (undefined4 *)0x0) {
    local_98 = (undefined4 *)0x0;
  }
  else {
    local_98 = CChsData::CChsData(puVar4);
  }
  local_8._0_1_ = 6;
  *(undefined4 **)(param_1 + 0x5c) = local_98;
  puVar4 = operator_new(8);
  local_8._0_1_ = 0xb;
  if (puVar4 == (undefined4 *)0x0) {
    local_9c = (undefined4 *)0x0;
  }
  else {
    local_9c = CMdlData::CMdlData(puVar4);
  }
  local_8 = CONCAT31(local_8._1_3_,6);
  *(undefined4 **)(param_1 + 0x58) = local_9c;
  if (local_3c == 1) {
    EcsSetType(1);
  }
  else {
    EcsSetType(2);
  }
  g_bProcOpen = 0;
  CSgCtrl::CSgCtrl(&local_44);
  local_8._0_1_ = 0xc;
  CSgCtrl::SetSgName(local_58);
  CSgCtrl::SetSgPort(local_30);
  CSgCtrl::SetSgIsaNo(local_14);
  CSgCtrl::SgOpen();
  CSgCtrl::SgReset();
  CGlobals::CGlobals(local_28);
  local_8._0_1_ = 0xd;
  LoadPrevModelFromRegistry();
  CVar5 = extraout_CL;
  CString::CString(aCStack_9e + -10,(CString *)(param_1 + 0x68));
  LoadModel(param_1,CVar5);
  local_1c = HASP_PASS1;
  local_20 = HASP_PASS2;
  local_54 = 0;
  HaspSeed(0,HASP_PASS2,5,0x929,0,HASP_PASS1,HASP_PASS2,(undefined4 *)local_2c,(int *)local_34,&local_40,
           &local_48);
  gHaspDocValue = (0x7f - local_2c[0]) - local_34[0];
  local_8._0_1_ = 0xc;
  CGlobals::~CGlobals(local_28);
  local_8._0_1_ = 6;
  CSgCtrl::~CSgCtrl(&local_44);
  local_8._0_1_ = 5;
  CString::~CString(local_38);
  local_8 = CONCAT31(local_8._1_3_,4);
  CString::~CString(local_18);
  ExceptionList = local_10;
  return param_1;
}

