// OnHScroll @ 004171c0  block .text  size 580

/* NAMES.md: CFactPresetSimpleDlg::OnHScroll  [sure] */

void __thiscall
CFactPresetSimpleDlg::OnHScroll
          (CFactPresetSimpleDlg *this,uint param_1,uint param_2,CScrollBar *param_3)

{
  short local_8;
  
  if (param_1 != 8) {
    g_focusState = 0;
    local_8 = CScrollBar::GetScrollPos((int)param_3);
    if (param_3 == (CScrollBar *)(this + 0x7e0)) {
      g_curItem = 0;
    }
    if (param_3 == (CScrollBar *)(this + 0x7a0)) {
      g_curItem = 1;
    }
    if (param_3 == (CScrollBar *)(this + 0x760)) {
      g_curItem = 2;
    }
    if (param_3 == (CScrollBar *)(this + 0x720)) {
      g_curItem = 3;
    }
    if (param_3 == (CScrollBar *)(this + 0x6e0)) {
      g_curItem = 4;
    }
    if (param_3 == (CScrollBar *)(this + 0x6a0)) {
      g_curItem = 5;
    }
    if (param_3 == (CScrollBar *)(this + 0x660)) {
      g_curItem = 6;
    }
    if (param_3 == (CScrollBar *)(this + 0x620)) {
      g_curItem = 7;
    }
    switch(param_1) {
    case 0:
      local_8 = local_8 + -1;
      break;
    case 1:
      local_8 = local_8 + 1;
      break;
    case 2:
      local_8 = local_8 + -0x14;
      break;
    case 3:
      local_8 = local_8 + 0x14;
      break;
    case 4:
      local_8 = (short)param_2;
      break;
    case 5:
      local_8 = (short)param_2;
    }
    if (local_8 < (short)(&DAT_004605a4)[g_curItem]) {
      local_8 = (&DAT_004605a4)[g_curItem];
    }
    if ((short)(&DAT_004605b4)[g_curItem] < local_8) {
      local_8 = (&DAT_004605b4)[g_curItem];
    }
    DAT_004605c6 = local_8;
    CEcsMonitor::WriteReg(g_pEcs,(int)*(short *)(g_chsTiming + 2 + g_curItem * 2),(int)local_8,1);
    *(short *)(this + g_curItem * 2 + 0xa48) = DAT_004605c6;
    RefreshValues();
    DAT_004605d4 = 1;
    CScrollBar::SetScrollPos(param_3,(int)DAT_004605c6,1);
    CWnd::ShowWindow((CWnd *)(this + 0x5e0),0);
    CWnd::ShowWindow((CWnd *)(this + 0x5a0),0);
    CWnd::ShowWindow((CWnd *)(this + 0x60),0);
    CWnd::OnHScroll((CWnd *)this,param_1,param_2,param_3);
  }
  return;
}

