// StepValue @ 0041741c  block .text  size 703

/* NAMES.md: CFactPresetSimpleDlg::StepValue  [likely] */

undefined4 __fastcall CFactPresetSimpleDlg::StepValue(int param_1)

{
  g_focusState = 0;
  if (DAT_004605c4 < 2) {
    if (DAT_004605c4 == 1) {
      DAT_004605c6 = *(short *)(param_1 + 0xa48 + g_curItem * 2) + 1;
    }
    else if (DAT_004605c4 == -32000) {
      DAT_004605c6 = (&DAT_004605a4)[g_curItem];
    }
    else if (DAT_004605c4 == -0x14) {
      DAT_004605c6 = *(short *)(param_1 + 0xa48 + g_curItem * 2) + -0x14;
    }
    else {
      if (DAT_004605c4 != -1) {
        g_focusState = 0;
        return 0;
      }
      DAT_004605c6 = *(short *)(param_1 + 0xa48 + g_curItem * 2) + -1;
    }
  }
  else if (DAT_004605c4 == 0x14) {
    DAT_004605c6 = *(short *)(param_1 + 0xa48 + g_curItem * 2) + 0x14;
  }
  else {
    if (DAT_004605c4 != 32000) {
      g_focusState = 0;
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
  CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsTiming + 2 + g_curItem * 2),(int)DAT_004605c6,1)
  ;
  *(short *)(param_1 + 0xa48 + g_curItem * 2) = DAT_004605c6;
  RefreshValues();
  DAT_004605d4 = 1;
  switch(g_curItem) {
  case 0:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x7e0),(int)DAT_004605c6,1);
    break;
  case 1:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x7a0),(int)DAT_004605c6,1);
    break;
  case 2:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x760),(int)DAT_004605c6,1);
    break;
  case 3:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x720),(int)DAT_004605c6,1);
    break;
  case 4:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x6e0),(int)DAT_004605c6,1);
    break;
  case 5:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x6a0),(int)DAT_004605c6,1);
    break;
  case 6:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x660),(int)DAT_004605c6,1);
    break;
  case 7:
    CScrollBar::SetScrollPos((CScrollBar *)(param_1 + 0x620),(int)DAT_004605c6,1);
  }
  return 1;
}

