// VtgSg_WriteBoxFile @ 0044102a  block .text  size 911

/* NAMES.md: VtgSg_WriteBoxFile  [guess] */

void VtgSg_WriteBoxFile(void)

{
  char *pcVar1;
  FILE *_File;
  short sVar2;
  CHAR local_184 [256];
  char local_84 [128];
  
  sqrt((double)(int)DAT_004606b2);
  sqrt((double)(int)DAT_004606b2);
  GetModuleFileNameA((HMODULE)0x0,local_184,0xff);
  pcVar1 = strrchr(local_184,0x5c);
  sVar2 = (short)pcVar1 - (short)local_184;
  strncpy(local_84,local_184,(int)sVar2);
  local_84[sVar2] = '\0';
  strcat(local_84,s__SG_DAS_BOX_vtp_0045ee18);
  _File = fopen(local_84,&DAT_0045ee28);
  fprintf(_File,&DAT_0045ee3c);
  fprintf(_File,&DAT_0045ee44);
  fprintf(_File,&DAT_0045ee54);
  ftol();
  fprintf(_File,s__s___3d_0045ee64,s_SET_A_0045ee5c);
  ftol();
  fprintf(_File,s__s___3d_0045ee78,s_SET_B_0045ee70);
  fprintf(_File,&DAT_0045ee9c);
  fprintf(_File,&DAT_0045eebc);
  fprintf(_File,&DAT_0045eec8);
  fprintf(_File,&DAT_0045eee0);
  fprintf(_File,&DAT_0045eef0);
  fprintf(_File,&DAT_0045ef00);
  fprintf(_File,&DAT_0045ef10);
  fprintf(_File,&DAT_0045ef20);
  fprintf(_File,&DAT_0045ef30);
  fprintf(_File,&DAT_0045ef40);
  fprintf(_File,&DAT_0045ef50);
  fprintf(_File,&DAT_0045ef60);
  fprintf(_File,&DAT_0045ef70);
  fprintf(_File,&DAT_0045ef80);
  fprintf(_File,&DAT_0045ef90);
  fprintf(_File,&DAT_0045efa0);
  fprintf(_File,&DAT_0045efb0);
  fprintf(_File,&DAT_0045efc4);
  fclose(_File);
  return;
}

