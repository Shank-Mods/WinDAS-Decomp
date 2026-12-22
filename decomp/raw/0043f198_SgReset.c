// SgReset @ 0043f198  block .text  size 140

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CSgCtrl::SgReset  [likely] */

void CSgCtrl::SgReset(void)

{
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ddac;
  local_10 = ExceptionList;
  g_jobState = 0;
  DAT_004606d4 = 0;
  _g_sgPatternState = 0;
  _DAT_0045e5ec = 3;
  _DAT_0045e5f0 = 0;
  ExceptionList = &local_10;
  CSgCtrl(&local_14);
  local_8 = 0;
  SgSetDefaultTiming();
  SgApply();
  local_8 = 0xffffffff;
  ~CSgCtrl(&local_14);
  ExceptionList = local_10;
  return;
}

