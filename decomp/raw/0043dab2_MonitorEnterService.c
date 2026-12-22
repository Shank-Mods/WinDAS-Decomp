// MonitorEnterService @ 0043dab2  block .text  size 1061

/* NAMES.md: MonitorEnterService  [likely] */

void MonitorEnterService(void)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  uint local_24;
  int local_20;
  int local_1c;
  CString local_18 [4];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd19;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  HaspSeed(0,&local_2c,2,0xff,0,HASP_PASS1,HASP_PASS2,&local_24,&local_2c,&local_34,&local_38);
  iVar3 = local_38 - local_34;
  local_24 = local_24 + 1;
  local_2c = (local_24 & 0xff) << 4;
  if (local_2c == 0xeb) {
    local_34 = local_38 * 100;
  }
  if (iVar3 == 0x8d96) {
    CString::CString(local_18);
    local_8 = 0;
    local_1c = 0;
    g_bEcsLinkFailed = 0;
    while (*(short *)(g_chsBlock + 0x614 + local_1c * 2) != 0) {
      pcVar2 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsBlock + 0x614 + local_1c * 2)
                                          );
      CString::operator=(local_18,pcVar2);
      bVar1 = operator(local_18,(uchar *)s_Timer_0045e264);
      if (bVar1) {
        local_30 = (int)*(short *)(g_chsBlock + 0x628 + local_1c * 2);
        for (local_28 = 0; local_28 < local_30; local_28 = local_28 + 1) {
          Sleep(100);
        }
      }
      if (*(short *)(g_chsBlock + 0x628 + local_1c * 2) < -900) {
        local_20 = local_1c;
        local_3c = (*(short *)(g_chsBlock + 0x628 + local_1c * 2) + 900) / -10;
        local_14 = -(*(short *)(g_chsBlock + 0x628 + local_1c * 2) + 900 + local_3c * 10);
        local_40 = CEcsMonitor::WriteReg
                             ((CEcsMonitor *)g_pEcs,
                              (int)*(short *)(g_chsBlock + 0x614 + local_1c * 2),
                              (int)*(short *)(g_chsBlock + 0x628 + local_1c * 2),1);
        if (local_40 == 0x20000002) {
          local_1c = local_20;
          do {
            local_1c = local_1c + 1;
            pcVar2 = (char *)CEcsBus::GetRegName(g_pEcs,(int)*(short *)(g_chsBlock + 0x614 +
                                                                       local_1c * 2));
            CString::operator=(local_18,pcVar2);
            bVar1 = operator(local_18,(uchar *)s_Timer_0045e26c);
            if (bVar1) {
              local_30 = (int)*(short *)(g_chsBlock + 0x628 + local_1c * 2);
              for (local_28 = 0; local_28 < local_30; local_28 = local_28 + 1) {
                Sleep(100);
              }
            }
            else {
              CEcsMonitor::WriteReg
                        ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x614 + local_1c * 2),
                         (int)*(short *)(g_chsBlock + 0x628 + local_1c * 2),1);
            }
            local_3c = local_3c + -1;
          } while (0 < local_3c);
          local_40 = CEcsMonitor::WriteReg
                               ((CEcsMonitor *)g_pEcs,
                                (int)*(short *)(g_chsBlock + 0x614 + local_20 * 2),
                                (int)*(short *)(g_chsBlock + 0x628 + local_20 * 2),1);
          if (local_40 == 0x20000002) {
            AfxMessageBox(s_ECS_syntax_Error_NG__NG__NG__0045e274,0,0);
          }
        }
        if (local_40 == 0x20000001) {
          AfxMessageBox(s_Can_t_connect_the_Monitor___Chec_0045e298,0,0);
          g_bEcsLinkFailed = 1;
          local_8 = 0xffffffff;
          CString::~CString(local_18);
          ExceptionList = local_10;
          return;
        }
        g_bEcsLinkFailed = 0;
        local_1c = local_14;
      }
      else {
        iVar3 = CEcsMonitor::WriteReg
                          ((CEcsMonitor *)g_pEcs,(int)*(short *)(g_chsBlock + 0x614 + local_1c * 2),
                           (int)*(short *)(g_chsBlock + 0x628 + local_1c * 2),1);
        if (iVar3 == 0x20000002) {
          AfxMessageBox(s_ECS_syntax_Error_0045e2d8,0,0);
        }
        if (iVar3 == 0x20000001) {
          AfxMessageBox(s_Can_t_connect_the_Monitor___Chec_0045e2ec,0,0);
          g_bEcsLinkFailed = 1;
          local_8 = 0xffffffff;
          CString::~CString(local_18);
          ExceptionList = local_10;
          return;
        }
        local_1c = local_1c + 1;
      }
    }
    MonitorKeyOnOffB();
    local_8 = 0xffffffff;
    CString::~CString(local_18);
  }
  else {
    local_34 = local_38 * 0xff;
    g_bEcsLinkFailed = 1;
    AfxMessageBox(s_Check_Configuration__0045e24c,0,0);
  }
  ExceptionList = local_10;
  return;
}

