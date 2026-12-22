// SetMdl @ 0043da07  block .text  size 52

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* NAMES.md: CGlobals::SetMdl  [likely] */

void CGlobals::SetMdl(int param_1)

{
  g_pMdl = param_1;
  g_mdlBlock = CMdlData::GetData(param_1);
  _g_mdlTimings = g_mdlBlock + 0x18;
  return;
}

