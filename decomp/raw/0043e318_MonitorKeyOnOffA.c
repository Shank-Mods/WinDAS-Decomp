// MonitorKeyOnOffA @ 0043e318  block .text  size 138

/* NAMES.md: MonitorKeyOnOffA  [guess] */

void MonitorKeyOnOffA(void)

{
  char *pcVar1;
  int local_8;
  
  if (*(short *)(g_chsItems + 0x66) != 0) {
    pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsItems + 0x66));
    if (*pcVar1 == '!') {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x66),0,1);
    }
    else {
      local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 0x66),1,1);
    }
    if (local_8 == 0) {
      AfxMessageBox(s_ECS_Error_KEY_ON_OFF__0045e3c8,0,0);
    }
  }
  return;
}

