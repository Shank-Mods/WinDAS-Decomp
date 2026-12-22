// FUN_00422930 @ 00422930  block .text  size 46

undefined4 * __thiscall FUN_00422930(void *this,uint param_1)

{
  CMdlSelMai::~CMdlSelMai(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

