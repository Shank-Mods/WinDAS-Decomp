// GetLastReleaseInfo @ 0043a596  block .text  size 236

/* NAMES.md: GetLastReleaseInfo  [likely] */

undefined4 GetLastReleaseInfo(char *param_1,short param_2)

{
  short sVar1;
  undefined2 extraout_var;
  void *_Memory;
  undefined4 uVar2;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 uVar3;
  
  sVar1 = GetReleaseCount(param_2);
  uVar3 = extraout_var;
  if (0 < sVar1) {
    _Memory = calloc((int)sVar1,0x34);
    if (_Memory == (void *)0x0) {
      return 0xffff;
    }
    uVar2 = ReadReleaseRecords(_Memory,param_2,sVar1);
    if ((short)uVar2 == -1) {
      free(_Memory);
      return CONCAT22(extraout_var_01,0xffff);
    }
    strcpy(param_1,(char *)((int)_Memory + sVar1 * 0x33 + -0x33));
    strcpy(param_1 + 0xf,(char *)((int)_Memory + sVar1 * 0x33 + -0x24));
    strcpy(param_1 + 0x1f,(char *)((int)_Memory + sVar1 * 0x33 + -0x14));
    free(_Memory);
    uVar3 = extraout_var_00;
  }
  return CONCAT22(uVar3,0xffff);
}

