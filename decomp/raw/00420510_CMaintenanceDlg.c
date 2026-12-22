// CMaintenanceDlg @ 00420510  block .text  size 576

/* NAMES.md: CMaintenanceDlg::CMaintenanceDlg  [sure] */

CDialog * __thiscall CMaintenanceDlg::CMaintenanceDlg(CMaintenanceDlg *this,CWnd *param_1)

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
  puStack_c = &LAB_0044c6cc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x86,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  CStatic::CStatic((CWnd *)(this + 0xa0));
  local_8._0_1_ = 2;
  CStatic::CStatic((CWnd *)(this + 0xe0));
  local_8._0_1_ = 3;
  CButton::CButton((CWnd *)(this + 0x120));
  local_8._0_1_ = 4;
  CButton::CButton((CWnd *)(this + 0x160));
  local_8._0_1_ = 5;
  CButton::CButton((CWnd *)(this + 0x1a0));
  local_8._0_1_ = 6;
  *(undefined ***)this = &vftable;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 7;
  if (pCVar1 == (CBrush *)0x0) {
    local_48 = 0;
  }
  else {
    local_48 = CBrush::CBrush(pCVar1,0xb48cc8);
  }
  local_8._0_1_ = 6;
  DAT_0045fe7c = local_48;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 8;
  if (pCVar1 == (CBrush *)0x0) {
    local_4c = 0;
  }
  else {
    local_4c = CBrush::CBrush(pCVar1,0xdcdc64);
  }
  local_8._0_1_ = 6;
  DAT_0045fe78 = local_4c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 9;
  if (pCVar1 == (CBrush *)0x0) {
    local_50 = 0;
  }
  else {
    local_50 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_0045fe74 = local_50;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 10;
  if (pCVar1 == (CBrush *)0x0) {
    local_54 = 0;
  }
  else {
    local_54 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 6;
  DAT_0045fe70 = local_54;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 0xb;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xc8fac8);
  }
  local_8._0_1_ = 6;
  DAT_0045fe6c = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8 = CONCAT31(local_8._1_3_,0xc);
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xf0dcc8);
  }
  DAT_0045fe68 = local_5c;
  ExceptionList = local_10;
  return (CDialog *)this;
}

