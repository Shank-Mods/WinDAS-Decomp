// OnOK @ 0042d197  block .text  size 37

/* NAMES.md: CProcSelDlg::OnOK  [sure] */

void __fastcall CProcSelDlg::OnOK(int param_1)

{
  int iVar1;
  
  iVar1 = CListBox::GetCurSel(param_1 + 0x60);
  if (iVar1 != -1) {
    RunSelectedProcedure();
  }
  return;
}

