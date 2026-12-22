// CSaveDataDlg @ 0043abd3  block .text  size 576

/* NAMES.md: CSaveDataDlg::CSaveDataDlg  [sure] */

CDialog * __thiscall CSaveDataDlg::CSaveDataDlg(CSaveDataDlg *this,CWnd *param_1)

{
  CBrush *pCVar1;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dadc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x88,param_1);
  local_8 = 0;
  CButton::CButton((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  CButton::CButton((CWnd *)(this + 0xa0));
  local_8._0_1_ = 2;
  CProgressCtrl::CProgressCtrl((CWnd *)(this + 0xe0));
  local_8._0_1_ = 3;
  CStatic::CStatic((CWnd *)(this + 0x120));
  local_8._0_1_ = 4;
  CListBox::CListBox((CWnd *)(this + 0x160));
  local_8._0_1_ = 5;
  CFile::CFile((CFile *)(this + 0x1a0));
  local_8._0_1_ = 6;
  *(undefined ***)this = &vftable;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 7;
  if (pCVar1 == (CBrush *)0x0) {
    local_48 = 0;
  }
  else {
    local_48 = CBrush::CBrush(pCVar1,0xdcc8dc);
  }
  local_8._0_1_ = 6;
  g_brush1 = local_48;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 8;
  if (pCVar1 == (CBrush *)0x0) {
    local_4c = 0;
  }
  else {
    local_4c = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_0046057c = local_4c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 9;
  if (pCVar1 == (CBrush *)0x0) {
    local_50 = 0;
  }
  else {
    local_50 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_00460578 = local_50;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 10;
  if (pCVar1 == (CBrush *)0x0) {
    local_54 = 0;
  }
  else {
    local_54 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  g_brush2 = local_54;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0xb;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xb4ffff);
  }
  local_8._0_1_ = 6;
  DAT_00460570 = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8 = CONCAT31(local_8._1_3_,0xc);
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xffffc8);
  }
  DAT_0046056c = local_5c;
  ExceptionList = local_10;
  return (CDialog *)this;
}

