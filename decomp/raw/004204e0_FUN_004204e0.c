// FUN_004204e0 @ 004204e0  block .text  size 46

undefined4 * __thiscall FUN_004204e0(void *this,uint param_1)

{
  CMdlData::~CMdlData(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

