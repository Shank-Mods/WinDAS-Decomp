// MoveTimingSelection @ 0041277f  block .text  size 144

/* NAMES.md: CFactPresetDlg::MoveTimingSelection  [likely] */

void __thiscall CFactPresetDlg::MoveTimingSelection(CFactPresetDlg *this,char param_1)

{
  short sVar1;
  short local_c;
  
  sVar1 = *(short *)(g_mdlBlock + 0x10);
  local_c = CListBox::GetCurSel((int)(this + 0xc24));
  if (param_1 == '\x01') {
    local_c = local_c + 1;
  }
  if (param_1 == -1) {
    local_c = local_c + -1;
  }
  if (local_c < 0) {
    local_c = 0;
  }
  if (sVar1 < local_c) {
    local_c = sVar1 + -1;
  }
  CListBox::SetCurSel((CListBox *)(this + 0xc24),(int)local_c);
  return;
}

