// FUN_0043eb10 @ 0043eb10  block .text  size 46

undefined4 * __thiscall FUN_0043eb10(void *this,uint param_1)

{
  CGlobals::~CGlobals(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

