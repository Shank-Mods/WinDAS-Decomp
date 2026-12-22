// FUN_0042a4b0 @ 0042a4b0  block .text  size 46

undefined4 * __thiscall FUN_0042a4b0(void *this,uint param_1)

{
  CServiceKey::~CServiceKey(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

