// EcsOpenLog @ 0040e9f7  block .text  size 150

/* NAMES.md: EcsOpenLog  [sure] */

void EcsOpenLog(void)

{
  char *pcVar1;
  uint uVar2;
  CFileException *pCVar3;
  CString local_14 [4];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044ae35;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CString::CString(local_14);
  local_8 = 0;
  if (g_ecsType == 1) {
    CString::operator=(local_14,s_ecs_log_00459b04);
  }
  else {
    CString::operator=(local_14,s_ecs2_log_00459b0c);
  }
  pCVar3 = (CFileException *)0x0;
  uVar2 = 0x1021;
  pcVar1 = (char *)FUN_00404940((undefined4 *)local_14);
  CFile::Open((CFile *)&g_ecsLogFile,pcVar1,uVar2,pCVar3);
  gEcsLoggingOn = 1;
  local_8 = 0xffffffff;
  CString::~CString(local_14);
  ExceptionList = local_10;
  return;
}

