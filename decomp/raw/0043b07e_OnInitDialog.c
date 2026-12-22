// OnInitDialog @ 0043b07e  block .text  size 957

/* NAMES.md: CSaveDataDlg::OnInitDialog  [sure] */

undefined4 __fastcall CSaveDataDlg::OnInitDialog(CDialog *param_1)

{
  CString *pCVar1;
  LPARAM LVar2;
  int iVar3;
  char *pcVar4;
  undefined4 *puVar5;
  CString *this;
  CString local_234 [4];
  CString local_230 [4];
  CString local_22c [4];
  CString local_228 [4];
  CString local_224 [4];
  CString local_220 [4];
  CWinApp *local_21c;
  CString local_218 [4];
  CFileDialog local_214 [140];
  undefined4 local_188;
  char *local_184;
  undefined4 local_18 [2];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dbb9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  g_downloadListShown = 0;
  CGlobals::CGlobals(local_18);
  local_8 = 0;
  MonitorEnterService();
  if (g_bEcsLinkFailed == 0) {
    CProgressCtrl::SetRange((CProgressCtrl *)(param_1 + 0xe0),0,100);
    CWnd::ShowWindow((CWnd *)(param_1 + 0x160),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xa0),0);
    CString::CString(local_218);
    local_8._0_1_ = 1;
    local_21c = (CWinApp *)AfxGetApp();
    CString::CString(local_220);
    local_8._0_1_ = 2;
    pCVar1 = (CString *)
             CWinApp::GetProfileStringA
                       (local_21c,(char *)local_224,s_WINDAS_0045df88,s_SAVE_PATH_0045df7c);
    local_8._0_1_ = 3;
    CString::operator=(local_220,pCVar1);
    local_8._0_1_ = 2;
    CString::~CString(local_224);
    DAT_00460558 = CStdData::GetBlockCount(g_pStd);
    g_groupCount = CEcsBus::GetGroupCount(g_pEcs);
    CListBox::ResetContent((int)(param_1 + 0x160));
    CString::Format(this,(char *)local_218);
    LVar2 = FUN_00404940((undefined4 *)local_218);
    CListBox::InsertString((CListBox *)(param_1 + 0x160),0xffffffff,LVar2);
    CFileDialog::CFileDialog
              (local_214,0,s___dat_0045dfcc,(char *)0x0,6,
               s_FILE___dat____dat_ALL_FILES______0045dfa8,(CWnd *)0x0);
    local_8._0_1_ = 4;
    local_188 = FUN_00404940((undefined4 *)local_220);
    local_184 = s_Save_the_data_from_monitor_to_Fi_0045dfd4;
    iVar3 = CFileDialog::DoModal(local_214);
    if (iVar3 == 1) {
      pCVar1 = (CString *)CFileDialog::GetFileName(local_214);
      local_8._0_1_ = 5;
      CString::operator=((CString *)&g_strDataFileName,pCVar1);
      local_8._0_1_ = 4;
      CString::~CString(local_228);
      pCVar1 = (CString *)CFileDialog::GetPathName(local_214);
      local_8._0_1_ = 6;
      CString::operator=((CString *)&g_strDataFilePath,pCVar1);
      local_8._0_1_ = 4;
      CString::~CString(local_22c);
      CString::GetLength((int *)&g_strDataFilePath);
      CString::GetLength((int *)&g_strDataFileName);
      pCVar1 = (CString *)CString::Left((CString *)&g_strDataFilePath,(int)local_230);
      local_8._0_1_ = 7;
      CString::operator=(local_220,pCVar1);
      local_8._0_1_ = 4;
      CString::~CString(local_230);
      pcVar4 = (char *)FUN_00404940((undefined4 *)local_220);
      CWinApp::WriteProfileStringA(local_21c,s_WINDAS_0045e004,s_SAVE_PATH_0045dff8,pcVar4);
    }
    else {
      (**(code **)(*(int *)param_1 + 0xd0))();
    }
    puVar5 = (undefined4 *)operator+((char *)local_234,(CString *)s_Save_File___0045e00c);
    local_8._0_1_ = 8;
    pcVar4 = (char *)FUN_00404940(puVar5);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x120),pcVar4);
    local_8._0_1_ = 4;
    CString::~CString(local_234);
    local_8._0_1_ = 2;
    CFileDialog::~CFileDialog(local_214);
    local_8._0_1_ = 1;
    CString::~CString(local_220);
    local_8 = (uint)local_8._1_3_ << 8;
    CString::~CString(local_218);
  }
  else {
    (**(code **)(*(int *)param_1 + 0xcc))();
  }
  local_8 = 0xffffffff;
  CGlobals::~CGlobals(local_18);
  ExceptionList = local_10;
  return 1;
}

