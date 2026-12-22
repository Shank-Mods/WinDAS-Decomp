// LoadLookups @ 0042381c  block .text  size 688

/* NAMES.md: CModelSelDlg::LoadLookups  [likely] */

void __thiscall CModelSelDlg::LoadLookups(CModelSelDlg *this,short param_1)

{
  undefined2 uVar1;
  void *pvVar2;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044caa5;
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
  if ((param_1 == 0) || (param_1 == 1)) {
    *(undefined4 *)(this + 0x6c) = 0;
    uVar1 = CMdlSelCya::GetCount();
    *(undefined2 *)(this + 0x70) = uVar1;
    if (*(short *)(this + 0x70) < 1) {
      pvVar2 = calloc(10,0xc);
      *(void **)(this + 0x6c) = pvVar2;
    }
    else {
      pvVar2 = calloc((int)*(short *)(this + 0x70) + 10,0xc);
      *(void **)(this + 0x6c) = pvVar2;
      CMdlSelCya::Read(*(int *)(this + 0x6c),*(short *)(this + 0x70));
    }
  }
  if ((param_1 == 0) || (param_1 == 2)) {
    *(undefined4 *)(this + 0x74) = 0;
    uVar1 = CMdlSelCus::GetCount();
    *(undefined2 *)(this + 0x78) = uVar1;
    if (*(short *)(this + 0x78) < 1) {
      pvVar2 = calloc(10,0x16);
      *(void **)(this + 0x74) = pvVar2;
    }
    else {
      pvVar2 = calloc((int)*(short *)(this + 0x78) + 10,0x16);
      *(void **)(this + 0x74) = pvVar2;
      CMdlSelCus::Read(*(int *)(this + 0x74),*(short *)(this + 0x78));
    }
  }
  if ((param_1 == 0) || (param_1 == 3)) {
    *(undefined4 *)(this + 0x7c) = 0;
    uVar1 = CMdlSelCmm::GetCount();
    *(undefined2 *)(this + 0x80) = uVar1;
    if (*(short *)(this + 0x80) < 1) {
      pvVar2 = calloc(10,0xc);
      *(void **)(this + 0x7c) = pvVar2;
    }
    else {
      pvVar2 = calloc((int)*(short *)(this + 0x80) + 10,0xc);
      *(void **)(this + 0x7c) = pvVar2;
      CMdlSelCmm::Read(*(int *)(this + 0x7c),*(short *)(this + 0x80));
    }
  }
  if ((param_1 == 0) || (param_1 == 4)) {
    *(undefined4 *)(this + 0x84) = 0;
    uVar1 = CMdlSelMai::GetCount();
    *(undefined2 *)(this + 0x88) = uVar1;
    if (*(short *)(this + 0x88) < 1) {
      pvVar2 = calloc(10,0xc);
      *(void **)(this + 0x84) = pvVar2;
    }
    else {
      pvVar2 = calloc((int)*(short *)(this + 0x88) + 10,0xc);
      *(void **)(this + 0x84) = pvVar2;
      CMdlSelMai::Read(*(int *)(this + 0x84),*(short *)(this + 0x88));
    }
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

