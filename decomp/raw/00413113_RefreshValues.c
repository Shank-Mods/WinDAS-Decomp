// RefreshValues @ 00413113  block .text  size 711

/* NAMES.md: CFactPresetDlg::RefreshValues  [likely] */

void CFactPresetDlg::RefreshValues(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 auStack_224 [128];
  int extraout_var;
  undefined *puVar3;
  CString *this;
  void *pvVar4;
  
  ExceptionList = auStack_224 + 0x85;
  CString::CString((CString *)(auStack_224 + 0x84));
  iVar2 = extraout_var;
  CWnd::ShowWindow((CWnd *)(extraout_var + 0xe4),0);
  CWnd::ShowWindow((CWnd *)(iVar2 + 0x124),0);
  CWnd::ShowWindow((CWnd *)(iVar2 + 0xa4),0);
  CWnd::ShowWindow((CWnd *)(iVar2 + 100),0);
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(pcVar1 + 0x9e4),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)0x6a5,(int)g_factPresetValues,1);
  iVar2 = (int)DAT_0045fbc6;
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x9a4),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(DAT_0045fbc6 + 0x664),(int)DAT_0045fbc6,1);
  puVar3 = &DAT_00459db8;
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(puVar3 + 0x964),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(puVar3 + 0x624),(int)DAT_0045fbc8,1);
  this = (CString *)(auStack_224 + 0x84);
  CString::Format(this,(char *)this);
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(this + 0x924),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(this + 0x5e4),(int)DAT_0045fbca,1);
  iVar2 = 0x4132b3;
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x8e4),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(iVar2 + 0x5a4),(int)DAT_0045fbcc,1);
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x8a4),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(iVar2 + 0x564),(int)DAT_0045fbce,1);
  pvVar4 = (void *)0x413343;
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x864),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(iVar2 + 0x524),(int)DAT_0045fbd0,1);
  CString::Format((CString *)(auStack_224 + 0x84),(char *)(auStack_224 + 0x84));
  pcVar1 = (char *)FUN_00404940(auStack_224 + 0x84);
  CWnd::SetWindowTextA((CWnd *)(iVar2 + 0x824),pcVar1);
  CScrollBar::SetScrollPos((CScrollBar *)(iVar2 + 0x4e4),(int)DAT_0045fbd2,1);
  CString::~CString((CString *)(auStack_224 + 0x84));
  ExceptionList = pvVar4;
  return;
}

