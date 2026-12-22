// ApplySliderStep @ 00436cc3  block .text  size 1408

/* NAMES.md: CStepDlg::ApplySliderStep  [likely] */

undefined4 __fastcall CStepDlg::ApplySliderStep(int param_1)

{
  char *pcVar1;
  undefined2 local_24 [2];
  CString local_20 [4];
  int local_1c;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d875;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CString::CString(local_20);
  local_8._0_1_ = 1;
  if (g_curItem == -1) {
    local_18 = 0;
    while( true ) {
      if (7 < local_18) {
        local_8 = (uint)local_8._1_3_ << 8;
        CString::~CString(local_20);
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return 0;
      }
      if (*(short *)(&DAT_00460324 + local_18 * 2) == -1) break;
      CScrollBar::SetScrollPos
                (*(CScrollBar **)(param_1 + 0x88 + local_18 * 4),
                 (int)*(short *)(&DAT_00460594 + local_18 * 2),1);
      local_18 = local_18 + 1;
    }
    local_8 = (uint)local_8._1_3_ << 8;
    CString::~CString(local_20);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
    ExceptionList = local_10;
    return 1;
  }
  if (DAT_004605c4 < 1) {
    if (DAT_004605c4 == 0) {
      DAT_004605c6 = *(short *)(&DAT_00460594 + g_curItem * 2);
    }
    else if (DAT_004605c4 == -32000) {
      DAT_004605c6 = (&DAT_004605a4)[g_curItem];
    }
    else if (DAT_004605c4 == -0x14) {
      DAT_004605c6 = *(short *)(&DAT_00460594 + g_curItem * 2) + -0x14;
    }
    else {
      if (DAT_004605c4 != -1) goto LAB_00436ebf;
      DAT_004605c6 = *(short *)(&DAT_00460594 + g_curItem * 2) + -1;
    }
  }
  else if (DAT_004605c4 == 1) {
    DAT_004605c6 = *(short *)(&DAT_00460594 + g_curItem * 2) + 1;
  }
  else if (DAT_004605c4 == 0x14) {
    DAT_004605c6 = *(short *)(&DAT_00460594 + g_curItem * 2) + 0x14;
  }
  else {
    if (DAT_004605c4 != 32000) {
LAB_00436ebf:
      local_8 = (uint)local_8._1_3_ << 8;
      CString::~CString(local_20);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return 0;
    }
    DAT_004605c6 = (&DAT_004605b4)[g_curItem];
  }
  if (DAT_004605c6 < (short)(&DAT_004605a4)[g_curItem]) {
    DAT_004605c6 = (&DAT_004605a4)[g_curItem];
  }
  if ((short)(&DAT_004605b4)[g_curItem] < DAT_004605c6) {
    DAT_004605c6 = (&DAT_004605b4)[g_curItem];
  }
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(&DAT_00460324 + g_curItem * 2),(int)DAT_004605c6,1);
  if (*(short *)(&DAT_004602e0 + g_curItem * 2) != -1) {
    CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(&DAT_004602e0 + g_curItem * 2),(int)DAT_004605c6,1)
    ;
  }
  *(short *)(&DAT_00460594 + g_curItem * 2) = DAT_004605c6;
  for (local_18 = 0; (local_18 < 8 && (*(short *)(&DAT_00460324 + local_18 * 2) != -1));
      local_18 = local_18 + 1) {
    CScrollBar::SetScrollPos
              (*(CScrollBar **)(param_1 + 0x88 + local_18 * 4),
               (int)*(short *)(&DAT_00460594 + local_18 * 2),1);
    CString::Format(local_14,(char *)local_14);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
    CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xa8 + local_18 * 4),pcVar1);
  }
  for (local_18 = 0; (local_18 < 4 && (*(short *)(&DAT_00460314 + local_18 * 2) != -1));
      local_18 = local_18 + 1) {
    if (0 < *(short *)(&DAT_00460304 + local_18 * 2)) {
      Sleep((int)*(short *)(&DAT_00460304 + local_18 * 2));
    }
    if (*(char *)(param_1 + 0x177 + DAT_0046035c * 0x82) == '\x1d') {
      CEcsMonitor::WriteReg
                (g_pEcs,(int)*(short *)(param_1 + 0x1a8 + DAT_0046035c * 0x82),
                 (int)*(short *)(param_1 + 0x1aa + DAT_0046035c * 0x82),1);
      Sleep((int)*(short *)(&DAT_00460304 + local_18 * 2));
    }
    local_1c = CEcsMonitor::ReadReg
                         (g_pEcs,(int)*(short *)(&DAT_00460314 + local_18 * 2),(uint *)local_24,1);
    (&DAT_004602fc)[local_18] = local_24[0];
    CWnd::ShowWindow(*(CWnd **)(param_1 + 0xe8 + local_18 * 4),0);
    CString::Format(local_20,(char *)local_20);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_20);
    CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xe8 + local_18 * 4),pcVar1);
    CWnd::ShowWindow(*(CWnd **)(param_1 + 0xe8 + local_18 * 4),5);
  }
  if (*(char *)(param_1 + 0x177 + DAT_0046035c * 0x82) == '\x1d') {
    CWnd::ShowWindow(*(CWnd **)(param_1 + 0xf0),0);
    CString::Format((CString *)(int)DAT_004602fe,(char *)local_20);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_20);
    CWnd::SetWindowTextA(*(CWnd **)(param_1 + 0xf0),pcVar1);
    CWnd::ShowWindow(*(CWnd **)(param_1 + 0xf0),5);
  }
  local_8 = (uint)local_8._1_3_ << 8;
  CString::~CString(local_20);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return 1;
}

