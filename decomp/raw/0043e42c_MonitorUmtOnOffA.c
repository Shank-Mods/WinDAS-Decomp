// MonitorUmtOnOffA @ 0043e42c  block .text  size 138

/* NAMES.md: MonitorUmtOnOffA  [guess] */

void MonitorUmtOnOffA(void)

{
  char *pcVar1;
  int local_8;
  
  if (*(short *)(g_chsItems + 0x68) != 0) {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsItems + 0x68));
    if (*pcVar1 == '!') {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x68),0,1);
    }
    else {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x68),1,1);
    }
    if (local_8 == 0) {
      AfxMessageBox(s_ECS_Error_UMT_ON_OFF__0045e3f8,0,0);
    }
  }
  return;
}

