// Write @ 0040a48a  block .text  size 231

/* NAMES.md: CMdlSelCus::Write  [sure] */

void CMdlSelCus::Write(int param_1,short param_2)

{
  undefined1 auStackY_dc [128];
  CFile local_30 [16];
  CString local_20 [4];
  short local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ab48;
  pvStack_10 = ExceptionList;
  local_14 = auStackY_dc + 0x88;
  ExceptionList = &pvStack_10;
  CString::CString(local_20);
  local_8 = 0;
  CNibbleCodec::CNibbleCodec(&local_18);
  local_8._1_3_ = (uint3)((uint)local_8 >> 8);
  local_8._0_1_ = 2;
  CFile::CFile(local_30,s_mdlsel_cus_004598d4,1);
  local_8._0_1_ = 3;
  for (local_1c = 0; local_1c < param_2; local_1c = local_1c + 1) {
    NibbleSwapEncode((char *)(param_1 + 2 + local_1c * 0x16),0x13);
    CFile::Write(local_30,(void *)(param_1 + local_1c * 0x16),0x16);
  }
  CFile::Close(local_30);
  local_8._0_1_ = 2;
  CFile::~CFile(local_30);
  local_8 = (uint)local_8._1_3_ << 8;
  CNibbleCodec::~CNibbleCodec(&local_18);
  local_8 = 0xffffffff;
  CString::~CString(local_20);
  FUN_0040a5e3();
  return;
}

