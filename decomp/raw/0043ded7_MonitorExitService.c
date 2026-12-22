// MonitorExitService @ 0043ded7  block .text  size 838

/* NAMES.md: MonitorExitService  [guess] */

void MonitorExitService(void)

{
  short sVar1;
  bool bVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int local_2c;
  int local_24;
  int local_1c;
  CString local_18 [4];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd2c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_18);
  local_8 = 0;
  local_1c = 0;
  MonitorKeyOnOffA();
  MonitorUmtOnOffA();
  while( true ) {
    while( true ) {
      iVar5 = local_1c;
      if (*(short *)(g_chsBlock + 0x640 + local_1c * 2) == 0) {
        local_8 = 0xffffffff;
        CString::~CString(local_18);
        ExceptionList = local_10;
        return;
      }
      pcVar3 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsBlock + 0x640 + local_1c * 2)
                                          );
      CString::operator=(local_18,pcVar3);
      bVar2 = operator(local_18,(uchar *)s_Timer_0045e32c);
      if (bVar2) {
        sVar1 = *(short *)(g_chsBlock + 0x654 + local_1c * 2);
        for (local_24 = 0; local_24 < sVar1; local_24 = local_24 + 1) {
          Sleep(100);
        }
      }
      if (-0x385 < *(short *)(g_chsBlock + 0x654 + local_1c * 2)) break;
      local_2c = (*(short *)(g_chsBlock + 0x654 + local_1c * 2) + 900) / -10;
      local_14 = -(*(short *)(g_chsBlock + 0x654 + local_1c * 2) + 900 + local_2c * 10);
      iVar4 = CEcsMonitor::WriteReg
                        ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x640 + local_1c * 2),
                         (int)*(short *)(g_chsBlock + 0x654 + local_1c * 2),1);
      if (iVar4 == 0x20000002) {
        do {
          local_1c = local_1c + 1;
          pcVar3 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsBlock + 0x640 +
                                                                     local_1c * 2));
          CString::operator=(local_18,pcVar3);
          bVar2 = operator(local_18,(uchar *)s_Timer_0045e334);
          if (bVar2) {
            sVar1 = *(short *)(g_chsBlock + 0x654 + local_1c * 2);
            for (local_24 = 0; local_24 < sVar1; local_24 = local_24 + 1) {
              Sleep(100);
            }
          }
          else {
            CEcsMonitor::WriteReg
                      ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x640 + local_1c * 2),
                       (int)*(short *)(g_chsBlock + 0x654 + local_1c * 2),1);
          }
          local_2c = local_2c + -1;
        } while (0 < local_2c);
        iVar5 = CEcsMonitor::WriteReg
                          ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x640 + iVar5 * 2),
                           (int)*(short *)(g_chsBlock + 0x654 + iVar5 * 2),1);
        if (iVar5 == 0x20000002) {
          AfxMessageBox(s_ECS_syntax_Error_NG__NG__NG__0045e33c,0,0);
        }
      }
      local_1c = local_14;
    }
    iVar5 = CEcsMonitor::WriteReg
                      ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x640 + local_1c * 2),
                       (int)*(short *)(g_chsBlock + 0x654 + local_1c * 2),1);
    if (iVar5 == 0x20000002) {
      AfxMessageBox(s_ECS_syntax_Error_0045e360,0,0);
    }
    if (iVar5 == 0x20000001) break;
    local_1c = local_1c + 1;
  }
  AfxMessageBox(s_Bus_is_NG___Check_connection___0045e374,0,0);
  local_8 = 0xffffffff;
  CString::~CString(local_18);
  ExceptionList = local_10;
  return;
}

