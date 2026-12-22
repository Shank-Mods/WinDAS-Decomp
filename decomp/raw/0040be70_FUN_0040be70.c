// FUN_0040be70 @ 0040be70  block .text  size 46

undefined4 * __thiscall FUN_0040be70(void *this,uint param_1)

{
  CEcsMonitor::~CEcsMonitor(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

