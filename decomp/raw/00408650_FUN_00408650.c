// FUN_00408650 @ 00408650  block .text  size 43

CButton * __thiscall FUN_00408650(void *this,uint param_1)

{
  CButton::~CButton(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

