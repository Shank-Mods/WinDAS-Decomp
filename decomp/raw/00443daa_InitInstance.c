// InitInstance @ 00443daa  block .text  size 607

/* NAMES.md: CWINDASApp::InitInstance  [sure] */

undefined4 __fastcall CWINDASApp::InitInstance(CWinApp *param_1)

{
  CSingleDocTemplate *this;
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  CDocTemplate *local_88;
  undefined4 local_80;
  undefined4 local_7c;
  CString local_6c [4];
  CFileException local_68 [20];
  CCommandLineInfo local_54 [36];
  CDocTemplate *local_30;
  short local_2c;
  undefined4 local_28;
  void *local_24;
  CFile local_20 [16];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e0f7;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  AfxEnableControlContainer((COccManager *)0x0);
  CWinApp::Enable3dControls(param_1);
  CWinApp::SetRegistryKey(param_1,s_WINDAS_0045f4b8);
  CWinApp::LoadStdProfileSettings(param_1,4);
  this = (CSingleDocTemplate *)FUN_00406d60(0x6c);
  local_8 = 0;
  if (this == (CSingleDocTemplate *)0x0) {
    local_88 = (CDocTemplate *)0x0;
  }
  else {
    local_88 = (CDocTemplate *)
               CSingleDocTemplate::CSingleDocTemplate
                         (this,0x80,(CRuntimeClass *)&CWINDASDoc::classCWINDASDoc,
                          (CRuntimeClass *)&CMainFrame::classCMainFrame,
                          (CRuntimeClass *)&CWINDASView::classCWINDASView);
  }
  local_8 = 0xffffffff;
  local_30 = local_88;
  CWinApp::AddDocTemplate(param_1,local_88);
  CCommandLineInfo::CCommandLineInfo(local_54);
  local_8 = 1;
  CWinApp::ParseCommandLine(param_1,local_54);
  iVar1 = CWinApp::ProcessShellCommand(param_1,local_54);
  if (iVar1 == 0) {
    local_7c = 0;
    local_8 = 0xffffffff;
    CCommandLineInfo::~CCommandLineInfo(local_54);
  }
  else {
    CWnd::ShowWindow(*(CWnd **)(param_1 + 0x20),5);
    CWnd::UpdateWindow(*(int *)(param_1 + 0x20));
    CReleaseFile::CReleaseFile(&local_28);
    local_8._0_1_ = 2;
    CString::CString(local_6c);
    local_8._0_1_ = 3;
    local_2c = GetReleaseCount(1);
    local_24 = calloc(0x33,(int)local_2c);
    ReadReleaseRecords(local_24,1,local_2c);
    CString::operator=(local_6c,s_New_Window_DAS_Program_Release_V_0045f4c0);
    CString::operator+=(local_6c,(char *)((int)local_24 + local_2c * 0x33 + -0x33));
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_6c);
    CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0x20),pcVar2);
    uVar3 = CheckExpertFile();
    g_bExpert = (ushort)((short)uVar3 == 1);
    CFile::CFile(local_20);
    local_8._0_1_ = 4;
    CFileException::CFileException(local_68,0,0xffffffff,(char *)0x0);
    local_8._0_1_ = 5;
    iVar1 = CFile::Open(local_20,s_C__Windows_System_srvkey_key_0045f508,0,local_68);
    if (iVar1 != 0) {
      g_bExpert = 1;
    }
    free(local_24);
    local_80 = 1;
    local_8._0_1_ = 4;
    CFileException::~CFileException((undefined4 *)local_68);
    local_8._0_1_ = 3;
    CFile::~CFile(local_20);
    local_8._0_1_ = 2;
    CString::~CString(local_6c);
    local_8 = CONCAT31(local_8._1_3_,1);
    CReleaseFile::~CReleaseFile(&local_28);
    local_8 = 0xffffffff;
    CCommandLineInfo::~CCommandLineInfo(local_54);
    local_7c = local_80;
  }
  ExceptionList = local_10;
  return local_7c;
}

