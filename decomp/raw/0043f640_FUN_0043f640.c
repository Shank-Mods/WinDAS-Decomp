// FUN_0043f640 @ 0043f640  block .text  size 46

undefined4 * __thiscall FUN_0043f640(void *this,uint param_1)

{
  CSgCtrl::~CSgCtrl(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

