// RunSteps @ 0042f85f  block .text  size 1370

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CStepDlg::RunSteps  [sure] */

void CStepDlg::RunSteps(void)

{
  short sVar1;
  char *pcVar2;
  int iVar3;
  CString *extraout_ECX;
  CString *extraout_ECX_00;
  CString *this;
  bool bVar4;
  uint uVar5;
  CCmdTarget *extraout_var;
  CCmdTarget *this_00;
  undefined4 local_24;
  short local_20;
  undefined4 local_1c;
  CString local_18 [4];
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d5bb;
  local_10 = ExceptionList;
  local_1c = 0;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  this_00 = extraout_var;
  CSgCtrl::CSgCtrl(&local_24);
  local_8 = CONCAT31(local_8._1_3_,1);
  while( true ) {
    CCmdTarget::BeginWaitCursor(this_00);
    g_focusState = 1;
    CWnd::SetFocus(*(CWnd **)(this_00 + 0x60));
    g_curItem = 0xffff;
    CListBox::ResetContent((int)(this_00 + 0x83ec));
    if (g_bDebug == 0) {
      CWnd::ShowWindow((CWnd *)(this_00 + 0x846c),0);
      this = extraout_ECX_00;
    }
    else {
      CWnd::ShowWindow((CWnd *)(this_00 + 0x846c),5);
      this = extraout_ECX;
    }
    CString::Format(this,(char *)local_18);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWnd::SetWindowTextA((CWnd *)(this_00 + 0x842c),pcVar2);
    CString::Format(local_18,(char *)local_18);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWnd::SetWindowTextA((CWnd *)(this_00 + 0x83ac),pcVar2);
    if (DAT_0046035a <= DAT_0046035c) {
      if ((g_bDebug != 0) && (DAT_0046035c == DAT_0046035a)) {
        AfxMessageBox(s_Debug_Mode___Prodedure_END___0045bc2c,0,0);
      }
      if (DAT_0046035a < DAT_0046035c) {
        CString::Format((CString *)(int)DAT_0046035c,(char *)local_18);
        this_00 = (CCmdTarget *)0x0;
        uVar5 = 0x24;
        pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
        AfxMessageBox(pcVar2,uVar5,(uint)this_00);
      }
      (**(code **)(*(int *)this_00 + 0xcc))();
      local_8 = local_8 & 0xffffff00;
      CSgCtrl::~CSgCtrl(&local_24);
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      ExceptionList = local_10;
      return;
    }
    if ((this_00[DAT_0046035c * 0x82 + 0x177] == (CCmdTarget)0x63) ||
       (this_00[DAT_0046035c * 0x82 + 0x177] == (CCmdTarget)0xd)) {
      DAT_0046035e = 1;
      CListBox::InsertString((CListBox *)(this_00 + 0x83ec),0xffffffff,0x45bc80);
    }
    else {
      sVar1 = CSgCtrl::GetSgType();
      if (sVar1 == 9) {
        if ((((*(short *)(this_00 + 0x13e) != -1) && (*(short *)(this_00 + 0x140) != -1)) &&
            (*(short *)(this_00 + 0x142) != -1)) &&
           ((byte)*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x174) < 0x17)) {
          SetInternalColor((CStepDlg *)this_00,
                           (char)*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x174));
        }
      }
      else {
        iVar3 = SgSetSignalPatternRgb
                          ((ushort)(byte)*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x172),
                           (ushort)(byte)*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x173),
                           (ushort)(byte)*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x174));
        if (iVar3 == 0) {
          AfxMessageBox(s_SG_set_is_NG__>_can_t_set___Chec_0045bc94,0,0);
        }
      }
      PrcWait(*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x175));
      ShowSignalStatus((int)this_00);
      HideButtons((CStepDlg *)this_00,1);
      HideSliderRows((CStepDlg *)this_00,1);
      HideReadbackRows((CStepDlg *)this_00,1);
      HideProductInfo((int)this_00);
      switch(*(CStepDlg *)(this_00 + DAT_0046035c * 0x82 + 0x177)) {
      case (CStepDlg)0x1:
      case (CStepDlg)0x2:
      case (CStepDlg)0x19:
      case (CStepDlg)0x1b:
      case (CStepDlg)0x1c:
      case (CStepDlg)0x1d:
      case (CStepDlg)0x1e:
      case (CStepDlg)0x1f:
        DAT_0046035e = 0;
        break;
      default:
        DAT_0046035e = 1;
        if (g_bDebug != 0) {
          _DAT_00460350 = 1;
          _DAT_00460352 = 2;
          _DAT_00460354 = 0;
          ShowButtons(this_00);
          DAT_004602da = 0;
          DAT_0046035e = 0;
        }
        break;
      case (CStepDlg)0xa:
      case (CStepDlg)0xb:
        DAT_0046035e = 1;
        bVar4 = g_bDebug != 0;
        if (bVar4) {
          _DAT_00460350 = 1;
          _DAT_00460352 = 0;
          ShowButtons(this_00);
          DAT_004602da = 0;
        }
        DAT_0046035e = (ushort)!bVar4;
        break;
      case (CStepDlg)0x1a:
        DAT_0046035e = 1;
        local_20 = *(short *)(this_00 + DAT_0046035c * 0x82 + 0x178) + -1;
        for (local_14 = 0; local_14 < 0x30; local_14 = local_14 + 1) {
          *(undefined2 *)(&DAT_00460368 + local_14 * 8 + local_20 * 2) =
               *(undefined2 *)(this_00 + local_14 * 2 + DAT_0046035c * 0x82 + 0x17a);
        }
      }
      CWnd::ShowWindow((CWnd *)(this_00 + 0x83ec),0);
      ExecStep();
    }
    CCmdTarget::EndWaitCursor(this_00);
    if (DAT_0046035e == 0) break;
    DAT_0046035c = DAT_0046035c + 1;
  }
  CWnd::ShowWindow((CWnd *)(this_00 + 0x83ec),5);
  local_8 = local_8 & 0xffffff00;
  CSgCtrl::~CSgCtrl(&local_24);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

