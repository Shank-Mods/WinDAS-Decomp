// OnDblclkTiming @ 00412295  block .text  size 54

/* NAMES.md: CFactPresetDlg::OnDblclkTiming  [sure] */

void __fastcall CFactPresetDlg::OnDblclkTiming(CCmdTarget *param_1)

{
  CCmdTarget::BeginWaitCursor(param_1);
  DAT_004605cc = CListBox::GetCurSel((int)(param_1 + 0xc24));
  SelectTiming();
  CCmdTarget::EndWaitCursor(param_1);
  return;
}

