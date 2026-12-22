// QdSg_SetInvert @ 00439460  block .text  size 121

/* NAMES.md: QdSg_SetInvert  [likely] */

void QdSg_SetInvert(void)

{
  undefined4 local_4c;
  undefined1 local_48 [52];
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d978;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_4c);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  if (*(int *)(local_14 + 8) == 0) {
    port_command(s_IVER_0_0045d1d8,local_48);
  }
  else {
    port_command(s_IVER_1_0045d1e0,local_48);
  }
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_4c);
  ExceptionList = local_10;
  return;
}

