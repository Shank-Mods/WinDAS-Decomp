// VtgSg_WriteIreFile @ 004413b9  block .text  size 885

/* NAMES.md: VtgSg_WriteIreFile  [guess] */

void VtgSg_WriteIreFile(void)

{
  char *pcVar1;
  FILE *_File;
  short sVar2;
  CHAR local_1d4 [256];
  undefined4 local_d4;
  short local_d0;
  char local_cc [52];
  short local_98;
  undefined *local_94;
  char local_90 [128];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044de92;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_d4);
  local_8 = 0;
  local_94 = CSgCtrl::GetSgPatternState();
  GetModuleFileNameA((HMODULE)0x0,local_1d4,0xff);
  pcVar1 = strrchr(local_1d4,0x5c);
  sVar2 = (short)pcVar1 - (short)local_1d4;
  strncpy(local_90,local_1d4,(int)sVar2);
  local_90[sVar2] = '\0';
  strcat(local_90,s__SG_DAS_IRE_vtc_0045efc8);
  _File = fopen(local_90,&DAT_0045efd8);
  strcpy(local_cc,s_VTG_Ver_5_2_0_HW_VTG_3A_135_08_3_0045efdc);
  fprintf(_File,&DAT_0045f004,local_cc);
  strcpy(local_cc,s_0_0_0_0045f00c);
  fprintf(_File,&DAT_0045f014,local_cc);
  local_98 = (short)((DAT_004606b0 * 0xff) / 100);
  switch(*(undefined4 *)(local_94 + 4)) {
  case 0:
    sprintf(local_cc,s__3d__3d__3d_0045f018,(int)local_98,0,0);
    break;
  case 1:
    sprintf(local_cc,s__3d__3d__3d_0045f024,0,(int)local_98,0);
    break;
  case 2:
    sprintf(local_cc,s__3d__3d__3d_0045f030,0,0,(int)local_98);
    break;
  default:
    sprintf(local_cc,s__3d__3d__3d_0045f060,(int)local_98,(int)local_98,(int)local_98);
    break;
  case 4:
    sprintf(local_cc,s__3d__3d__3d_0045f054,(int)local_98,0,(int)local_98);
    break;
  case 5:
    sprintf(local_cc,s__3d__3d__3d_0045f03c,(int)local_98,(int)local_98,0);
    break;
  case 6:
    sprintf(local_cc,s__3d__3d__3d_0045f048,0,(int)local_98,(int)local_98);
  }
  fprintf(_File,&DAT_0045f06c,local_cc);
  for (local_d0 = 2; local_d0 < 0x100; local_d0 = local_d0 + 1) {
    sprintf(local_cc,s__3d__3d__3d_0045f070,(int)local_d0,(int)local_d0,(int)local_d0);
    fprintf(_File,&DAT_0045f07c,local_cc);
  }
  fprintf(_File,s_700_300_0045f080);
  fclose(_File);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_d4);
  ExceptionList = local_10;
  return;
}

