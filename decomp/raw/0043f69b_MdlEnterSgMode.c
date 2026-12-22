// MdlEnterSgMode @ 0043f69b  block .text  size 389

/* NAMES.md: MdlEnterSgMode  [likely] */

void MdlEnterSgMode(short param_1)

{
  int iVar1;
  short local_10;
  short local_c;
  
  if (param_1 == 0) {
    local_10 = *(short *)(g_mdlBlock + 0x8182);
  }
  else if (param_1 == 1) {
    local_10 = *(short *)(g_mdlBlock + 0x8184);
  }
  if (local_10 == 0) {
    if (*(short *)(g_mdlBlock + 0x8234 + param_1 * 0x14) != 0) {
      local_c = 0;
      while ((local_c < 5 && (*(short *)(g_mdlBlock + 0x8234 + param_1 * 0x14 + local_c * 2) != 0)))
      {
        iVar1 = CEcsMonitor::WriteReg
                          (g_pEcs,(int)*(short *)(g_mdlBlock + 0x8234 + param_1 * 0x14 + local_c * 2
                                                 ),
                           (int)*(short *)(g_mdlBlock + param_1 * 0x14 + 0x823e + local_c * 2),1);
        if (iVar1 == 0x20000002) {
          AfxMessageBox(s_ECS_syntax_Error_NG__NG__NG__0045eaf0,0,0);
        }
        if (iVar1 == 0x20000001) {
          AfxMessageBox(s_Can_t_connect_the_Monitor___Chec_0045eb14,0,0);
        }
        local_c = local_c + 1;
      }
    }
  }
  else if (local_10 == 7) {
    strcpy(&g_savedTimingName,(char *)(g_mdlBlock + 0x1f8));
    strcpy((char *)(g_mdlBlock + 0x1f8),s_Can_not_use_0045eb54);
  }
  return;
}

