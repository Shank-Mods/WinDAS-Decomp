// FillGrid @ 0042312f  block .text  size 1594

/* NAMES.md: CModelSelDlg::FillGrid  [likely] */

void __thiscall CModelSelDlg::FillGrid(CModelSelDlg *this,short param_1,undefined2 param_2)

{
  undefined4 uVar1;
  char local_10 [8];
  short local_8;
  
  if (param_1 == 0) {
    CMSFlexGrid::SetCols((CWnd *)(this + 0x120));
    CMSFlexGrid::SetRows((CWnd *)(this + 0x120));
    if (*(short *)(this + 0x6a) < 0x14) {
      CMSFlexGrid::SetRows((CWnd *)(this + 0x120));
    }
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x0);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x1);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x2);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x3);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x4);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x5);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x6);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x7);
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(this + 0x120),(CWnd *)0x8);
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    if (*(short *)(this + 0x6a) < 0x14) {
      DAT_0045fee8 = 0x14;
    }
    else {
      DAT_0045fee8 = *(short *)(this + 0x6a);
    }
    for (local_8 = 1; local_8 <= DAT_0045fee8; local_8 = local_8 + 1) {
      CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(this + 0x120),(CWnd *)(int)local_8);
      CMSFlexGrid::SetRow((CWnd *)(this + 0x120));
      sprintf(local_10,&DAT_0045af44,(int)local_8);
      CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    }
    CMSFlexGrid::SetRow((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
  }
  if (param_1 == 0) {
    g_modelDisplayTable = 0;
    uVar1 = ModelDb_BuildDisplayTable(&g_modelDisplayTable);
    *(short *)(this + 0x94) = (short)uVar1;
  }
  else {
    *(undefined2 *)(this + 0x94) = param_2;
  }
  CMSFlexGrid::SetRedraw((CWnd *)(this + 0x120));
  for (local_8 = 0; (int)local_8 <= *(short *)(this + 0x94) + -1; local_8 = local_8 + 1) {
    CMSFlexGrid::SetRow((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCol((CWnd *)(this + 0x120));
    CMSFlexGrid::SetCellAlignment((CWnd *)(this + 0x120));
    CMSFlexGrid::SetText((CWnd *)(this + 0x120));
  }
  CMSFlexGrid::SetRedraw((CWnd *)(this + 0x120));
  return;
}

