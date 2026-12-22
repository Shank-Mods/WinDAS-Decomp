// ApplySliderEdit @ 00437243  block .text  size 373

/* NAMES.md: CStepDlg::ApplySliderEdit  [likely] */

void __fastcall CStepDlg::ApplySliderEdit(int param_1)

{
  bool bVar1;
  char *pcVar2;
  void *pvVar3;
  uchar *puVar4;
  CString local_20 [4];
  uint local_1c;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d891;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CWnd::GetWindowTextA(*(CWnd **)(param_1 + 0xa8 + g_curItem * 4),local_14);
  pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
  local_18 = atoi(pcVar2);
  puVar4 = (uchar *)0x2;
  pvVar3 = (void *)CString::Left(local_14,(int)local_20);
  local_8._0_1_ = 1;
  bVar1 = operator(pvVar3,puVar4);
  local_1c = CONCAT31(local_1c._1_3_,bVar1);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_20);
  if ((local_1c & 0xff) == 0) {
    if (local_18 == 0) {
      CString::Format((CString *)(int)g_curItem,(char *)local_14);
      pcVar2 = (char *)FUN_00404940((undefined4 *)local_14);
      CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xa8 + g_curItem * 4),pcVar2);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
  }
  else {
    local_18 = 0;
  }
  *(undefined2 *)(&DAT_00460594 + g_curItem * 2) = (undefined2)local_18;
  DAT_004605c4 = 0;
  ApplySliderStep(param_1);
  if (g_focusState == 6) {
    g_focusState = DAT_004602dc;
  }
  else {
    g_focusState = g_focusState + -1;
  }
  HandleTabKey(param_1);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

