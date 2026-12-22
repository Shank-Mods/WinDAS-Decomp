// NextField @ 00413f47  block .text  size 1527

/* NAMES.md: CFactPresetDlg::NextField  [likely] */

void __fastcall CFactPresetDlg::NextField(int param_1)

{
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b86a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (DAT_004605cc != -1) {
    if (DAT_00460590 == 0) {
      switch(g_focusState) {
      case 0:
        g_focusState = 1;
        CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
        CWnd::SetFocus((CWnd *)(param_1 + 0x9e4));
        g_curItem = 0;
        RefreshValues();
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 1:
        switch(g_curItem) {
        case 0:
          CWnd::SetFocus((CWnd *)(param_1 + 0x9a4));
          break;
        case 1:
          CWnd::SetFocus((CWnd *)(param_1 + 0x964));
          break;
        case 2:
          CWnd::SetFocus((CWnd *)(param_1 + 0x924));
          break;
        case 3:
          CWnd::SetFocus((CWnd *)(param_1 + 0x8e4));
          break;
        case 4:
          CWnd::SetFocus((CWnd *)(param_1 + 0x8a4));
          break;
        case 5:
          CWnd::SetFocus((CWnd *)(param_1 + 0x864));
          break;
        default:
          CWnd::SetFocus((CWnd *)(param_1 + 0x824));
          break;
        case 7:
          g_focusState = 9;
          g_curItem = 0xffff;
          RefreshValues();
          CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
          CWnd::ShowWindow((CWnd *)(param_1 + 0x124),0);
          CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
          CWnd::ShowWindow((CWnd *)(param_1 + 0x124),5);
          CWnd::SetFocus((CWnd *)(param_1 + 0x164));
          local_8 = 0xffffffff;
          CString::~CString(local_14);
          ExceptionList = local_10;
          return;
        }
        g_curItem = g_curItem + 1;
        RefreshValues();
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      default:
        g_focusState = 0;
        CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 100),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0xc24));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 9:
        g_focusState = 10;
        CWnd::ShowWindow((CWnd *)(param_1 + 0x124),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0x1a4));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 10:
        g_focusState = 0xb;
        CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0x1e4));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
      }
    }
    else {
      switch(g_focusState) {
      case 0:
        g_focusState = 0xb;
        CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),5);
        CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
        CWnd::SetFocus((CWnd *)(param_1 + 0x1e4));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 1:
        switch(g_curItem) {
        case 0:
          g_focusState = 0;
          g_curItem = 0xffff;
          RefreshValues();
          CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
          CWnd::ShowWindow((CWnd *)(param_1 + 100),5);
          CWnd::SetFocus((CWnd *)(param_1 + 0xc24));
          local_8 = 0xffffffff;
          CString::~CString(local_14);
          ExceptionList = local_10;
          return;
        case 1:
          CWnd::SetFocus((CWnd *)(param_1 + 0x9e4));
          break;
        case 2:
          CWnd::SetFocus((CWnd *)(param_1 + 0x9a4));
          break;
        case 3:
          CWnd::SetFocus((CWnd *)(param_1 + 0x964));
          break;
        case 4:
          CWnd::SetFocus((CWnd *)(param_1 + 0x924));
          break;
        case 5:
          CWnd::SetFocus((CWnd *)(param_1 + 0x8e4));
          break;
        case 6:
          CWnd::SetFocus((CWnd *)(param_1 + 0x8a4));
          break;
        case 7:
          CWnd::SetFocus((CWnd *)(param_1 + 0x864));
          break;
        default:
          CWnd::SetFocus((CWnd *)(param_1 + 0x824));
        }
        g_curItem = g_curItem + -1;
        RefreshValues();
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      default:
        g_focusState = 10;
        CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0xa4));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 9:
        g_focusState = 1;
        g_curItem = 7;
        CWnd::SetFocus((CWnd *)(param_1 + 0x824));
        CWnd::ShowWindow((CWnd *)(param_1 + 0x124),0);
        RefreshValues();
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        break;
      case 10:
        g_focusState = 9;
        CWnd::ShowWindow((CWnd *)(param_1 + 0xa4),0);
        CWnd::ShowWindow((CWnd *)(param_1 + 0x124),5);
        CWnd::SetFocus((CWnd *)(param_1 + 0x164));
        local_8 = 0xffffffff;
        CString::~CString(local_14);
      }
    }
    ExceptionList = local_10;
    return;
  }
  if (g_focusState == 0) {
    g_focusState = 0xb;
    CWnd::ShowWindow((CWnd *)(param_1 + 100),0);
    CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),5);
    CWnd::SetFocus((CWnd *)(param_1 + 0x1e4));
    local_8 = 0xffffffff;
    CString::~CString(local_14);
    ExceptionList = local_10;
    return;
  }
  g_focusState = 0;
  CWnd::ShowWindow((CWnd *)(param_1 + 0xe4),0);
  CWnd::ShowWindow((CWnd *)(param_1 + 100),5);
  CWnd::SetFocus((CWnd *)(param_1 + 0xc24));
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

