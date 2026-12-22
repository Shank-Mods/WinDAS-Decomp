// QdSg_SetTimingAndPattern @ 00438972  block .text  size 558

/* NAMES.md: QdSg_SetTimingAndPattern  [likely] */

int __cdecl QdSg_SetTimingAndPattern(void *param_1)

{
  int local_b4;
  undefined2 local_ac [4];
  undefined4 local_a4;
  int local_a0;
  char local_9c [80];
  undefined2 *local_4c;
  char local_48 [52];
  int *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d93c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_a4);
  local_8 = 0;
  local_14 = (int *)CSgCtrl::GetSgPatternState();
  if (g_jobState == 0) {
    strcpy(local_9c,s_OUTG_0_0045cf10);
    port_command(local_9c,local_48);
  }
  local_4c = local_ac;
  QdSg_TimingToPixels(param_1,local_4c);
  DAT_00460546 = *local_4c;
  DAT_00460544 = *(undefined2 *)((int)param_1 + 0x5c);
  QdSg_SetPattern();
  if ((g_jobState == 0) || ((g_jobState == 1 && (DAT_004606d4 == 0)))) {
    QdSg_SetTiming(param_1);
  }
  if (*local_14 != 0xd) {
    port_command(s_AVSC_1_0_1_0_1_0_0045cf18,local_48);
  }
  QdSg_SetInvert();
  if (g_jobState == 0) {
    strcpy(local_9c,s_OUTG_1_0045cf2c);
    port_command(local_9c,local_48);
    Sleep(500);
  }
  strcpy(local_9c,s_FMTG__0045cf34);
  port_command(local_9c,local_48);
  local_b4 = atoi(local_48);
  local_a0 = local_b4;
  if (local_b4 == 0) {
    if ((g_jobState == 0) || (((g_jobState == 1 && (DAT_004606d4 == 0)) || (*local_14 == 0xd)))) {
      strcpy(local_9c,s_ALLU_0045cf3c);
      port_command(local_9c,local_48);
      Sleep(400);
    }
    else {
      strcpy(local_9c,s_IMGU_0045cf44);
      port_command(local_9c,local_48);
    }
    local_b4 = 1;
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_a4);
  }
  else {
    local_8 = 0xffffffff;
    CSgCtrl::~CSgCtrl(&local_a4);
  }
  ExceptionList = local_10;
  return local_b4;
}

