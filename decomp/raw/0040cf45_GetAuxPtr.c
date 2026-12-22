// GetAuxPtr @ 0040cf45  block .text  size 30

/* NAMES.md: CEcsBus::GetAuxPtr  [guess] */

int __thiscall CEcsBus::GetAuxPtr(CEcsBus *this,int param_1)

{
  return param_1 * 0x24 + *(int *)(this + 0x454);
}

