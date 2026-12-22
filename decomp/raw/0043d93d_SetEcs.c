// SetEcs @ 0043d93d  block .text  size 31

/* NAMES.md: CGlobals::SetEcs  [likely] */

void __thiscall CGlobals::SetEcs(CGlobals *this,undefined4 param_1)

{
  g_pEcs = param_1;
  SetState(this,0);
  return;
}

