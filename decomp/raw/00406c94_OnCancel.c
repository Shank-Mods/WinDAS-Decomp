// OnCancel @ 00406c94  block .text  size 55

/* NAMES.md: CConfigDlg::OnCancel  [sure] */

void __fastcall CConfigDlg::OnCancel(CDialog *param_1)

{
  if (((DAT_0045f7fc == 0) && (DAT_0045f7f8 == 7)) && (DAT_0045f7f4 == 0)) {
    g_bExpert = 1;
  }
  CDialog::OnCancel(param_1);
  return;
}

