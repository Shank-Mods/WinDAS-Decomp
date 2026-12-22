// SaveLookups @ 00423acc  block .text  size 367

/* NAMES.md: CModelSelDlg::SaveLookups  [likely] */

void __thiscall CModelSelDlg::SaveLookups(CModelSelDlg *this,short param_1)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cad3;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CMdlSelCya::CMdlSelCya(&local_1c);
  local_8 = 0;
  CMdlSelCus::CMdlSelCus(&local_20);
  local_8._0_1_ = 1;
  CMdlSelCmm::CMdlSelCmm(&local_18);
  local_8._0_1_ = 2;
  CMdlSelMai::CMdlSelMai(&local_14);
  local_8 = CONCAT31(local_8._1_3_,3);
  if (((param_1 == 0) || (param_1 == 1)) && (0 < *(short *)(this + 0x70))) {
    CMdlSelCya::Write(*(int *)(this + 0x6c),*(short *)(this + 0x70));
  }
  if (((param_1 == 0) || (param_1 == 2)) && (0 < *(short *)(this + 0x78))) {
    CMdlSelCus::Write(*(int *)(this + 0x74),*(short *)(this + 0x78));
  }
  if (((param_1 == 0) || (param_1 == 3)) && (0 < *(short *)(this + 0x80))) {
    CMdlSelCmm::Write(*(int *)(this + 0x7c),*(short *)(this + 0x80));
  }
  if (((param_1 == 0) || (param_1 == 4)) && (0 < *(short *)(this + 0x88))) {
    CMdlSelMai::Write(*(int *)(this + 0x84),*(short *)(this + 0x88));
  }
  local_8._0_1_ = 2;
  CMdlSelMai::~CMdlSelMai(&local_14);
  local_8._0_1_ = 1;
  CMdlSelCmm::~CMdlSelCmm(&local_18);
  local_8 = (uint)local_8._1_3_ << 8;
  CMdlSelCus::~CMdlSelCus(&local_20);
  local_8 = 0xffffffff;
  CMdlSelCya::~CMdlSelCya(&local_1c);
  ExceptionList = local_10;
  return;
}

