// FUN_00404910 @ 00404910  block .text  size 46

undefined4 * __thiscall FUN_00404910(void *this,uint param_1)

{
  CMdlSelCya::~CMdlSelCya(this);
  if ((param_1 & 1) != 0) {
    operator_delete(this);
  }
  return this;
}

