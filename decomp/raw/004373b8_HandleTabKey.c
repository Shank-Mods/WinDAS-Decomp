// HandleTabKey @ 004373b8  block .text  size 1555

/* NAMES.md: CStepDlg::HandleTabKey  [likely] */

void __fastcall CStepDlg::HandleTabKey(int param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d8a4;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (DAT_00460590 != 0) {
    switch(g_focusState) {
    case 0:
      goto switchD_00437719_caseD_0;
    case 1:
      CWnd::SetFocus((CWnd *)(param_1 + 0x83ec));
      g_focusState = 0;
      g_curItem = 0xffff;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    case 2:
    case 3:
    case 4:
    case 5:
      g_focusState = g_focusState + -1;
      CWnd::SetFocus(*(CWnd **)(param_1 + 0x5c + g_focusState * 4));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    case 6:
      g_focusState = DAT_004602dc;
      CWnd::SetFocus(*(CWnd **)(param_1 + 0x5c + DAT_004602dc * 4));
      g_curItem = 0xffff;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
      g_focusState = g_focusState + -1;
      CWnd::SetFocus(*(CWnd **)(param_1 + 0x90 + g_focusState * 4));
      g_curItem = g_focusState + -6;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    case 0xe:
    case 0xf:
    case 0x10:
      if (g_focusState < 0xf) {
        g_focusState = DAT_004602dc;
        CWnd::SetFocus(*(CWnd **)(param_1 + 0x5c + DAT_004602dc * 4));
        g_curItem = 0xffff;
        DAT_004605c4 = 0;
        ApplySliderStep(param_1);
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return;
      }
      g_focusState = g_focusState + -1;
      CWnd::SetFocus(*(CWnd **)(param_1 + 0xf4 + g_focusState * 4));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    default:
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
  }
  switch(g_focusState) {
  case 0:
    g_focusState = 1;
    CWnd::SetFocus(*(CWnd **)(param_1 + 0x60));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
    break;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    if (g_focusState < DAT_004602dc) {
      CWnd::SetFocus(*(CWnd **)(param_1 + 0x60 + g_focusState * 4));
      g_focusState = g_focusState + 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
    if ((g_focusState == DAT_004602dc) && (DAT_004602da != 0)) {
      CWnd::SetFocus(*(CWnd **)(param_1 + 0xa8));
      g_curItem = 0;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      g_focusState = 6;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
    if ((g_focusState == DAT_004602dc) && (DAT_004602da == 0)) {
      if (*(short *)(param_1 + 0x84ac) == 1) {
        g_focusState = 0xe;
        CWnd::SetFocus(*(CWnd **)(param_1 + 300));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return;
      }
      g_focusState = 0;
      g_curItem = 0xffff;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      CWnd::SetFocus((CWnd *)(param_1 + 0x83ec));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
    if ((int)g_focusState < DAT_004602da + 5) {
      CWnd::SetFocus(*(CWnd **)(param_1 + 0x94 + g_focusState * 4));
      g_curItem = g_focusState + -5;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      g_focusState = g_focusState + 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else if ((int)g_focusState < DAT_004602da + 5) {
switchD_00437413_caseD_e:
      if (g_focusState < 0x10) {
        g_focusState = g_focusState + 1;
        CWnd::SetFocus(*(CWnd **)(param_1 + 0xf4 + g_focusState * 4));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
      }
      else {
        CWnd::SetFocus((CWnd *)(param_1 + 0x83ec));
        g_focusState = 0;
        g_curItem = -1;
        DAT_004605c4 = 0;
        ApplySliderStep(param_1);
        local_8 = 0xffffffff;
        CString::~CString(local_14);
      }
    }
    else {
      CWnd::SetFocus((CWnd *)(param_1 + 0x83ec));
      g_focusState = 0;
      g_curItem = -1;
      DAT_004605c4 = 0;
      ApplySliderStep(param_1);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    break;
  case 0xe:
  case 0xf:
  case 0x10:
    goto switchD_00437413_caseD_e;
  default:
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
switchD_00437719_caseD_0:
  if (DAT_004602da != 0) {
    g_focusState = DAT_004602da + 5;
    CWnd::SetFocus(*(CWnd **)(param_1 + 0x90 + g_focusState * 4));
    g_curItem = g_focusState + -6;
    DAT_004605c4 = 0;
    ApplySliderStep(param_1);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
    ExceptionList = local_10;
    return;
  }
  if (*(short *)(param_1 + 0x84ac) == 0) {
    g_focusState = DAT_004602dc;
    CWnd::SetFocus(*(CWnd **)(param_1 + 0x5c + DAT_004602dc * 4));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
    ExceptionList = local_10;
    return;
  }
  g_focusState = 0x10;
  CWnd::SetFocus(*(CWnd **)(param_1 + 0x134));
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

