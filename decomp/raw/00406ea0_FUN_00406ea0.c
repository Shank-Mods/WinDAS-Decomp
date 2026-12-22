// FUN_00406ea0 @ 00406ea0  block .text  size 43

CComboBox * __thiscall FUN_00406ea0(void *this,uint param_1)

{
  CComboBox::~CComboBox(this);
  if ((param_1 & 1) != 0) {
    FUN_00406d40(this);
  }
  return this;
}

