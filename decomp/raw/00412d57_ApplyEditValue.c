// ApplyEditValue @ 00412d57  block .text  size 756

/* NAMES.md: CFactPresetDlg::ApplyEditValue  [likely] */

void __fastcall CFactPresetDlg::ApplyEditValue(int param_1)

{
  bool bVar1;
  char *_Str;
  void *pvVar2;
  uchar *puVar3;
  CString local_20 [4];
  uint local_1c;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_0044b7cb;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  switch(g_curItem) {
  case 0:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x9e4),local_14);
    break;
  case 1:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x9a4),local_14);
    break;
  case 2:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x964),local_14);
    break;
  case 3:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x924),local_14);
    break;
  case 4:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x8e4),local_14);
    break;
  case 5:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x8a4),local_14);
    break;
  case 6:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x864),local_14);
    break;
  case 7:
    CWnd::GetWindowTextA((CWnd *)(param_1 + 0x824),local_14);
  }
  _Str = (char *)FUN_00404940((undefined4 *)local_14);
  local_18 = atoi(_Str);
  puVar3 = (uchar *)0x2;
  pvVar2 = (void *)CString::Left(local_14,(int)local_20);
  local_8._0_1_ = 1;
  bVar1 = operator(pvVar2,puVar3);
  local_1c = CONCAT31(local_1c._1_3_,bVar1);
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_20);
  if ((local_1c & 0xff) == 0) {
    if (local_18 == 0) {
      RefreshValues();
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
  }
  else {
    local_18 = 0;
  }
  if (local_18 < (short)(&DAT_004605a4)[g_curItem]) {
    local_18 = (int)(short)(&DAT_004605a4)[g_curItem];
  }
  if ((short)(&DAT_004605b4)[g_curItem] < local_18) {
    local_18 = (int)(short)(&DAT_004605b4)[g_curItem];
  }
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsTiming + 2 + g_curItem * 2),local_18,1);
  (&g_factPresetValues)[g_curItem] = (undefined2)local_18;
  RefreshValues();
  DAT_004605d4 = 1;
  switch(g_curItem) {
  case 0:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x6a4),local_18,1);
    break;
  case 1:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x664),local_18,1);
    break;
  case 2:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x624),local_18,1);
    break;
  case 3:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x5e4),local_18,1);
    break;
  case 4:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x5a4),local_18,1);
    break;
  case 5:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x564),local_18,1);
    break;
  case 6:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x524),local_18,1);
    break;
  case 7:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x4e4),local_18,1);
  }
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

