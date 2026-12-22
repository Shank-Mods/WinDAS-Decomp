// OnSelchangeEcsPort @ 0040690a  block .text  size 80

/* NAMES.md: CConfigDlg::OnSelchangeEcsPort  [likely] */

void __fastcall CConfigDlg::OnSelchangeEcsPort(int param_1)

{
  DAT_0045f7fc = CComboBox::GetCurSel(param_1 + 0x120);
  if ((DAT_0045f7fc != 0) && (DAT_0045f7fc == DAT_0045f7f4)) {
    DAT_0045f7fc = DAT_0045f80c;
    AfxMessageBox(s_Ecs_Port_is_same_as_SG_Port__>_C_004597a8,0,0);
  }
  return;
}

