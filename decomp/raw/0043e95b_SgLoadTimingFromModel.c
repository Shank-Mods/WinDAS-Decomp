// SgLoadTimingFromModel @ 0043e95b  block .text  size 423

/* NAMES.md: SgLoadTimingFromModel  [likely] */

undefined4 SgLoadTimingFromModel(void)

{
  undefined4 local_1c;
  char *local_18;
  char *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd81;
  local_10 = ExceptionList;
  local_18 = (char *)(g_mdlBlock + 0xfb8);
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_1c);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgTiming();
  *(int *)(local_14 + 0x20) = (int)*(short *)(local_18 + 0x20);
  strcpy(local_14,local_18);
  strcpy(local_14 + 0x10,local_18 + 0x10);
  *(undefined4 *)(local_14 + 0x24) = *(undefined4 *)(local_18 + 0x24);
  *(undefined4 *)(local_14 + 0x28) = *(undefined4 *)(local_18 + 0x28);
  *(undefined4 *)(local_14 + 0x2c) = *(undefined4 *)(local_18 + 0x2c);
  *(undefined4 *)(local_14 + 0x30) = *(undefined4 *)(local_18 + 0x30);
  *(undefined4 *)(local_14 + 0x34) = *(undefined4 *)(local_18 + 0x34);
  *(undefined4 *)(local_14 + 0x38) = *(undefined4 *)(local_18 + 0x38);
  *(undefined4 *)(local_14 + 0x3c) = *(undefined4 *)(local_18 + 0x3c);
  *(undefined4 *)(local_14 + 0x40) = *(undefined4 *)(local_18 + 0x40);
  *(undefined4 *)(local_14 + 0x44) = *(undefined4 *)(local_18 + 0x44);
  *(int *)(local_14 + 0x48) = (int)*(short *)(local_18 + 0x48);
  *(int *)(local_14 + 0x4c) = (int)*(short *)(local_18 + 0x4a);
  *(int *)(local_14 + 0x50) = (int)*(short *)(local_18 + 0x4c);
  *(int *)(local_14 + 0x54) = (int)*(short *)(local_18 + 0x4e);
  *(int *)(local_14 + 0x58) = (int)*(short *)(local_18 + 0x50);
  *(int *)(local_14 + 0x5c) = (int)*(short *)(local_18 + 0x52);
  *(int *)(local_14 + 0x60) = (int)*(short *)(local_18 + 0x54);
  *(int *)(local_14 + 100) = (int)*(short *)(local_18 + 0x56);
  *(int *)(local_14 + 0x68) = (int)*(short *)(local_18 + 0x58);
  *(int *)(local_14 + 0x6c) = (int)*(short *)(local_18 + 0x5a);
  *(int *)(local_14 + 0x70) = (int)*(short *)(local_18 + 0x5c);
  *(int *)(local_14 + 0x7c) = (int)*(short *)(local_18 + 0x5e);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_1c);
  ExceptionList = local_10;
  return 1;
}

