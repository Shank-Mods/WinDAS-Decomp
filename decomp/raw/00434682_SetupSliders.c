// SetupSliders @ 00434682  block .text  size 1477

/* NAMES.md: CStepDlg::SetupSliders  [likely] */

void CStepDlg::SetupSliders(short param_1)

{
  undefined2 uVar1;
  char *pcVar2;
  uint uVar3;
  CString *this;
  int iVar4;
  CStepDlg *extraout_var;
  CStepDlg *pCVar5;
  int iVar6;
  uint in_stack_ffffffac;
  undefined1 local_50 [4];
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  tagRECT local_3c;
  tagRECT local_2c;
  short local_1c;
  CString local_18 [4];
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d747;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  local_2c.left = (LONG)*(short *)(extraout_var + 0x144);
  local_2c.top = (LONG)*(short *)(extraout_var + 0x146);
  local_2c.right = (LONG)*(short *)(extraout_var + 0x148);
  local_2c.bottom = (LONG)*(short *)(extraout_var + 0x14a);
  local_3c.left = (LONG)*(short *)(extraout_var + 0x150);
  local_3c.top = (LONG)*(short *)(extraout_var + 0x146);
  local_3c.right = (LONG)*(short *)(extraout_var + 0x152);
  local_3c.bottom = (LONG)*(short *)(extraout_var + 0x14a);
  local_50 = (undefined1  [4])(int)*(short *)(extraout_var + 0x154);
  local_4c = (int)*(short *)(extraout_var + 0x146);
  local_48 = (int)*(short *)(extraout_var + 0x156);
  local_44 = (int)*(short *)(extraout_var + 0x14a);
  pCVar5 = extraout_var;
  if (param_1 == 0) {
    for (local_1c = 0; local_1c < 8; local_1c = local_1c + 1) {
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 0x88),&local_2c,1);
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 0xa8),&local_3c,1);
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 200),(tagRECT *)local_50,1);
      local_2c.top = local_2c.top + *(short *)(pCVar5 + 0x14e);
      local_2c.bottom = local_2c.bottom + *(short *)(pCVar5 + 0x14e);
      local_3c.top = local_3c.top + *(short *)(pCVar5 + 0x14e);
      local_3c.bottom = local_3c.bottom + *(short *)(pCVar5 + 0x14e);
      local_4c = local_4c + *(short *)(pCVar5 + 0x14e);
      local_44 = local_44 + *(short *)(pCVar5 + 0x14e);
    }
  }
  else {
    for (local_1c = 0; local_1c < 8; local_1c = local_1c + 1) {
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 0x88),&local_2c,1);
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 0xa8),&local_3c,1);
      CWnd::MoveWindow(*(CWnd **)(pCVar5 + local_1c * 4 + 200),(tagRECT *)local_50,1);
      local_2c.top = local_2c.top + *(short *)(pCVar5 + 0x14e) * 2;
      local_2c.bottom = local_2c.bottom + *(short *)(pCVar5 + 0x14e) * 2;
      local_3c.top = local_3c.top + *(short *)(pCVar5 + 0x14e) * 2;
      local_3c.bottom = local_3c.bottom + *(short *)(pCVar5 + 0x14e) * 2;
      local_4c = local_4c + *(short *)(pCVar5 + 0x14e) * 2;
      local_44 = local_44 + *(short *)(pCVar5 + 0x14e) * 2;
    }
  }
  for (local_1c = 0; local_1c < 8; local_1c = local_1c + 1) {
    *(undefined2 *)(&DAT_004602e0 + local_1c * 2) = 0xffff;
  }
  if (0 < *(int *)(g_chsBlock + 0x544)) {
    local_1c = 0;
    while ((local_1c < 8 && (0 < *(short *)(&DAT_00460324 + local_1c * 2)))) {
      for (local_14 = 0; (int)local_14 < *(int *)(g_chsBlock + 0x544); local_14 = local_14 + 1) {
        if (*(short *)(g_chsBlock + 0x548 + local_14 * 2) ==
            *(short *)(&DAT_00460324 + local_1c * 2)) {
          *(undefined2 *)(&DAT_004602e0 + local_1c * 2) =
               *(undefined2 *)(g_chsBlock + 0x5ac + local_14 * 2);
          *(undefined2 *)(&DAT_004602e2 + local_1c * 2) = 0xffff;
          break;
        }
      }
      local_1c = local_1c + 1;
    }
  }
  HideSliderRows(pCVar5,1);
  DAT_004602da = 0;
  local_1c = 0;
  while( true ) {
    if (7 < local_1c) {
      local_8 = 0xffffffff;
      CString::~CString(local_18);
      ExceptionList = local_10;
      return;
    }
    if (*(short *)(&DAT_00460324 + local_1c * 2) < 1) break;
    DAT_004602da = local_1c + 1;
    CEcsBus::GetRegName(g_pEcs,(int)*(short *)(&DAT_00460324 + local_1c * 2));
    CString::Format(this,(char *)local_18);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    CWnd::SetWindowTextA(*(CWnd **)(pcVar2 + local_1c * 4 + 200),pcVar2);
    uVar1 = CEcsBus::GetRegMax(g_pEcs,(int)*(short *)(&DAT_00460324 + local_1c * 2));
    (&DAT_004605b4)[local_1c] = uVar1;
    uVar1 = CEcsBus::GetRegMin(g_pEcs,(int)*(short *)(&DAT_00460324 + local_1c * 2));
    (&DAT_004605a4)[local_1c] = uVar1;
    CScrollBar::SetScrollRange
              (*(CScrollBar **)(local_1c * 4 + 0x89),(int)(short)(&DAT_004605a4)[local_1c],
               (int)(short)(&DAT_004605b4)[local_1c],1);
    local_40 = CEcsMonitor::ReadReg
                         ((CEcsMonitor *)g_pEcs,(int)*(short *)(&DAT_00460324 + local_1c * 2),
                          (uint *)(local_18 + -0x3c),1);
    if ((&DAT_004605a4)[local_1c] == 0) {
      *(short *)(&DAT_00460594 + local_1c * 2) = (short)in_stack_ffffffac;
    }
    else {
      uVar3 = SignExtend8(in_stack_ffffffac);
      *(short *)(&DAT_00460594 + local_1c * 2) = (short)uVar3;
    }
    CScrollBar::SetScrollPos
              (*(CScrollBar **)(local_1c * 4 + 0x89),(int)*(short *)(&DAT_00460594 + local_1c * 2),1
              );
    iVar4 = (int)*(short *)(&DAT_00460594 + local_1c * 2);
    CString::Format((CString *)(int)local_1c,(char *)local_18);
    pcVar2 = (char *)FUN_00404940((undefined4 *)local_18);
    iVar6 = 0x434be4;
    CWnd::SetWindowTextA(*(CWnd **)(iVar4 + 0xa8 + local_1c * 4),pcVar2);
    iVar4 = 0x434bf9;
    CWnd::ShowWindow(*(CWnd **)(iVar6 + 0x88 + local_1c * 4),5);
    iVar6 = 0x434c0e;
    CWnd::ShowWindow(*(CWnd **)(iVar4 + 0xa8 + local_1c * 4),5);
    in_stack_ffffffac = 5;
    CWnd::ShowWindow(*(CWnd **)(iVar6 + 200 + local_1c * 4),5);
    local_1c = local_1c + 1;
  }
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

