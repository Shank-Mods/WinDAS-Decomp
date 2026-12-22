// MonitorPowerOn @ 0043e21d  block .text  size 124

/* NAMES.md: MonitorPowerOn  [likely] */

int MonitorPowerOn(void)

{
  char *pcVar1;
  int local_8;
  
  pcVar1 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsItems + 100));
  if (*pcVar1 == '#') {
    local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 100),0,1);
  }
  else {
    local_8 = CEcsMonitor::WriteReg((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsItems + 100),1,1);
  }
  if (local_8 == 0) {
    AfxMessageBox(s_ECS_Error_POWER_ON__0045e398,0,0);
  }
  return local_8;
}

