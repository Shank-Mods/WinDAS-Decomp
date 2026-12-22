// CStepDlg @ 0042d584  block .text  size 2019

/* NAMES.md: CStepDlg::CStepDlg  [sure] */

CDialog * __thiscall CStepDlg::CStepDlg(CStepDlg *this,CWnd *param_1)

{
  CWnd *pCVar1;
  CBrush *pCVar2;
  CDcnvPointDlg *this_00;
  CDialog *local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  CWnd *local_d0;
  CWnd *local_cc;
  CWnd *local_c8;
  CWnd *local_c4;
  CWnd *local_c0;
  CWnd *local_bc;
  CWnd *local_b8;
  CWnd *local_b4;
  CWnd *local_b0;
  CWnd *local_ac;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d4b8;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x87,param_1);
  local_8 = 0;
  CString::CString((CString *)(this + 0x8364));
  local_8._0_1_ = 1;
  CEdit::CEdit((CWnd *)(this + 0x836c));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(this + 0x83ac));
  local_8._0_1_ = 3;
  CListBox::CListBox((CWnd *)(this + 0x83ec));
  local_8._0_1_ = 4;
  CStatic::CStatic((CWnd *)(this + 0x842c));
  local_8._0_1_ = 5;
  CButton::CButton((CWnd *)(this + 0x846c));
  *(undefined ***)this = &vftable;
  g_pStepDlg = this;
  for (local_14 = 0; local_8._0_1_ = 6, local_14 < 5; local_14 = local_14 + 1) {
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 7;
    if (pCVar1 == (CWnd *)0x0) {
      local_ac = (CWnd *)0x0;
    }
    else {
      local_ac = CButton::CButton(pCVar1);
    }
    local_8._0_1_ = 6;
    *(CWnd **)(this + local_14 * 4 + 0x60) = local_ac;
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 8;
    if (pCVar1 == (CWnd *)0x0) {
      local_b0 = (CWnd *)0x0;
    }
    else {
      local_b0 = CEdit::CEdit(pCVar1);
    }
    *(CWnd **)(this + local_14 * 4 + 0x74) = local_b0;
  }
  for (local_14 = 0; local_8._0_1_ = 6, local_14 < 8; local_14 = local_14 + 1) {
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 9;
    if (pCVar1 == (CWnd *)0x0) {
      local_b4 = (CWnd *)0x0;
    }
    else {
      local_b4 = CScrollBar::CScrollBar(pCVar1);
    }
    local_8._0_1_ = 6;
    *(CWnd **)(this + local_14 * 4 + 0x88) = local_b4;
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 10;
    if (pCVar1 == (CWnd *)0x0) {
      local_b8 = (CWnd *)0x0;
    }
    else {
      local_b8 = CEdit::CEdit(pCVar1);
    }
    local_8._0_1_ = 6;
    *(CWnd **)(this + local_14 * 4 + 0xa8) = local_b8;
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 0xb;
    if (pCVar1 == (CWnd *)0x0) {
      local_bc = (CWnd *)0x0;
    }
    else {
      local_bc = CStatic::CStatic(pCVar1);
    }
    local_8._0_1_ = 6;
    *(CWnd **)(this + local_14 * 4 + 200) = local_bc;
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 0xc;
    if (pCVar1 == (CWnd *)0x0) {
      local_c0 = (CWnd *)0x0;
    }
    else {
      local_c0 = CStatic::CStatic(pCVar1);
    }
    local_8._0_1_ = 6;
    *(CWnd **)(this + local_14 * 4 + 0xe8) = local_c0;
    pCVar1 = (CWnd *)FUN_00406d60(0x40);
    local_8._0_1_ = 0xd;
    if (pCVar1 == (CWnd *)0x0) {
      local_c4 = (CWnd *)0x0;
    }
    else {
      local_c4 = CStatic::CStatic(pCVar1);
    }
    *(CWnd **)(this + local_14 * 4 + 0x108) = local_c4;
  }
  pCVar1 = (CWnd *)FUN_00406d60(0x40);
  local_8._0_1_ = 0xe;
  if (pCVar1 == (CWnd *)0x0) {
    local_c8 = (CWnd *)0x0;
  }
  else {
    local_c8 = CEdit::CEdit(pCVar1);
  }
  local_8._0_1_ = 6;
  *(CWnd **)(this + 300) = local_c8;
  pCVar1 = (CWnd *)FUN_00406d60(0x40);
  local_8._0_1_ = 0xf;
  if (pCVar1 == (CWnd *)0x0) {
    local_cc = (CWnd *)0x0;
  }
  else {
    local_cc = CEdit::CEdit(pCVar1);
  }
  local_8._0_1_ = 6;
  *(CWnd **)(this + 0x130) = local_cc;
  pCVar1 = (CWnd *)FUN_00406d60(0x40);
  local_8._0_1_ = 0x10;
  if (pCVar1 == (CWnd *)0x0) {
    local_d0 = (CWnd *)0x0;
  }
  else {
    local_d0 = CEdit::CEdit(pCVar1);
  }
  local_8._0_1_ = 6;
  *(CWnd **)(this + 0x134) = local_d0;
  g_bProcOpen = 1;
  CFont::CreateFont((CFont *)&g_stepFonts,0x12,6,0,0,400,0,0,0,0,0,0,0,0,s_Century_0045bb6c);
  CFont::CreateFont((CFont *)&DAT_004602d0,0xf,4,0,0,400,0,0,0,0,0,0,0,0,s_Century_0045bb74);
  CFont::CreateFont((CFont *)&DAT_004602c8,0xf,5,0,0,400,0,0,0,0,0,0,0,0,s_Century_0045bb7c);
  CFont::CreateFont((CFont *)&DAT_004602c0,0xf,5,0,0,400,0,0,0,0,0,0,0,0,s_Century_0045bb84);
  CFont::CreateFont((CFont *)&DAT_004602b8,0xf,3,0,0,400,0,0,0,0,0,0,0,0x30,s_Courier_0045bb8c);
  CFont::CreateFont((CFont *)&g_fontStepBig,0xf,6,0,0,400,0,0,0,0,0,0,0,0,s_Century_0045bb94);
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x11;
  if (pCVar2 == (CBrush *)0x0) {
    local_d4 = 0;
  }
  else {
    local_d4 = CBrush::CBrush(pCVar2,0xbe8cc8);
  }
  local_8._0_1_ = 6;
  DAT_00460070 = local_d4;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x12;
  if (pCVar2 == (CBrush *)0x0) {
    local_d8 = 0;
  }
  else {
    local_d8 = CBrush::CBrush(pCVar2,0xfafa32);
  }
  local_8._0_1_ = 6;
  DAT_0046006c = local_d8;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x13;
  if (pCVar2 == (CBrush *)0x0) {
    local_dc = 0;
  }
  else {
    local_dc = CBrush::CBrush(pCVar2,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_00460068 = local_dc;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x14;
  if (pCVar2 == (CBrush *)0x0) {
    local_e0 = 0;
  }
  else {
    local_e0 = CBrush::CBrush(pCVar2,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_00460064 = local_e0;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x15;
  if (pCVar2 == (CBrush *)0x0) {
    local_e4 = 0;
  }
  else {
    local_e4 = CBrush::CBrush(pCVar2,0xc8fafa);
  }
  local_8._0_1_ = 6;
  DAT_00460060 = local_e4;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x16;
  if (pCVar2 == (CBrush *)0x0) {
    local_e8 = 0;
  }
  else {
    local_e8 = CBrush::CBrush(pCVar2,0xc8fac8);
  }
  local_8._0_1_ = 6;
  DAT_0046005c = local_e8;
  pCVar2 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0x17;
  if (pCVar2 == (CBrush *)0x0) {
    local_ec = 0;
  }
  else {
    local_ec = CBrush::CBrush(pCVar2,0xfac832);
  }
  local_8._0_1_ = 6;
  DAT_00460058 = local_ec;
  this_00 = (CDcnvPointDlg *)FUN_00406d60(0x16c);
  local_8._0_1_ = 0x18;
  if (this_00 == (CDcnvPointDlg *)0x0) {
    local_f0 = (CDialog *)0x0;
  }
  else {
    local_f0 = CDcnvPointDlg::CDcnvPointDlg(this_00,param_1);
  }
  local_8 = CONCAT31(local_8._1_3_,6);
  *(CDialog **)(this + 0x128) = local_f0;
  CDialog::Create(*(CDialog **)(this + 0x128),0x99,param_1);
  ExceptionList = local_10;
  return (CDialog *)this;
}

