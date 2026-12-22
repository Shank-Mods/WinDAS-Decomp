// QdSg_FreeIre @ 004395a4  block .text  size 490

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: QdSg_FreeIre  [guess] */

void QdSg_FreeIre(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  double dVar4;
  float fVar5;
  float fVar6;
  char local_a0 [52];
  undefined1 local_6c [52];
  char local_38 [52];
  
  _DAT_004606a8 = (double)(int)DAT_004606b2;
  _DAT_004606a0 = (float)(int)DAT_004606b0 / 100.0;
  dVar4 = sqrt(_DAT_004606a8);
  fVar6 = (float)((float10)10.0 - (float10)dVar4);
  _DAT_0046053c = (float)(((float10)10.0 - (float10)dVar4) / (float10)20.0);
  dVar4 = sqrt(_DAT_004606a8);
  fVar5 = (float)dVar4;
  _DAT_00460540 = fVar5 / 10.0;
  iVar1 = (int)DAT_00460546;
  DAT_00460536 = ftol();
  iVar2 = (int)DAT_00460544;
  DAT_0046053a = ftol();
  iVar3 = (int)DAT_00460546;
  DAT_00460534 = ftol();
  DAT_00460538 = ftol((int)DAT_00460544,iVar3,iVar2,iVar1,fVar5,fVar6);
  port_command(&DAT_0045d1e8,local_6c);
  port_command(&DAT_0045d1f0,local_6c);
  sprintf(local_38,s_RECT_White__4d__4d__4d__4d_GrayP_0045d1f8,(int)DAT_00460536,(int)DAT_0046053a,
          (int)DAT_00460534,(int)DAT_00460538);
  port_command(local_38,local_6c);
  sprintf(local_a0,s_AVSC__1_3f__1_3f__1_3f_0045d220,(double)_DAT_004606a0,(double)_DAT_004606a0,
          (double)_DAT_004606a0);
  port_command(local_a0,local_6c);
  port_command(&DAT_0045d238,local_6c);
  port_command(s_IMGA_FREE_IRE_0045d240,local_6c);
  return;
}

