// OnUpdateDcnv @ 0041d6f0  block .text  size 421

/* NAMES.md: CMainFrame::OnUpdateDcnv  [sure] */

void CMainFrame::OnUpdateDcnv(undefined4 *param_1)

{
  bool bVar1;
  CString *pCVar2;
  char *pcVar3;
  void *pvVar4;
  uchar *puVar5;
  CString local_30 [4];
  uint local_2c;
  CString local_28 [4];
  CString local_24 [4];
  CString local_20 [4];
  short local_1c;
  CString local_18 [4];
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044c552;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  CString::CString(local_14);
  local_8 = CONCAT31(local_8._1_3_,1);
  (**(code **)*param_1)(0);
  local_1c = 0;
  do {
    if (*(int *)(g_mdlBlock + 0x80b8) <= (int)local_1c) {
LAB_0041d86a:
      local_8 = local_8 & 0xffffff00;
      CString::~CString(local_14);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      ExceptionList = local_10;
      return;
    }
    CString::Format(g_mdlBlock,(char *)local_18);
    pCVar2 = (CString *)operator+(local_20,&g_strPrcDir);
    local_8._0_1_ = 2;
    pcVar3 = (char *)operator+(local_24,pCVar2);
    local_8._0_1_ = 3;
    pCVar2 = (CString *)operator+(local_28,pcVar3);
    local_8._0_1_ = 4;
    CString::operator=(local_14,pCVar2);
    local_8._0_1_ = 3;
    CString::~CString(local_28);
    local_8._0_1_ = 2;
    CString::~CString(local_24);
    local_8._0_1_ = 1;
    CString::~CString(local_20);
    pcVar3 = s_dcnv_PRC_0045a5d4;
    puVar5 = (uchar *)0x8;
    pvVar4 = (void *)CString::Right(local_14,(int)local_30);
    local_8._0_1_ = 5;
    bVar1 = operator(pvVar4,puVar5);
    local_2c = CONCAT31(local_2c._1_3_,bVar1);
    local_8 = CONCAT31(local_8._1_3_,1);
    CString::~CString(local_30);
    if ((local_2c & 0xff) != 0) {
      (**(code **)*param_1)(1,pcVar3);
      goto LAB_0041d86a;
    }
    local_1c = local_1c + 1;
  } while( true );
}

