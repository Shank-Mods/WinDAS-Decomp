// RefreshValues @ 00416b79  block .text  size 743

/* NAMES.md: CFactPresetSimpleDlg::RefreshValues  [likely] */

void CFactPresetSimpleDlg::RefreshValues(void)

{
  char *pcVar1;
  CString *pCVar2;
  char *pcVar3;
  undefined4 auStack_224 [128];
  int extraout_var;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  void *pvVar7;
  
  ExceptionList = auStack_224 + 0x85;
  CString::CString((CString *)(auStack_224 + 0x84));
  iVar4 = extraout_var;
  CWnd::ShowWindow((CWnd *)(extraout_var + 0x60),0);
  CWnd::ShowWindow((CWnd *)(iVar4 + 0x5a0),0);
  CWnd::ShowWindow((CWnd *)(iVar4 + 0x5e0),0);
  CString::Format((CString *)(int)*(short *)(iVar4 + 0xa48),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0x9e0),pcVar1);
  iVar4 = 1;
  CScrollBar::SetScrollPos((CScrollBar *)0x7e1,(int)sRam00000a49,1);
  iVar4 = (int)*(short *)(iVar4 + 0xa4a);
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  iVar5 = 0x416c54;
  CWnd::SetWindowTextA((CWnd *)(iVar4 + 0x9a0),pcVar1);
  pCVar2 = (CString *)(int)*(short *)(iVar5 + 0xa4a);
  CScrollBar::SetScrollPos((CScrollBar *)(pCVar2 + 0x7a0),(int)pCVar2,1);
  puVar6 = &DAT_00459f20;
  CString::Format(pCVar2,(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(puVar6 + 0x960),pcVar1);
  iVar4 = 0x416cbd;
  CScrollBar::SetScrollPos((CScrollBar *)(puVar6 + 0x760),(int)*(short *)(puVar6 + 0xa4c),1);
  pcVar1 = (char *)(auStack_224 + 0x84);
  CString::Format((CString *)(int)*(short *)(iVar4 + 0xa4e),pcVar1);
  pcVar3 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0x920),pcVar3);
  CScrollBar::SetScrollPos((CScrollBar *)(pcVar1 + 0x720),(int)*(short *)(pcVar1 + 0xa4e),1);
  pCVar2 = (CString *)0x416d24;
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pCVar2 + 0x8e0),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(pCVar2 + 0x6e0),(int)*(short *)(pCVar2 + 0xa50),1);
  CString::Format(pCVar2,(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pCVar2 + 0x8a0),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(pCVar2 + 0x6a0),(int)*(short *)(pCVar2 + 0xa52),1);
  pvVar7 = (void *)0x416dc0;
  CString::Format((CString *)(int)*(short *)(pCVar2 + 0xa54),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pCVar2 + 0x860),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(pCVar2 + 0x660),(int)*(short *)(pCVar2 + 0xa54),1);
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pCVar2 + 0x820),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(pCVar2 + 0x620),(int)*(short *)(pCVar2 + 0xa56),1);
  CString::~CString((CString *)(auStack_224 + 0x84));
  ExceptionList = pvVar7;
  return;
}

