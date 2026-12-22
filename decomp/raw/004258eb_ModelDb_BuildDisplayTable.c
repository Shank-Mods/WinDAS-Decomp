// ModelDb_BuildDisplayTable @ 004258eb  block .text  size 1610

/* NAMES.md: ModelDb_BuildDisplayTable  [sure] */

undefined4 ModelDb_BuildDisplayTable(int *param_1)

{
  short sVar1;
  undefined4 uVar2;
  void *pvVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  void *local_54;
  undefined4 local_50;
  undefined4 local_4c;
  short local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  void *local_34;
  short local_30;
  short local_2c;
  void *local_28;
  short local_24;
  short local_20;
  void *local_1c;
  void *local_18;
  short local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044cbf6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CNibbleCodec::CNibbleCodec(&local_3c);
  local_8 = 0;
  CMdlSelCya::CMdlSelCya(&local_44);
  local_8._0_1_ = 1;
  CMdlSelCus::CMdlSelCus(&local_50);
  local_8._0_1_ = 2;
  CMdlSelCmm::CMdlSelCmm(&local_40);
  local_8._0_1_ = 3;
  CMdlSelMai::CMdlSelMai(&local_4c);
  local_8._0_1_ = 4;
  CModelDb::CModelDb(&local_38);
  local_8._0_1_ = 5;
  uVar2 = ModelDb_GetCount();
  local_14 = (short)uVar2;
  if (local_14 < 1) {
    local_8._0_1_ = 4;
    CModelDb::~CModelDb(&local_38);
    local_8._0_1_ = 3;
    CMdlSelMai::~CMdlSelMai(&local_4c);
    local_8._0_1_ = 2;
    CMdlSelCmm::~CMdlSelCmm(&local_40);
    local_8._0_1_ = 1;
    CMdlSelCus::~CMdlSelCus(&local_50);
    local_8 = (uint)local_8._1_3_ << 8;
    CMdlSelCya::~CMdlSelCya(&local_44);
    local_8 = 0xffffffff;
    CNibbleCodec::~CNibbleCodec(&local_3c);
    uVar2 = CONCAT22(extraout_var_00,0xffff);
  }
  else {
    local_34 = calloc((int)local_14,0x80);
    pvVar3 = calloc((int)local_14,0xaa);
    *param_1 = (int)pvVar3;
    uVar2 = ModelDb_Read((int)local_34,local_14);
    if ((short)uVar2 == 1) {
      for (local_24 = 0; local_24 < local_14; local_24 = local_24 + 1) {
        NibbleSwapDecode((char *)((int)local_34 + local_24 * 0x80),0x13);
        NibbleSwapDecode((char *)((int)local_34 + local_24 * 0x80 + 0x16),9);
        NibbleSwapDecode((char *)((int)local_34 + local_24 * 0x80 + 0x20),9);
        NibbleSwapDecode((char *)((int)local_34 + local_24 * 0x80 + 0x30),0x27);
      }
      local_18 = (void *)0x0;
      local_48 = CMdlSelCya::GetCount();
      if (0 < local_48) {
        local_18 = calloc((int)local_48,0xc);
        CMdlSelCya::Read((int)local_18,local_48);
      }
      local_1c = (void *)0x0;
      sVar1 = CMdlSelCus::GetCount();
      if (0 < sVar1) {
        local_1c = calloc((int)sVar1,0x16);
        CMdlSelCus::Read((int)local_1c,sVar1);
      }
      local_54 = (void *)0x0;
      local_20 = CMdlSelCmm::GetCount();
      if (0 < local_20) {
        local_54 = calloc((int)local_20,0xc);
        CMdlSelCmm::Read((int)local_54,local_20);
      }
      local_28 = (void *)0x0;
      local_30 = CMdlSelMai::GetCount();
      if (0 < local_30) {
        local_28 = calloc((int)local_30,0xc);
        CMdlSelMai::Read((int)local_28,local_30);
      }
      for (local_24 = 0; local_24 < local_14; local_24 = local_24 + 1) {
        strcpy((char *)(*param_1 + local_24 * 0xaa),(char *)((int)local_34 + local_24 * 0x80));
        strcpy((char *)(*param_1 + 0x1e + local_24 * 0xaa),
               (char *)((int)local_34 + local_24 * 0x80 + 0x16));
        strcpy((char *)(*param_1 + 0x28 + local_24 * 0xaa),
               (char *)((int)local_34 + local_24 * 0x80 + 0x20));
        strncpy((char *)(*param_1 + 0x5a + local_24 * 0xaa),
                (char *)((int)local_34 + local_24 * 0x80 + 0x30),0x27);
        for (local_2c = 0; local_2c < local_48; local_2c = local_2c + 1) {
          if (*(short *)((int)local_34 + local_24 * 0x80 + 0x14) ==
              *(short *)((int)local_18 + local_2c * 0xc)) {
            strcpy((char *)(*param_1 + 0x14 + local_24 * 0xaa),
                   (char *)((int)local_18 + local_2c * 0xc + 2));
            break;
          }
        }
        for (local_2c = 0; local_2c < sVar1; local_2c = local_2c + 1) {
          if (*(short *)((int)local_34 + local_24 * 0x80 + 0x2a) ==
              *(short *)((int)local_1c + local_2c * 0x16)) {
            strcpy((char *)(*param_1 + 0x32 + local_24 * 0xaa),
                   (char *)((int)local_1c + local_2c * 0x16 + 2));
            break;
          }
        }
        for (local_2c = 0; local_2c < local_20; local_2c = local_2c + 1) {
          if (*(short *)((int)local_34 + local_24 * 0x80 + 0x2c) ==
              *(short *)((int)local_54 + local_2c * 0xc)) {
            strcpy((char *)(*param_1 + 0x46 + local_24 * 0xaa),
                   (char *)((int)local_54 + local_2c * 0xc + 2));
            break;
          }
        }
        for (local_2c = 0; local_2c < local_30; local_2c = local_2c + 1) {
          if (*(short *)((int)local_34 + local_24 * 0x80 + 0x2e) ==
              *(short *)((int)local_28 + local_2c * 0xc)) {
            strcpy((char *)(*param_1 + 0x50 + local_24 * 0xaa),
                   (char *)((int)local_28 + local_2c * 0xc + 2));
            break;
          }
        }
      }
      free(local_34);
      free(local_18);
      free(local_1c);
      free(local_54);
      free(local_28);
      sVar1 = local_14;
      local_8._0_1_ = 4;
      CModelDb::~CModelDb(&local_38);
      local_8._0_1_ = 3;
      CMdlSelMai::~CMdlSelMai(&local_4c);
      local_8._0_1_ = 2;
      CMdlSelCmm::~CMdlSelCmm(&local_40);
      local_8._0_1_ = 1;
      CMdlSelCus::~CMdlSelCus(&local_50);
      local_8 = (uint)local_8._1_3_ << 8;
      CMdlSelCya::~CMdlSelCya(&local_44);
      local_8 = 0xffffffff;
      CNibbleCodec::~CNibbleCodec(&local_3c);
      uVar2 = CONCAT22(extraout_var_01,sVar1);
    }
    else {
      local_8._0_1_ = 4;
      CModelDb::~CModelDb(&local_38);
      local_8._0_1_ = 3;
      CMdlSelMai::~CMdlSelMai(&local_4c);
      local_8._0_1_ = 2;
      CMdlSelCmm::~CMdlSelCmm(&local_40);
      local_8._0_1_ = 1;
      CMdlSelCus::~CMdlSelCus(&local_50);
      local_8 = (uint)local_8._1_3_ << 8;
      CMdlSelCya::~CMdlSelCya(&local_44);
      local_8 = 0xffffffff;
      CNibbleCodec::~CNibbleCodec(&local_3c);
      uVar2 = CONCAT22(extraout_var,0xffff);
    }
  }
  ExceptionList = local_10;
  return uVar2;
}

