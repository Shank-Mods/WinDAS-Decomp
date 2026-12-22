// FUN_00405b10 @ 00405b10  block .text  size 46

undefined4 * __thiscall FUN_00405b10(void *this,uint param_1)

{
  CMdlSelCmm::~CMdlSelCmm(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

