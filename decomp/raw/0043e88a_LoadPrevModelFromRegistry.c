// LoadPrevModelFromRegistry @ 0043e88a  block .text  size 209

/* NAMES.md: LoadPrevModelFromRegistry  [sure] */

void LoadPrevModelFromRegistry(void)

{
  CString *pCVar1;
  CString local_1c [4];
  CString local_18 [4];
  CWinApp *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd6e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_14 = (CWinApp *)AfxGetApp();
  pCVar1 = (CString *)
           CWinApp::GetProfileStringA
                     (local_14,(char *)local_18,s_WINDAS_0045e4d4,s_PREV_KV_0045e4cc);
  local_8 = 0;
  CString::operator=((CString *)&g_strModelName,pCVar1);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  pCVar1 = (CString *)
           CWinApp::GetProfileStringA
                     (local_14,(char *)local_1c,s_WINDAS_0045e4e8,s_PREV_file_0045e4dc);
  local_8 = 1;
  CString::operator=((CString *)&g_strMdlFile,pCVar1);
  local_8 = 0xffffffff;
  CString::~CString(local_1c);
  CString::operator=((CString *)(g_pDoc + 0x68),(CString *)&g_strMdlFile);
  ExceptionList = local_10;
  return;
}

