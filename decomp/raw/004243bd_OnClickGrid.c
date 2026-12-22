// OnClickGrid @ 004243bd  block .text  size 251

/* NAMES.md: CModelSelDlg::OnClickGrid  [likely] */

void __fastcall CModelSelDlg::OnClickGrid(void *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_1c [2];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cae6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CGlobals::CGlobals(local_1c);
  local_8 = 0;
  iVar1 = CMSFlexGrid::GetRow((CWnd *)((int)param_1 + 0x120));
  local_14 = CMSFlexGrid::GetCol((CWnd *)((int)param_1 + 0x120));
  iVar2 = CMSFlexGrid::GetRowSel((CWnd *)((int)param_1 + 0x120));
  if ((iVar1 == 1) && (0 < iVar2 + -1)) {
    if (local_14 == 1) {
      SortByName(param_1);
    }
    else if (local_14 == 2) {
      SortByChassis(param_1);
    }
    else if (local_14 == 5) {
      SortByCustomer(param_1);
    }
  }
  if (iVar1 + -1 < -1) {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_1c);
  }
  else if (iVar1 + -1 < (int)*(short *)((int)param_1 + 0x6a)) {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_1c);
  }
  else {
    local_8 = 0xffffffff;
    CGlobals::~CGlobals(local_1c);
  }
  ExceptionList = local_10;
  return;
}

