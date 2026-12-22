// OnUpdate @ 004461c8  block .text  size 133

/* NAMES.md: CWINDASView::OnUpdate  [likely] */

void __fastcall CWINDASView::OnUpdate(int param_1)

{
  char *pcVar1;
  
  pcVar1 = (char *)FUN_00404940(&g_strModelName);
  CWnd::SetWindowTextA((CWnd *)(param_1 + 0x180),pcVar1);
  if (g_bDebug == 0) {
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x100),&DAT_004607cc);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xc0),&DAT_004607d0);
  }
  else {
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0x100),s_File_Name___0045f784);
    pcVar1 = (char *)FUN_00404940(&g_strMdlFile);
    CWnd::SetWindowTextA((CWnd *)(param_1 + 0xc0),pcVar1);
  }
  return;
}

