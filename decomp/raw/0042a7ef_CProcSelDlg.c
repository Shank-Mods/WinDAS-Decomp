// CProcSelDlg @ 0042a7ef  block .text  size 530

/* NAMES.md: CProcSelDlg::CProcSelDlg  [sure] */

CDialog * __thiscall CProcSelDlg::CProcSelDlg(CProcSelDlg *this,CWnd *param_1)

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
  puStack_c = &LAB_0044cff1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x8e,param_1);
  local_8 = 0;
  CListBox::CListBox((CWnd *)(this + 0x60));
  local_8._0_1_ = 1;
  *(undefined ***)this = &vftable;
  CFont::CreateFont((CFont *)&g_fontProcSel,0xf,3,0,0,400,0,0,0,0,0,0,0,0x30,s_Courier_0045b520);
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 2;
  if (pCVar1 == (CBrush *)0x0) {
    local_48 = 0;
  }
  else {
    local_48 = CBrush::CBrush(pCVar1,0xc8c8fa);
  }
  local_8._0_1_ = 1;
  DAT_00460038 = local_48;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 3;
  if (pCVar1 == (CBrush *)0x0) {
    local_4c = 0;
  }
  else {
    local_4c = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 1;
  DAT_00460034 = local_4c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 4;
  if (pCVar1 == (CBrush *)0x0) {
    local_50 = 0;
  }
  else {
    local_50 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 1;
  DAT_00460030 = local_50;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 5;
  if (pCVar1 == (CBrush *)0x0) {
    local_54 = 0;
  }
  else {
    local_54 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 1;
  DAT_0046002c = local_54;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 6;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xc8fac8);
  }
  local_8._0_1_ = 1;
  DAT_00460028 = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8 = CONCAT31(local_8._1_3_,7);
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xfabe96);
  }
  DAT_00460024 = local_5c;
  ExceptionList = local_10;
  return (CDialog *)this;
}

