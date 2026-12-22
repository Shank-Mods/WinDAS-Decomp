// OnReleaseVer @ 0040f03f  block .text  size 773

/* NAMES.md: CExpertDlg::OnReleaseVer  [sure] */

void __fastcall CExpertDlg::OnReleaseVer(int param_1)

{
  short local_24;
  char local_20 [4];
  short local_1c;
  undefined4 local_18;
  void *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044af6e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CReleaseFile::CReleaseFile(&local_18);
  local_8 = 0;
  HideTimingEdit(param_1);
  local_1c = GetReleaseCount(1);
  local_14 = calloc(0x33,(int)local_1c);
  ReadReleaseRecords(local_14,1,local_1c);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x0);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x1);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x2);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x3);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x4);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x5);
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)0x6);
  CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCellAlignment((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCellAlignment((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetCellAlignment((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  CMSFlexGrid::SetRows((CWnd *)(param_1 + 0x2e0));
  for (local_24 = 1; local_24 <= local_1c; local_24 = local_24 + 1) {
    CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(param_1 + 0x2e0),(CWnd *)(int)local_24);
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    _itoa((int)local_24,local_20,10);
    CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCellAlignment((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x2e0));
    CMSFlexGrid::SetText((CWnd *)(param_1 + 0x2e0));
  }
  free(local_14);
  ShowGrid(param_1);
  local_8 = 0xffffffff;
  CReleaseFile::~CReleaseFile(&local_18);
  ExceptionList = local_10;
  return;
}

