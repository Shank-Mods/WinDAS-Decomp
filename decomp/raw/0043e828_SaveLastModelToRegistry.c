// SaveLastModelToRegistry @ 0043e828  block .text  size 98

/* NAMES.md: SaveLastModelToRegistry  [sure] */

void SaveLastModelToRegistry(void)

{
  CWinApp *this;
  char *pcVar1;
  
  CString::operator=((CString *)(g_pDoc + 0x68),(CString *)&g_strMdlFile);
  this = (CWinApp *)AfxGetApp();
  pcVar1 = (char *)FUN_00404940(&g_strModelName);
  CWinApp::WriteProfileStringA(this,s_WINDAS_0045e4b0,s_PREV_KV_0045e4a8,pcVar1);
  pcVar1 = (char *)FUN_00404940(&g_strMdlFile);
  CWinApp::WriteProfileStringA(this,s_WINDAS_0045e4c4,s_PREV_file_0045e4b8,pcVar1);
  return;
}

