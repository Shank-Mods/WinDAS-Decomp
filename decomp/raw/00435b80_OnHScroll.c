// OnHScroll @ 00435b80  block .text  size 583

/* NAMES.md: CStepDlg::OnHScroll  [sure] */

void __thiscall CStepDlg::OnHScroll(CStepDlg *this,uint param_1,uint param_2,CScrollBar *param_3)

{
  char *pcVar1;
  short local_1c;
  short local_18;
  CString local_14 [4];
  void *local_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_0044d7a1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (param_1 == 8) {
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else {
    local_1c = CScrollBar::GetScrollPos((int)param_3);
    for (local_18 = 0; local_18 < 8; local_18 = local_18 + 1) {
      if (param_3 == *(CScrollBar **)(this + local_18 * 4 + 0x88)) {
        g_curItem = local_18;
        g_focusState = local_18 + 6;
        break;
      }
    }
    switch(param_1) {
    case 0:
      local_1c = local_1c + -1;
      break;
    case 1:
      local_1c = local_1c + 1;
      break;
    case 2:
      local_1c = local_1c + -0x14;
      break;
    case 3:
      local_1c = local_1c + 0x14;
      break;
    case 4:
      local_1c = (short)param_2;
      break;
    case 5:
      local_1c = (short)param_2;
    }
    if (local_1c < (short)(&DAT_004605a4)[g_curItem]) {
      local_1c = (&DAT_004605a4)[g_curItem];
    }
    if ((short)(&DAT_004605b4)[g_curItem] < local_1c) {
      local_1c = (&DAT_004605b4)[g_curItem];
    }
    DAT_004605c6 = local_1c;
    CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(&DAT_00460324 + g_curItem * 2),(int)local_1c,1);
    *(short *)(&DAT_00460594 + g_curItem * 2) = DAT_004605c6;
    CString::Format((CString *)(int)DAT_004605c6,(char *)local_14);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
    CWnd::SetWindowTextA(*(CWnd **)(this + g_curItem * 4 + 0xa8),pcVar1);
    CScrollBar::SetScrollPos(param_3,(int)DAT_004605c6,1);
    if (g_focusState == 6) {
      g_focusState = DAT_004602dc;
    }
    else {
      g_focusState = g_focusState + -1;
    }
    HandleTabKey((int)this);
    CWnd::OnHScroll((CWnd *)this,param_1,param_2,param_3);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

