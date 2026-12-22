// OnInitDialog @ 00442494  block .text  size 752

/* NAMES.md: CViewerDlg::OnInitDialog  [sure] */

undefined4 __fastcall CViewerDlg::OnInitDialog(CDialog *param_1)

{
  CString *pCVar1;
  LPARAM LVar2;
  int iVar3;
  char *pcVar4;
  CString *this;
  CString local_228 [4];
  CString local_224 [4];
  CString local_220 [4];
  CString local_21c [4];
  CWinApp *local_218;
  int local_214;
  CString local_210 [4];
  CFileDialog local_20c [140];
  undefined4 local_180;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dfdc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::OnInitDialog(param_1);
  DAT_004606d8 = 0;
  CString::CString(local_210);
  local_8 = 0;
  local_218 = (CWinApp *)AfxGetApp();
  CString::CString(local_21c);
  local_8._0_1_ = 1;
  pCVar1 = (CString *)
           CWinApp::GetProfileStringA
                     (local_218,(char *)local_220,s_WINDAS_0045f220,s_SAVE_PATH_0045f214);
  local_8._0_1_ = 2;
  CString::operator=(local_21c,pCVar1);
  local_8._0_1_ = 1;
  CString::~CString(local_220);
  DAT_00460558 = CStdData::GetBlockCount(g_pStd);
  g_groupCount = CEcsBus::GetGroupCount(g_pEcs);
  CListBox::ResetContent((int)(param_1 + 0x60));
  CString::Format(this,(char *)local_210);
  LVar2 = FUN_00404940((undefined4 *)local_210);
  CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar2);
  CFileDialog::CFileDialog
            (local_20c,1,s___dat_0045f264,(char *)0x0,0x1004,
             s_FILE___dat____dat_ALL_FILES______0045f240,(CWnd *)0x0);
  local_8._0_1_ = 3;
  local_180 = FUN_00404940((undefined4 *)local_21c);
  iVar3 = CFileDialog::DoModal(local_20c);
  if (iVar3 == 1) {
    pCVar1 = (CString *)CFileDialog::GetFileName(local_20c);
    local_8._0_1_ = 4;
    CString::operator=((CString *)&g_strDataFileName,pCVar1);
    local_8._0_1_ = 3;
    CString::~CString(local_224);
    pCVar1 = (CString *)CFileDialog::GetPathName(local_20c);
    local_8._0_1_ = 5;
    CString::operator=((CString *)&g_strDataFilePath,pCVar1);
    local_8._0_1_ = 3;
    CString::~CString(local_228);
    for (local_214 = 0; local_214 < DAT_00460558; local_214 = local_214 + 1) {
      CString::Format(local_210,(char *)local_210);
      LVar2 = FUN_00404940((undefined4 *)local_210);
      CListBox::InsertString((CListBox *)(param_1 + 0x60),0xffffffff,LVar2);
    }
  }
  else {
    (**(code **)(*(int *)param_1 + 0xd0))();
  }
  pcVar4 = (char *)FUN_00404940((undefined4 *)&g_strDataFileName);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0xe0),pcVar4);
  local_8._0_1_ = 1;
  CFileDialog::~CFileDialog(local_20c);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_21c);
  local_8 = 0xffffffff;
  CString::~CString(local_210);
  ExceptionList = local_10;
  return 1;
}

