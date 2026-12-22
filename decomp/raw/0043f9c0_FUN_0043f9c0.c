// FUN_0043f9c0 @ 0043f9c0  block .text  size 46

undefined4 * __thiscall FUN_0043f9c0(void *this,uint param_1)

{
  CSgModeGuard::~CSgModeGuard(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

