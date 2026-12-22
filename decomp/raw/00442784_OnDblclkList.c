// OnDblclkList @ 00442784  block .text  size 154

/* NAMES.md: CViewerDlg::OnDblclkList  [sure] */

void CViewerDlg::OnDblclkList(void)

{
  int iVar1;
  CString *this;
  int extraout_var;
  void *pvVar2;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dfef;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  CListBox::ResetContent(extraout_var + 0xa0);
  CString::Format(this,(char *)local_14);
  iVar1 = FUN_00404940((undefined4 *)local_14);
  CListBox::InsertString((CListBox *)(iVar1 + 0xa0),0xffffffff,iVar1);
  pvVar2 = (void *)0x4427f4;
  DAT_004606dc = CListBox::GetCurSel(iVar1 + 0x60);
  ViewFile(pvVar2);
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

