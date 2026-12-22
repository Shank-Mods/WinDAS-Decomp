// QdSg_SetPattern @ 00439265  block .text  size 451

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: QdSg_SetPattern  [likely] */

void QdSg_SetPattern(void)

{
  undefined4 local_4c;
  undefined1 local_48 [52];
  undefined4 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044d965;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_4c);
  local_8 = 0;
  local_14 = (undefined4 *)CSgCtrl::GetSgPatternState();
  switch(*local_14) {
  case 0:
  case 7:
    if (_DAT_004606c8 <= 2.982) {
      port_command(s_IMGL_Linearty_0045d15c,local_48);
    }
    else {
      port_command(s_IMGL_hatch5x4_0045d14c,local_48);
    }
    break;
  case 1:
    port_command(s_IMGL_MEMEPlus_0045d0f0,local_48);
    break;
  case 2:
    port_command(s_IMGL_GRAYBAR_0045d100,local_48);
    break;
  case 3:
    port_command(s_IMGL_FLAT_0045d110,local_48);
    break;
  case 4:
  case 0xc:
    port_command(s_IMGL_SMPTE133_0045d1c8,local_48);
    break;
  case 5:
    port_command(s_IMGL_Check_11_0045d11c,local_48);
    break;
  case 6:
    if (_DAT_004606c8 <= 2.982) {
      port_command(s_IMGL_Linearty_0045d13c,local_48);
    }
    else {
      port_command(s_IMGL_hatch4x3_0045d12c,local_48);
    }
    break;
  case 8:
    if (_DAT_004606c8 <= 2.982) {
      port_command(s_IMGL_Linearty_0045d17c,local_48);
    }
    else {
      port_command(s_IMGL_hatch24s_0045d16c,local_48);
    }
    break;
  case 9:
    port_command(s_IMGL_FLATGRAY_0045d18c,local_48);
    break;
  case 10:
    port_command(s_IMGL_RASTER_0045d1ac,local_48);
    break;
  case 0xb:
    DAT_004606b2 = 6;
    DAT_004606b0 = 100;
    QdSg_FreeIre();
    port_command(s_IMGL_FREE_IRE_0045d1b8,local_48);
    break;
  case 0xd:
    QdSg_FreeIre();
    port_command(s_IMGL_FREE_IRE_0045d19c,local_48);
  }
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_4c);
  ExceptionList = local_10;
  return;
}

