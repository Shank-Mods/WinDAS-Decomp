// SetChassisGlobals @ 0043d9a0  block .text  size 103

/* NAMES.md: SetChassisGlobals  [likely] */

void SetChassisGlobals(int param_1)

{
  g_pChs = param_1;
  g_chsBlock = CChsData::GetData(param_1);
  g_chsTiming = g_chsBlock + 0x14;
  g_chsItems = g_chsBlock + 300;
  g_chsFailure = g_chsBlock + 0x2b8;
  g_chsThunkRegs = g_chsBlock + 0x81c;
  return;
}

