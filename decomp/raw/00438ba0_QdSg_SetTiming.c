// QdSg_SetTiming @ 00438ba0  block .text  size 1705

/* NAMES.md: QdSg_SetTiming  [likely] */

void __cdecl QdSg_SetTiming(void *param_1)

{
  undefined2 local_a8 [4];
  undefined4 local_a0;
  char local_9c [80];
  undefined2 *local_4c;
  undefined1 local_48 [52];
  undefined *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d952;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_a0);
  local_8 = 0;
  local_14 = CSgCtrl::GetSgPatternState();
  if (*(int *)((int)param_1 + 0x6c) == 0) {
    *(undefined4 *)((int)param_1 + 0x6c) = 1;
  }
  else {
    *(undefined4 *)((int)param_1 + 0x6c) = 0;
  }
  if (*(int *)((int)param_1 + 0x70) == 0) {
    *(undefined4 *)((int)param_1 + 0x70) = 1;
  }
  else {
    *(undefined4 *)((int)param_1 + 0x70) = 0;
  }
  local_4c = local_a8;
  QdSg_TimingToPixels(param_1,local_4c);
  sprintf(local_9c,s_FMTN_Mode_d_0045cf4c);
  port_command(local_9c,local_48);
  strcpy(local_9c,&DAT_0045cf58);
  port_command(local_9c,local_48);
  sprintf(local_9c,s__s_6_0f_0045cf68,s_HRAT_0045cf60,(double)*(float *)((int)param_1 + 0x28));
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cf78,s_HRES_0045cf70);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cf88,s_HTOT_0045cf80);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cf98,s_HSPD_0045cf90);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cfa8,s_HSPW_0045cfa0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cfb8,s_HSPP_0045cfb0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cfc8,s_VRES_0045cfc0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cfd8,s_VTOT_0045cfd0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cfe8,s_VSPD_0045cfe0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045cff8,s_VSPW_0045cff0);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045d008,s_VSPP_0045d000);
  port_command(local_9c,local_48);
  sprintf(local_9c,&DAT_0045d018,s_SCAN_0045d010);
  port_command(local_9c,local_48);
  strcpy(local_9c,s_AVST_2_0045d020);
  port_command(local_9c,local_48);
  strcpy(local_9c,s_ASCT_2_0045d028);
  port_command(local_9c,local_48);
  strcpy(local_9c,s_DSCT_2_0045d030);
  port_command(local_9c,local_48);
  if (*(int *)((int)param_1 + 0x60) == 0) {
    if (*(int *)((int)param_1 + 100) == 0) {
      if (*(int *)((int)param_1 + 0x68) == 0) {
        strcpy(local_9c,s_SSST_1_0045d068);
        port_command(local_9c,local_48);
        strcpy(local_9c,s_HSPP_1_0045d070);
        port_command(local_9c,local_48);
        strcpy(local_9c,s_VSPP_1_0045d078);
        port_command(local_9c,local_48);
      }
      else {
        strcpy(local_9c,s_SSST_2_0045d050);
        port_command(local_9c,local_48);
        strcpy(local_9c,s_HSPP_0_0045d058);
        port_command(local_9c,local_48);
        strcpy(local_9c,s_VSPP_1_0045d060);
        port_command(local_9c,local_48);
      }
    }
    else {
      strcpy(local_9c,s_SSST_1_0045d048);
      port_command(local_9c,local_48);
    }
  }
  else {
    if (*(int *)((int)param_1 + 100) == 0) {
      strcpy(local_9c,s_SSST_3_0045d040);
    }
    else {
      strcpy(local_9c,s_SSST_5_0045d038);
    }
    port_command(local_9c,local_48);
  }
  switch(*(undefined4 *)(local_14 + 4)) {
  case 0:
    strcpy(local_9c,s_XVSG_1_0_0_0045d080);
    break;
  case 1:
    strcpy(local_9c,s_XVSG_0_1_0_0045d08c);
    break;
  case 2:
    strcpy(local_9c,s_XVSG_0_0_1_0045d098);
    break;
  case 3:
    strcpy(local_9c,s_XVSG_1_1_1_0045d0c8);
    break;
  case 4:
    strcpy(local_9c,s_XVSG_1_0_1_0045d0bc);
    break;
  case 5:
    strcpy(local_9c,s_XVSG_1_1_0_0045d0a4);
    break;
  case 6:
    strcpy(local_9c,s_XVSG_0_1_1_0045d0b0);
  }
  port_command(local_9c,local_48);
  strcpy(local_9c,&DAT_0045d0d4);
  port_command(local_9c,local_48);
  strcpy(local_9c,&DAT_0045d0dc);
  port_command(local_9c,local_48);
  sprintf(local_9c,s_FMTL_Mode_d_0045d0e4);
  port_command(local_9c,local_48);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_a0);
  ExceptionList = local_10;
  return;
}

