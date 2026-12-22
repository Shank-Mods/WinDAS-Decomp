// ~CModelSelDlg @ 00422dd3  block .text  size 581

/* NAMES.md: CModelSelDlg::~CModelSelDlg  [sure] */

void __fastcall CModelSelDlg::~CModelSelDlg(CDialog *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0044ca64;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined ***)param_1 = &vftable;
  local_8 = 3;
  if (g_brush1 != (int *)0x0) {
    (**(code **)(*g_brush1 + 4))(1);
  }
  if (DAT_0046057c != (int *)0x0) {
    (**(code **)(*DAT_0046057c + 4))(1);
  }
  if (DAT_00460578 != (int *)0x0) {
    (**(code **)(*DAT_00460578 + 4))(1);
  }
  if (g_brush2 != (int *)0x0) {
    (**(code **)(*g_brush2 + 4))(1);
  }
  if (DAT_00460570 != (int *)0x0) {
    (**(code **)(*DAT_00460570 + 4))(1);
  }
  if (DAT_0046056c != (int *)0x0) {
    (**(code **)(*DAT_0046056c + 4))(1);
  }
  if (*(int *)(param_1 + 0x60) != 0) {
    free(*(void **)(param_1 + 0x60));
  }
  if (*(int *)(param_1 + 0x6c) != 0) {
    free(*(void **)(param_1 + 0x6c));
  }
  if (*(int *)(param_1 + 0x74) != 0) {
    free(*(void **)(param_1 + 0x74));
  }
  if (*(int *)(param_1 + 0x84) != 0) {
    free(*(void **)(param_1 + 0x84));
  }
  if (*(int *)(param_1 + 0x7c) != 0) {
    free(*(void **)(param_1 + 0x7c));
  }
  if (*(int *)(param_1 + 0x98) != 0) {
    free(*(void **)(param_1 + 0x98));
  }
  ModelDb_FreeDisplayTable(g_modelDisplayTable);
  local_8._0_1_ = 2;
  CMSFlexGrid::~CMSFlexGrid((CWnd *)(param_1 + 0x120));
  local_8._0_1_ = 1;
  CListBox::~CListBox((CListBox *)(param_1 + 0xe0));
  local_8 = (uint)local_8._1_3_ << 8;
  CStatic::~CStatic((CStatic *)(param_1 + 0xa0));
  local_8 = 0xffffffff;
  CDialog::~CDialog(param_1);
  ExceptionList = local_10;
  return;
}

