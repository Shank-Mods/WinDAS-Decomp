// ShowReadback @ 004342e8  block .text  size 647

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CStepDlg::ShowReadback  [likely] */

void CStepDlg::ShowReadback(void)

{
  char *pcVar1;
  CString *this;
  CStepDlg *this_00;
  int iVar2;
  int iVar3;
  CStepDlg *pCVar4;
  undefined2 uVar5;
  undefined4 in_stack_ffffffe0;
  CString local_1c [2];
  CString aCStack_1a [2];
  int local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d734;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_1c);
  local_8 = 0;
  pCVar4 = this_00;
  HideReadbackRows(this_00,1);
  _DAT_004602d8 = 0;
  for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
    (&DAT_004602fc)[local_14] = 0;
  }
  local_14 = 0;
  while ((uVar5 = (undefined2)in_stack_ffffffe0, local_14 < 4 &&
         (0 < *(short *)(&DAT_00460314 + local_14 * 2)))) {
    _DAT_004602d8 = local_14 + 1;
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(&DAT_00460314 + local_14 * 2));
    CString::Format(local_1c,(char *)local_1c);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA(*(CWnd **)(pcVar1 + local_14 * 4 + 0x108),pcVar1);
    if (pcVar1[DAT_0046035c * 0x82 + 0x177] == '\x1d') {
      CEcsMonitor::WriteReg
                ((CEcsMonitor *)g_pEcs,(int)*(short *)(DAT_0046035c * 0x82 + 0x1a9),
                 (int)*(short *)(DAT_0046035c * 0x82 + 0x1ab),1);
    }
    local_18 = CEcsMonitor::ReadReg
                         ((CEcsMonitor *)g_pEcs,(int)*(short *)(&DAT_00460314 + local_14 * 2),
                          (uint *)(local_1c + -4),1);
    (&DAT_004602fc)[local_14] = uVar5;
    this = (CString *)(int)(short)(&DAT_004602fc)[local_14];
    CString::Format(this,(char *)local_1c);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    iVar2 = 0x4344a7;
    CWnd::SetWindowTextA(*(CWnd **)(this + local_14 * 4 + 0xe8),pcVar1);
    iVar3 = 0x4344bc;
    CWnd::ShowWindow(*(CWnd **)(iVar2 + 0x108 + local_14 * 4),5);
    in_stack_ffffffe0 = 5;
    pCVar4 = (CStepDlg *)0x4344d1;
    CWnd::ShowWindow(*(CWnd **)(iVar3 + 0xe8 + local_14 * 4),5);
    local_14 = local_14 + 1;
  }
  if (pCVar4[DAT_0046035c * 0x82 + 0x177] == (CStepDlg)0x1d) {
    CWnd::ShowWindow(*(CWnd **)(pCVar4 + 0xf0),0);
    CString::Format((CString *)(int)DAT_004602fe,(char *)local_1c);
    pcVar1 = (char *)FUN_00404940((undefined4 *)local_1c);
    CWnd::SetWindowTextA(*(CWnd **)(pcVar1 + 0xf0),pcVar1);
    CWnd::ShowWindow(pCRam000000f5,5);
  }
  local_8 = 0xffffffff;
  CString::~CString(local_1c);
  ExceptionList = local_10;
  return;
}

