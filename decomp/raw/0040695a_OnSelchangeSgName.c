// OnSelchangeSgName @ 0040695a  block .text  size 302

/* NAMES.md: CConfigDlg::OnSelchangeSgName  [sure] */

void __fastcall CConfigDlg::OnSelchangeSgName(int param_1)

{
  DAT_0045f7f8 = CComboBox::GetCurSel(param_1 + 0x60);
  switch(DAT_0045f7f8) {
  case 0:
  case 1:
  case 2:
  case 3:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 4:
  case 5:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 6:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),1);
    break;
  case 7:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  case 8:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
    break;
  default:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),1);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),1);
    break;
  case 10:
    CWnd::EnableWindow((CWnd *)(param_1 + 0xa0),0);
    CWnd::EnableWindow((CWnd *)(param_1 + 0xe0),0);
  }
  return;
}

