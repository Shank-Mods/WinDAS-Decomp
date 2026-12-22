// OnOK @ 0044445f  block .text  size 40

/* NAMES.md: CAboutDlg::OnOK  [sure] */

void __fastcall CAboutDlg::OnOK(CDialog *param_1)

{
  if (g_aboutSwitchBits != 3) {
    g_aboutSwitchBits = 0;
  }
  CDialog::OnOK(param_1);
  return;
}

