// ShowButtons @ 00433f40  block .text  size 893

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CStepDlg::ShowButtons  [likely] */

void __fastcall CStepDlg::ShowButtons(void *param_1)

{
  char *pcVar1;
  LPARAM LVar2;
  CString *this;
  short local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d721;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  local_18 = 0;
  while( true ) {
    if (4 < local_18) {
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
    if (*(short *)(&DAT_00460350 + local_18 * 2) == 0) break;
    DAT_004602dc = local_18 + 1;
    pcVar1 = (char *)FUN_00404940((undefined4 *)
                                  (&DAT_0046009c + *(short *)(&DAT_00460350 + local_18 * 2) * 4));
    CWnd::SetWindowTextA(*(CWnd **)((int)param_1 + local_18 * 4 + 0x60),pcVar1);
    CWnd::ShowWindow(*(CWnd **)((int)param_1 + local_18 * 4 + 0x60),5);
    switch(*(undefined1 *)((int)param_1 + DAT_0046035c * 0x82 + 0x177)) {
    case 1:
    case 2:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
      *(ushort *)(&DAT_00460344 + local_18 * 2) =
           (ushort)*(byte *)((int)param_1 + (int)local_18 + DAT_0046035c * 0x82 + 0x18d);
      break;
    case 0x19:
      *(ushort *)(&DAT_00460344 + local_18 * 2) =
           (ushort)*(byte *)((int)param_1 + (int)local_18 + DAT_0046035c * 0x82 + 399);
      if ((((local_18 == 2) && (_DAT_00460354 == 0x11)) && (DAT_00460348 == 0)) &&
         (DAT_00460348 = DAT_0046035c + -1, DAT_00460510 == 1)) {
        DAT_00460348 = DAT_0046035c;
      }
      if (((local_18 == 3) && (sRam00460356 == 6)) && (uRam0046034a == 0)) {
        uRam0046034a = (ushort)*(byte *)((int)&g_pStepDlg + DAT_0046050e + 3);
      }
      if (((local_18 == 4) && (_DAT_00460358 == 0xe)) && (sRam0046034c == 0)) {
        sRam0046034c = DAT_0046035c;
      }
    }
    if (g_bDebug == 0) {
      CWnd::ShowWindow(*(CWnd **)((int)param_1 + local_18 * 4 + 0x74),0);
    }
    else {
      if (((*(short *)(&DAT_00460350 + local_18 * 2) != 1) &&
          (*(short *)(&DAT_00460350 + local_18 * 2) != 2)) &&
         ((this = (CString *)0x0, *(short *)(&DAT_00460344 + local_18 * 2) == 0 ||
          (this = (CString *)(int)DAT_0046035a,
          (int)this < (int)*(short *)(&DAT_00460344 + local_18 * 2))))) {
        CString::Format(this,(char *)local_14);
        LVar2 = FUN_00404940((undefined4 *)local_14);
        CListBox::InsertString((CListBox *)((int)param_1 + 0x83ec),0xffffffff,LVar2);
        AfxMessageBox(s_JUMP_data_is_NG__>_not_registere_0045cbe8,0,0);
      }
      if (DAT_0046035e != 0) {
        _DAT_00460344 = 0;
      }
      FixupButtonJumps();
      CWnd::ShowWindow(*(CWnd **)((int)param_1 + local_18 * 4 + 0x74),5);
      CString::Format((CString *)(int)local_18,(char *)local_14);
      pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
      CWnd::SetWindowTextA(*(CWnd **)((int)param_1 + local_18 * 4 + 0x74),pcVar1);
    }
    local_18 = local_18 + 1;
  }
  HideButtons(param_1,local_18 + 1);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

