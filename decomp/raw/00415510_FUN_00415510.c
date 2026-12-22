// FUN_00415510 @ 00415510  block .text  size 43

CGdiObject * __thiscall FUN_00415510(void *this,uint param_1)

{
  CFont::~CFont(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

