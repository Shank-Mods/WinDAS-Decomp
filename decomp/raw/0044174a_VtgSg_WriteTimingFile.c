// VtgSg_WriteTimingFile @ 0044174a  block .text  size 2322

/* NAMES.md: VtgSg_WriteTimingFile  [likely] */

void VtgSg_WriteTimingFile(void)

{
  char *pcVar1;
  FILE *_File;
  short sVar2;
  CHAR local_1cc [256];
  undefined4 local_cc;
  char local_c8 [52];
  char *local_94;
  char local_90 [128];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0044dea8;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CSgCtrl::CSgCtrl(&local_cc);
  local_8 = 0;
  local_94 = CSgCtrl::GetSgTiming();
  GetModuleFileNameA((HMODULE)0x0,local_1cc,0xff);
  pcVar1 = strrchr(local_1cc,0x5c);
  sVar2 = (short)pcVar1 - (short)local_1cc;
  strncpy(local_90,local_1cc,(int)sVar2);
  local_90[sVar2] = '\0';
  strcat(local_90,s__SG_DAS_VTG_vtt_0045f08c);
  _File = fopen(local_90,&DAT_0045f09c);
  strcpy(local_c8,s_VTG_Ver_5_0_4_HTIM_VLIN_HW_VTG_3_0045f0a0);
  fprintf(_File,&DAT_0045f0d0);
  strcpy(local_c8,s_DAS_VTG_File_0045f0d4);
  fprintf(_File,&DAT_0045f0e4);
  sprintf(local_c8,s__3_3f_0045f0e8,(double)(*(float *)(local_94 + 0x28) / 1000.0));
  fprintf(_File,&DAT_0045f0f0);
  sprintf(local_c8,s__3_3f_0045f0f4,(double)*(float *)(local_94 + 0x2c));
  fprintf(_File,&DAT_0045f0fc);
  sprintf(local_c8,s__3_3f_0045f100,(double)*(float *)(local_94 + 0x40));
  fprintf(_File,&DAT_0045f108);
  sprintf(local_c8,s__5_0f_0045f10c,
          (double)(((*(float *)(local_94 + 0x24) / *(float *)(local_94 + 0x28)) * 1e+06 *
                   *(float *)(local_94 + 0x40)) / *(float *)(local_94 + 0x2c)));
  fprintf(_File,&DAT_0045f114);
  sprintf(local_c8,s__3_3f_0045f118,(double)*(float *)(local_94 + 0x38));
  fprintf(_File,&DAT_0045f120);
  sprintf(local_c8,s__3_3f_0045f124,(double)*(float *)(local_94 + 0x3c));
  fprintf(_File,&DAT_0045f12c);
  sprintf(local_c8,&DAT_0045f130);
  fprintf(_File,&DAT_0045f134);
  sprintf(local_c8,&DAT_0045f138);
  if (*(int *)(local_94 + 0x7c) != 0) {
    sprintf(local_c8,&DAT_0045f13c);
  }
  fprintf(_File,&DAT_0045f140);
  sprintf(local_c8,&DAT_0045f144);
  fprintf(_File,&DAT_0045f148);
  sprintf(local_c8,&DAT_0045f14c);
  fprintf(_File,&DAT_0045f150);
  if (*(int *)(local_94 + 100) != 0) {
    if (*(int *)(local_94 + 0x6c) == 0) {
      strcpy(local_c8,&DAT_0045f158);
    }
    else {
      strcpy(local_c8,&DAT_0045f154);
    }
    fprintf(_File,&DAT_0045f15c);
    if (*(int *)(local_94 + 0x70) == 0) {
      strcpy(local_c8,&DAT_0045f164);
    }
    else {
      strcpy(local_c8,&DAT_0045f160);
    }
    fprintf(_File,&DAT_0045f168);
    strcpy(local_c8,&DAT_0045f16c);
    fprintf(_File,&DAT_0045f170);
    strcpy(local_c8,&DAT_0045f174);
    fprintf(_File,&DAT_0045f178);
  }
  if (*(int *)(local_94 + 0x60) != 0) {
    strcpy(local_c8,&DAT_0045f17c);
    fprintf(_File,&DAT_0045f184);
    fprintf(_File,&DAT_0045f188);
    strcpy(local_c8,&DAT_0045f18c);
    fprintf(_File,&DAT_0045f190);
    strcpy(local_c8,&DAT_0045f194);
    fprintf(_File,&DAT_0045f198);
  }
  if (*(int *)(local_94 + 0x68) != 0) {
    strcpy(local_c8,&DAT_0045f19c);
    fprintf(_File,&DAT_0045f1a0);
    strcpy(local_c8,&DAT_0045f1a4);
    fprintf(_File,&DAT_0045f1ac);
    strcpy(local_c8,&DAT_0045f1b0);
    fprintf(_File,&DAT_0045f1b4);
    if (*(int *)(local_94 + 0x6c) == 0) {
      strcpy(local_c8,&DAT_0045f1bc);
    }
    else {
      strcpy(local_c8,&DAT_0045f1b8);
    }
    fprintf(_File,&DAT_0045f1c0);
  }
  sprintf(local_c8,s__3_3f_0045f1c4,(double)*(float *)(local_94 + 0x34));
  fprintf(_File,&DAT_0045f1cc);
  sprintf(local_c8,&DAT_0045f1d0);
  fprintf(_File,&DAT_0045f1d4);
  sprintf(local_c8,s__3_3f_0045f1d8,(double)*(float *)(local_94 + 0x24));
  fprintf(_File,&DAT_0045f1e0);
  if (*(int *)(local_94 + 0x7c) == 0) {
    strcpy(local_c8,&DAT_0045f1e8);
  }
  else {
    strcpy(local_c8,&DAT_0045f1e4);
  }
  fprintf(_File,&DAT_0045f1ec);
  strcpy(local_c8,&DAT_0045f1f0);
  fprintf(_File,&DAT_0045f1f4);
  fprintf(_File,&DAT_0045f1f8);
  fprintf(_File,&DAT_0045f1fc);
  fprintf(_File,&DAT_0045f200);
  strcpy(local_c8,&DAT_0045f204);
  fprintf(_File,&DAT_0045f208);
  strcpy(local_c8,&DAT_0045f20c);
  fprintf(_File,&DAT_0045f210);
  fclose(_File);
  local_8 = 0xffffffff;
  CSgCtrl::~CSgCtrl(&local_cc);
  ExceptionList = local_10;
  return;
}

