// OnHScroll @ 0041280f  block .text  size 608

/* NAMES.md: CFactPresetDlg::OnHScroll  [sure] */

void __thiscall
CFactPresetDlg::OnHScroll(CFactPresetDlg *this,uint param_1,uint param_2,CScrollBar *param_3)

{
  short local_8;
  
  if ((param_1 != 8) && (DAT_004605d0 != -1)) {
    g_focusState = 1;
    local_8 = CScrollBar::GetScrollPos((int)param_3);
    if (param_3 == (CScrollBar *)(this + 0x6a4)) {
      g_curItem = 0;
    }
    if (param_3 == (CScrollBar *)(this + 0x664)) {
      g_curItem = 1;
    }
    if (param_3 == (CScrollBar *)(this + 0x624)) {
      g_curItem = 2;
    }
    if (param_3 == (CScrollBar *)(this + 0x5e4)) {
      g_curItem = 3;
    }
    if (param_3 == (CScrollBar *)(this + 0x5a4)) {
      g_curItem = 4;
    }
    if (param_3 == (CScrollBar *)(this + 0x564)) {
      g_curItem = 5;
    }
    if (param_3 == (CScrollBar *)(this + 0x524)) {
      g_curItem = 6;
    }
    if (param_3 == (CScrollBar *)(this + 0x4e4)) {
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
    (&g_factPresetValues)[g_curItem] = DAT_004605c6;
    RefreshValues();
    DAT_004605d4 = 1;
    CScrollBar::SetScrollPos(param_3,(int)DAT_004605c6,1);
    CWnd::ShowWindow((CWnd *)(this + 100),0);
    CWnd::ShowWindow((CWnd *)(this + 0xa4),0);
    CWnd::ShowWindow((CWnd *)(this + 0x124),0);
    CWnd::ShowWindow((CWnd *)(this + 0xe4),0);
    CWnd::OnHScroll((CWnd *)this,param_1,param_2,param_3);
  }
  return;
}

