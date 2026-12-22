// CFactPresetSimpleDlg @ 00415740  block .text  size 1399

/* NAMES.md: CFactPresetSimpleDlg::CFactPresetSimpleDlg  [sure] */

CDialog * __thiscall
CFactPresetSimpleDlg::CFactPresetSimpleDlg(CFactPresetSimpleDlg *this,CWnd *param_1)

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
  puStack_c = &LAB_0044bb6e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x6c,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  CButton::CButton((CWnd *)(this + 0xa0));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(this + 0xe0));
  local_8._0_1_ = 3;
  CButton::CButton((CWnd *)(this + 0x120));
  local_8._0_1_ = 4;
  CButton::CButton((CWnd *)(this + 0x160));
  local_8._0_1_ = 5;
  CStatic::CStatic((CWnd *)(this + 0x1a0));
  local_8._0_1_ = 6;
  CStatic::CStatic((CWnd *)(this + 0x1e0));
  local_8._0_1_ = 7;
  CStatic::CStatic((CWnd *)(this + 0x220));
  local_8._0_1_ = 8;
  CStatic::CStatic((CWnd *)(this + 0x260));
  local_8._0_1_ = 9;
  CStatic::CStatic((CWnd *)(this + 0x2a0));
  local_8._0_1_ = 10;
  CStatic::CStatic((CWnd *)(this + 0x2e0));
  local_8._0_1_ = 0xb;
  CStatic::CStatic((CWnd *)(this + 800));
  local_8._0_1_ = 0xc;
  CStatic::CStatic((CWnd *)(this + 0x360));
  local_8._0_1_ = 0xd;
  CStatic::CStatic((CWnd *)(this + 0x3a0));
  local_8._0_1_ = 0xe;
  CStatic::CStatic((CWnd *)(this + 0x3e0));
  local_8._0_1_ = 0xf;
  CStatic::CStatic((CWnd *)(this + 0x420));
  local_8._0_1_ = 0x10;
  CStatic::CStatic((CWnd *)(this + 0x460));
  local_8._0_1_ = 0x11;
  CStatic::CStatic((CWnd *)(this + 0x4a0));
  local_8._0_1_ = 0x12;
  CStatic::CStatic((CWnd *)(this + 0x4e0));
  local_8._0_1_ = 0x13;
  CStatic::CStatic((CWnd *)(this + 0x520));
  local_8._0_1_ = 0x14;
  CStatic::CStatic((CWnd *)(this + 0x560));
  local_8._0_1_ = 0x15;
  CStatic::CStatic((CWnd *)(this + 0x5a0));
  local_8._0_1_ = 0x16;
  CStatic::CStatic((CWnd *)(this + 0x5e0));
  local_8._0_1_ = 0x17;
  CScrollBar::CScrollBar((CWnd *)(this + 0x620));
  local_8._0_1_ = 0x18;
  CScrollBar::CScrollBar((CWnd *)(this + 0x660));
  local_8._0_1_ = 0x19;
  CScrollBar::CScrollBar((CWnd *)(this + 0x6a0));
  local_8._0_1_ = 0x1a;
  CScrollBar::CScrollBar((CWnd *)(this + 0x6e0));
  local_8._0_1_ = 0x1b;
  CScrollBar::CScrollBar((CWnd *)(this + 0x720));
  local_8._0_1_ = 0x1c;
  CScrollBar::CScrollBar((CWnd *)(this + 0x760));
  local_8._0_1_ = 0x1d;
  CScrollBar::CScrollBar((CWnd *)(this + 0x7a0));
  local_8._0_1_ = 0x1e;
  CScrollBar::CScrollBar((CWnd *)(this + 0x7e0));
  local_8._0_1_ = 0x1f;
  CEdit::CEdit((CWnd *)(this + 0x820));
  local_8._0_1_ = 0x20;
  CEdit::CEdit((CWnd *)(this + 0x860));
  local_8._0_1_ = 0x21;
  CEdit::CEdit((CWnd *)(this + 0x8a0));
  local_8._0_1_ = 0x22;
  CEdit::CEdit((CWnd *)(this + 0x8e0));
  local_8._0_1_ = 0x23;
  CEdit::CEdit((CWnd *)(this + 0x920));
  local_8._0_1_ = 0x24;
  CEdit::CEdit((CWnd *)(this + 0x960));
  local_8._0_1_ = 0x25;
  CEdit::CEdit((CWnd *)(this + 0x9a0));
  local_8._0_1_ = 0x26;
  CEdit::CEdit((CWnd *)(this + 0x9e0));
  local_8._0_1_ = 0x27;
  CFont::CFont((CGdiObject *)(this + 0xa40));
  local_8._0_1_ = 0x28;
  *(undefined ***)this = &vftable;
  CFont::CreateFont((CFont *)(this + 0xa40),0xf,3,0,0,400,0,0,0,0,0,0,0,0x30,s_Courier_00459ec8);
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x29;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xb4dcf0);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa20) = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2a;
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xdcdc64);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa24) = local_5c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2b;
  if (pCVar1 == (CBrush *)0x0) {
    local_60 = 0;
  }
  else {
    local_60 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa28) = local_60;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2c;
  if (pCVar1 == (CBrush *)0x0) {
    local_64 = 0;
  }
  else {
    local_64 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa2c) = local_64;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2d;
  if (pCVar1 == (CBrush *)0x0) {
    local_68 = 0;
  }
  else {
    local_68 = CBrush::CBrush(pCVar1,0xffffc8);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa30) = local_68;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2e;
  if (pCVar1 == (CBrush *)0x0) {
    local_6c = 0;
  }
  else {
    local_6c = CBrush::CBrush(pCVar1,0xb4dcf0);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa34) = local_6c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x2f;
  if (pCVar1 == (CBrush *)0x0) {
    local_70 = 0;
  }
  else {
    local_70 = CBrush::CBrush(pCVar1,0x6464fa);
  }
  local_8._0_1_ = 0x28;
  *(undefined4 *)(this + 0xa38) = local_70;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8 = CONCAT31(local_8._1_3_,0x30);
  if (pCVar1 == (CBrush *)0x0) {
    local_74 = 0;
  }
  else {
    local_74 = CBrush::CBrush(pCVar1,0xff);
  }
  *(undefined4 *)(this + 0xa3c) = local_74;
  *(undefined2 *)(this + 0xa5a) = 0;
  ExceptionList = local_10;
  return (CDialog *)this;
}

