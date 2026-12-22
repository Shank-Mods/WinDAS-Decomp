// FixupButtonJumps @ 00434d8f  block .text  size 130

/* NAMES.md: FixupButtonJumps  [likely] */

void FixupButtonJumps(void)

{
  short local_8;
  
  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    if ((*(short *)(&DAT_00460350 + local_8 * 2) == 1) &&
       (*(short *)(&DAT_00460344 + local_8 * 2) == 0)) {
      *(short *)(&DAT_00460344 + local_8 * 2) = DAT_0046035c + 1;
    }
    if (*(short *)(&DAT_00460350 + local_8 * 2) == 2) {
      *(undefined2 *)(&DAT_00460344 + local_8 * 2) = 0;
    }
  }
  return;
}

