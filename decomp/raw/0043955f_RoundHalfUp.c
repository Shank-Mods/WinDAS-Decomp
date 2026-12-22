// RoundHalfUp @ 0043955f  block .text  size 69

/* NAMES.md: RoundHalfUp  [likely] */

undefined4 __thiscall RoundHalfUp(void *this,float param_1)

{
  undefined4 uVar1;
  
  if ((0.5 <= param_1) || (param_1 < 0.0)) {
    uVar1 = ftol(this);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

