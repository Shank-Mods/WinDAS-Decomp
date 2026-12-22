// RunStdSequenceB @ 0043e69b  block .text  size 350

/* NAMES.md: RunStdSequenceB  [guess] */

void RunStdSequenceB(void)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  int local_1c;
  int local_18;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dd52;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  local_18 = 0;
  do {
    if (*(int *)(g_stdBlock + 0x50 + local_18 * 8) == 0) {
      local_8 = 0xffffffff;
      CString::~CString(local_14);
      ExceptionList = local_10;
      return;
    }
    pcVar2 = (char *)CEcsBus::GetRegName(g_pEcs,*(uint *)(g_stdBlock + 0x50 + local_18 * 8));
    CString::operator=(local_14,pcVar2);
    bVar1 = operator(local_14,(uchar *)s_Timer_0045e468);
    if (bVar1) {
      iVar3 = *(int *)(g_stdBlock + 0x54 + local_18 * 8);
      for (local_1c = 0; local_1c < iVar3; local_1c = local_1c + 1) {
        Sleep(100);
      }
    }
    else {
      iVar3 = CEcsMonitor::WriteReg
                        ((CEcsMonitor *)g_pEcs,*(uint *)(g_stdBlock + 0x50 + local_18 * 8),
                         *(int *)(g_stdBlock + 0x54 + local_18 * 8),1);
      if (iVar3 == 0x20000002) {
        AfxMessageBox(s_ECS_syntax_Error_0045e470,0,0);
      }
      if (iVar3 == 0x20000001) {
        AfxMessageBox(s_Bus_is_NG___Check_connection___0045e484,0,0);
        local_8 = 0xffffffff;
        CString::~CString(local_14);
        ExceptionList = local_10;
        return;
      }
    }
    local_18 = local_18 + 1;
  } while( true );
}

