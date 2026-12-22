// CFactPresetDlg @ 00410b9f  block .text  size 1503

/* NAMES.md: CFactPresetDlg::CFactPresetDlg  [sure] */

CDialog * __thiscall CFactPresetDlg::CFactPresetDlg(CFactPresetDlg *this,CWnd *param_1)

{
  CBrush *pCVar1;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044b476;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x85,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 100));
  local_8._0_1_ = 1;
  CStatic::CStatic((CWnd *)(this + 0xa4));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(this + 0xe4));
  local_8._0_1_ = 3;
  CStatic::CStatic((CWnd *)(this + 0x124));
  local_8._0_1_ = 4;
  CButton::CButton((CWnd *)(this + 0x164));
  local_8._0_1_ = 5;
  CButton::CButton((CWnd *)(this + 0x1a4));
  local_8._0_1_ = 6;
  CButton::CButton((CWnd *)(this + 0x1e4));
  local_8._0_1_ = 7;
  CStatic::CStatic((CWnd *)(this + 0x224));
  local_8._0_1_ = 8;
  CStatic::CStatic((CWnd *)(this + 0x264));
  local_8._0_1_ = 9;
  CStatic::CStatic((CWnd *)(this + 0x2a4));
  local_8._0_1_ = 10;
  CStatic::CStatic((CWnd *)(this + 0x2e4));
  local_8._0_1_ = 0xb;
  CStatic::CStatic((CWnd *)(this + 0x324));
  local_8._0_1_ = 0xc;
  CStatic::CStatic((CWnd *)(this + 0x364));
  local_8._0_1_ = 0xd;
  CStatic::CStatic((CWnd *)(this + 0x3a4));
  local_8._0_1_ = 0xe;
  CStatic::CStatic((CWnd *)(this + 0x3e4));
  local_8._0_1_ = 0xf;
  CStatic::CStatic((CWnd *)(this + 0x424));
  local_8._0_1_ = 0x10;
  CStatic::CStatic((CWnd *)(this + 0x464));
  local_8._0_1_ = 0x11;
  CStatic::CStatic((CWnd *)(this + 0x4a4));
  local_8._0_1_ = 0x12;
  CScrollBar::CScrollBar((CWnd *)(this + 0x4e4));
  local_8._0_1_ = 0x13;
  CScrollBar::CScrollBar((CWnd *)(this + 0x524));
  local_8._0_1_ = 0x14;
  CScrollBar::CScrollBar((CWnd *)(this + 0x564));
  local_8._0_1_ = 0x15;
  CScrollBar::CScrollBar((CWnd *)(this + 0x5a4));
  local_8._0_1_ = 0x16;
  CScrollBar::CScrollBar((CWnd *)(this + 0x5e4));
  local_8._0_1_ = 0x17;
  CScrollBar::CScrollBar((CWnd *)(this + 0x624));
  local_8._0_1_ = 0x18;
  CScrollBar::CScrollBar((CWnd *)(this + 0x664));
  local_8._0_1_ = 0x19;
  CScrollBar::CScrollBar((CWnd *)(this + 0x6a4));
  local_8._0_1_ = 0x1a;
  CStatic::CStatic((CWnd *)(this + 0x6e4));
  local_8._0_1_ = 0x1b;
  CStatic::CStatic((CWnd *)(this + 0x724));
  local_8._0_1_ = 0x1c;
  CStatic::CStatic((CWnd *)(this + 0x764));
  local_8._0_1_ = 0x1d;
  CStatic::CStatic((CWnd *)(this + 0x7a4));
  local_8._0_1_ = 0x1e;
  CStatic::CStatic((CWnd *)(this + 0x7e4));
  local_8._0_1_ = 0x1f;
  CEdit::CEdit((CWnd *)(this + 0x824));
  local_8._0_1_ = 0x20;
  CEdit::CEdit((CWnd *)(this + 0x864));
  local_8._0_1_ = 0x21;
  CEdit::CEdit((CWnd *)(this + 0x8a4));
  local_8._0_1_ = 0x22;
  CEdit::CEdit((CWnd *)(this + 0x8e4));
  local_8._0_1_ = 0x23;
  CEdit::CEdit((CWnd *)(this + 0x924));
  local_8._0_1_ = 0x24;
  CEdit::CEdit((CWnd *)(this + 0x964));
  local_8._0_1_ = 0x25;
  CEdit::CEdit((CWnd *)(this + 0x9a4));
  local_8._0_1_ = 0x26;
  CEdit::CEdit((CWnd *)(this + 0x9e4));
  local_8._0_1_ = 0x27;
  CStatic::CStatic((CWnd *)(this + 0xa24));
  local_8._0_1_ = 0x28;
  CStatic::CStatic((CWnd *)(this + 0xa64));
  local_8._0_1_ = 0x29;
  CStatic::CStatic((CWnd *)(this + 0xaa4));
  local_8._0_1_ = 0x2a;
  CStatic::CStatic((CWnd *)(this + 0xae4));
  local_8._0_1_ = 0x2b;
  CStatic::CStatic((CWnd *)(this + 0xb24));
  local_8._0_1_ = 0x2c;
  CStatic::CStatic((CWnd *)(this + 0xb64));
  local_8._0_1_ = 0x2d;
  CStatic::CStatic((CWnd *)(this + 0xba4));
  local_8._0_1_ = 0x2e;
  CStatic::CStatic((CWnd *)(this + 0xbe4));
  local_8._0_1_ = 0x2f;
  CListBox::CListBox((CWnd *)(this + 0xc24));
  local_8._0_1_ = 0x30;
  *(undefined ***)this = &vftable;
  CFont::CreateFont((CFont *)&g_fontFactPreset,0xf,3,0,0,400,0,0,0,0,0,0,0,0x30,s_Courier_00459cf4);
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x31;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xb4dcf0);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbf0 = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x32;
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xdcdc64);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbec = local_5c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x33;
  if (pCVar1 == (CBrush *)0x0) {
    local_60 = 0;
  }
  else {
    local_60 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbe8 = local_60;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x34;
  if (pCVar1 == (CBrush *)0x0) {
    local_64 = 0;
  }
  else {
    local_64 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbe4 = local_64;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x35;
  if (pCVar1 == (CBrush *)0x0) {
    local_68 = 0;
  }
  else {
    local_68 = CBrush::CBrush(pCVar1,0xffffc8);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbe0 = local_68;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x36;
  if (pCVar1 == (CBrush *)0x0) {
    local_6c = 0;
  }
  else {
    local_6c = CBrush::CBrush(pCVar1,0xb4dcf0);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbdc = local_6c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x37;
  if (pCVar1 == (CBrush *)0x0) {
    local_70 = 0;
  }
  else {
    local_70 = CBrush::CBrush(pCVar1,0x6464fa);
  }
  local_8._0_1_ = 0x30;
  DAT_0045fbd8 = local_70;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8 = CONCAT31(local_8._1_3_,0x38);
  if (pCVar1 == (CBrush *)0x0) {
    local_74 = 0;
  }
  else {
    local_74 = CBrush::CBrush(pCVar1,0xff);
  }
  DAT_0045fbd4 = local_74;
  ExceptionList = local_10;
  return (CDialog *)this;
}

