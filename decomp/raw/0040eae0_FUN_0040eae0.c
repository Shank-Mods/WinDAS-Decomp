// FUN_0040eae0 @ 0040eae0  block .text  size 46

undefined4 * __thiscall FUN_0040eae0(void *this,uint param_1)

{
  CEcsPort::~CEcsPort(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

