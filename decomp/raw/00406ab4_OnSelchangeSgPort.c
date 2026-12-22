// OnSelchangeSgPort @ 00406ab4  block .text  size 80

/* NAMES.md: CConfigDlg::OnSelchangeSgPort  [sure] */

void __fastcall CConfigDlg::OnSelchangeSgPort(int param_1)

{
  DAT_0045f7f4 = CComboBox::GetCurSel(param_1 + 0xa0);
  if ((DAT_0045f7f4 != 0) && (DAT_0045f7f4 == DAT_0045f7fc)) {
    DAT_0045f7f4 = DAT_0045f804;
    AfxMessageBox(s_SG_Port_is_same_as_Ecs_Port__>_C_004597d8,0,0);
  }
  return;
}

