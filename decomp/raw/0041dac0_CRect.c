// CRect @ 0041dac0  block .text  size 51

/* NAMES.md: CRect::CRect  [sure] */

undefined4 * __thiscall
CRect::CRect(CRect *this,undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
            )

{
  *(undefined4 *)this = param_1;
  *(undefined4 *)(this + 4) = param_2;
  *(undefined4 *)(this + 8) = param_3;
  *(undefined4 *)(this + 0xc) = param_4;
  return (undefined4 *)this;
}

