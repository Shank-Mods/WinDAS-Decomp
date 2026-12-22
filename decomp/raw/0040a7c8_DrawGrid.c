// DrawGrid @ 0040a7c8  block .text  size 678

/* NAMES.md: CDcnvPointDlg::DrawGrid  [likely] */

undefined4 __fastcall CDcnvPointDlg::DrawGrid(int param_1)

{
  int local_24;
  short local_1c;
  short local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044aba6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CWnd::MoveWindow(*(CWnd **)(param_1 + 0x164),400,100,400,0x15e,1);
  CString::CString(local_14);
  local_8 = 0;
  *(short *)(param_1 + 0x60) = (short)(0x12c0 / (longlong)(DAT_0045bab4 + 1));
  *(short *)(param_1 + 0x62) = (short)(0xe10 / (longlong)(DAT_0045bab6 + 1));
  CMSFlexGrid::SetCols((CWnd *)(param_1 + 0x124));
  CMSFlexGrid::SetRows((CWnd *)(param_1 + 0x124));
  CMSFlexGrid::SetColWidth((CMSFlexGrid *)(param_1 + 0x124),(CWnd *)0x0);
  for (local_18 = 0; (int)local_18 < DAT_0045bab4 + 1; local_18 = local_18 + 1) {
    for (local_1c = 0; (int)local_1c < DAT_0045bab6 + 1; local_1c = local_1c + 1) {
      CMSFlexGrid::SetCol((CWnd *)(param_1 + 0x124));
      CMSFlexGrid::SetRow((CWnd *)(param_1 + 0x124));
      CMSFlexGrid::SetCellAlignment((CWnd *)(param_1 + 0x124));
    }
  }
  local_24 = param_1;
  for (local_18 = 1; (int)local_18 < DAT_0045bab4 + 1; local_18 = local_18 + 1) {
    CMSFlexGrid::SetColWidth((CMSFlexGrid *)(local_24 + 0x124),(CWnd *)(int)local_18);
    CMSFlexGrid::SetRow((CWnd *)(local_24 + 0x124));
    CMSFlexGrid::SetCol((CWnd *)(local_24 + 0x124));
    CString::Format((CString *)(int)local_18,(char *)local_14);
    local_24 = FUN_00404940((undefined4 *)local_14);
    CMSFlexGrid::SetText((CWnd *)(local_24 + 0x124));
  }
  for (local_18 = 1; (int)local_18 < DAT_0045bab6 + 1; local_18 = local_18 + 1) {
    CMSFlexGrid::SetRowHeight((CMSFlexGrid *)(local_24 + 0x124),(CWnd *)(int)local_18);
    CMSFlexGrid::SetCol((CWnd *)(local_24 + 0x124));
    CMSFlexGrid::SetRow((CWnd *)(local_24 + 0x124));
    CString::Format((CString *)(local_18 + 0x40),(char *)local_14);
    local_24 = FUN_00404940((undefined4 *)local_14);
    CMSFlexGrid::SetText((CWnd *)(local_24 + 0x124));
  }
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return 1;
}

