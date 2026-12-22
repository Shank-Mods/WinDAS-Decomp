// ShowTimingName @ 004137c0  block .text  size 377

/* NAMES.md: CFactPresetDlg::ShowTimingName  [likely] */

void __thiscall CFactPresetDlg::ShowTimingName(CFactPresetDlg *this,int param_1)

{
  char *pcVar1;
  CString *pCVar2;
  CString local_20 [4];
  CString local_1c [4];
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b816;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CString::CString(local_1c);
  local_8 = CONCAT31(local_8._1_3_,1);
  if (*(short *)(this + 0x60) == 0) {
    CString::Format(g_mdlBlock + param_1 * 0x50 + 0x54,(char *)local_14);
  }
  else {
    CString::Format(g_mdlBlock,(char *)local_14);
  }
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWnd::SetWindowTextA((CWnd *)(this + 0x6e4),pcVar1);
  CString::Format((CString *)(param_1 + 1),(char *)local_14);
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWnd::SetWindowTextA((CWnd *)(this + 0x7e4),pcVar1);
  CString::operator=(local_14,&DAT_0045fc20);
  for (local_18 = 0; local_18 < 0xb; local_18 = local_18 + 1) {
    pCVar2 = (CString *)operator+(local_20,&g_regNameStrings + local_18 * 4);
    local_8._0_1_ = 2;
    CString::operator+=(local_14,pCVar2);
    local_8 = CONCAT31(local_8._1_3_,1);
    CString::~CString(local_20);
  }
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CWnd::SetWindowTextA((CWnd *)(this + 0x2a4),pcVar1);
  local_8 = local_8 & 0xffffff00;
  CString::~CString(local_1c);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

