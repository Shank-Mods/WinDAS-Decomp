// FUN_0040a600 @ 0040a600  block .text  size 46

undefined4 * __thiscall FUN_0040a600(void *this,uint param_1)

{
  CMdlSelCus::~CMdlSelCus(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

