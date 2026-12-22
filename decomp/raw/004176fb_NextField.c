// NextField @ 004176fb  block .text  size 1159

/* NAMES.md: CFactPresetSimpleDlg::NextField  [likely] */

void __fastcall CFactPresetSimpleDlg::NextField(int param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_0044be3d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (DAT_00460590 == 0) {
    if (g_focusState == 0) {
      switch(g_curItem) {
      case 0:
        CWnd::SetFocus((CWnd *)(param_1 + 0x9a0));
        break;
      case 1:
        CWnd::SetFocus((CWnd *)(param_1 + 0x960));
        break;
      case 2:
        CWnd::SetFocus((CWnd *)(param_1 + 0x920));
        break;
      case 3:
        CWnd::SetFocus((CWnd *)(param_1 + 0x8e0));
        break;
      case 4:
        CWnd::SetFocus((CWnd *)(param_1 + 0x8a0));
        break;
      case 5:
        CWnd::SetFocus((CWnd *)(param_1 + 0x860));
        break;
      default:
        CWnd::SetFocus((CWnd *)(param_1 + 0x820));
        break;
      case 7:
        g_focusState = 8;
        g_curItem = 0xffff;
        RefreshValues();
        CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0x120));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return;
      }
      g_curItem = g_curItem + 1;
      RefreshValues();
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else if (g_focusState == 8) {
      g_focusState = 9;
      CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),0);
      CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),5);
      CWnd::SetFocus((CWnd *)(param_1 + 0x160));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else if (g_focusState == 9) {
      g_focusState = 10;
      CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
      CWnd::ShowWindow((CWnd *)(param_1 + 0x60),5);
      CWnd::SetFocus((CWnd *)(param_1 + 0xa0));
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
    else {
      g_focusState = 0;
      CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
      g_curItem = 0;
      CWnd::SetFocus((CWnd *)(param_1 + 0x9e0));
      RefreshValues();
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
  }
  else if (g_focusState == 0) {
    switch(g_curItem) {
    case 0:
      g_focusState = 10;
      g_curItem = 0xffff;
      RefreshValues();
      CWnd::ShowWindow((CWnd *)(param_1 + 0x60),5);
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    case 1:
      CWnd::SetFocus((CWnd *)(param_1 + 0x9e0));
      break;
    case 2:
      CWnd::SetFocus((CWnd *)(param_1 + 0x9a0));
      break;
    case 3:
      CWnd::SetFocus((CWnd *)(param_1 + 0x960));
      break;
    case 4:
      CWnd::SetFocus((CWnd *)(param_1 + 0x920));
      break;
    case 5:
      CWnd::SetFocus((CWnd *)(param_1 + 0x8e0));
      break;
    case 6:
      CWnd::SetFocus((CWnd *)(param_1 + 0x8a0));
      break;
    case 7:
      CWnd::SetFocus((CWnd *)(param_1 + 0x860));
      break;
    default:
      CWnd::SetFocus((CWnd *)(param_1 + 0x820));
    }
    g_curItem = g_curItem + -1;
    RefreshValues();
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else if (g_focusState == 8) {
    g_focusState = 0;
    g_curItem = 7;
    CWnd::SetFocus((CWnd *)(param_1 + 0x820));
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),0);
    RefreshValues();
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else if (g_focusState == 9) {
    g_focusState = 8;
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5a0),5);
    CWnd::SetFocus((CWnd *)(param_1 + 0x120));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  else {
    g_focusState = 9;
    CWnd::ShowWindow((CWnd *)(param_1 + 0x60),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0x5e0),5);
    CWnd::SetFocus((CWnd *)(param_1 + 0x5e0));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return;
}

