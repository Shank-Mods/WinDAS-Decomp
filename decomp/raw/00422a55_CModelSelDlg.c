// CModelSelDlg @ 00422a55  block .text  size 894

/* NAMES.md: CModelSelDlg::CModelSelDlg  [sure] */

CDialog * __thiscall CModelSelDlg::CModelSelDlg(CModelSelDlg *this,CWnd *param_1)

{
  CBrush *pCVar1;
  undefined4 uVar2;
  void *pvVar3;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  short local_1c;
  undefined4 local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ca24;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialog::CDialog((CDialog *)this,0x82,param_1);
  local_8 = 0;
  CStatic::CStatic((CWnd *)(this + 0xa0));
  local_8._0_1_ = 1;
  CListBox::CListBox((CWnd *)(this + 0xe0));
  local_8._0_1_ = 2;
  CMSFlexGrid::CMSFlexGrid((CWnd *)(this + 0x120));
  local_8._0_1_ = 3;
  *(undefined ***)this = &vftable;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 4;
  if (pCVar1 == (CBrush *)0x0) {
    local_54 = 0;
  }
  else {
    local_54 = CBrush::CBrush(pCVar1,0xe6dcc8);
  }
  local_8._0_1_ = 3;
  g_brush1 = local_54;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 5;
  if (pCVar1 == (CBrush *)0x0) {
    local_58 = 0;
  }
  else {
    local_58 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 3;
  DAT_0046057c = local_58;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 6;
  if (pCVar1 == (CBrush *)0x0) {
    local_5c = 0;
  }
  else {
    local_5c = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 3;
  DAT_00460578 = local_5c;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 7;
  if (pCVar1 == (CBrush *)0x0) {
    local_60 = 0;
  }
  else {
    local_60 = CBrush::CBrush(pCVar1,0xdcb4f0);
  }
  local_8._0_1_ = 3;
  g_brush2 = local_60;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 8;
  if (pCVar1 == (CBrush *)0x0) {
    local_64 = 0;
  }
  else {
    local_64 = CBrush::CBrush(pCVar1,0xb4f0ff);
  }
  local_8._0_1_ = 3;
  DAT_00460570 = local_64;
  pCVar1 = (CBrush *)FUN_00406d60(8);
  local_8._0_1_ = 9;
  if (pCVar1 == (CBrush *)0x0) {
    local_68 = 0;
  }
  else {
    local_68 = CBrush::CBrush(pCVar1,0xb4c8ff);
  }
  local_8._0_1_ = 3;
  DAT_0046056c = local_68;
  CModelDb::CModelDb(&local_18);
  local_8._0_1_ = 10;
  CNibbleCodec::CNibbleCodec(&local_14);
  local_8 = CONCAT31(local_8._1_3_,0xb);
  uVar2 = ModelDb_GetCount();
  *(short *)(this + 0x6a) = (short)uVar2;
  pvVar3 = calloc((int)*(short *)(this + 0x6a),0x80);
  *(void **)(this + 0x60) = pvVar3;
  pvVar3 = calloc((int)*(short *)(this + 0x6a),2);
  *(void **)(this + 0x98) = pvVar3;
  *(undefined4 *)(this + 0x9c) = *(undefined4 *)(this + 0x98);
  *(undefined2 *)(this + 0x90) = *(undefined2 *)(this + 0x6a);
  ModelDb_Read(*(int *)(this + 0x60),*(short *)(this + 0x6a));
  for (local_1c = 0; local_1c < *(short *)(this + 0x6a); local_1c = local_1c + 1) {
    NibbleSwapDecode((char *)(*(int *)(this + 0x60) + local_1c * 0x80),0x13);
    NibbleSwapDecode((char *)(*(int *)(this + 0x60) + 0x16 + local_1c * 0x80),9);
    NibbleSwapDecode((char *)(*(int *)(this + 0x60) + 0x20 + local_1c * 0x80),9);
    NibbleSwapDecode((char *)(*(int *)(this + 0x60) + 0x30 + local_1c * 0x80),0x27);
    *(short *)(*(int *)(this + 0x98) + local_1c * 2) = local_1c + 1;
  }
  LoadLookups(this,0);
  local_8._0_1_ = 10;
  CNibbleCodec::~CNibbleCodec(&local_14);
  local_8 = CONCAT31(local_8._1_3_,3);
  CModelDb::~CModelDb(&local_18);
  ExceptionList = local_10;
  return (CDialog *)this;
}

