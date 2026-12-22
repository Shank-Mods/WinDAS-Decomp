// SgCheckTimingLimits @ 0043f343  block .text  size 739

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CSgCtrl::SgCheckTimingLimits  [likely] */

undefined4 CSgCtrl::SgCheckTimingLimits(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  undefined4 uVar7;
  uint uVar8;
  
  sVar1 = ftol();
  if (*(short *)(&g_sgLimits + g_sgType * 10) < sVar1) {
    if (g_sgLimitMsg != 0) {
      AfxMessageBox(s_SG_can_t_set_this_Timing___Conve_0045ea2c,0,0);
    }
    _DAT_0045e51c = _DAT_0045e51c / 2.0;
  }
  sVar1 = ftol();
  if (*(short *)(&g_sgLimits + g_sgType * 10) < sVar1) {
    if (g_sgLimitMsg != 0) {
      AfxMessageBox(s_SG_can_t_set_this_Timing___Conve_0045ea68,0,0);
    }
    _DAT_0045e51c = _DAT_0045e51c / 2.0;
  }
  sVar1 = ftol();
  if (*(short *)(&DAT_0045e57a + g_sgType * 10) < sVar1) {
    AfxMessageBox(s_SG_can_t_set_this_Timing__>>__HF_0045eaa8,0,0);
    uVar7 = 0;
  }
  else {
    sVar1 = ftol();
    if (*(short *)(&DAT_0045e57c + g_sgType * 10) < sVar1) {
      AfxMessageBox(s_SG_can_t_set_this_Timing__>>__VF_0045eacc,0,0);
      uVar7 = 0;
    }
    else {
      sVar1 = ftol();
      uVar8 = (int)sVar1 & 0x80000001;
      if ((int)uVar8 < 0) {
        uVar8 = (uVar8 - 1 | 0xfffffffe) + 1;
      }
      if (uVar8 == 1) {
        sVar1 = ftol();
        sVar2 = ftol();
        sVar3 = ftol();
        sVar4 = ftol();
        sVar5 = ftol();
        sVar6 = ftol();
        sVar1 = sVar1 + -1;
        _DAT_0045e51c = ((float)(int)sVar1 * _DAT_0045e520) / 1e+06 + 0.0005;
        _DAT_0045e538 = ((1.0 / _DAT_0045e520) / (float)(int)sVar1) * 1e+06;
        _DAT_0045e524 = (float)(int)sVar1 * _DAT_0045e538;
        _DAT_0045e528 = (float)(int)sVar2 * _DAT_0045e538;
        _DAT_0045e52c = (float)(int)sVar3 * _DAT_0045e538;
        _DAT_0045e530 = (float)(int)sVar4 * _DAT_0045e538;
        _DAT_0045e534 = (float)(int)sVar5 * _DAT_0045e538;
        _DAT_0045e538 = (float)(int)(short)(sVar6 + -1) * _DAT_0045e538;
      }
      uVar7 = 1;
    }
  }
  return uVar7;
}

