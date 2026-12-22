// SignExtend8 @ 0043510b  block .text  size 41

/* NAMES.md: SignExtend8  [sure] */

uint SignExtend8(uint param_1)

{
  if ((param_1 & 0x80) != 0) {
    param_1 = (param_1 & 0x7f) - 0x80;
  }
  return param_1;
}

