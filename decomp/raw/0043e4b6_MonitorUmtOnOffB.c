// MonitorUmtOnOffB @ 0043e4b6  block .text  size 138

/* NAMES.md: MonitorUmtOnOffB  [guess] */

void MonitorUmtOnOffB(void)

{
  char *pcVar1;
  int local_8;
  
  if (*(short *)(g_chsItems + 0x68) != 0) {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsItems + 0x68));
    if (*pcVar1 == '!') {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x68),1,1);
    }
    else {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x68),0,1);
    }
    if (local_8 == 0) {
      AfxMessageBox(s_ECS_Error_UMT_ON_OFF__0045e410,0,0);
    }
  }
  return;
}

