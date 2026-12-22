// FUN_00415690 @ 00415690  block .text  size 43

CScrollBar * __thiscall FUN_00415690(void *this,uint param_1)

{
  CScrollBar::~CScrollBar(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

