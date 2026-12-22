// entry @ 00449e6e  block .text  size 338

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void entry(void)

{
  undefined4 *puVar1;
  uint uVar2;
  HMODULE pHVar3;
  byte *pbVar4;
  HINSTANCE__ *pHVar5;
  undefined1 auStack_7a [6];
  char **local_74;
  _startupinfo local_70;
  int local_6c;
  char **local_68;
  int local_64;
  _STARTUPINFOA local_60;
  undefined1 *local_1c;
  void *pvStack_14;
  undefined *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004528a0;
  puStack_10 = &DAT_00449fd8;
  pvStack_14 = ExceptionList;
  local_1c = auStack_7a + -0xe;
  local_8 = 0;
  ExceptionList = &pvStack_14;
  __set_app_type(2);
  _DAT_004607f4 = 0xffffffff;
  DAT_004607f8 = 0xffffffff;
  puVar1 = (undefined4 *)__p__fmode();
  *puVar1 = DAT_004607e8;
  puVar1 = (undefined4 *)__p__commode();
  *puVar1 = DAT_004607e4;
  _DAT_004607f0 = *(undefined4 *)_adjust_fdiv_exref;
  FUN_0044a005();
  if (DAT_0045f7e0 == 0) {
    __setusermatherr(&LAB_0044a002);
  }
  FUN_00449ff0();
  initterm(&DAT_00459064,&DAT_00459068);
  local_70.newmode = DAT_004607e0;
  __getmainargs(&local_64,&local_74,&local_68,DAT_004607dc,&local_70);
  initterm(&DAT_00459000,&DAT_00459060);
  pbVar4 = *(byte **)_acmdln_exref;
  if (*pbVar4 != 0x22) {
    do {
      if (*pbVar4 < 0x21) goto LAB_00449f61;
      pbVar4 = pbVar4 + 1;
    } while( true );
  }
  do {
    pbVar4 = pbVar4 + 1;
    if (*pbVar4 == 0) break;
  } while (*pbVar4 != 0x22);
  if (*pbVar4 != 0x22) goto LAB_00449f61;
  do {
    pbVar4 = pbVar4 + 1;
LAB_00449f61:
  } while ((*pbVar4 != 0) && (*pbVar4 < 0x21));
  local_60.dwFlags = 0;
  GetStartupInfoA(&local_60);
  if ((local_60.dwFlags & 1) == 0) {
    uVar2 = 10;
  }
  else {
    uVar2 = (uint)local_60.wShowWindow;
  }
  pHVar5 = (HINSTANCE__ *)0x0;
  pHVar3 = GetModuleHandleA((LPCSTR)0x0);
  local_6c = FUN_0044a020(pHVar3,pHVar5,(char *)pbVar4,uVar2);
                    /* WARNING: Subroutine does not return */
  exit(local_6c);
}

