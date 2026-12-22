// PreTranslateMessage @ 0044631e  block .text  size 291

/* NAMES.md: CWINDASView::PreTranslateMessage  [sure] */

int __thiscall CWINDASView::PreTranslateMessage(CWINDASView *this,tagMSG *param_1)

{
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044e53a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (param_1->message == 0x100) {
    switch(param_1->wParam) {
    case 0x71:
      OnKeyF2ModelSel((CWnd *)this);
      local_18 = 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      local_24 = local_18;
      break;
    case 0x72:
      OnKeyF3Config((CWnd *)this);
      local_1c = 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      local_24 = local_1c;
      break;
    default:
      goto switchD_0044637a_caseD_2;
    case 0x74:
      OnKeyF5FactPreset((CWnd *)this);
      local_20 = 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      local_24 = local_20;
      break;
    case 0x75:
      OnKeyF6ContSg((CWnd *)this);
      local_24 = 1;
      local_8 = 0xffffffff;
      CString::~CString(local_14);
    }
  }
  else {
switchD_0044637a_caseD_2:
    local_24 = CFormView::PreTranslateMessage((CFormView *)this,param_1);
    local_8 = 0xffffffff;
    CString::~CString(local_14);
  }
  ExceptionList = local_10;
  return local_24;
}

