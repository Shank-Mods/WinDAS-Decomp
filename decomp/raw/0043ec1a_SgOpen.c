// SgOpen @ 0043ec1a  block .text  size 703

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CSgCtrl::SgOpen  [likely] */

undefined4 CSgCtrl::SgOpen(void)

{
  char cVar1;
  int iVar2;
  int local_44;
  char local_38 [52];
  
  switch(g_sgType) {
  case 0:
  case 1:
  case 2:
  case 3:
    if (g_sgPort == 0) {
      AfxMessageBox(s_Astro_SG_is_not_used__Please_che_0045e780,0,0);
    }
    else {
      cVar1 = VG_SelectTransWay(0);
      if (cVar1 != '\0') {
        AfxMessageBox(s_ASTRO_SG_PORT_SETUP_ERROR_0045e70c,0,0);
        return 1;
      }
      cVar1 = VG_SelectSeriConfig(0x2580,7,0,0,g_sgPort);
      if (cVar1 != '\0') {
        AfxMessageBox(s_ASTRO_SG_PORT_SETUP_ERROR_0045e728,0,0);
        return 1;
      }
      cVar1 = VG_SelectDevice(1,3);
      if (cVar1 != '\0') {
        AfxMessageBox(s_ASTRO_SG_PANEL_ROM_SETUP_ERROR_0045e744,0,0);
        return 1;
      }
      cVar1 = VG_Open();
      if (cVar1 != '\0') {
        AfxMessageBox(s_ASTRO_SG_PORT_SETUP_ERROR_0045e764,0,0);
        return 1;
      }
      VG_Close();
    }
    break;
  case 4:
  case 5:
    cVar1 = VTG_OpenCard(g_vtgCard);
    g_vtgCard = (int)cVar1;
    if (g_vtgCard == -1) {
      AfxMessageBox(s_VG516_530_is_NG__Please_check_co_0045e7b8,0,0);
    }
    break;
  case 6:
    switch(g_sgIsaNo) {
    case 0:
      AfxMessageBox(s_QD801GF_ISA_is_not_used__Please_c_0045e7e4,0,0);
      break;
    case 1:
      local_44 = port_open(&DAT_0045e81c);
      break;
    case 2:
      local_44 = port_open(&DAT_0045e824);
      break;
    case 3:
      local_44 = port_open(&DAT_0045e82c);
      break;
    case 4:
      local_44 = port_open(&DAT_0045e834);
      break;
    default:
      local_44 = 0;
    }
    if (local_44 != 0) {
      AfxMessageBox(s_QD801GF_ISA_is_NG__Please_check_c_0045e83c,0,0);
    }
    break;
  case 7:
    switch(g_sgPort) {
    case 0:
      AfxMessageBox(s_QD801GF_232_is_not_used__Please_c_0045e86c,0,0);
      break;
    case 1:
      local_44 = port_open(&DAT_0045e8a4);
      break;
    case 2:
      local_44 = port_open(&DAT_0045e8ac);
      break;
    case 3:
      local_44 = port_open(&DAT_0045e8b4);
      break;
    case 4:
      local_44 = port_open(&DAT_0045e8bc);
      break;
    default:
      local_44 = 0;
    }
    if (local_44 != 0) {
      AfxMessageBox(s_QD801GF_232_is_NG__Please_check_c_0045e8c4,0,0);
    }
    break;
  case 10:
    iVar2 = port_open(&DAT_0045e8f4);
    if (iVar2 < 1) {
      port_command(s_VERF__0045e920,local_38);
      _DAT_004606c8 = atof(local_38);
    }
    else {
      AfxMessageBox(s_QD_PCI_Cards_will_be_inaccessabl_0045e8fc,0,0);
    }
  }
  return 1;
}

