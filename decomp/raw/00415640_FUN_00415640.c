// FUN_00415640 @ 00415640  block .text  size 43

CEdit * __thiscall FUN_00415640(void *this,uint param_1)

{
  CEdit::~CEdit(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

