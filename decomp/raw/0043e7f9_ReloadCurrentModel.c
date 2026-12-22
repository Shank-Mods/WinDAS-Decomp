// ReloadCurrentModel @ 0043e7f9  block .text  size 47

/* NAMES.md: ReloadCurrentModel  [likely] */

void __fastcall ReloadCurrentModel(CString param_1)

{
  CString aCStack_11 [13];
  
  CString::CString(aCStack_11 + -3,(CString *)(g_pDoc + 0x68));
  CWINDASDoc::LoadModel(g_pDoc,param_1);
  return;
}

